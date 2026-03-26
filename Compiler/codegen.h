/*
 * codegen8086.h
 * =============
 * Génération du code assembleur 8086 à partir des quadruplets.
 * ProLang Compiler — Master 1 USTHB 2025/2026
 *
 * Modèle mémoire : SMALL (DS = SS)
 * Toutes les variables integer → DW (16 bits signés)
 * Toutes les variables float   → DD (32 bits IEEE)  — émulées par entiers ici
 * Temporaires : stockés en pile (BP-offset) ou en mémoire BSS
 */

#ifndef CODEGEN8086_H
#define CODEGEN8086_H

#include <stdio.h>
#include "quad.h"
#include "table_Hashage.h"

/**
 * Génère le code assembleur 8086 vers le fichier fp.
 * @param qt        table de quadruplets (après optimisation)
 * @param st        table des symboles (pour les déclarations .data)
 * @param fp        fichier de sortie (.asm)
 */
void cg_generate(const QuadTable *qt, const SymbolTable *st, FILE *fp);

#endif 

