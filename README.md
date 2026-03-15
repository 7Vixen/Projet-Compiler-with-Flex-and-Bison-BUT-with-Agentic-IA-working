# ProLang Compiler
> Mini-compilateur pour le langage **ProLang** — Master 1 USTHB 2025/2026  
> Réalisé avec **FLEX** (analyse lexicale) et **BISON** (analyse syntaxique/sémantique)

---

## Table des matières

1. [Architecture du projet](#architecture-du-projet)
2. [Flux d'exécution](#flux-dexécution)
3. [Analyse Lexicale — `lexical.l`](#analyse-lexicale--lexicall)
4. [Analyse Syntaxique/Sémantique — `rollback.y`](#analyse-syntaxiquesémantique--rollbacky)
5. [Table des Symboles — `table_Hashage.c/h`](#table-des-symboles--table_hashagech)
6. [Compilation et Exécution](#compilation-et-exécution)

---

## Architecture du projet

Le compilateur est organisé en trois modules indépendants et complémentaires :

| Fichier | Outil | Rôle |
|---|---|---|
| `lexical.l` | FLEX | Analyse lexicale — découpe le source en tokens |
| `rollback.y` | BISON | Analyse syntaxique et sémantique — valide la grammaire |
| `table_Hashage.c/.h` | C | Table des symboles — stocke et gère les identificateurs |

---

## Flux d'exécution

```
+----------------+      yylex()      +------------------+
| Fichier Source | ----------------> |  lexical.l       |
|   (ProLang)    |                   |  (Scanner Flex)  |
+----------------+                   +--------+---------+
                                              |
                                              | Tokens (yylval)
                                              v
+----------------+      st_insert()  +------------------+
| table_Hashage  | <---------------- |  rollback.y      |
|  (Symboles)    | ----------------> |  (Parser Bison)  |
+----------------+      st_lookup()  +--------+---------+
                                              |
                                              v
                                     +------------------+
                                     |  Console (Sortie |
                                     |   / Erreurs)     |
                                     +------------------+
```

Le paradigme de traitement suit une chaîne séquentielle :

1. **FLEX** lit le flux de caractères source.
2. Pour chaque entité reconnue par RegEx, FLEX fournit un token et des valeurs associées à BISON via `yylex()`.
3. **BISON**, dirigé par `yyparse()`, assemble l'arbre syntaxique prédictif.
4. **BISON** utilise les méthodes de la table de hachage pour vérifier et mémoriser l'utilisation et la validité du typage des variables déclarées.

---

## Analyse Lexicale — `lexical.l`

L'analyseur FLEX tokenise le flux d'entrée. Il traque la ligne (`yylineno`) et la colonne courante (`yycolumn`) à chaque match, ce qui autorise un rapport d'erreur positionnel précis.

### Tokens définis

- **Structure** : `BeginProject`, `EndProject`, `Setup`, `Run`
- **Déclarations et Types** : `define`, `const`, `integer`, `float`
- **Structures de contrôle** : `if`, `else`, `loop`, `while`, `for`, `in`, `to`
- **Identificateurs et Valeurs** : identifiants (`T_IDENT`), chaînes (`T_STRING`), entiers bornés (`T_CONST_INT`), réels (`T_CONST_FLOAT`)
- **Opérateurs et Séparateurs** : `+`, `-`, `<`, `{`, `[`, `=`, `<-`, etc.

### Règles lexicales principales

```lex
{IDENT_BASE}      { /* Vérifie max 14 caractères, non fini par '_' → T_IDENT */ }
{ENTIER}          { /* Vérifie les bornes int (-32768 à 32767) → T_CONST_INT */ }
"("[+-]{REEL}")"  { /* Extrait la valeur d'un réel signé → T_CONST_FLOAT  */ }
```

L'analyseur ignore les espaces et les commentaires, et remet à zéro `yycolumn` à chaque fin de ligne.

### Gestion des erreurs lexicales

Lorsqu'une expression ne correspond à aucun pattern, ou qu'une règle est violée (identifiant > 14 caractères, entier hors bornes), FLEX lève une erreur précise sur `stderr` et **continue** la lecture :

```c
fprintf(stderr, "Erreur_Lexicale, ligne %d, colonne %d, entite : '%s'\n",
        yylineno, yycolumn - (int)yyleng, yytext);
```

---

## Analyse Syntaxique/Sémantique — `rollback.y`

Le fichier BISON définit une grammaire de type **LALR(1)** et évalue la sémantique de ProLang pour garantir que chaque instruction respecte les normes du langage.

### Priorité et associativité des opérateurs

Les conflits Shift/Reduce sont résolus par les directives suivantes (ordre croissant de priorité) :

```bison
%left  T_AND
%left  T_OR
%right T_NON
%left  T_LT T_GT T_LE T_GE T_EQ T_NEQ
%left  T_PLUS T_MINUS
%left  T_MUL T_DIV
```

`T_MUL` est évalué plus prioritairement que `T_PLUS` — BISON lit cette liste de bas en haut.

### Structure générale de la grammaire

```bison
programme
    : T_BEGINPROJECT T_IDENT T_SEMI
      T_SETUP T_COLON partie_declarations
      T_RUN T_COLON T_LBRACE partie_instructions T_RBRACE
      T_ENDPROJECT T_SEMI
        { /* Termine l'analyse, affiche la table des symboles */ }
    ;
```

### Fonction `main()`, `yyparse()` et `yylex()`

La fonction `main` pilote l'infrastructure :

1. Définit le pointeur de fichier `yyin` et initialise `st_init(&symtable)`.
2. Appelle `yyparse()`.
3. `yyparse()` ingère itérativement les règles en requérant des tokens à `yylex()`.
4. Libère la mémoire à la fin via `st_free(&symtable)`.

### Actions sémantiques

Derrière chaque règle reconnue, une action C effectue les vérifications de sens :

```c
Symbol *sym = st_lookup(&symtable, $1);
if (sym == NULL) {
    report_error("Erreur_Semantique : identificateur non declare", ...);
}
```

Les vérifications couvrent :
- Double déclaration d'un identificateur
- Utilisation d'un identificateur non déclaré
- Tentative de modification d'une constante
- Indexation d'une variable non-tableau

### Format des messages d'erreur

Conforme au cahier des charges :

```
Type_de_l_erreur, ligne X, colonne Y, entite : 'nom'
```

---

## Table des Symboles — `table_Hashage.c/h`

La table des symboles sauvegarde l'état environnemental des variables au moment du parsing pour injecter le contexte approprié dans les vérifications sémantiques.

### Structure `Symbol`

```c
typedef struct Symbol {
    char name[15];       // Nom de l'identificateur (14 caractères max + '\0')
    Nature nature;       // NAT_VAR / NAT_CONST / NAT_ARRAY
    DataType type;       // TYPE_INTEGER / TYPE_FLOAT / TYPE_UNKNOWN
    Value value;         // Union { int_val, float_val }
    int is_init;         // 1 si initialisé, 0 sinon
    int array_size;      // Taille si tableau, 0 sinon
    int line, column;    // Position dans le source
    struct Symbol *next; // Chaînage pour gestion des collisions
} Symbol;
```

La `SymbolTable` embarque un tableau de buckets (`Symbol *buckets[TABLE_SIZE]`) avec `TABLE_SIZE = 211` (nombre premier — minimise les collisions).

### Algorithme de hachage — djb2

```c
unsigned int st_hash(const char *key) {
    unsigned int hash = 5381;
    while (*key)
        hash = hash * 33 + (unsigned char)(*key++);
    return hash % TABLE_SIZE;
}
```

L'algorithme **djb2** est particulièrement efficace sur les chaînes courtes (noms de variables usuels).

### Gestion des collisions — External Chaining

```
 SymbolTable
+-------------+
| count: 3    |       (Bucket Array)
| buckets     | ---> [ 0 ] -> NULL
+-------------+      [...]
                     [ 52] -> +--------------+    +--------------+
                              | name: "var1" | -> | name: "idx"  | -> NULL
                              | type: FLOAT  |    | type: INT    |
                              +--------------+    +--------------+
                     [...]
                     [210] -> +--------------+
                              | name: "max"  | -> NULL
                              | type: CONST  |
                              +--------------+
```

Plusieurs clés générant le même hash sont stockées en **liste chaînée** dans le même bucket.

### Cycle de vie des opérations

| Opération | Fonction | Complexité | Description |
|---|---|---|---|
| Insertion | `st_insert()` | O(1) | Calcul du hash, `malloc`, insertion **en tête** de liste |
| Recherche | `st_lookup()` | O(1) moyen | Résolution du hash, parcours linéaire du chaînage |
| Suppression | `st_delete()` | O(n) | Relie `prev->next = cur->next`, libère avec `free(cur)` |
| Libération | `st_free()` | O(n) | Balayage complet de 0 à `TABLE_SIZE`, libère tous les nœuds |

---

## Compilation et Exécution

### Prérequis

- `flex` — générateur d'analyseur lexical
- `bison` — générateur d'analyseur syntaxique
- `gcc` — compilateur C

### Commandes

```bash
# 1. Générer l'analyseur lexical
flex lexical.l

# 2. Générer l'analyseur syntaxique
bison -d rollback.y

# 3. Compiler l'ensemble
gcc table_Hashage.c lex.yy.c rollback.tab.c -o compiler

# 4. Exécuter sur un fichier source ProLang
./compiler < programme.prolang
```

### Format de sortie

En cas de succès :
```
========================================
  TABLE DES SYMBOLES — ProLang
  Total : N entrée(s)
========================================
Nom         Nature  Type     Valeur  Init  Taille  Ligne  Col
...
========================================
Compilation terminee avec succes.
```

En cas d'erreur :
```
Erreur_Lexicale, ligne 3, colonne 5, entite : 'X'
Erreur_Semantique : identificateur non declare, ligne 12, colonne 8, entite : 'val'
Compilation terminee avec des erreurs.
```