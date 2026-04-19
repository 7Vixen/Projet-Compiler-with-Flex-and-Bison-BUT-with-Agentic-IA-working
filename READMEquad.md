# 📋 Documentation — Quadruplets (Code Intermédiaire)

## Compilateur ProLang — Master 1 USTHB 2025/2026

---

## 1. C'est quoi un Quadruplet ?

Un **quadruplet** est la représentation intermédiaire du code source. C'est une instruction
simplifiée à **4 champs** qui sert de pont entre le code ProLang et le code assembleur 8086.

```
( Opérateur,  Argument1,  Argument2,  Résultat )
```

### Pourquoi on utilise ça ?

```
Code ProLang          Quadruplets              Assembleur 8086
  (source)      →     (intermédiaire)     →      (cible)
                      ^^^^^^^^^^^^^^^^^^
                      On est ici !
```

Le quadruplet est une **représentation universelle** qui :
- Est **indépendante** de la machine cible (ni ProLang, ni x86)
- Facilite les **optimisations** (élimination de code mort, propagation de constantes...)
- Permet de **générer du code** pour n'importe quelle architecture ensuite

### Exemple concret

Le code ProLang :
```
ma_variable <- ma_variable + 1 ;
```

Produit **2 quadruplets** :
```
Index  Op    Arg1           Arg2    Résultat
  9    +     ma_variable    1       t1          ← calcul dans un temporaire
 10    :=    t1             -       ma_variable ← affectation du résultat
```

---

## 2. Les structures de données

### 2.1 L'énumération `QOpcode` — Les opérateurs

Définie dans `quad.h` (lignes 18-60), c'est un `enum` qui liste **tous les types d'opérations**
possibles dans un quadruplet :

```c
typedef enum {
    /* Arithmétiques */
    QOP_ADD,        // +         Résultat = Arg1 + Arg2
    QOP_SUB,        // -         Résultat = Arg1 - Arg2
    QOP_MUL,        // *         Résultat = Arg1 * Arg2
    QOP_DIV,        // /         Résultat = Arg1 / Arg2

    /* Affectation */
    QOP_ASSIGN,     // :=        Résultat = Arg1

    /* Tableaux */
    QOP_ARR_READ,   // ARR_R     Résultat = Arg1[Arg2]
    QOP_ARR_WRITE,  // ARR_W     Arg1[Arg2] = Résultat

    /* Comparaisons — retournent vrai/faux dans Résultat */
    QOP_LT,         // <
    QOP_LE,         // <=
    QOP_GT,         // >
    QOP_GE,         // >=
    QOP_EQ,         // ==
    QOP_NEQ,        // !=

    /* Logiques */
    QOP_AND,        // ET logique
    QOP_OR,         // OU logique
    QOP_NOT,        // NON logique (unaire : Arg2 = "-")

    /* Sauts (contrôle de flux) */
    QOP_JMP,        // Saut inconditionnel vers Arg1
    QOP_JF,         // Saut si Arg1 est FAUX → va à Résultat
    QOP_JT,         // Saut si Arg1 est VRAI → va à Résultat

    /* Labels */
    QOP_LABEL,      // Marque une position dans le code

    /* Entrées/Sorties */
    QOP_IN,         // Lecture clavier → Résultat
    QOP_OUT_STR,    // Affiche la chaîne Arg1
    QOP_OUT_VAR,    // Affiche la valeur de la variable Arg1

    /* Fin */
    QOP_HALT        // Arrêt du programme
} QOpcode;
```

**Type de structure** : C'est un **enum C** (entier implicite 0, 1, 2, ...).
En mémoire, chaque opcode est juste un entier (4 octets).

---

### 2.2 La structure `Quad` — Un seul quadruplet

Définie dans `quad.h` (lignes 65-70) :

```c
typedef struct {
    QOpcode opcode;             // L'opérateur (enum, 4 octets)
    char    arg1[MAX_ARG_LEN];  // 1er argument (chaîne, 32 octets)
    char    arg2[MAX_ARG_LEN];  // 2ème argument (chaîne, 32 octets)
    char    result[MAX_ARG_LEN]; // Résultat (chaîne, 32 octets)
} Quad;
```

**Type de structure** : C'est un **struct C** de taille fixe.

```
┌─────────────────────────────────────────────────────┐
│                   Quad (100 octets)                  │
├──────────┬──────────────┬──────────────┬─────────────┤
│ opcode   │    arg1      │    arg2      │   result    │
│ (4 oct)  │  (32 oct)    │  (32 oct)    │  (32 oct)   │
│ ex: QOP_ │ ex: "ma_var" │ ex: "1"      │ ex: "t1"    │
│   ADD    │              │              │             │
└──────────┴──────────────┴──────────────┴─────────────┘
```

