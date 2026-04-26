/*
  syntaxic.y — Analyse syntaxico-sémantique + génération de code intermédiaire
  ProLang Compiler — Master 1 USTHB 2025/2026

  CORRECTION conflit shift/reduce :
     liste_vars (récursion gauche pure), tableau distingué par T_LBRACK
*/

%{
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "table_Hashage.h"
#include "quad.h"
#include "optimizer.h"
#include "codegen.h"

/* ------- Tables globales ------- */
SymbolTable symtable;
QuadTable   quadtable;

/* ------- Fonctions utilitaires ------- */
extern int  yylex(void);
extern int  yylineno;
extern int  yycolumn;
extern char *yytext;

void yyerror(const char *msg);

static void report_error(const char *type, int line, int col, const char *entity) {
    fprintf(stderr, "%s, ligne %d, colonne %d, entite : '%s'\n",
            type, line, col, entity);
}

static DataType current_type = TYPE_UNKNOWN;

/* --- Liste temporaire des variables en attente de type --- */
#define MAX_PENDING_VARS 64
static char pending_vars[MAX_PENDING_VARS][MAX_NAME_LEN];
static int  pending_count = 0;

static void pending_reset(void) { pending_count = 0; }
static void pending_add(const char *name) {
    if (pending_count < MAX_PENDING_VARS) {
        strncpy(pending_vars[pending_count], name, MAX_NAME_LEN - 1);
        pending_vars[pending_count][MAX_NAME_LEN - 1] = '\0';
        pending_count++;
    }
}

/* ExprInfo est defini dans table_Hashage.h */

/* Helper : new temp as string (static buffer) */
static char _tmp_buf[MAX_ARG_LEN];
static char *new_temp(void) {
    char *t = qt_new_temp(&quadtable);
    strncpy(_tmp_buf, t, MAX_ARG_LEN - 1);
    return _tmp_buf;
}

/* Helper : resoudre le type d'une operation binaire (mode strict) */
static DataType check_binop_types(DataType left, DataType right,
                                   int line, int col, const char *op) {
    if (left == TYPE_UNKNOWN || right == TYPE_UNKNOWN)
        return TYPE_UNKNOWN;
    if (left != right) {
        fprintf(stderr,
            "Erreur_Semantique : incompatibilite de types dans l operation '%s'"
            " (integer vs float), ligne %d, colonne %d\n", op, line, col);
        return TYPE_UNKNOWN;
    }
    return left;
}
%}

%locations

%union {
    int        int_val;
    float      float_val;
    char      *str_val;   /* identificateur ou temporaire alloue par strdup */
    DataType   dtype;
    ExprInfo   expr;      /* expression avec type propage */
}

/* ------------------------------------------------------------------ */
%token T_BEGINPROJECT T_ENDPROJECT T_SETUP T_RUN
%token T_DEFINE T_CONST
%token T_INTEGER T_FLOAT
%token T_IF T_THEN T_ELSE T_ENDIF
%token T_LOOP T_WHILE T_ENDLOOP
%token T_FOR T_FOR_IN T_TO T_ENDFOR
%token T_INPUT
%token T_AND T_OR T_NON
%token T_OUT
%token <str_val>   T_IDENT T_STRING
%token <int_val>   T_CONST_INT
%token <float_val> T_CONST_FLOAT
%token T_ASSIGN T_EQ_INIT
%token T_LE T_GE T_EQ T_NEQ T_LT T_GT
%token T_PLUS T_MINUS T_MUL T_DIV
%token T_SEMI T_COLON T_PIPE
%token T_LBRACE T_RBRACE T_LBRACK T_RBRACK T_LPAREN T_RPAREN T_COMMA

/* Types semantiques pour les non-terminaux produisant une valeur */
%type <expr>    expression
%type <str_val> condition_expr borne_for

%left  T_AND
%left  T_OR
%right T_NON
%left  T_LT T_GT T_LE T_GE T_EQ T_NEQ
%left  T_PLUS T_MINUS
%left  T_MUL T_DIV

