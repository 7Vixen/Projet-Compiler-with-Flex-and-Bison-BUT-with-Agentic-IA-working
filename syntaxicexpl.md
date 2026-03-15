# Grammaire du Langage ProLang
## Compilateur Master 1 — USTHB 2025/2026

---

## Légende

| Notation | Signification |
|---|---|
| `NOM_MAJUSCULE` | **Terminal** (token produit par FLEX) |
| `nom_minuscule` | **Non-terminal** (règle grammaticale BISON) |
| `ε` | Production vide (epsilon) |
| `\|` | Alternative |

---

## 1. Structure Générale du Programme

```
programme  -->  T_BEGINPROJECT  T_IDENT  T_SEMI
                T_SETUP  T_COLON
                    partie_declarations
                T_RUN  T_COLON
                T_LBRACE
                    partie_instructions
                T_RBRACE
                T_ENDPROJECT  T_SEMI
```

---

## 2. Partie Déclarations

```
partie_declarations  -->  partie_declarations  declaration
                       |  ε

declaration  -->  decl_define
              |   decl_constante
```

### 2.1 Déclaration de Variable / Tableau (`define`)

```
decl_define  -->  T_DEFINE  liste_vars  T_COLON  type  T_SEMI

             |    T_DEFINE  liste_vars  T_COLON  type  T_EQ_INIT  T_CONST_INT    T_SEMI

             |    T_DEFINE  liste_vars  T_COLON  type  T_EQ_INIT  T_CONST_FLOAT  T_SEMI

             |    T_DEFINE  liste_vars  T_COLON  T_LBRACK  type  T_SEMI  T_CONST_INT  T_RBRACK  T_SEMI

             |    error  T_SEMI
```

> **Clé de lecture :** après `T_COLON`, BISON regarde le lookahead :
> - `T_LBRACK` → c'est un **tableau**
> - `T_INTEGER` ou `T_FLOAT` → c'est une **variable simple**

```
liste_vars  -->  T_IDENT
             |   liste_vars  T_PIPE  T_IDENT
```

> Exemple : `define a | b | c : integer ;`
> → `liste_vars` dérive `a`, puis `a | b`, puis `a | b | c`

### 2.2 Déclaration de Constante (`const`)

```
decl_constante  -->  T_CONST  T_IDENT  T_COLON  T_INTEGER  T_EQ_INIT  T_CONST_INT    T_SEMI
                 |   T_CONST  T_IDENT  T_COLON  T_FLOAT    T_EQ_INIT  T_CONST_FLOAT  T_SEMI
                 |   error  T_SEMI
```

### 2.3 Type

```
type  -->  T_INTEGER
       |   T_FLOAT
```

---

## 3. Partie Instructions

```
partie_instructions  -->  partie_instructions  instruction
                      |   ε

instruction  -->  affectation
             |    condition
             |    boucle_while
             |    boucle_for
             |    lecture
             |    ecriture
             |    error  T_SEMI
```

### 3.1 Affectation

```
affectation  -->  T_IDENT  T_ASSIGN  expression  T_SEMI

             |    T_IDENT  T_LBRACK  expression  T_RBRACK  T_ASSIGN  expression  T_SEMI
```

> Exemple 1 : `A <- 23 ;`
> Exemple 2 : `B[5] <- (H + 2) / (5 - b) ;`

### 3.2 Condition (`if`)

```
condition  -->  T_IF  T_LPAREN  condition_expr  T_RPAREN  T_THEN  T_COLON
                T_LBRACE  partie_instructions  T_RBRACE
                T_ELSE
                T_LBRACE  partie_instructions  T_RBRACE
                T_ENDIF  T_SEMI
```

> Exemple :
> ```
> if (Aa + 2 > Bb) then: {
>     H <- J - 5 ;
> } else {
>     H <- H - 1 ;
> } endIf ;
> ```

### 3.3 Boucle While

```
boucle_while  -->  T_LOOP  T_WHILE  T_LPAREN  condition_expr  T_RPAREN
                   T_LBRACE  partie_instructions  T_RBRACE
                   T_ENDLOOP  T_SEMI
```

> Exemple :
> ```
> loop while (x < 10) {
>     x <- x + 1 ;
> } endloop ;
> ```

### 3.4 Boucle For

```
boucle_for  -->  T_FOR  T_IDENT  T_IN  borne_for  T_TO  borne_for
                 T_LBRACE  partie_instructions  T_RBRACE
                 T_ENDFOR  T_SEMI

borne_for   -->  T_CONST_INT
             |   T_IDENT
```

> Exemple :
> ```
> for i in 1 to 10 {
>     Ka <- Hj * i ;
> } endfor ;
> ```

### 3.5 Lecture / Écriture

```
lecture   -->  T_IN  T_LPAREN  T_IDENT  T_RPAREN  T_SEMI

ecriture  -->  T_OUT  T_LPAREN  liste_out  T_RPAREN  T_SEMI

liste_out  -->  elem_out
            |   liste_out  T_COMMA  elem_out

elem_out   -->  T_STRING
            |   T_IDENT
```

> Exemple :
> ```
> in(UserName) ;
> out("Vous avez saisi : ", UserName) ;
> ```

---

## 4. Expressions Arithmétiques

```
expression  -->  expression  T_PLUS   expression
             |   expression  T_MINUS  expression
             |   expression  T_MUL    expression
             |   expression  T_DIV    expression
             |   T_LPAREN  expression  T_RPAREN
             |   T_IDENT
             |   T_IDENT  T_LBRACK  expression  T_RBRACK
             |   T_CONST_INT
             |   T_CONST_FLOAT
```

