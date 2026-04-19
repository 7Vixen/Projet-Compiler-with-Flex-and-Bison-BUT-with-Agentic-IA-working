# Directives Strictes pour la Génération de Quadruplets (Projet Prolang Compilation)

## 1. Contexte et Objectif
Tes précédentes générations de code intermédiaire étaient théoriquement correctes d'un point de vue académique général (utilisation de `LABEL`, `JF`, `JMP`, `L1`, `L2`, etc.). [cite_start]Cependant, pour ce projet spécifique, **tu dois impérativement t'adapter au formalisme exact exigé par mon enseignante**[cite: 2]. Les étiquettes textuelles (labels) ne sont pas acceptées dans notre représentation.

Ta mission est de générer les quadruplets en respectant **exclusivement** la structure et la syntaxe définies ci-dessous.

## 2. Structure Fondamentale d'un Quadruplet
[cite_start]Chaque quadruplet doit suivre strictement cette structure à 4 champs[cite: 11, 12]:
[cite_start]`(Opérateur, Opérande1, Opérande 2, Resultat)` [cite: 12]

**Règles de formatage :**
* [cite_start]Le format d'affichage dans le terminal doit être : `Index - ( Opérateur , Opérande1 , Opérande2 , Résultat )`[cite: 153].
* [cite_start]Lorsqu'un champ est vide ou inutilisé, il faut **obligatoirement** écrire la chaîne de caractères `"vide"`[cite: 22]. Ne laisse pas de blancs et n'utilise pas de tirets `-`.

## 3. Les Branchements (La Règle d'Or)
C'est ici que tu dois modifier ton comportement. **N'utilise PLUS JAMAIS de `LABEL`, `L1`, `L2`, `JF`, `JT` ou `JMP`.**

[cite_start]Dans notre formalisme, les sauts se font directement vers **l'index numérique** du quadruplet cible, qui est inséré dans le champ `Opérande1` grâce à une fonction de mise à jour (Backpatching)[cite: 130, 131, 132, 133].

### A. Branchement Conditionnel (Si Faux) : `BZ`
* [cite_start]**Opérateur :** `BZ` (Branch if Zero)[cite: 22].
* [cite_start]**Opérande 1 :** L'index numérique du quadruplet cible (généré dynamiquement par backpatching)[cite: 27].
* [cite_start]**Opérande 2 :** La variable contenant le résultat de la condition (ex: `T.cond` ou `temp_cond`)[cite: 27, 167].
* [cite_start]**Résultat :** `vide`[cite: 27].
* [cite_start]*Exemple :* `0 - ( BZ , 3 , temp_cond , vide )` [cite: 167]

### B. Branchement Inconditionnel (Saut) : `BR`
* [cite_start]**Opérateur :** `BR` (Branch)[cite: 24].
* [cite_start]**Opérande 1 :** L'index numérique du quadruplet cible[cite: 29].
* [cite_start]**Opérande 2 :** `vide`[cite: 24].
* [cite_start]**Résultat :** `vide`[cite: 24].
* [cite_start]*Exemple :* `2 - ( BR , 4 , vide , vide )` [cite: 167]

## 4. Les Affectations : `=`
Pour affecter une valeur à une variable, la structure est la suivante :
* [cite_start]**Opérateur :** `=`[cite: 23].
* [cite_start]**Opérande 1 :** La valeur ou la variable source[cite: 23].
* [cite_start]**Opérande 2 :** `vide`[cite: 23].
* [cite_start]**Résultat :** La variable de destination[cite: 23].
* [cite_start]*Exemple :* `1 - ( = , 5 , vide , A )` [cite: 167]

---

## 5. Exemple Comparatif (Ce qu'il faut faire vs Ce qu'il ne faut pas faire)

[cite_start]**Code source :** `if (v) A=5; else B=2;` [cite: 20]

❌ **Ce que tu faisais (À BANNIR) :**
```text
  0 - ( >= , v , 0 , t0 )
  1 - ( JF , t0 , - , L1 )
  2 - ( := , 5 , - , A )
  3 - ( JMP, - , - , L2 )
  4 - LABEL L1
  5 - ( := , 2 , - , B )
  6 - LABEL L2