%%

programme
    : T_BEGINPROJECT T_IDENT T_SEMI
      T_SETUP T_COLON
          partie_declarations
      T_RUN T_COLON
      T_LBRACE
          partie_instructions
      T_RBRACE
      T_ENDPROJECT T_SEMI
        {
            /* Émet HALT */
            qt_emit(&quadtable, QOP_HALT, "vide", "vide", "vide");

            /* Affiche table des symboles */
            st_print(&symtable);

            /* Affiche code intermédiaire brut */
            qt_print(&quadtable);

            /* Optimisation */
            opt_run(&quadtable);
            qt_print(&quadtable);

            /* Génération 8086 */
            FILE *asm_fp = fopen("output.asm", "w");
            if (asm_fp) {
                cg_generate(&quadtable, &symtable, asm_fp);
                fclose(asm_fp);
                printf("[CodeGen] Fichier output.asm créé.\n");
            } else {
                perror("output.asm");
            }

            free($2);
        }
    ;

/* ================================================================== */
/*  DÉCLARATIONS                                                        */
/* ================================================================== */

partie_declarations
    : partie_declarations declaration
    | /* ε */
    ;

declaration
    : decl_define
    | decl_constante
    ;

decl_define
    : T_DEFINE liste_vars T_COLON type T_SEMI
        {
            /* Mise à jour rétroactive du type pour toutes les vars en attente */
            int i;
            for (i = 0; i < pending_count; i++) {
                Symbol *sym = st_lookup(&symtable, pending_vars[i]);
                if (sym) sym->type = current_type;
            }
            pending_reset();
        }

    | T_DEFINE liste_vars T_COLON type T_EQ_INIT T_CONST_INT T_SEMI
        {
            /* Mise à jour du type + valeur initiale entière */
            int i;
            for (i = 0; i < pending_count; i++) {
                Symbol *sym = st_lookup(&symtable, pending_vars[i]);
                if (sym) {
                    sym->type = current_type;
                    sym->is_initialized = 1;
                    if (current_type == TYPE_INTEGER)
                        sym->value.int_val = $6;
                    else
                        sym->value.float_val = (float)$6;
                    /* Quadruplet d'initialisation */
                    char buf[MAX_ARG_LEN];
                    snprintf(buf, MAX_ARG_LEN, "%d", $6);
                    qt_emit(&quadtable, QOP_ASSIGN, buf, "vide", pending_vars[i]);
                }
            }
            pending_reset();
        }

    | T_DEFINE liste_vars T_COLON type T_EQ_INIT T_CONST_FLOAT T_SEMI
        {
            /* Mise à jour du type + valeur initiale flottante */
            int i;
            for (i = 0; i < pending_count; i++) {
                Symbol *sym = st_lookup(&symtable, pending_vars[i]);
                if (sym) {
                    sym->type = current_type;
                    sym->is_initialized = 1;
                    if (current_type == TYPE_FLOAT)
                        sym->value.float_val = $6;
                    else
                        sym->value.int_val = (int)$6;
                    /* Quadruplet d'initialisation */
                    char buf[MAX_ARG_LEN];
                    snprintf(buf, MAX_ARG_LEN, "%.6g", (double)$6);
                    qt_emit(&quadtable, QOP_ASSIGN, buf, "vide", pending_vars[i]);
                }
            }
            pending_reset();
        }

    | T_DEFINE liste_vars T_COLON T_LBRACK type T_SEMI T_CONST_INT T_RBRACK T_SEMI
        {
            /* Mise à jour : nature ARRAY + type + taille */
            int i;
            for (i = 0; i < pending_count; i++) {
                Symbol *sym = st_lookup(&symtable, pending_vars[i]);
                if (sym) {
                    sym->type = current_type;
                    sym->nature = NAT_ARRAY;
                    sym->array_size = $7;
                }
            }
            pending_reset();
        }
    ;