> **Note** : Les arguments sont des **chaînes de caractères** (pas des pointeurs vers
> la table des symboles). Ça simplifie le code mais limite les noms à 31 caractères.

---

### 2.3 La structure `QuadTable` — Le tableau de tous les quadruplets

Définie dans `quad.h` (lignes 75-80) :

```c
typedef struct {
    Quad   quads[MAX_QUADS];  // Tableau statique de 2000 quadruplets
    int    count;             // Nombre de quadruplets émis
    int    temp_count;        // Compteur pour t0, t1, t2, ...
    int    label_count;       // Compteur pour L0, L1, L2, ...
} QuadTable;
```

**Type de structure** : C'est un **tableau statique** encapsulé dans un struct.

```
QuadTable
┌─────────────────────────────────────────────────────────┐
│  count = 5        temp_count = 2       label_count = 1  │
├─────────────────────────────────────────────────────────┤
│  quads[0]  │ (:=,  "10",          "-",   "ma_variable") │
│  quads[1]  │ (:=,  "42767",       "-",   "max_val")     │
│  quads[2]  │ (:=,  "120",         "-",   "ma_variable") │
│  quads[3]  │ (>=,  "ma_variable", "100", "t0")          │
│  quads[4]  │ (JF,  "t0",          "-",   "L0")          │
│  quads[5]  │  ...vide...                                 │
│     ...    │  ...                                        │
│  quads[1999]│ ...vide...                                 │
└─────────────────────────────────────────────────────────┘
```

> **Pourquoi un tableau statique et pas dynamique (malloc) ?**
> - Plus simple à implémenter (pas de gestion mémoire)
> - Accès direct par index O(1) — crucial pour le backpatching
> - 2000 quadruplets est largement suffisant pour un projet M1

---

## 3. Les fonctions (API)

### 3.1 `qt_init` — Initialisation

```c
void qt_init(QuadTable *qt);
```

Met tout à zéro : le tableau, les compteurs. **Doit être appelée avant toute utilisation.**

---

### 3.2 `qt_new_temp` — Générer un temporaire

```c
char *qt_new_temp(QuadTable *qt);
// Appel 1 → retourne "t0"
// Appel 2 → retourne "t1"
// Appel 3 → retourne "t2"  ...
```

Les **temporaires** sont des "variables invisibles" créées par le compilateur pour stocker
des résultats intermédiaires.

Exemple : `x <- a + b * c ;` nécessite un temporaire :
```
Quad 0:  (*,  "b",  "c",  "t0")     ← t0 = b * c
Quad 1:  (+,  "a",  "t0", "t1")     ← t1 = a + t0
Quad 2:  (:=, "t1", "-",  "x")      ← x  = t1
```

**Implémentation** : Utilise un buffer statique `temp_buf[1000][32]` pour éviter les `malloc`.

---

### 3.3 `qt_new_label` — Générer un label

```c
char *qt_new_label(QuadTable *qt);
// Appel 1 → retourne "L0"
// Appel 2 → retourne "L1"  ...
```

Les **labels** marquent des positions dans le code pour les sauts (`if`, `while`, `for`).

---

### 3.4 `qt_emit` — Émettre un quadruplet ⭐ (Fonction principale)

```c
int qt_emit(QuadTable *qt, QOpcode op,
            const char *arg1, const char *arg2, const char *result);
```

C'est la fonction **la plus importante**. Elle :
1. Vérifie qu'il reste de la place (sinon erreur fatale)
2. Copie l'opcode et les 3 arguments dans `quads[count]`
3. Incrémente `count`
4. **Retourne l'index** du quadruplet émis (utile pour le backpatching)

Exemple d'appel depuis `syntaxic.y` :
```c
// Pour l'expression : ma_variable + 1
char *t = strdup(new_temp());                        // t = "t1"
qt_emit(&quadtable, QOP_ADD, "ma_variable", "1", t); // émet (+, ma_variable, 1, t1)
```

---

### 3.5 `qt_patch` — Backpatching (correction rétroactive)

```c
void qt_patch(QuadTable *qt, int idx, const char *result);
```

Modifie le champ `result` d'un quadruplet **déjà émis**. C'est essentiel pour les
structures de contrôle (`if`/`else`, `while`) où on ne connaît pas encore la destination
du saut au moment de l'émission.

