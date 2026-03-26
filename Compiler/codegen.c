/*
 * codegen8086.c
 * =============
 * Génération du code assembleur 8086 (NASM syntax) depuis les quadruplets.
 * ProLang Compiler — Master 1 USTHB 2025/2026
 *
 * Conventions :
 *  - Modèle SMALL  (une seule segment de données, une seule segment de code)
 *  - Variables déclarées dans .data / .bss
 *  - Temporaires stockés dans .bss  (t0, t1, …  → DW chacun)
 *  - Entiers → AX/BX (16 bits)
 *  - Flottants → simulation entière (arrondi)
 *  - Chaînes de texte → section .data avec '\0' terminal
 *  - OUT utilise la macro DOS int 21h (ah=09h pour chaîne, ah=02h pour char)
 *  - IN  utilise la macro DOS int 21h (ah=01h → AL)
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "codegen.h"

/* ------------------------------------------------------------------ */
/*  Structures internes                                                 */
/* ------------------------------------------------------------------ */

#define MAX_STRINGS  256
#define MAX_STR_LEN  256

typedef struct {
    char label[32];
    char value[MAX_STR_LEN];
} StringEntry;

static StringEntry str_pool[MAX_STRINGS];
static int         str_count = 0;

/* ------------------------------------------------------------------ */
/*  Utilitaires                                                         */
/* ------------------------------------------------------------------ */

static int is_number(const char *s) {
    if (!s || !*s) return 0;
    const char *p = s;
    if (*p == '-' || *p == '+') p++;
    int dot = 0, digits = 0;
    for (; *p; p++) {
        if (*p == '.') { if (dot++) return 0; }
        else if (isdigit((unsigned char)*p)) digits++;
        else return 0;
    }
    return digits > 0;
}

/* Ajoute une chaîne littérale dans le pool, retourne son label */
static const char *add_string(const char *val) {
    int i;
    for (i = 0; i < str_count; i++)
        if (strcmp(str_pool[i].value, val) == 0)
            return str_pool[i].label;
    snprintf(str_pool[str_count].label, 32, "str_%d", str_count);
    strncpy(str_pool[str_count].value, val, MAX_STR_LEN - 1);
    return str_pool[str_count++].label;
}

/* ------------------------------------------------------------------ */
/*  Émission d'une valeur dans AX                                       */
/* ------------------------------------------------------------------ */
static void load_ax(FILE *fp, const char *op) {
    if (!op || strcmp(op, "-") == 0) return;
    if (is_number(op))
        fprintf(fp, "    mov  ax, %d\n", atoi(op));
    else
        fprintf(fp, "    mov  ax, [%s]\n", op);
}

static void load_bx(FILE *fp, const char *op) {
    if (!op || strcmp(op, "-") == 0) return;
    if (is_number(op))
        fprintf(fp, "    mov  bx, %d\n", atoi(op));
    else
        fprintf(fp, "    mov  bx, [%s]\n", op);
}

static void store_ax(FILE *fp, const char *dest) {
    if (!dest || strcmp(dest, "-") == 0) return;
    fprintf(fp, "    mov  [%s], ax\n", dest);
}

/* ------------------------------------------------------------------ */
/*  Sections .data et .bss                                             */
/* ------------------------------------------------------------------ */

static void emit_data_section(FILE *fp, const SymbolTable *st) {
    int i;
    fprintf(fp, "section .data\n");

    /* Chaînes pour les messages d'OUT */
    /* Elles sont émises après le parcours des quadruplets (deux passes) */

    /* Variables/constantes initialisées */
    for (i = 0; i < TABLE_SIZE; i++) {
        Symbol *sym = st->buckets[i];
        while (sym) {
            if (sym->nature == NAT_CONST || sym->is_initialized) {
                if (sym->type == TYPE_INTEGER)
                    fprintf(fp, "    %-16s dw %d\n", sym->name, sym->value.int_val);
                else
                    /* float : stocké comme entier arrondi pour 8086 simple */
                    fprintf(fp, "    %-16s dw %d  ; float approx\n",
                            sym->name, (int)sym->value.float_val);
            }
            sym = sym->next;
        }
    }

    /* Séparateur + newline pour OUT */
    fprintf(fp, "    _newline        db 0Dh, 0Ah, '$'\n");
    fprintf(fp, "\n");
}