liste_vars
    : T_IDENT
        {
            if (st_lookup(&symtable, $1) != NULL) {
                report_error("Erreur_Semantique : double declaration",
                             @1.first_line, @1.first_column, $1);
            } else {
                Value empty_val; empty_val.int_val = 0;
                st_insert(&symtable, $1, NAT_VAR, TYPE_UNKNOWN,
                          0, empty_val, 0, @1.first_line, @1.first_column);
                pending_add($1);
            }
            free($1);
        }
    | liste_vars T_PIPE T_IDENT
        {
            if (st_lookup(&symtable, $3) != NULL) {
                report_error("Erreur_Semantique : double declaration",
                             @3.first_line, @3.first_column, $3);
            } else {
                Value empty_val; empty_val.int_val = 0;
                st_insert(&symtable, $3, NAT_VAR, TYPE_UNKNOWN,
                          0, empty_val, 0, @3.first_line, @3.first_column);
                pending_add($3);
            }
            free($3);
        }
    ;

decl_constante
    : T_CONST T_IDENT T_COLON T_INTEGER T_EQ_INIT T_CONST_INT T_SEMI
        {
            if (st_lookup(&symtable, $2) != NULL) {
                report_error("Erreur_Semantique : double declaration",
                             @2.first_line, @2.first_column, $2);
            } else {
                Value v; v.int_val = $6;
                st_insert(&symtable, $2, NAT_CONST, TYPE_INTEGER,
                          1, v, 0, @2.first_line, @2.first_column);
                /* Quadruplet d'initialisation */
                char buf[MAX_ARG_LEN];
                snprintf(buf, MAX_ARG_LEN, "%d", $6);
                qt_emit(&quadtable, QOP_ASSIGN, buf, "vide", $2);
            }
            free($2);
        }
    | T_CONST T_IDENT T_COLON T_FLOAT T_EQ_INIT T_CONST_FLOAT T_SEMI
        {
            if (st_lookup(&symtable, $2) != NULL) {
                report_error("Erreur_Semantique : double declaration",
                             @2.first_line, @2.first_column, $2);
            } else {
                Value v; v.float_val = $6;
                st_insert(&symtable, $2, NAT_CONST, TYPE_FLOAT,
                          1, v, 0, @2.first_line, @2.first_column);
                char buf[MAX_ARG_LEN];
                snprintf(buf, MAX_ARG_LEN, "%.6g", (double)$6);
                qt_emit(&quadtable, QOP_ASSIGN, buf, "vide", $2);
            }
            free($2);
        }
    | error T_SEMI
        { yyerror("Erreur_Syntaxique : declaration de constante malformee"); }
    ;

type
    : T_INTEGER { current_type = TYPE_INTEGER; }
    | T_FLOAT   { current_type = TYPE_FLOAT;   }
    ;

/* ================================================================== */
/*  INSTRUCTIONS                                                        */
/* ================================================================== */

partie_instructions
    : partie_instructions instruction
    | /* ε */
    ;

instruction
    : affectation
    | condition
    | boucle_while
    | boucle_for
    | lecture
    | ecriture
    | error T_SEMI
        { yyerror("Erreur_Syntaxique : instruction invalide"); }
    ;

