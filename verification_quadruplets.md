# Vérification des Quadruplets — test.txt → quad.txt

## ✅ Résultat Global : TOUS LES QUADRUPLETS SONT CORRECTS

Aucun champ vide manquant, tous les branchements pointent vers les bons index.

---

## 1. Déclarations (Q0–Q3) ✅

| Quad | Source | Vérification |
|------|--------|-------------|
| `0 - ( = , 10 , vide , ma_variable )` | `define ma_variable : integer = 10` | ✅ Format `(=, source, vide, dest)` respecté |
| `1 - ( = , 34.8 , vide , float_val )` | `define float_val : float = 34.8` | ✅ |
| `2 - ( = , 1 , vide , i )` | `define i : integer = 1` | ✅ |
| `3 - ( = , 4767 , vide , max_val )` | `const max_val : integer = 4767` | ✅ |

---

## 2. Affectation (Q4) ✅

| Quad | Source |
|------|--------|
| `4 - ( = , 120 , vide , ma_variable )` | `ma_variable <- 120` ✅ |

---

## 3. Condition if/else (Q5–Q9) ✅

Source : `if (ma_variable >= 100) then: { output("Alerte...") } else { output("Vitesse...") } endIf`

| Quad | Rôle | Vérification |
|------|------|-------------|
| `5 - ( >= , ma_variable , 100 , t0 )` | Évalue la condition | ✅ t0 = 1 si vrai, 0 si faux |
| `6 - ( BZ , 9 , t0 , vide )` | Si t0==0 → sauter au **Q9** (else) | ✅ Index **9** = début du else |
| `7 - ( OUT_S , Alerte Vitesse Elevee , vide , vide )` | Bloc THEN | ✅ |
| `8 - ( BR , 10 , vide , vide )` | Sauter après le else → **Q10** | ✅ Index **10** = première instruction après endif |
| `9 - ( OUT_S , Vitesse Normale , vide , vide )` | Bloc ELSE | ✅ |

### Trace d'exécution :
```
CAS 1 : ma_variable >= 100 (VRAI) → t0=1
  Q5 → Q6 (BZ ne saute PAS car t0≠0) → Q7 (output then) → Q8 (BR→Q10) → ✅

CAS 2 : ma_variable < 100 (FAUX) → t0=0
  Q5 → Q6 (BZ SAUTE à Q9) → Q9 (output else) → tombe sur Q10 → ✅
```

---

## 4. Boucle for (Q10–Q17) ✅

Source : `for i in 1 to 10 { ma_variable <- ma_variable + 1 } endfor`

| Quad | Rôle | Vérification |
|------|------|-------------|
| `10 - ( = , 1 , vide , i )` | Initialisation i=1 | ✅ |
| `11 - ( + , ma_variable , 1 , t1 )` | **Début corps** : t1 = ma_variable + 1 | ✅ loop_start = **11** |
| `12 - ( = , t1 , vide , ma_variable )` | ma_variable = t1 | ✅ |
| `13 - ( + , i , 1 , t2 )` | Incrémentation : t2 = i + 1 | ✅ |
| `14 - ( = , t2 , vide , i )` | i = t2 | ✅ |
| `15 - ( <= , i , 10 , t3 )` | Condition de boucle | ✅ |
| `16 - ( BZ , 18 , t3 , vide )` | Si t3==0 (i>10) → sortir à **Q18** | ✅ Index **18** = après la boucle |
| `17 - ( BR , 11 , vide , vide )` | Retour au corps → **Q11** | ✅ Index **11** = début corps |

### Trace d'exécution :
```
Itération i=1 : Q10→Q11-Q12(corps)→Q13-Q14(i=2)→Q15(2<=10→t3=1)→Q16(BZ pas de saut)→Q17(BR→Q11)
Itération i=2 : Q11-Q12(corps)→Q13-Q14(i=3)→Q15(3<=10→t3=1)→Q16(BZ pas)→Q17(BR→Q11)
...
Itération i=10: Q11-Q12(corps)→Q13-Q14(i=11)→Q15(11<=10→t3=0)→Q16(BZ→Q18) → SORTIE ✅
```

---

## 5. Boucle while (Q18–Q22) ✅

Source : `loop while (ma_variable < 200) { ma_variable <- ma_variable + 1 } endloop`

| Quad | Rôle | Vérification |
|------|------|-------------|
| `18 - ( < , ma_variable , 200 , t4 )` | **Début boucle** : évalue condition | ✅ start_idx = **18** |
| `19 - ( BZ , 23 , t4 , vide )` | Si t4==0 (ma_variable>=200) → sortir à **Q23** | ✅ Index **23** = après la boucle |
| `20 - ( + , ma_variable , 1 , t5 )` | Corps : t5 = ma_variable + 1 | ✅ |
| `21 - ( = , t5 , vide , ma_variable )` | ma_variable = t5 | ✅ |
| `22 - ( BR , 18 , vide , vide )` | Retour au début → **Q18** | ✅ Index **18** = réévaluation condition |

### Trace d'exécution :
```
Tour 1 : Q18(130<200→t4=1)→Q19(BZ pas)→Q20-Q21(ma_variable=131)→Q22(BR→Q18)
Tour 2 : Q18(131<200→t4=1)→Q19(BZ pas)→Q20-Q21(ma_variable=132)→...
...
Dernier : Q18(200<200→t4=0)→Q19(BZ→Q23) → SORTIE ✅
```

---

## 6. I/O et HALT (Q23–Q26) ✅

| Quad | Source | Vérification |
|------|--------|-------------|
| `23 - ( IN , vide , vide , float_val )` | `input(float_val)` | ✅ |
| `24 - ( OUT_S , Valeur :  , vide , vide )` | `output("Valeur : ", ...)` | ✅ |
| `25 - ( OUT_V , float_val , vide , vide )` | `output(..., float_val)` | ✅ |
| `26 - ( HALT , vide , vide , vide )` | Fin du programme | ✅ |

---

## 7. Vérification du Format

| Critère | Statut |
|---------|--------|
| Format `Index - ( Op , Arg1 , Arg2 , Résultat )` | ✅ |
| Champs vides = `"vide"` (pas de `-` ni de blancs) | ✅ |
| Pas de `LABEL`, `JF`, `JT`, `JMP` | ✅ |
| `BZ` : `( BZ , index_cible , condition , vide )` | ✅ |
| `BR` : `( BR , index_cible , vide , vide )` | ✅ |
| `=` au lieu de `:=` | ✅ |
| Backpatching : tous les index numériques corrects | ✅ |
| Total réduit de 31 à 27 (suppression des 4 LABEL) | ✅ |

