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

