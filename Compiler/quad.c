

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "quad.h"

/* Buffers statiques pour les noms générés (évite malloc/free fréquents) */
static char temp_buf[MAX_TEMPS][MAX_ARG_LEN];
static char label_buf[MAX_TEMPS][MAX_ARG_LEN];

/* ------------------------------------------------------------------ */
void qt_init(QuadTable *qt) {
    memset(qt->quads, 0, sizeof(qt->quads));
    qt->count       = 0;
    qt->temp_count  = 0;
    qt->label_count = 0;
}

/* ------------------------------------------------------------------ */
char *qt_new_temp(QuadTable *qt) {
    int n = qt->temp_count++;
    snprintf(temp_buf[n % MAX_TEMPS], MAX_ARG_LEN, "t%d", n);
    return temp_buf[n % MAX_TEMPS];
}

/* ------------------------------------------------------------------ */
/* Conservé pour compatibilité — ne plus utiliser dans les nouvelles   */
/* générations de quadruplets.                                         */
char *qt_new_label(QuadTable *qt) {
    int n = qt->label_count++;
    snprintf(label_buf[n % MAX_TEMPS], MAX_ARG_LEN, "L%d", n);
    return label_buf[n % MAX_TEMPS];
}

/* ------------------------------------------------------------------ */
int qt_emit(QuadTable *qt, QOpcode op,
            const char *arg1, const char *arg2, const char *result)
{
    if (qt->count >= MAX_QUADS) {
        fprintf(stderr, "Erreur_Interne : dépassement de la table de quadruplets\n");
        exit(EXIT_FAILURE);
    }
    int idx = qt->count++;
    qt->quads[idx].opcode = op;
    strncpy(qt->quads[idx].arg1,   arg1   ? arg1   : "vide", MAX_ARG_LEN - 1);
    strncpy(qt->quads[idx].arg2,   arg2   ? arg2   : "vide", MAX_ARG_LEN - 1);
    strncpy(qt->quads[idx].result, result ? result : "vide", MAX_ARG_LEN - 1);
    return idx;
}

/* ------------------------------------------------------------------ */
void qt_patch(QuadTable *qt, int idx, const char *result) {
    if (idx < 0 || idx >= qt->count) return;
    strncpy(qt->quads[idx].result, result, MAX_ARG_LEN - 1);
}

/* ------------------------------------------------------------------ */
void qt_patch_arg1(QuadTable *qt, int idx, const char *arg1) {
    if (idx < 0 || idx >= qt->count) return;
    strncpy(qt->quads[idx].arg1, arg1, MAX_ARG_LEN - 1);
}

/* ------------------------------------------------------------------ */
const char *qop_str(QOpcode op) {
    switch (op) {
        case QOP_ADD:       return "+";
        case QOP_SUB:       return "-";
        case QOP_MUL:       return "*";
        case QOP_DIV:       return "/";
        case QOP_ASSIGN:    return "=";
        case QOP_ARR_READ:  return "ARR_R";
        case QOP_ARR_WRITE: return "ARR_W";
        case QOP_LT:        return "<";
        case QOP_LE:        return "<=";
        case QOP_GT:        return ">";
        case QOP_GE:        return ">=";
        case QOP_EQ:        return "==";
        case QOP_NEQ:       return "!=";
        case QOP_AND:       return "AND";
        case QOP_OR:        return "OR";
        case QOP_NOT:       return "NOT";
        case QOP_BZ:        return "BZ";
        case QOP_BR:        return "BR";
        /* Anciens opcodes (conservés pour Optimizer/CodeGen) */
        case QOP_JMP:       return "JMP";
        case QOP_JF:        return "JF";
        case QOP_JT:        return "JT";
        case QOP_LABEL:     return "LABEL";
        case QOP_IN:        return "IN";
        case QOP_OUT_STR:   return "OUT_S";
        case QOP_OUT_VAR:   return "OUT_V";
        case QOP_HALT:      return "HALT";
        default:            return "???";
    }
}

/* ------------------------------------------------------------------ */
void qt_print(const QuadTable *qt) {
    int i;
    printf("\n========================================\n");
    printf("  CODE INTERMEDIAIRE (quadruplets) — ProLang\n");
    printf("  Total : %d quadruplet(s)\n", qt->count);
    printf("========================================\n");
    for (i = 0; i < qt->count; i++) {
        const Quad *q = &qt->quads[i];
        printf("%d - ( %s , %s , %s , %s )\n",
               i, qop_str(q->opcode), q->arg1, q->arg2, q->result);
    }
    printf("========================================\n\n");
}

/* ------------------------------------------------------------------ */
void qt_free(QuadTable *qt) {
    qt->count       = 0;
    qt->temp_count  = 0;
    qt->label_count = 0;
}