/* ---- Affectation ------------------------------------------------- */
affectation
    : T_IDENT T_ASSIGN expression T_SEMI
        {
            Symbol *sym = st_lookup(&symtable, $1);
            if (sym == NULL)
                report_error("Erreur_Semantique : identificateur non declare",
                             @1.first_line, @1.first_column, $1);
            else if (sym->nature == NAT_CONST)
                report_error("Erreur_Semantique : tentative de modification d une constante",
                             @1.first_line, @1.first_column, $1);
            else {
                /* Verification incompatibilite de types dans l'affectation */
                if (sym->type != TYPE_UNKNOWN && $3.type != TYPE_UNKNOWN
                    && sym->type != $3.type) {
                    fprintf(stderr,
                        "Erreur_Semantique : incompatibilite de types dans l affectation"
                        " (%s <- %s), ligne %d, colonne %d, entite : '%s'\n",
                        sym->type == TYPE_INTEGER ? "integer" : "float",
                        $3.type == TYPE_INTEGER ? "integer" : "float",
                        @1.first_line, @1.first_column, $1);
                }
                qt_emit(&quadtable, QOP_ASSIGN, $3.place, "vide", $1);
            }
            free($1);
            free($3.place);
        }
    | T_IDENT T_LBRACK expression T_RBRACK T_ASSIGN expression T_SEMI
        {
            Symbol *sym = st_lookup(&symtable, $1);
            if (sym == NULL)
                report_error("Erreur_Semantique : identificateur non declare",
                             @1.first_line, @1.first_column, $1);
            else if (sym->nature != NAT_ARRAY)
                report_error("Erreur_Semantique : indexation d une variable non-tableau",
                             @1.first_line, @1.first_column, $1);
            else {
                /* Verification indice flottant */
                if ($3.type == TYPE_FLOAT)
                    report_error("Erreur_Semantique : indice de tableau de type reel (entier requis)",
                                 @3.first_line, @3.first_column, $1);
                /* Verification incompatibilite de types */
                if (sym->type != TYPE_UNKNOWN && $6.type != TYPE_UNKNOWN
                    && sym->type != $6.type) {
                    fprintf(stderr,
                        "Erreur_Semantique : incompatibilite de types dans l affectation"
                        " (%s <- %s), ligne %d, colonne %d, entite : '%s'\n",
                        sym->type == TYPE_INTEGER ? "integer" : "float",
                        $6.type == TYPE_INTEGER ? "integer" : "float",
                        @1.first_line, @1.first_column, $1);
                }
                qt_emit(&quadtable, QOP_ARR_WRITE, $3.place, $6.place, $1);
            }
            free($1); free($3.place); free($6.place);
        }
    ;

/* ---- Condition if/then/else -------------------------------------- */
condition
    : T_IF T_LPAREN condition_expr T_RPAREN T_THEN T_COLON
      T_LBRACE
          {
              /* BZ : si la condition est fausse, sauter vers le bloc else */
              /* arg1 = index cible (inconnu, sera patché par backpatching) */
              /* arg2 = variable contenant le résultat de la condition     */
              int bz_idx = qt_emit(&quadtable, QOP_BZ, "vide", $3, "vide");
              free($3);
              $<int_val>$ = bz_idx; /* sauvegarde index BZ pour backpatching */
          }
          partie_instructions
      T_RBRACE
      T_ELSE
          {
              /* BR : saut inconditionnel pour éviter le bloc else */
              int br_idx = qt_emit(&quadtable, QOP_BR, "vide", "vide", "vide");
              /* Backpatch du BZ : il saute ici (début du bloc else) */
              char idx_buf[MAX_ARG_LEN];
              snprintf(idx_buf, MAX_ARG_LEN, "%d", quadtable.count);
              qt_patch_arg1(&quadtable, $<int_val>8, idx_buf);
              $<int_val>$ = br_idx; /* sauvegarde index BR pour backpatching */
          }
      T_LBRACE partie_instructions T_RBRACE
      T_ENDIF T_SEMI
          {
              /* Backpatch du BR : il saute ici (après le bloc else) */
              char idx_buf[MAX_ARG_LEN];
              snprintf(idx_buf, MAX_ARG_LEN, "%d", quadtable.count);
              qt_patch_arg1(&quadtable, $<int_val>12, idx_buf);
          }
    ;

