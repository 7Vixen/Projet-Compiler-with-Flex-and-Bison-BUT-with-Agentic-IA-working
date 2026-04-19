; ============================================================
;  Code assembleur 8086 (NASM) genere par ProLang Compiler
;  
; ============================================================
bits 16
org  100h

section .data
    i                dw 1
    max_val          dw 4767
    ma_variable      dw 10
    float_val        dw 34  ; float approx
    _newline        db 0Dh, 0Ah, '$'

    str_0            db "Alerte Vitesse Elevee", '$'
    str_1            db "Vitesse Normale", '$'
    str_2            db "Valeur : ", '$'

section .bss
    t0               resw 1
    t1               resw 1
    t2               resw 1
    t3               resw 1
    t4               resw 1
    t5               resw 1
    _input_buf      resb 16

section .text
global _start

_start:
    ; Initialisation segments
    mov  ax, @data
    mov  ds, ax
    mov  es, ax

    ; [  0] =        10             vide           ma_variable   
    mov  ax, 10
    mov  [ma_variable], ax
    ; [  1] =        34.8           vide           float_val     
    mov  ax, 34
    mov  [float_val], ax
    ; [  2] =        1              vide           i             
    mov  ax, 1
    mov  [i], ax
    ; [  3] =        4767           vide           max_val       
    mov  ax, 4767
    mov  [max_val], ax
    ; [  4] =        120            vide           ma_variable   
    mov  ax, 120
    mov  [ma_variable], ax
    ; [  5] >=       ma_variable    100            t0            
    mov  ax, [ma_variable]
    mov  bx, 100
    cmp  ax, bx
    setge al
    movzx ax, al
    mov  [t0], ax
    ; [  6] BZ       9              t0             vide          
    ; ??? quadruplet non géré: BZ
    ; [  7] OUT_S    Alerte Vitesse Elevee vide           vide          
    ; OUT_STR(Alerte Vitesse Elevee)
    mov  ah, 09h
    mov  dx, Alerte Vitesse Elevee
    int  21h
    ; [  8] BR       10             vide           vide          
    ; ??? quadruplet non géré: BR
    ; [  9] OUT_S    Vitesse Normale vide           vide          
    ; OUT_STR(Vitesse Normale)
    mov  ah, 09h
    mov  dx, Vitesse Normale
    int  21h
    ; [ 10] =        1              vide           i             
    mov  ax, 1
    mov  [i], ax
    ; [ 11] +        ma_variable    1              t1            
    mov  ax, [ma_variable]
    mov  bx, 1
    add  ax, bx
    mov  [t1], ax
    ; [ 12] =        t1             vide           ma_variable   
    mov  ax, [t1]
    mov  [ma_variable], ax
    ; [ 13] +        i              1              t2            
    mov  ax, [i]
    mov  bx, 1
    add  ax, bx
    mov  [t2], ax
    ; [ 14] =        t2             vide           i             
    mov  ax, [t2]
    mov  [i], ax
    ; [ 15] <=       i              10             t3            
    mov  ax, [i]
    mov  bx, 10
    cmp  ax, bx
    setle al
    movzx ax, al
    mov  [t3], ax
    ; [ 16] BZ       18             t3             vide          
    ; ??? quadruplet non géré: BZ
    ; [ 17] BR       11             vide           vide          
    ; ??? quadruplet non géré: BR
    ; [ 18] <        ma_variable    200            t4            
    mov  ax, [ma_variable]
    mov  bx, 200
    cmp  ax, bx
    setl al
    movzx ax, al
    mov  [t4], ax
    ; [ 19] BZ       23             t4             vide          
    ; ??? quadruplet non géré: BZ
    ; [ 20] +        ma_variable    1              t5            
    mov  ax, [ma_variable]
    mov  bx, 1
    add  ax, bx
    mov  [t5], ax
    ; [ 21] =        t5             vide           ma_variable   
    mov  ax, [t5]
    mov  [ma_variable], ax
    ; [ 22] BR       18             vide           vide          
    ; ??? quadruplet non géré: BR
    ; [ 23] IN       vide           vide           float_val     
    ; IN(float_val)
    mov  ah, 01h
    int  21h
    sub  al, '0'
    movzx ax, al
    mov  [float_val], ax
    ; [ 24] OUT_S    Valeur :       vide           vide          
    ; OUT_STR(Valeur : )
    mov  ah, 09h
    mov  dx, Valeur : 
    int  21h
    ; [ 25] OUT_V    float_val      vide           vide          
    ; OUT_VAR(float_val)
    mov  ax, [float_val]
    call _print_int
    ; [ 26] HALT     vide           vide           vide          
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