static void emit_bss_section(FILE *fp, const SymbolTable *st, int temp_count) {
    int i;
    fprintf(fp, "section .bss\n");

    /* Variables non initialisées */
    for (i = 0; i < TABLE_SIZE; i++) {
        Symbol *sym = st->buckets[i];
        while (sym) {
            if (sym->nature == NAT_VAR && !sym->is_initialized) {
                if (sym->nature == NAT_ARRAY)
                    fprintf(fp, "    %-16s resw %d\n", sym->name, sym->array_size);
                else
                    fprintf(fp, "    %-16s resw 1\n", sym->name);
            }
            sym = sym->next;
        }
    }

    /* Temporaires */
    for (i = 0; i < temp_count; i++)
        fprintf(fp, "    t%-15d resw 1\n", i);

    /* Buffer pour l'entrée utilisateur */
    fprintf(fp, "    _input_buf      resb 16\n");
    fprintf(fp, "\n");
}

/* ------------------------------------------------------------------ */
/*  Corps du code                                                       */
/* ------------------------------------------------------------------ */

static void emit_quad(FILE *fp, const Quad *q) {
    switch (q->opcode) {

    /* ---- Affectation -------------------------------------------- */
    case QOP_ASSIGN:
        load_ax(fp, q->arg1);
        store_ax(fp, q->result);
        break;

    /* ---- Arithmétiques ------------------------------------------ */
    case QOP_ADD:
        load_ax(fp, q->arg1);
        load_bx(fp, q->arg2);
        fprintf(fp, "    add  ax, bx\n");
        store_ax(fp, q->result);
        break;

    case QOP_SUB:
        load_ax(fp, q->arg1);
        load_bx(fp, q->arg2);
        fprintf(fp, "    sub  ax, bx\n");
        store_ax(fp, q->result);
        break;

    case QOP_MUL:
        load_ax(fp, q->arg1);
        load_bx(fp, q->arg2);
        fprintf(fp, "    imul ax, bx\n");
        store_ax(fp, q->result);
        break;

    case QOP_DIV:
        load_ax(fp, q->arg1);
        fprintf(fp, "    cwd\n");          /* sign-extend AX → DX:AX */
        load_bx(fp, q->arg2);
        fprintf(fp, "    idiv bx\n");      /* AX = quotient */
        store_ax(fp, q->result);
        break;

    /* ---- Accès tableau ------------------------------------------ */
    case QOP_ARR_READ:
        /* result = arr[index]  arg1=arr  arg2=index */
        load_bx(fp, q->arg2);
        fprintf(fp, "    shl  bx, 1\n");   /* index * 2 (DW = 2 octets) */
        fprintf(fp, "    mov  ax, [%s + bx]\n", q->arg1);
        store_ax(fp, q->result);
        break;

    case QOP_ARR_WRITE:
        /* arr[index] = src   result=arr  arg1=index  arg2=src */
        load_bx(fp, q->arg1);
        fprintf(fp, "    shl  bx, 1\n");
        load_ax(fp, q->arg2);
        fprintf(fp, "    mov  [%s + bx], ax\n", q->result);
        break;

    /* ---- Comparaisons + sauts conditionnels --------------------- */
    /* Les comparaisons génèrent JF/JT directement dans le contexte  */
    /* On émet ici le CMP + SET en AX (0 ou 1)                       */
    case QOP_LT:
        load_ax(fp, q->arg1);
        load_bx(fp, q->arg2);
        fprintf(fp, "    cmp  ax, bx\n");
        fprintf(fp, "    setl al\n");
        fprintf(fp, "    movzx ax, al\n");
        store_ax(fp, q->result);
        break;

    case QOP_LE:
        load_ax(fp, q->arg1);
        load_bx(fp, q->arg2);
        fprintf(fp, "    cmp  ax, bx\n");
        fprintf(fp, "    setle al\n");
        fprintf(fp, "    movzx ax, al\n");
        store_ax(fp, q->result);
        break;

    case QOP_GT:
        load_ax(fp, q->arg1);
        load_bx(fp, q->arg2);
        fprintf(fp, "    cmp  ax, bx\n");
        fprintf(fp, "    setg al\n");
        fprintf(fp, "    movzx ax, al\n");
        store_ax(fp, q->result);
        break;

    case QOP_GE:
        load_ax(fp, q->arg1);
        load_bx(fp, q->arg2);
        fprintf(fp, "    cmp  ax, bx\n");
        fprintf(fp, "    setge al\n");
        fprintf(fp, "    movzx ax, al\n");
        store_ax(fp, q->result);
        break;

    case QOP_EQ:
        load_ax(fp, q->arg1);
        load_bx(fp, q->arg2);
        fprintf(fp, "    cmp  ax, bx\n");
        fprintf(fp, "    sete al\n");
        fprintf(fp, "    movzx ax, al\n");
        store_ax(fp, q->result);
        break;

    case QOP_NEQ:
        load_ax(fp, q->arg1);
        load_bx(fp, q->arg2);
        fprintf(fp, "    cmp  ax, bx\n");
        fprintf(fp, "    setne al\n");
        fprintf(fp, "    movzx ax, al\n");
        store_ax(fp, q->result);
        break;

    /* ---- Logiques ----------------------------------------------- */
    case QOP_AND:
        load_ax(fp, q->arg1);
        load_bx(fp, q->arg2);
        fprintf(fp, "    and  ax, bx\n");
        store_ax(fp, q->result);
        break;

    case QOP_OR:
        load_ax(fp, q->arg1);
        load_bx(fp, q->arg2);
        fprintf(fp, "    or   ax, bx\n");
        store_ax(fp, q->result);
        break;

    case QOP_NOT:
        load_ax(fp, q->arg1);
        fprintf(fp, "    test ax, ax\n");
        fprintf(fp, "    setz al\n");
        fprintf(fp, "    movzx ax, al\n");
        store_ax(fp, q->result);
        break;

    /* ---- Sauts -------------------------------------------------- */
    case QOP_JMP:
        fprintf(fp, "    jmp  %s\n", q->result);
        break;

    case QOP_JF:
        /* JF  cond  -  label : saute si cond == 0 */
        load_ax(fp, q->arg1);
        fprintf(fp, "    test ax, ax\n");
        fprintf(fp, "    jz   %s\n", q->result);
        break;

    case QOP_JT:
        load_ax(fp, q->arg1);
        fprintf(fp, "    test ax, ax\n");
        fprintf(fp, "    jnz  %s\n", q->result);
        break;

    case QOP_LABEL:
        fprintf(fp, "%s:\n", q->arg1);
        break;

    /* ---- I/O ---------------------------------------------------- */
    case QOP_IN:
        /* Lecture d'un entier 16 bits depuis stdin (simplifiée DOS) */
        fprintf(fp, "    ; IN(%s)\n", q->result);
        fprintf(fp, "    mov  ah, 01h\n");
        fprintf(fp, "    int  21h\n");
        fprintf(fp, "    sub  al, '0'\n");
        fprintf(fp, "    movzx ax, al\n");
        store_ax(fp, q->result);
        break;

    case QOP_OUT_STR:
        /* arg1 est le label de la chaîne */
        fprintf(fp, "    ; OUT_STR(%s)\n", q->arg1);
        fprintf(fp, "    mov  ah, 09h\n");
        fprintf(fp, "    mov  dx, %s\n", q->arg1);
        fprintf(fp, "    int  21h\n");
        break;

    case QOP_OUT_VAR:
        /* Affiche la valeur entière d'une variable */
        fprintf(fp, "    ; OUT_VAR(%s)\n", q->arg1);
        load_ax(fp, q->arg1);
        /* Routine d'affichage entier simplifiée */
        fprintf(fp, "    call _print_int\n");
        break;

    /* ---- Fin programme ------------------------------------------ */
    case QOP_HALT:
        fprintf(fp, "    mov  ah, 4Ch\n");
        fprintf(fp, "    xor  al, al\n");
        fprintf(fp, "    int  21h\n");
        break;

    default:
        fprintf(fp, "    ; ??? quadruplet non géré: %s\n", qop_str(q->opcode));
        break;
    }
}

