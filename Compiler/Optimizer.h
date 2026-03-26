/*
 * optimizer.h
 * ===========
 * Optimisation du code intermédiaire.
 * Passes implémentées :
 *   1. Élimination du code mort  (instructions sans usage)
 *   2. Propagation des constantes
 *   3. Élimination des redondances (Common Sub-expression Elimination, simple)
 *   4. Élimination des sauts inutiles  (JMP vers label immédiatement suivant)
 *
 * ProLang Compiler — Master 1 USTHB 2025/2026
 */

#ifndef OPTIMIZER_H
#define OPTIMIZER_H

#include "quad.h"

/**
 * Lance toutes les passes d'optimisation sur la table de quadruplets.
 * Modifie qt en place et retourne le nombre de quadruplets supprimés/modifiés.
 */
int opt_run(QuadTable *qt);

/** Propagation de constantes uniquement. */
int opt_constant_folding(QuadTable *qt);

/** Élimination des assignations redondantes (t1 := t1). */
int opt_dead_assign(QuadTable *qt);

/** Élimination des JMP vers le label immédiatement suivant. */
int opt_useless_jumps(QuadTable *qt);

#endif /* OPTIMIZER_H */