/* ---- Boucle while ------------------------------------------------ */
boucle_while
    : T_LOOP T_WHILE
          {
              /* Sauvegarde l'index de début (où la condition sera évaluée) */
              $<int_val>$ = quadtable.count;
          }
      T_LPAREN condition_expr T_RPAREN
          {
              /* BZ : si condition fausse, sortir de la boucle */
              int bz_idx = qt_emit(&quadtable, QOP_BZ, "vide", $5, "vide");
              free($5);
              $<int_val>$ = bz_idx; /* sauvegarde index BZ pour backpatching */
          }
      T_LBRACE partie_instructions T_RBRACE
      T_ENDLOOP T_SEMI
        {
            /* BR : retour au début de la boucle (réévaluer la condition) */
            char start_buf[MAX_ARG_LEN];
            snprintf(start_buf, MAX_ARG_LEN, "%d", $<int_val>3);
            qt_emit(&quadtable, QOP_BR, start_buf, "vide", "vide");
            /* Backpatch du BZ : il saute ici (après la boucle) */
            char end_buf[MAX_ARG_LEN];
            snprintf(end_buf, MAX_ARG_LEN, "%d", quadtable.count);
            qt_patch_arg1(&quadtable, $<int_val>7, end_buf);
        }
    ;

/* ---- Boucle for -------------------------------------------------- */
boucle_for
    : T_FOR T_IDENT T_FOR_IN borne_for T_TO borne_for
      T_LBRACE
          {
              /* Initialisation : idf = val_init */
              Symbol *sym = st_lookup(&symtable, $2);
              if (sym == NULL)
                  report_error("Erreur_Semantique : identificateur non declare",
                               @2.first_line, @2.first_column, $2);
              qt_emit(&quadtable, QOP_ASSIGN, $4, "vide", $2);
              free($4);
              /* Sauvegarde l'index de début du corps de boucle */
              $<int_val>$ = quadtable.count;
          }
          partie_instructions
      T_RBRACE
      T_ENDFOR T_SEMI
        {
            /* Incrémente idf */
            char *tmp = strdup(new_temp());
            qt_emit(&quadtable, QOP_ADD, $2, "1", tmp);
            qt_emit(&quadtable, QOP_ASSIGN, tmp, "vide", $2);
            /* Comparaison i <= limite */
            char *cmp = strdup(new_temp());
            qt_emit(&quadtable, QOP_LE, $2, $6, cmp);
            /* BZ : si condition fausse (i > limite), sortir */
            int bz_idx = qt_emit(&quadtable, QOP_BZ, "vide", cmp, "vide");
            /* BR : retour au début du corps de boucle */
            char start_buf[MAX_ARG_LEN];
            snprintf(start_buf, MAX_ARG_LEN, "%d", $<int_val>8);
            qt_emit(&quadtable, QOP_BR, start_buf, "vide", "vide");
            /* Backpatch du BZ : il saute ici (après la boucle) */
            char exit_buf[MAX_ARG_LEN];
            snprintf(exit_buf, MAX_ARG_LEN, "%d", quadtable.count);
            qt_patch_arg1(&quadtable, bz_idx, exit_buf);
            free(tmp); free(cmp); free($2); free($6);
        }
    ;

borne_for
    : T_CONST_INT
        {
            char *buf = (char *)malloc(MAX_ARG_LEN);
            snprintf(buf, MAX_ARG_LEN, "%d", $1);
            $$ = buf;
        }
    | T_IDENT
        {
            Symbol *sym = st_lookup(&symtable, $1);
            if (sym == NULL)
                report_error("Erreur_Semantique : identificateur non declare",
                             @1.first_line, @1.first_column, $1);
            $$ = $1; /* $1 est déjà un strdup du lexer */
        }
    ;

/* ---- Lecture ----------------------------------------------------- */
lecture
    : T_INPUT T_LPAREN T_IDENT T_RPAREN T_SEMI
        {
            Symbol *sym = st_lookup(&symtable, $3);
            if (sym == NULL)
                report_error("Erreur_Semantique : identificateur non declare",
                             @3.first_line, @3.first_column, $3);
            else
                qt_emit(&quadtable, QOP_IN, "vide", "vide", $3);
            free($3);
        }
    ;

/* ---- Écriture ---------------------------------------------------- */
ecriture
    : T_OUT T_LPAREN liste_out T_RPAREN T_SEMI
    ;

liste_out
    : elem_out
    | liste_out T_COMMA elem_out
    ;

