# Vérification rigoureuse des quadruplets — `quad.txt`

## Source analysée : `test.txt`

```
BeginProject test_prog ;
Setup :
    define ma_variable : integer = 10 ;
    define float_val : float = 34.8 ;
    define i : integer = 1 ;
    const max_val : integer = 4767 ;

Run :
{
    ma_variable <- 120 ;

    if (ma_variable >= 100) then: {
        output("Alerte Vitesse Elevee") ;
    } else {
        output("Vitesse Normale") ;
    } endIf ;

    for i in 1 to 10 {
        ma_variable <- ma_variable + 1 ;
    } endfor ;

    loop while (ma_variable < 200) {
        ma_variable <- ma_variable + 1 ;
    } endloop ;

    input(float_val) ;
    output("Valeur : ", float_val) ;
}
EndProject ;
```

---

## Quadruplets générés (31 au total)

```
Index  Op       Arg1                Arg2           Résultat
--------------------------------------------------------------
0      :=       10                  -              ma_variable
1      :=       34.8                -              float_val
2      :=       1                   -              i
3      :=       4767                -              max_val
4      :=       120                 -              ma_variable
5      >=       ma_variable         100            t0
6      JF       t0                  -              L0
7      OUT_S    Alerte Vitesse Elevee -            -
8      JMP      -                   -              L1
9      LABEL    L0                  -              -
10     OUT_S    Vitesse Normale     -              -
11     LABEL    L1                  -              -
12     :=       1                   -              i
13     LABEL    L2                  -              -
14     +        ma_variable         1              t1
15     :=       t1                  -              ma_variable
16     +        i                   1              t2
17     :=       t2                  -              i
18     <=       i                   10             t3
19     JT       t3                  -              L2
20     LABEL    L3                  -              -
21     <        ma_variable         200            t4
22     JF       t4                  -              L4
23     +        ma_variable         1              t5
24     :=       t5                  -              ma_variable
25     JMP      -                   -              L3
26     LABEL    L4                  -              -
27     IN       -                   -              float_val
28     OUT_S    Valeur :            -              -
29     OUT_V    float_val           -              -
30     HALT     -                   -              -
```

---

## Analyse détaillée par bloc

### 1. Déclarations (Quad 0–3) ✅ CORRECT

| Quad | Source | Verdict |
|---|---|---|
| `0: := 10 → ma_variable` | `define ma_variable : integer = 10` | ✅ |
| `1: := 34.8 → float_val` | `define float_val : float = 34.8` | ✅ |
| `2: := 1 → i` | `define i : integer = 1` | ✅ |
| `3: := 4767 → max_val` | `const max_val : integer = 4767` | ✅ |

---

### 2. Affectation `ma_variable <- 120` (Quad 4) ✅ CORRECT

| Quad | Source | Verdict |
|---|---|---|
| `4: := 120 → ma_variable` | `ma_variable <- 120 ;` | ✅ |

---

### 3. Bloc `if/else/endIf` (Quad 5–11) ✅ CORRECT

Source :
```
if (ma_variable >= 100) then: {
    output("Alerte Vitesse Elevee") ;
} else {
    output("Vitesse Normale") ;
} endIf ;
```

Quadruplets attendus selon la grammaire (`syntaxic.y`, lignes 392–420) :

| Étape | Quad attendu | Quad obtenu | Verdict |
|---|---|---|---|
| Évaluer condition | `>= ma_variable 100 → t0` | `5: >= ma_variable 100 t0` | ✅ |
| JF vers else | `JF t0 → L_else` | `6: JF t0 - L0` | ✅ |
| Bloc then | `OUT_S "Alerte Vitesse Elevee"` | `7: OUT_S Alerte Vitesse Elevee` | ✅ |
| JMP vers fin | `JMP → L_end` | `8: JMP - - L1` | ✅ |
| LABEL else | `LABEL L_else` | `9: LABEL L0` | ✅ (L0 = L_else) |
| Bloc else | `OUT_S "Vitesse Normale"` | `10: OUT_S Vitesse Normale` | ✅ |
| LABEL fin | `LABEL L_end` | `11: LABEL L1` | ✅ (L1 = L_end) |

**Flux de contrôle :**
- Si `ma_variable >= 100` est **vrai** → exécute quad 7 (Alerte), saute à L1 (quad 11) = fin
- Si `ma_variable >= 100` est **faux** → saute à L0 (quad 9) = else, exécute quad 10 (Vitesse Normale), tombe sur L1 = fin

✅ **Logique parfaitement correcte.**

---

### 4. Boucle `for` (Quad 12–19) ✅ CORRECT

Source :
```
for i in 1 to 10 {
    ma_variable <- ma_variable + 1 ;
} endfor ;
```

Quadruplets attendus selon la grammaire (`syntaxic.y`, lignes 452–483) :