/* ------------------------------------------------------------------ */
/*  Routine utilitaire : affichage d'un entier 16 bits signé           */
/* ------------------------------------------------------------------ */
static void emit_print_int(FILE *fp) {
    fprintf(fp,
        "_print_int:\n"
        "    ; Affiche AX en décimal (entier signé 16 bits)\n"
        "    push bp\n"
        "    mov  bp, sp\n"
        "    sub  sp, 8\n"
        "    test ax, ax\n"
        "    jns  .pos\n"
        "    push ax\n"
        "    mov  al, '-'\n"
        "    mov  ah, 02h\n"
        "    int  21h\n"
        "    pop  ax\n"
        "    neg  ax\n"
        ".pos:\n"
        "    mov  cx, 0\n"
        "    mov  bx, 10\n"
        ".div_loop:\n"
        "    xor  dx, dx\n"
        "    div  bx\n"
        "    push dx\n"
        "    inc  cx\n"
        "    test ax, ax\n"
        "    jnz  .div_loop\n"
        ".print_loop:\n"
        "    pop  dx\n"
        "    add  dl, '0'\n"
        "    mov  ah, 02h\n"
        "    int  21h\n"
        "    loop .print_loop\n"
        "    mov  sp, bp\n"
        "    pop  bp\n"
        "    ret\n\n");
}