elem_out
    : T_STRING
        {
            qt_emit(&quadtable, QOP_OUT_STR, $1, "vide", "vide");
            free($1);
        }
    | T_IDENT
        {
            Symbol *sym = st_lookup(&symtable, $1);
            if (sym == NULL)
                report_error("Erreur_Semantique : identificateur non declare",
                             @1.first_line, @1.first_column, $1);
            else
                qt_emit(&quadtable, QOP_OUT_VAR, $1, "vide", "vide");
            free($1);
        }
    ;

/* ================================================================== */
/*  EXPRESSIONS ARITHMÉTIQUES                                          */
/* ================================================================== */

expression
    : expression T_PLUS expression
        {
            char *t = strdup(new_temp());
            DataType rt = check_binop_types($1.type, $3.type,
                              @2.first_line, @2.first_column, "+");
            qt_emit(&quadtable, QOP_ADD, $1.place, $3.place, t);
            free($1.place); free($3.place);
            $$.place = t;
            $$.type  = rt;
        }
    | expression T_MINUS expression
        {
            char *t = strdup(new_temp());
            DataType rt = check_binop_types($1.type, $3.type,
                              @2.first_line, @2.first_column, "-");
            qt_emit(&quadtable, QOP_SUB, $1.place, $3.place, t);
            free($1.place); free($3.place);
            $$.place = t;
            $$.type  = rt;
        }
    | expression T_MUL expression
        {
            char *t = strdup(new_temp());
            DataType rt = check_binop_types($1.type, $3.type,
                              @2.first_line, @2.first_column, "*");
            qt_emit(&quadtable, QOP_MUL, $1.place, $3.place, t);
            free($1.place); free($3.place);
            $$.place = t;
            $$.type  = rt;
        }
    | expression T_DIV expression
        {
            /* Verification division par zero (constantes connues) */
            if ($3.type == TYPE_INTEGER && strcmp($3.place, "0") == 0)
                report_error("Erreur_Semantique : division par zero",
                             @3.first_line, @3.first_column, $3.place);
            else if ($3.type == TYPE_FLOAT && atof($3.place) == 0.0)
                report_error("Erreur_Semantique : division par zero",
                             @3.first_line, @3.first_column, $3.place);

            char *t = strdup(new_temp());
            DataType rt = check_binop_types($1.type, $3.type,
                              @2.first_line, @2.first_column, "/");
            qt_emit(&quadtable, QOP_DIV, $1.place, $3.place, t);
            free($1.place); free($3.place);
            $$.place = t;
            $$.type  = rt;
        }
    | T_LPAREN expression T_RPAREN
        { $$ = $2; }
    | T_IDENT
        {
            Symbol *sym = st_lookup(&symtable, $1);
            if (sym == NULL)
                report_error("Erreur_Semantique : identificateur non declare",
                             @1.first_line, @1.first_column, $1);
            $$.place = $1;
            $$.type  = (sym != NULL) ? sym->type : TYPE_UNKNOWN;
        }
    | T_IDENT T_LBRACK expression T_RBRACK
        {
            Symbol *sym = st_lookup(&symtable, $1);
            if (sym == NULL)
                report_error("Erreur_Semantique : identificateur non declare",
                             @1.first_line, @1.first_column, $1);
            else if (sym->nature != NAT_ARRAY)
                report_error("Erreur_Semantique : indexation d une variable non-tableau",
                             @1.first_line, @1.first_column, $1);
            /* Verification indice flottant */
            if ($3.type == TYPE_FLOAT)
                report_error("Erreur_Semantique : indice de tableau de type reel (entier requis)",
                             @3.first_line, @3.first_column, $1);
            char *t = strdup(new_temp());
            qt_emit(&quadtable, QOP_ARR_READ, $1, $3.place, t);
            free($1); free($3.place);
            $$.place = t;
            $$.type  = (sym != NULL) ? sym->type : TYPE_UNKNOWN;
        }
    | T_CONST_INT
        {
            char *buf = (char *)malloc(MAX_ARG_LEN);
            snprintf(buf, MAX_ARG_LEN, "%d", $1);
            $$.place = buf;
            $$.type  = TYPE_INTEGER;
        }
    | T_CONST_FLOAT
        {
            char *buf = (char *)malloc(MAX_ARG_LEN);
            snprintf(buf, MAX_ARG_LEN, "%.6g", (double)$1);
            $$.place = buf;
            $$.type  = TYPE_FLOAT;
        }
    ;

