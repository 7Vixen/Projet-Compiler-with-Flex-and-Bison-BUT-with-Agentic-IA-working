; ============================================================
;  Code assembleur 8086 (NASM) genere par ProLang Compiler
;  
; ============================================================
bits 16
org  100h

section .data
    Pi               dw 3  ; float approx
    moyenne          dw 0  ; float approx
    Max              dw 100
    somme            dw 0
    _newline        db 0Dh, 0Ah, '$'

    str_0            db "Valeur finale de x: ", '$'
    str_1            db "Somme: ", '$'
    str_2            db "Moyenne: ", '$'

section .bss
    a                resw 1
    b                resw 1
    i                resw 1
    j                resw 1
    k                resw 1
    x                resw 1
    y                resw 1
    z                resw 1
    t0               resw 1
    t1               resw 1
    t2               resw 1
    t3               resw 1
    t4               resw 1
    t5               resw 1
    t6               resw 1
    t7               resw 1
    t8               resw 1
    t9               resw 1
    t10              resw 1
    t11              resw 1
    t12              resw 1
    t13              resw 1
    t14              resw 1
    t15              resw 1
    t16              resw 1
    t17              resw 1
    t18              resw 1
    t19              resw 1
    t20              resw 1
    t21              resw 1
    t22              resw 1
    t23              resw 1
    t24              resw 1
    t25              resw 1
    t26              resw 1
    t27              resw 1
    t28              resw 1
    t29              resw 1
    t30              resw 1
    t31              resw 1
    t32              resw 1
    t33              resw 1
    t34              resw 1
    t35              resw 1
    t36              resw 1
    t37              resw 1
    t38              resw 1
    t39              resw 1
    t40              resw 1
    t41              resw 1
    t42              resw 1
    t43              resw 1
    t44              resw 1
    t45              resw 1
    t46              resw 1
    t47              resw 1
    t48              resw 1
    t49              resw 1
    t50              resw 1
    t51              resw 1
    _input_buf      resb 16

section .text
global _start

