
#ifndef QUAD_H
#define QUAD_H

#include "table_Hashage.h"

/* ------------------------------------------------------------------ */
/*  Taille maximale du tableau de quadruplets                          */
/* ------------------------------------------------------------------ */
#define MAX_QUADS   2000
#define MAX_TEMPS   1000
#define MAX_OP_LEN  8
#define MAX_ARG_LEN 32

/* ------------------------------------------------------------------ */
/*  Opérateurs des quadruplets                                         */
/* ------------------------------------------------------------------ */
typedef enum {
    /* Arithmétiques */
    QOP_ADD,    /* +   */
    QOP_SUB,    /* -   */
    QOP_MUL,    /* *   */
    QOP_DIV,    /* /   */

    /* Affectation */
    QOP_ASSIGN, /* = */

    /* Accès tableau */
    QOP_ARR_READ,  /* result = arr[index]  */
    QOP_ARR_WRITE, /* arr[index] = src     */

    /* Comparaisons */
    QOP_LT,
    QOP_LE,
    QOP_GT,
    QOP_GE,
    QOP_EQ,
    QOP_NEQ,

    /* Logiques */
    QOP_AND,
    QOP_OR,
    QOP_NOT,

    /* Branchements — nouveau formalisme (BZ/BR + backpatching) */
    QOP_BZ,         /* Branch if Zero  : saut conditionnel (si faux)  */
    QOP_BR,         /* Branch          : saut inconditionnel          */

    /* Anciens opcodes — conservés pour compatibilité Optimizer/CodeGen */
    QOP_JMP,        /* saut inconditionnel (OBSOLETE — ne plus générer) */
    QOP_JF,         /* jump if false       (OBSOLETE — ne plus générer) */
    QOP_JT,         /* jump if true        (OBSOLETE — ne plus générer) */
    QOP_LABEL,      /* label               (OBSOLETE — ne plus générer) */

    /* I/O */
    QOP_IN,
    QOP_OUT_STR,
    QOP_OUT_VAR,

    /* Fin programme */
    QOP_HALT
} QOpcode;

/* ------------------------------------------------------------------ */
/*  Un quadruplet : (op, arg1, arg2, result)                          */
/* ------------------------------------------------------------------ */
typedef struct {
    QOpcode opcode;
    char    arg1[MAX_ARG_LEN];
    char    arg2[MAX_ARG_LEN];
    char    result[MAX_ARG_LEN];
} Quad;

/* ------------------------------------------------------------------ */
/*  Table des quadruplets                                               */
/* ------------------------------------------------------------------ */
typedef struct {
    Quad   quads[MAX_QUADS];
    int    count;
    int    temp_count;   /* compteur de variables temporaires */
    int    label_count;  /* conservé pour compatibilité       */
} QuadTable;

/* ------------------------------------------------------------------ */
/*  API publique                                                        */
/* ------------------------------------------------------------------ */

/** Initialise la table de quadruplets. */
void qt_init(QuadTable *qt);

/** Génère un nouveau nom de temporaire (t0, t1, …). */
char *qt_new_temp(QuadTable *qt);

/** Génère un nouveau label (L0, L1, …) — conservé pour compatibilité. */
char *qt_new_label(QuadTable *qt);

/**
 * Émet un quadruplet et retourne son index.
 * Les champs NULL sont remplacés par "vide".
 */
int qt_emit(QuadTable *qt, QOpcode op,
            const char *arg1, const char *arg2, const char *result);

/** Modifie le champ result d'un quadruplet existant (backpatching). */
void qt_patch(QuadTable *qt, int idx, const char *result);

/** Modifie le champ arg1 d'un quadruplet existant (backpatching BZ/BR). */
void qt_patch_arg1(QuadTable *qt, int idx, const char *arg1);

/** Affiche tous les quadruplets au format : Index - ( Op , Arg1 , Arg2 , Résultat ). */
void qt_print(const QuadTable *qt);

/** Libère les ressources (chaînes allouées). */
void qt_free(QuadTable *qt);

/** Retourne le nom de l'opérateur en chaîne lisible. */
const char *qop_str(QOpcode op);

#endif