/* ================================================================== */
/*  EXPRESSIONS DE CONDITION                                           */
/* ================================================================== */

condition_expr
    : expression T_GT expression
        {
            char *t = strdup(new_temp());
            check_binop_types($1.type, $3.type, @2.first_line, @2.first_column, ">");
            qt_emit(&quadtable, QOP_GT, $1.place, $3.place, t);
            free($1.place); free($3.place); $$ = t;
        }
    | expression T_LT expression
        {
            char *t = strdup(new_temp());
            check_binop_types($1.type, $3.type, @2.first_line, @2.first_column, "<");
            qt_emit(&quadtable, QOP_LT, $1.place, $3.place, t);
            free($1.place); free($3.place); $$ = t;
        }
    | expression T_GE expression
        {
            char *t = strdup(new_temp());
            check_binop_types($1.type, $3.type, @2.first_line, @2.first_column, ">=");
            qt_emit(&quadtable, QOP_GE, $1.place, $3.place, t);
            free($1.place); free($3.place); $$ = t;
        }
    | expression T_LE expression
        {
            char *t = strdup(new_temp());
            check_binop_types($1.type, $3.type, @2.first_line, @2.first_column, "<=");
            qt_emit(&quadtable, QOP_LE, $1.place, $3.place, t);
            free($1.place); free($3.place); $$ = t;
        }
    | expression T_EQ expression
        {
            char *t = strdup(new_temp());
            check_binop_types($1.type, $3.type, @2.first_line, @2.first_column, "==");
            qt_emit(&quadtable, QOP_EQ, $1.place, $3.place, t);
            free($1.place); free($3.place); $$ = t;
        }
    | expression T_NEQ expression
        {
            char *t = strdup(new_temp());
            check_binop_types($1.type, $3.type, @2.first_line, @2.first_column, "!=");
            qt_emit(&quadtable, QOP_NEQ, $1.place, $3.place, t);
            free($1.place); free($3.place); $$ = t;
        }
    | condition_expr T_AND condition_expr
        {
            char *t = strdup(new_temp());
            qt_emit(&quadtable, QOP_AND, $1, $3, t);
            free($1); free($3); $$ = t;
        }
    | condition_expr T_OR condition_expr
        {
            char *t = strdup(new_temp());
            qt_emit(&quadtable, QOP_OR, $1, $3, t);
            free($1); free($3); $$ = t;
        }
    | T_NON T_LPAREN condition_expr T_RPAREN
        {
            char *t = strdup(new_temp());
            qt_emit(&quadtable, QOP_NOT, $3, "vide", t);
            free($3); $$ = t;
        }
    | T_LPAREN condition_expr T_RPAREN
        { $$ = $2; }
    ;

%%

/* ================================================================== */
void yyerror(const char *msg) {
    fprintf(stderr, "%s, ligne %d, colonne %d, entite : '%s'\n",
            msg, yylineno, yycolumn, yytext ? yytext : "?");
}

int main(int argc, char *argv[]) {
    extern FILE *yyin;

    if (argc > 1) {
        yyin = fopen(argv[1], "r");
        if (!yyin) { perror(argv[1]); return EXIT_FAILURE; }
    } else {
        yyin = stdin;
    }

    st_init(&symtable);
    qt_init(&quadtable);

    int result = yyparse();

    qt_free(&quadtable);
    st_free(&symtable);
    if (yyin != stdin) fclose(yyin);

    if (result == 0)
        printf("Compilation terminee avec succes.\n");
    else
        printf("Compilation terminee avec des erreurs.\n");

    return result;
}