```
Étape 1 : On émet le saut sans connaître la destination
  Quad 4:  (JF, "t0", "-", "???")    ← on ne sait pas où sauter !

Étape 2 : On continue à compiler le bloc if...

Étape 3 : On connaît maintenant la destination → backpatch !
  qt_patch(&quadtable, 4, "L0");
  Quad 4:  (JF, "t0", "-", "L0")     ← corrigé !
```

---

### 3.6 `qop_str` — Conversion opcode → chaîne

```c
const char *qop_str(QOpcode op);
// QOP_ADD → "+"
// QOP_ASSIGN → ":="
// QOP_JF → "JF"
// etc.
```

Utilisée par `qt_print` pour l'affichage lisible.

---

### 3.7 `qt_print` — Affichage du code intermédiaire

```c
void qt_print(const QuadTable *qt);
```

Produit la sortie formatée qu'on voit dans le terminal :
```
========================================
  CODE INTERMEDIAIRE (quadruplets) — ProLang
  Total : 22 quadruplet(s)
========================================
Index  Op       Arg1           Arg2           Résultat
------------------------------------------------------------------
0      :=       10             -              ma_variable
1      :=       42767          -              max_val
...
```

---

### 3.8 `qt_free` — Libération

```c
void qt_free(QuadTable *qt);
```

Remet les compteurs à zéro. Comme le tableau est statique (pas de `malloc`),
il n'y a pas de mémoire dynamique à libérer.

---

## 4. Flux complet : du code source au quadruplet

```
    Code ProLang                   Bison (syntaxic.y)              QuadTable
  ┌─────────────────┐           ┌──────────────────────┐       ┌─────────────┐
  │ ma_variable <- 5;│  lexer   │ Reconnaît la règle   │       │ quads[0]:   │
  │                  │ ───────► │ affectation:         │       │  :=, 5, -,  │
  │                  │  tokens  │  T_IDENT T_ASSIGN    │──────►│  ma_variable│
  │                  │          │  expression T_SEMI   │ emit  │             │
  └─────────────────┘           └──────────────────────┘       └─────────────┘
                                                                     │
                                                                     ▼
                                                               ┌─────────────┐
                                                               │ Optimiseur  │
                                                               │ (opt_run)   │
                                                               └──────┬──────┘
                                                                      │
                                                                      ▼
                                                               ┌─────────────┐
                                                               │  CodeGen    │
                                                               │ (cg_generate│
                                                               │  → .asm)    │
                                                               └─────────────┘
```

---

## 5. Exemple complet : traduction d'un `if/else`

Code ProLang :
```
if (x >= 10) then: {
    out("Grand") ;
} else {
    out("Petit") ;
} endIf ;
```

Quadruplets générés :
```
Index  Op       Arg1      Arg2    Résultat    Explication
─────────────────────────────────────────────────────────
  0    >=       x         10      t0          t0 = (x >= 10)
  1    JF       t0        -       L0          Si t0 est faux → saute à L0
  2    OUT_S    Grand     -       -           Affiche "Grand"
  3    JMP      -         -       L1          Saute par dessus le else
  4    LABEL    L0        -       -           ← Point d'entrée du else
  5    OUT_S    Petit     -       -           Affiche "Petit"
  6    LABEL    L1        -       -           ← Suite du programme
```

---

## 6. Récapitulatif des structures de données

| Structure    | Type C              | Rôle                                | Taille mémoire     |
|-------------|---------------------|-------------------------------------|---------------------|
| `QOpcode`   | `enum` (entier)     | Identifie l'opération               | 4 octets            |
| `Quad`      | `struct` fixe       | Un quadruplet (op, a1, a2, res)     | ~100 octets         |
| `QuadTable` | `struct` + tableau  | Conteneur de tous les quadruplets   | ~200 Ko (statique)  |
| `temp_buf`  | Tableau 2D statique | Stocke les noms t0, t1, t2...       | ~32 Ko              |
| `label_buf` | Tableau 2D statique | Stocke les noms L0, L1, L2...       | ~32 Ko              |

> **Choix de conception** : Tout est **statique** (pas de `malloc` pour les quads).
> C'est un choix de simplicité adapté à un projet M1 où on ne compile pas des
> programmes de millions de lignes.

---

## 7. Constantes importantes

| Constante      | Valeur  | Signification                            |
|----------------|---------|------------------------------------------|
| `MAX_QUADS`    | 2000    | Nombre max de quadruplets                |
| `MAX_TEMPS`    | 1000    | Nombre max de temporaires / labels       |
| `MAX_OP_LEN`   | 8       | Taille max du nom d'un opérateur         |
| `MAX_ARG_LEN`  | 32      | Taille max d'un argument (nom de var...) |
