/*
 * optimizer.c
 * ===========
 * Passes d'optimisation du code intermédiaire.
 * ProLang Compiler — Master 1 USTHB 2025/2026
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "optimizer.h"

/* ------------------------------------------------------------------ */
/*  Utilitaires                                                         */
/* ------------------------------------------------------------------ */

/* Teste si une chaîne est une constante numérique entière ou réelle */
static int is_const(const char *s) {
    if (!s || s[0] == '-') return 0; /* on ignore les négatifs pour simplifier */
    int dot = 0;
    for (; *s; s++) {
        if (*s == '.') { if (dot++) return 0; }
        else if (!isdigit((unsigned char)*s)) return 0;
    }
    return 1;
}

/* ------------------------------------------------------------------ */
/*  1. Propagation / pliage de constantes                              */
/*     Remplace (t0, +, 3, 4) => (t0, :=, 7, -)                      */
/* ------------------------------------------------------------------ */
int opt_constant_folding(QuadTable *qt) {
    int changes = 0;
    int i;
    for (i = 0; i < qt->count; i++) {
        Quad *q = &qt->quads[i];
        /* On ne traite que les quadruplets arithmétiques binaires */
        if (q->opcode != QOP_ADD && q->opcode != QOP_SUB &&
            q->opcode != QOP_MUL && q->opcode != QOP_DIV)
            continue;
        if (!is_const(q->arg1) || !is_const(q->arg2)) continue;

        double a = atof(q->arg1);
        double b = atof(q->arg2);
        double r = 0.0;
        int    valid = 1;

        switch (q->opcode) {
            case QOP_ADD: r = a + b; break;
            case QOP_SUB: r = a - b; break;
            case QOP_MUL: r = a * b; break;
            case QOP_DIV:
                if (b == 0.0) { valid = 0; break; }
                r = a / b;
                break;
            default: valid = 0;
        }
        if (!valid) continue;

        /* Remplace par une assignation de constante */
        q->opcode = QOP_ASSIGN;
        if (r == (int)r)
            snprintf(q->arg1, MAX_ARG_LEN, "%d", (int)r);
        else
            snprintf(q->arg1, MAX_ARG_LEN, "%.6g", r);
        strncpy(q->arg2,   "-", MAX_ARG_LEN);
        changes++;
    }
    return changes;
}

/* ------------------------------------------------------------------ */
/*  2. Élimination des auto-assignations  (x := x)                    */
/* ------------------------------------------------------------------ */
int opt_dead_assign(QuadTable *qt) {
    int changes = 0;
    int i, j;
    for (i = 0; i < qt->count; i++) {
        Quad *q = &qt->quads[i];
        if (q->opcode == QOP_ASSIGN &&
            strcmp(q->arg1, q->result) == 0) {
            /* Décale tous les quadruplets suivants */
            for (j = i; j < qt->count - 1; j++)
                qt->quads[j] = qt->quads[j + 1];
            qt->count--;
            i--; /* ré-examine la même position */
            changes++;
        }
    }
    return changes;
}

/* ------------------------------------------------------------------ */
/*  3. Élimination des JMP inutiles                                    */
/*     JMP Lx suivi immédiatement du LABEL Lx => supprimé             */
/* ------------------------------------------------------------------ */
int opt_useless_jumps(QuadTable *qt) {
    int changes = 0;
    int i, j;
    for (i = 0; i < qt->count - 1; i++) {
        Quad *q = &qt->quads[i];
        Quad *n = &qt->quads[i + 1];
        if (q->opcode == QOP_JMP &&
            n->opcode == QOP_LABEL &&
            strcmp(q->result, n->arg1) == 0) {
            /* Supprime le JMP */
            for (j = i; j < qt->count - 1; j++)
                qt->quads[j] = qt->quads[j + 1];
            qt->count--;
            i--;
            changes++;
        }
    }
    return changes;
}

/* ------------------------------------------------------------------ */
/*  opt_run — Lance toutes les passes                                   */
/* ------------------------------------------------------------------ */
int opt_run(QuadTable *qt) {
    int total = 0;
    int pass, changed;
    int max_passes = 10;

    printf("[Optimiseur] Début de l'optimisation (%d quadruplets)\n", qt->count);

    for (pass = 0; pass < max_passes; pass++) {
        changed  = opt_constant_folding(qt);
        changed += opt_dead_assign(qt);
        changed += opt_useless_jumps(qt);
        total   += changed;
        if (changed == 0) break;
        printf("[Optimiseur] Passe %d : %d modification(s)\n", pass + 1, changed);
    }

    printf("[Optimiseur] Fin : %d optimisation(s), %d quadruplets restants\n\n",
           total, qt->count);
    return total;
}