/* ------------------------------------------------------------------ */
/*  Collecte préalable des chaînes littérales dans les quadruplets     */
/* ------------------------------------------------------------------ */
static void collect_strings(const QuadTable *qt) {
    int i;
    str_count = 0;
    for (i = 0; i < qt->count; i++) {
        const Quad *q = &qt->quads[i];
        if (q->opcode == QOP_OUT_STR) {
            /* arg1 contient la chaîne entre guillemets ou sans */
            add_string(q->arg1);
        }
    }
}

static void emit_string_data(FILE *fp) {
    int i;
    for (i = 0; i < str_count; i++) {
        /* NASM : db "...", '$' */
        fprintf(fp, "    %-16s db \"%s\", '$'\n",
                str_pool[i].label, str_pool[i].value);
    }
}

/* ------------------------------------------------------------------ */
/*  Point d'entrée principal                                            */
/* ------------------------------------------------------------------ */
void cg_generate(const QuadTable *qt, const SymbolTable *st, FILE *fp) {
    int i;

    collect_strings(qt);

    /* ---- En-tête ------------------------------------------------ */
    fprintf(fp,
        "; ============================================================\n"
        ";  Code assembleur 8086 (NASM) généré par ProLang Compiler\n"
        ";  Master 1 USTHB 2025/2026\n"
        "; ============================================================\n"
        "bits 16\n"
        "org  100h\n\n"
    );

    /* ---- Segment de données ------------------------------------- */
    emit_data_section(fp, st);
    emit_string_data(fp);
    fprintf(fp, "\n");

    /* ---- Segment BSS -------------------------------------------- */
    emit_bss_section(fp, st, qt->temp_count);

    /* ---- Segment de code ---------------------------------------- */
    fprintf(fp, "section .text\n");
    fprintf(fp, "global _start\n\n");
    fprintf(fp, "_start:\n");
    fprintf(fp, "    ; Initialisation segments\n");
    fprintf(fp, "    mov  ax, @data\n");
    fprintf(fp, "    mov  ds, ax\n");
    fprintf(fp, "    mov  es, ax\n\n");

    /* ---- Quadruplets -------------------------------------------- */
    for (i = 0; i < qt->count; i++) {
        const Quad *q = &qt->quads[i];
        /* Commentaire : quadruplet original */
        fprintf(fp, "    ; [%3d] %-8s %-14s %-14s %-14s\n",
                i, qop_str(q->opcode), q->arg1, q->arg2, q->result);
        emit_quad(fp, q);
    }

    /* ---- Fin programme par défaut ------------------------------- */
    fprintf(fp, "\n    ; Fin du programme\n");
    fprintf(fp, "    mov  ah, 4Ch\n");
    fprintf(fp, "    xor  al, al\n");
    fprintf(fp, "    int  21h\n\n");

    /* ---- Routine print_int ------------------------------------- */
    emit_print_int(fp);

    fprintf(fp,
        "; ============================================================\n"
        ";  Fin du fichier généré\n"
        "; ============================================================\n"
    );

    printf("[CodeGen] Fichier assembleur 8086 généré (%d quadruplets)\n",
           qt->count);
}
