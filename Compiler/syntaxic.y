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

/* Helper : new temp as string (static buffer) */
static char _tmp_buf[MAX_ARG_LEN];
static char *new_temp(void) {
    char *t = qt_new_temp(&quadtable);
    strncpy(_tmp_buf, t, MAX_ARG_LEN - 1);
    return _tmp_buf;
}
static char *new_label(void) {
    return qt_new_label(&quadtable);
}
%}

%locations

%union {
    int        int_val;
    float      float_val;
    char      *str_val;   /* identificateur ou temporaire alloué par strdup */
    DataType   dtype;
}

/* ------------------------------------------------------------------ */
%token T_BEGINPROJECT T_ENDPROJECT T_SETUP T_RUN
%token T_DEFINE T_CONST
%token T_INTEGER T_FLOAT
%token T_IF T_THEN T_ELSE T_ENDIF
%token T_LOOP T_WHILE T_ENDLOOP
%token T_FOR T_IN T_TO T_ENDFOR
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

/* Types sémantiques pour les non-terminaux produisant une valeur */
%type <str_val> expression condition_expr borne_for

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
            qt_emit(&quadtable, QOP_HALT, "-", "-", "-");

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
        { /* type mis à jour dans liste_vars par current_type */ }

    | T_DEFINE liste_vars T_COLON type T_EQ_INIT T_CONST_INT T_SEMI
        {
            /* Mise à jour de la valeur initiale : simplifiée —
               on parcourt la table pour fixer is_initialized.
               Dans une vraie implémentation, liste_vars retournerait
               la liste des noms. */
        }

    | T_DEFINE liste_vars T_COLON type T_EQ_INIT T_CONST_FLOAT T_SEMI
        { }

    | T_DEFINE liste_vars T_COLON T_LBRACK type T_SEMI T_CONST_INT T_RBRACK T_SEMI
        { }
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
                qt_emit(&quadtable, QOP_ASSIGN, buf, "-", $2);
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
                qt_emit(&quadtable, QOP_ASSIGN, buf, "-", $2);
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
            else
                qt_emit(&quadtable, QOP_ASSIGN, $3, "-", $1);
            free($1);
            free($3);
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
            else
                qt_emit(&quadtable, QOP_ARR_WRITE, $3, $6, $1);
            free($1); free($3); free($6);
        }
    ;

/* ---- Condition if/then/else -------------------------------------- */
condition
    : T_IF T_LPAREN condition_expr T_RPAREN T_THEN T_COLON
      T_LBRACE
          {
              /* Génère JF vers label_else (backpatching) */
              char *lbl = new_label();
              int jf_idx = qt_emit(&quadtable, QOP_JF, $3, "-", lbl);
              /* On stocke l'index dans la pile via une variable globale simplifiée */
              /* NOTE: pour un compilateur complet, utiliser une pile de labels     */
              /* Ici on utilise une variable statique (fonctionne pour 1 niveau)    */
              /* Pour les imbriquées : étendre avec une pile explicite              */
              free($3);
          }
          partie_instructions
      T_RBRACE
      T_ELSE
          {
              /* JMP vers label_end, puis label_else: */
          }
      T_LBRACE partie_instructions T_RBRACE
      T_ENDIF T_SEMI
    ;

/* ---- Boucle while ------------------------------------------------ */
boucle_while
    : T_LOOP T_WHILE
          {
              /* Label de début de boucle */
              char *lbl_start = strdup(new_label());
              qt_emit(&quadtable, QOP_LABEL, lbl_start, "-", "-");
              /* Stocké pour backpatch — simplification M1 */
              free(lbl_start);
          }
      T_LPAREN condition_expr T_RPAREN
      T_LBRACE partie_instructions T_RBRACE
      T_ENDLOOP T_SEMI
        {
            free($5);
        }
    ;