| Étape | Quad attendu | Quad obtenu | Verdict |
|---|---|---|---|
| Init `i := 1` | `:= 1 → i` | `12: := 1 - i` | ✅ |
| LABEL début | `LABEL L_debut` | `13: LABEL L2` | ✅ |
| Corps: `ma_variable + 1` | `+ ma_variable 1 → t1` | `14: + ma_variable 1 t1` | ✅ |
| Corps: affectation | `:= t1 → ma_variable` | `15: := t1 - ma_variable` | ✅ |
| Incrément `i` | `+ i 1 → t2` | `16: + i 1 t2` | ✅ |
| Affectation incr. | `:= t2 → i` | `17: := t2 - i` | ✅ |
| Test `i <= 10` | `<= i 10 → t3` | `18: <= i 10 t3` | ✅ |
| JT vers début | `JT t3 → L_debut` | `19: JT t3 - L2` | ✅ |

**Flux de contrôle :**
1. `i` est initialisé à 1
2. On entre dans le corps de la boucle (LABEL L2)
3. On exécute le corps (`ma_variable++`)
4. On incrémente `i` (i++)
5. On teste `i <= 10`  → si **vrai**, on saute à L2 (retour); si **faux**, on continue (quad 20)

> [!IMPORTANT]
> **Attention : La sémantique du `for` utilise un test en fin de boucle (do-while style).** Cela signifie que le corps est **toujours exécuté au moins une fois** avant le test. C'est un choix de conception valide, mais il diffère d'un `for` classique de type C qui teste avant chaque itération. Ici, avec `i` initialisé à 1 et la borne à 10, le corps sera exécuté exactement **10 fois** (i = 1, 2, ..., 10), ce qui est le comportement attendu pour `for i in 1 to 10`.
>
> Cependant, si la borne de départ dépassait la borne de fin (ex : `for i in 11 to 10`), le corps s'exécuterait quand même **une fois** avant de sortir, ce qui pourrait être un bug potentiel dans la conception du compilateur. Pour le cas présent, c'est correct.

✅ **Logique correcte pour ce cas de test.**

---

### 5. Boucle `while` (Quad 20–26) ✅ CORRECT

Source :
```
loop while (ma_variable < 200) {
    ma_variable <- ma_variable + 1 ;
} endloop ;
```

Quadruplets attendus selon la grammaire (`syntaxic.y`, lignes 424–449) :

| Étape | Quad attendu | Quad obtenu | Verdict |
|---|---|---|---|
| LABEL début | `LABEL L_start` | `20: LABEL L3` | ✅ |
| Test condition | `< ma_variable 200 → t4` | `21: < ma_variable 200 t4` | ✅ |
| JF vers fin | `JF t4 → L_end` | `22: JF t4 - L4` | ✅ |
| Corps: `ma_variable + 1` | `+ ma_variable 1 → t5` | `23: + ma_variable 1 t5` | ✅ |
| Corps: affectation | `:= t5 → ma_variable` | `24: := t5 - ma_variable` | ✅ |
| JMP vers début | `JMP → L_start` | `25: JMP - - L3` | ✅ |
| LABEL fin | `LABEL L_end` | `26: LABEL L4` | ✅ |

**Flux de contrôle :**
1. On arrive à L3 (début)
2. On teste `ma_variable < 200`
3. Si **faux** → JF vers L4 (quad 26) = sortie
4. Si **vrai** → on exécute le corps (`ma_variable++`), puis JMP vers L3 = retour au test

✅ **Logique parfaitement correcte.** Pattern classique de boucle while pré-testée.

---

### 6. Lecture et écriture (Quad 27–29) ✅ CORRECT

Source :
```
input(float_val) ;
output("Valeur : ", float_val) ;
```

| Quad | Source | Verdict |
|---|---|---|
| `27: IN - - float_val` | `input(float_val)` | ✅ |
| `28: OUT_S "Valeur :" - -` | `output("Valeur : ", ...)` | ✅ |
| `29: OUT_V float_val - -` | `output(..., float_val)` | ✅ |

Le `output` à deux arguments est correctement décomposé en deux quadruplets : un `OUT_S` pour la chaîne et un `OUT_V` pour la variable.

---

### 7. Terminaison (Quad 30) ✅ CORRECT

| Quad | Source | Verdict |
|---|---|---|
| `30: HALT - - -` | `EndProject ;` | ✅ |

---

## 🏁 Verdict Final

| Bloc | Quadruplets | Verdict |
|---|---|---|
| Déclarations (Q0–Q3) | 4 quads | ✅ Correct |
| Affectation (Q4) | 1 quad | ✅ Correct |
| if/else/endIf (Q5–Q11) | 7 quads | ✅ Correct |
| for loop (Q12–Q19) | 8 quads | ✅ Correct |
| while loop (Q20–Q26) | 7 quads | ✅ Correct |
| I/O (Q27–Q29) | 3 quads | ✅ Correct |
| HALT (Q30) | 1 quad | ✅ Correct |
| **Total** | **31 quads** | **✅ Tout est correct** |

> [!TIP]
> **Seule remarque mineure :** La boucle `for` utilise un test en fin de boucle (style `do-while`), ce qui garantit au moins une exécution du corps. Pour le cas `1 to 10` c'est parfait, mais pour des bornes inversées, cela pourrait être un souci. Ce n'est **pas** un bug dans les quadruplets générés, mais un choix d'architecture dans la grammaire `syntaxic.y`.