> **Grammaire ambiguë** — les conflits shift/reduce sont résolus par les
> directives `%left` / `%right` de BISON (voir section 6).

---

## 5. Expressions de Condition

```
condition_expr  -->  expression  T_GT   expression
                 |   expression  T_LT   expression
                 |   expression  T_GE   expression
                 |   expression  T_LE   expression
                 |   expression  T_EQ   expression
                 |   expression  T_NEQ  expression
                 |   T_LPAREN  condition_expr  T_AND  condition_expr  T_RPAREN
                 |   T_LPAREN  condition_expr  T_OR   condition_expr  T_RPAREN
                 |   T_NON  T_LPAREN  condition_expr  T_RPAREN
```

> Les opérateurs logiques **AND** et **OR** sont toujours entre parenthèses.
> **NON** est un opérateur unaire préfixe.

---

## 6. Priorité et Associativité des Opérateurs

> Ordre **croissant** de priorité (du moins au plus fort) :

| Priorité | Directivé BISON | Opérateur(s) |
|---|---|---|
| 1 — la plus faible | `%left` | `T_AND` |
| 2 | `%left` | `T_OR` |
| 3 | `%right` | `T_NON` *(unaire)* |
| 4 | `%left` | `T_LT  T_GT  T_LE  T_GE  T_EQ  T_NEQ` |
| 5 | `%left` | `T_PLUS  T_MINUS` |
| 6 — la plus forte | `%left` | `T_MUL  T_DIV` |

> **Remarque sur `T_NON`** : déclaré `%right` car c'est un opérateur
> unaire préfixe. Le cahier des charges précise "associativité gauche
> pour tous les opérateurs" mais BISON exige `%right` (ou `%precedence`)
> pour les unaires — ce choix est justifié techniquement.

---

## 7. Tableau des Terminaux (Tokens FLEX → BISON)

| Token | Lexème correspondant |
|---|---|
| `T_BEGINPROJECT` | `BeginProject` |
| `T_ENDPROJECT` | `EndProject` |
| `T_SETUP` | `Setup` |
| `T_RUN` | `Run` |
| `T_DEFINE` | `define` |
| `T_CONST` | `const` |
| `T_INTEGER` | `integer` |
| `T_FLOAT` | `float` |
| `T_IF` | `if` |
| `T_THEN` | `then` |
| `T_ELSE` | `else` |
| `T_ENDIF` | `endIf` |
| `T_LOOP` | `loop` |
| `T_WHILE` | `while` |
| `T_ENDLOOP` | `endloop` |
| `T_FOR` | `for` |
| `T_IN` | `in` |
| `T_TO` | `to` |
| `T_ENDFOR` | `endfor` |
| `T_AND` | `AND` |
| `T_OR` | `OR` |
| `T_NON` | `NON` |
| `T_OUT` | `out` |
| `T_ASSIGN` | `<-` |
| `T_EQ_INIT` | `=` *(initialisation uniquement)* |
| `T_EQ` | `==` |
| `T_NEQ` | `!=` |
| `T_LT` | `<` |
| `T_GT` | `>` |
| `T_LE` | `<=` |
| `T_GE` | `>=` |
| `T_PLUS` | `+` |
| `T_MINUS` | `-` |
| `T_MUL` | `*` |
| `T_DIV` | `/` |
| `T_SEMI` | `;` |
| `T_COLON` | `:` |
| `T_PIPE` | `\|` |
| `T_COMMA` | `,` |
| `T_LBRACE` | `{` |
| `T_RBRACE` | `}` |
| `T_LBRACK` | `[` |
| `T_RBRACK` | `]` |
| `T_LPAREN` | `(` |
| `T_RPAREN` | `)` |
| `T_IDENT` | identificateur (ex: `moyenne`, `Tab1`) |
| `T_CONST_INT` | constante entière (ex: `42`) |
| `T_CONST_FLOAT` | constante réelle (ex: `3.14`) |
| `T_STRING` | chaîne littérale (ex: `"bonjour"`) |

---

## 8. Exemple de Dérivation Complète

Programme minimal :

```
BeginProject monprog ;
Setup :
    define x : integer = 5 ;
    const Pi : float = 3.14 ;
Run :
{
    x <- x + 1 ;
    out("valeur : ", x) ;
}
EndProject ;
```

Arbre de dérivation simplifié :

```
programme
├── T_BEGINPROJECT  T_IDENT("monprog")  T_SEMI
├── T_SETUP  T_COLON
├── partie_declarations
│   ├── declaration → decl_define
│   │   └── T_DEFINE  liste_vars("x")  T_COLON  type(integer)
│   │       T_EQ_INIT  T_CONST_INT(5)  T_SEMI
│   └── declaration → decl_constante
│       └── T_CONST  T_IDENT("Pi")  T_COLON  T_FLOAT
│           T_EQ_INIT  T_CONST_FLOAT(3.14)  T_SEMI
├── T_RUN  T_COLON  T_LBRACE
├── partie_instructions
│   ├── instruction → affectation
│   │   └── T_IDENT("x")  T_ASSIGN
│   │       expression(x + 1)  T_SEMI
│   └── instruction → ecriture
│       └── T_OUT  T_LPAREN
│           liste_out → T_STRING  T_COMMA  T_IDENT("x")
│           T_RPAREN  T_SEMI
└── T_RBRACE  T_ENDPROJECT  T_SEMI
```