_start:
    ; Initialisation segments
    mov  ax, @data
    mov  ds, ax
    mov  es, ax

    ; [  0] =        0              vide           somme         
    mov  ax, 0
    mov  [somme], ax
    ; [  1] =        0              vide           moyenne       
    mov  ax, 0
    mov  [moyenne], ax
    ; [  2] =        3.14159        vide           Pi            
    mov  ax, 3
    mov  [Pi], ax
    ; [  3] =        100            vide           Max           
    mov  ax, 100
    mov  [Max], ax
    ; [  4] =        10             vide           x             
    mov  ax, 10
    mov  [x], ax
    ; [  5] =        5              vide           y             
    mov  ax, 5
    mov  [y], ax
    ; [  6] =        2              vide           z             
    mov  ax, 2
    mov  [z], ax
    ; [  7] =        2.5            vide           a             
    mov  ax, 2
    mov  [a], ax
    ; [  8] +        a              Pi             t0            
    mov  ax, [a]
    mov  bx, [Pi]
    add  ax, bx
    mov  [t0], ax
    ; [  9] *        t0             2              t1            
    mov  ax, [t0]
    mov  bx, 2
    imul ax, bx
    mov  [t1], ax
    ; [ 10] =        t1             vide           b             
    mov  ax, [t1]
    mov  [b], ax
    ; [ 11] *        y              z              t2            
    mov  ax, [y]
    mov  bx, [z]
    imul ax, bx
    mov  [t2], ax
    ; [ 12] +        x              t2             t3            
    mov  ax, [x]
    mov  bx, [t2]
    add  ax, bx
    mov  [t3], ax
    ; [ 13] ARR_W    0              t3             Tabint        
    mov  bx, 0
    shl  bx, 1
    mov  ax, [t3]
    mov  [Tabint + bx], ax
    ; [ 14] +        b              3.5            t4            
    mov  ax, [b]
    mov  bx, 3
    add  ax, bx
    mov  [t4], ax
    ; [ 15] /        t4             2              t5            
    mov  ax, [t4]
    cwd
    mov  bx, 2
    idiv bx
    mov  [t5], ax
    ; [ 16] ARR_W    1              t5             Tabfloat      
    mov  bx, 1
    shl  bx, 1
    mov  ax, [t5]
    mov  [Tabfloat + bx], ax
    ; [ 17] >        x              y              t6            
    mov  ax, [x]
    mov  bx, [y]
    cmp  ax, bx
    setg al
    movzx ax, al
    mov  [t6], ax
    ; [ 18] +        x              y              t7            
    mov  ax, [x]
    mov  bx, [y]
    add  ax, bx
    mov  [t7], ax
    ; [ 19] <        z              t7             t8            
    mov  ax, [z]
    mov  bx, [t7]
    cmp  ax, bx
    setl al
    movzx ax, al
    mov  [t8], ax
    ; [ 20] AND      t6             t8             t9            
    mov  ax, [t6]
    mov  bx, [t8]
    and  ax, bx
    mov  [t9], ax
    ; [ 21] ==       y              0              t10           
    mov  ax, [y]
    mov  bx, 0
    cmp  ax, bx
    sete al
    movzx ax, al
    mov  [t10], ax
    ; [ 22] NOT      t10            vide           t11           
    mov  ax, [t10]
    test ax, ax
    setz al
    movzx ax, al
    mov  [t11], ax
    ; [ 23] OR       t9             t11            t12           
    mov  ax, [t9]
    mov  bx, [t11]
    or   ax, bx
    mov  [t12], ax
    ; [ 24] BZ       50             t12            vide          
    ; ??? quadruplet non géré: BZ
    ; [ 25] +        x              y              t13           
    mov  ax, [x]
    mov  bx, [y]
    add  ax, bx
    mov  [t13], ax
    ; [ 26] +        t13            z              t14           
    mov  ax, [t13]
    mov  bx, [z]
    add  ax, bx
    mov  [t14], ax
    ; [ 27] =        t14            vide           somme         
    mov  ax, [t14]
    mov  [somme], ax
    ; [ 28] =        0              vide           i             
    mov  ax, 0
    mov  [i], ax
    ; [ 29] ARR_R    Tabint         i              t15           
    mov  bx, [i]
    shl  bx, 1
    mov  ax, [Tabint + bx]
    mov  [t15], ax
    ; [ 30] +        t15            i              t16           
    mov  ax, [t15]
    mov  bx, [i]
    add  ax, bx
    mov  [t16], ax
    ; [ 31] ARR_W    i              t16            Tabint        
    mov  bx, [i]
    shl  bx, 1
    mov  ax, [t16]
    mov  [Tabint + bx], ax
    ; [ 32] <        i              5              t17           
    mov  ax, [i]
    mov  bx, 5
    cmp  ax, bx
    setl al
    movzx ax, al
    mov  [t17], ax
    ; [ 33] ARR_R    Tabint         i              t18           
    mov  bx, [i]
    shl  bx, 1
    mov  ax, [Tabint + bx]
    mov  [t18], ax
    ; [ 34] >        t18            10             t19           
    mov  ax, [t18]
    mov  bx, 10
    cmp  ax, bx
    setg al
    movzx ax, al
    mov  [t19], ax
    ; [ 35] AND      t17            t19            t20           
    mov  ax, [t17]
    mov  bx, [t19]
    and  ax, bx
    mov  [t20], ax
    ; [ 36] BZ       41             t20            vide          
    ; ??? quadruplet non géré: BZ
    ; [ 37] ARR_R    Tabint         i              t21           
    mov  bx, [i]
    shl  bx, 1
    mov  ax, [Tabint + bx]
    mov  [t21], ax
    ; [ 38] *        t21            1.5            t22           
    mov  ax, [t21]
    mov  bx, 1
    imul ax, bx
    mov  [t22], ax
    ; [ 39] ARR_W    i              t22            Tabfloat      
    mov  bx, [i]
    shl  bx, 1
    mov  ax, [t22]
    mov  [Tabfloat + bx], ax
    ; [ 40] BR       44             vide           vide          
    ; ??? quadruplet non géré: BR
    ; [ 41] ARR_R    Tabint         i              t23           
    mov  bx, [i]
    shl  bx, 1
    mov  ax, [Tabint + bx]
    mov  [t23], ax
    ; [ 42] /        t23            2              t24           
    mov  ax, [t23]
    cwd
    mov  bx, 2
    idiv bx
    mov  [t24], ax
    ; [ 43] ARR_W    i              t24            Tabfloat      
    mov  bx, [i]
    shl  bx, 1
    mov  ax, [t24]
    mov  [Tabfloat + bx], ax
    ; [ 44] +        i              1              t25           
    mov  ax, [i]
    mov  bx, 1
    add  ax, bx
    mov  [t25], ax
    ; [ 45] =        t25            vide           i             
    mov  ax, [t25]
    mov  [i], ax
    ; [ 46] <=       i              10             t26           
    mov  ax, [i]
    mov  bx, 10
    cmp  ax, bx
    setle al
    movzx ax, al
    mov  [t26], ax
    ; [ 47] BZ       49             t26            vide          
    ; ??? quadruplet non géré: BZ
    ; [ 48] BR       29             vide           vide          
    ; ??? quadruplet non géré: BR
    ; [ 49] BR       51             vide           vide          
    ; ??? quadruplet non géré: BR
    ; [ 50] =        0              vide           somme         
    mov  ax, 0
    mov  [somme], ax
    ; [ 51] <=       x              Max            t27           
    mov  ax, [x]
    mov  bx, [Max]
    cmp  ax, bx
    setle al
    movzx ax, al
    mov  [t27], ax
    ; [ 52] !=       y              0              t28           
    mov  ax, [y]
    mov  bx, 0
    cmp  ax, bx
    setne al
    movzx ax, al
    mov  [t28], ax
    ; [ 53] <        z              10             t29           
    mov  ax, [z]
    mov  bx, 10
    cmp  ax, bx
    setl al
    movzx ax, al
    mov  [t29], ax
    ; [ 54] OR       t28            t29            t30           
    mov  ax, [t28]
    mov  bx, [t29]
    or   ax, bx
    mov  [t30], ax
    ; [ 55] AND      t27            t30            t31           
    mov  ax, [t27]
    mov  bx, [t30]
    and  ax, bx
    mov  [t31], ax
    ; [ 56] BZ       73             t31            vide          
    ; ??? quadruplet non géré: BZ
    ; [ 57] +        x              1              t32           
    mov  ax, [x]
    mov  bx, 1
    add  ax, bx
    mov  [t32], ax
    ; [ 58] =        t32            vide           x             
    mov  ax, [t32]
    mov  [x], ax
    ; [ 59] ==       x              y              t33           
    mov  ax, [x]
    mov  bx, [y]
    cmp  ax, bx
    sete al
    movzx ax, al
    mov  [t33], ax
    ; [ 60] NOT      t33            vide           t34           
    mov  ax, [t33]
    test ax, ax
    setz al
    movzx ax, al
    mov  [t34], ax
    ; [ 61] BZ       72             t34            vide          
    ; ??? quadruplet non géré: BZ
    ; [ 62] +        y              1              t35           
    mov  ax, [y]
    mov  bx, 1
    add  ax, bx
    mov  [t35], ax
    ; [ 63] =        t35            vide           y             
    mov  ax, [t35]
    mov  [y], ax
    ; [ 64] +        x              1              t36           
    mov  ax, [x]
    mov  bx, 1
    add  ax, bx
    mov  [t36], ax
    ; [ 65] ARR_R    Tabint         0              t37           
    mov  bx, 0
    shl  bx, 1
    mov  ax, [Tabint + bx]
    mov  [t37], ax
    ; [ 66] ARR_R    Tabint         1              t38           
    mov  bx, 1
    shl  bx, 1
    mov  ax, [Tabint + bx]
    mov  [t38], ax
    ; [ 67] +        t37            t38            t39           
    mov  ax, [t37]
    mov  bx, [t38]
    add  ax, bx
    mov  [t39], ax
    ; [ 68] -        x              y              t40           
    mov  ax, [x]
    mov  bx, [y]
    sub  ax, bx
    mov  [t40], ax
    ; [ 69] *        t39            t40            t41           
    mov  ax, [t39]
    mov  bx, [t40]
    imul ax, bx
    mov  [t41], ax
    ; [ 70] ARR_W    t36            t41            Tabint        
    mov  bx, [t36]
    shl  bx, 1
    mov  ax, [t41]
    mov  [Tabint + bx], ax
    ; [ 71] BR       59             vide           vide          
    ; ??? quadruplet non géré: BR
    ; [ 72] BR       51             vide           vide          
    ; ??? quadruplet non géré: BR
    ; [ 73] =        1              vide           j             
    mov  ax, 1
    mov  [j], ax
    ; [ 74] -        j              1              t42           
    mov  ax, [j]
    mov  bx, 1
    sub  ax, bx
    mov  [t42], ax
    ; [ 75] ARR_R    Tabfloat       t42            t43           
    mov  bx, [t42]
    shl  bx, 1
    mov  ax, [Tabfloat + bx]
    mov  [t43], ax
    ; [ 76] ARR_R    Tabfloat       j              t44           
    mov  bx, [j]
    shl  bx, 1
    mov  ax, [Tabfloat + bx]
    mov  [t44], ax
    ; [ 77] +        t43            t44            t45           
    mov  ax, [t43]
    mov  bx, [t44]
    add  ax, bx
    mov  [t45], ax
    ; [ 78] /        t45            2              t46           
    mov  ax, [t45]
    cwd
    mov  bx, 2
    idiv bx
    mov  [t46], ax
    ; [ 79] ARR_W    j              t46            Tabfloat      
    mov  bx, [j]
    shl  bx, 1
    mov  ax, [t46]
    mov  [Tabfloat + bx], ax
    ; [ 80] ARR_R    Tabfloat       j              t47           
    mov  bx, [j]
    shl  bx, 1
    mov  ax, [Tabfloat + bx]
    mov  [t47], ax
    ; [ 81] +        moyenne        t47            t48           
    mov  ax, [moyenne]
    mov  bx, [t47]
    add  ax, bx
    mov  [t48], ax
    ; [ 82] =        t48            vide           moyenne       
    mov  ax, [t48]
    mov  [moyenne], ax
    ; [ 83] +        j              1              t49           
    mov  ax, [j]
    mov  bx, 1
    add  ax, bx
    mov  [t49], ax
    ; [ 84] =        t49            vide           j             
    mov  ax, [t49]
    mov  [j], ax
    ; [ 85] <=       j              20             t50           
    mov  ax, [j]
    mov  bx, 20
    cmp  ax, bx
    setle al
    movzx ax, al
    mov  [t50], ax
    ; [ 86] BZ       88             t50            vide          
    ; ??? quadruplet non géré: BZ
    ; [ 87] BR       74             vide           vide          
    ; ??? quadruplet non géré: BR
    ; [ 88] /        moyenne        20             t51           
    mov  ax, [moyenne]
    cwd
    mov  bx, 20
    idiv bx
    mov  [t51], ax
    ; [ 89] =        t51            vide           moyenne       
    mov  ax, [t51]
    mov  [moyenne], ax
    ; [ 90] IN       vide           vide           x             
    ; IN(x)
    mov  ah, 01h
    int  21h
    sub  al, '0'
    movzx ax, al
    mov  [x], ax
    ; [ 91] OUT_S    Valeur finale de x:  vide           vide          
    ; OUT_STR(Valeur finale de x: )
    mov  ah, 09h
    mov  dx, Valeur finale de x: 
    int  21h
    ; [ 92] OUT_V    x              vide           vide          
    ; OUT_VAR(x)
    mov  ax, [x]
    call _print_int
    ; [ 93] OUT_S    Somme:         vide           vide          
    ; OUT_STR(Somme: )
    mov  ah, 09h
    mov  dx, Somme: 
    int  21h
    ; [ 94] OUT_V    somme          vide           vide          
    ; OUT_VAR(somme)
    mov  ax, [somme]
    call _print_int
    ; [ 95] OUT_S    Moyenne:       vide           vide          
    ; OUT_STR(Moyenne: )
    mov  ah, 09h
    mov  dx, Moyenne: 
    int  21h
    ; [ 96] OUT_V    moyenne        vide           vide          
    ; OUT_VAR(moyenne)
    mov  ax, [moyenne]
    call _print_int
    ; [ 97] HALT     vide           vide           vide          
    mov  ah, 4Ch
    xor  al, al
    int  21h

    ; Fin du programme
    mov  ah, 4Ch
    xor  al, al
    int  21h

_print_int:
    ; Affiche AX en décimal (entier signé 16 bits)
    push bp
    mov  bp, sp
    sub  sp, 8
    test ax, ax
    jns  .pos
    push ax
    mov  al, '-'
    mov  ah, 02h
    int  21h
    pop  ax
    neg  ax
.pos:
    mov  cx, 0
    mov  bx, 10
.div_loop:
    xor  dx, dx
    div  bx
    push dx
    inc  cx
    test ax, ax
    jnz  .div_loop
.print_loop:
    pop  dx
    add  dl, '0'
    mov  ah, 02h
    int  21h
    loop .print_loop
    mov  sp, bp
    pop  bp
    ret

; ============================================================
;  Fin du fichier généré
; ============================================================