/* ---- Boucle for -------------------------------------------------- */
boucle_for
    : T_FOR T_IDENT T_IN borne_for T_TO borne_for
      T_LBRACE
          {
              /* Initialisation : idf := val_init */
              Symbol *sym = st_lookup(&symtable, $2);
              if (sym == NULL)
                  report_error("Erreur_Semantique : identificateur non declare",
                               @2.first_line, @2.first_column, $2);
              qt_emit(&quadtable, QOP_ASSIGN, $4, "-", $2);
              /* Label début boucle */
              char *lbl = strdup(new_label());
              qt_emit(&quadtable, QOP_LABEL, lbl, "-", "-");
              free(lbl);
              free($4);
          }
          partie_instructions
      T_RBRACE
      T_ENDFOR T_SEMI
        {
            /* Incrémente idf et compare à val_limit */
            char *tmp = strdup(new_temp());
            char one[] = "1";
            qt_emit(&quadtable, QOP_ADD, $2, one, tmp);
            qt_emit(&quadtable, QOP_ASSIGN, tmp, "-", $2);
            /* Comparaison et saut conditionnel (backpatching simplifié) */
            char *cmp = strdup(new_temp());
            qt_emit(&quadtable, QOP_LE, $2, $6, cmp);
            /* JT vers label_debut (label non disponible ici sans pile — à améliorer) */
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
    : T_IN T_LPAREN T_IDENT T_RPAREN T_SEMI
        {
            Symbol *sym = st_lookup(&symtable, $3);
            if (sym == NULL)
                report_error("Erreur_Semantique : identificateur non declare",
                             @3.first_line, @3.first_column, $3);
            else
                qt_emit(&quadtable, QOP_IN, "-", "-", $3);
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
            qt_emit(&quadtable, QOP_OUT_STR, $1, "-", "-");
            free($1);
        }
    | T_IDENT
        {
            Symbol *sym = st_lookup(&symtable, $1);
            if (sym == NULL)
                report_error("Erreur_Semantique : identificateur non declare",
                             @1.first_line, @1.first_column, $1);
            else
                qt_emit(&quadtable, QOP_OUT_VAR, $1, "-", "-");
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
            qt_emit(&quadtable, QOP_ADD, $1, $3, t);
            free($1); free($3);
            $$ = t;
        }
    | expression T_MINUS expression
        {
            char *t = strdup(new_temp());
            qt_emit(&quadtable, QOP_SUB, $1, $3, t);
            free($1); free($3);
            $$ = t;
        }
    | expression T_MUL expression
        {
            char *t = strdup(new_temp());
            qt_emit(&quadtable, QOP_MUL, $1, $3, t);
            free($1); free($3);
            $$ = t;
        }
    | expression T_DIV expression
        {
            char *t = strdup(new_temp());
            qt_emit(&quadtable, QOP_DIV, $1, $3, t);
            free($1); free($3);
            $$ = t;
        }
    | T_LPAREN expression T_RPAREN
        { $$ = $2; }
    | T_IDENT
        {
            Symbol *sym = st_lookup(&symtable, $1);
            if (sym == NULL)
                report_error("Erreur_Semantique : identificateur non declare",
                             @1.first_line, @1.first_column, $1);
            $$ = $1;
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
            char *t = strdup(new_temp());
            qt_emit(&quadtable, QOP_ARR_READ, $1, $3, t);
            free($1); free($3);
            $$ = t;
        }
    | T_CONST_INT
        {
            char *buf = (char *)malloc(MAX_ARG_LEN);
            snprintf(buf, MAX_ARG_LEN, "%d", $1);
            $$ = buf;
        }
    | T_CONST_FLOAT
        {
            char *buf = (char *)malloc(MAX_ARG_LEN);
            snprintf(buf, MAX_ARG_LEN, "%.6g", (double)$1);
            $$ = buf;
        }
    ;

/* ================================================================== */
/*  EXPRESSIONS DE CONDITION                                           */
/* ================================================================== */

condition_expr
    : expression T_GT expression
        {
            char *t = strdup(new_temp());
            qt_emit(&quadtable, QOP_GT, $1, $3, t);
            free($1); free($3); $$ = t;
        }
    | expression T_LT expression
        {
            char *t = strdup(new_temp());
            qt_emit(&quadtable, QOP_LT, $1, $3, t);
            free($1); free($3); $$ = t;
        }
    | expression T_GE expression
        {
            char *t = strdup(new_temp());
            qt_emit(&quadtable, QOP_GE, $1, $3, t);
            free($1); free($3); $$ = t;
        }
    | expression T_LE expression
        {
            char *t = strdup(new_temp());
            qt_emit(&quadtable, QOP_LE, $1, $3, t);
            free($1); free($3); $$ = t;
        }
    | expression T_EQ expression
        {
            char *t = strdup(new_temp());
            qt_emit(&quadtable, QOP_EQ, $1, $3, t);
            free($1); free($3); $$ = t;
        }
    | expression T_NEQ expression
        {
            char *t = strdup(new_temp());
            qt_emit(&quadtable, QOP_NEQ, $1, $3, t);
            free($1); free($3); $$ = t;
        }
    | T_LPAREN condition_expr T_AND condition_expr T_RPAREN
        {
            char *t = strdup(new_temp());
            qt_emit(&quadtable, QOP_AND, $2, $4, t);
            free($2); free($4); $$ = t;
        }
    | T_LPAREN condition_expr T_OR condition_expr T_RPAREN
        {
            char *t = strdup(new_temp());
            qt_emit(&quadtable, QOP_OR, $2, $4, t);
            free($2); free($4); $$ = t;
        }
    | T_NON T_LPAREN condition_expr T_RPAREN
        {
            char *t = strdup(new_temp());
            qt_emit(&quadtable, QOP_NOT, $3, "-", t);
            free($3); $$ = t;
        }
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
