; ============================================================
;  Code assembleur 8086 (NASM) généré par ProLang Compiler
;  Master 1 USTHB 2025/2026
; ============================================================
bits 16
org  100h

section .data
    max_val          dw 42767
    _newline        db 0Dh, 0Ah, '$'

    str_0            db "Alerte Vitesse Elevee", '$'
    str_1            db "Vitesse Normale", '$'
    str_2            db "Valeur : ", '$'

section .bss
    ma_variable      resw 1
    float_val        resw 1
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

    ; [  0] :=       42767          -              max_val       
    mov  ax, 42767
    mov  [max_val], ax
    ; [  1] :=       120            -              ma_variable   
    mov  ax, 120
    mov  [ma_variable], ax
    ; [  2] >=       ma_variable    100            t0            
    mov  ax, [ma_variable]
    mov  bx, 100
    cmp  ax, bx
    setge al
    movzx ax, al
    mov  [t0], ax
    ; [  3] JF       t0             -              L0            
    mov  ax, [t0]
    test ax, ax
    jz   L0
    ; [  4] OUT_S    Alerte Vitesse Elevee -              -             
    ; OUT_STR(Alerte Vitesse Elevee)
    mov  ah, 09h
    mov  dx, Alerte Vitesse Elevee
    int  21h
    ; [  5] OUT_S    Vitesse Normale -              -             
    ; OUT_STR(Vitesse Normale)
    mov  ah, 09h
    mov  dx, Vitesse Normale
    int  21h
    ; [  6] :=       1              -              i             
    mov  ax, 1
    mov  [i], ax
    ; [  7] LABEL    L1             -              -             
L1:
    ; [  8] +        ma_variable    1              t1            
    mov  ax, [ma_variable]
    mov  bx, 1
    add  ax, bx
    mov  [t1], ax
    ; [  9] :=       t1             -              ma_variable   
    mov  ax, [t1]
    mov  [ma_variable], ax
    ; [ 10] +        i              1              t2            
    mov  ax, [i]
    mov  bx, 1
    add  ax, bx
    mov  [t2], ax
    ; [ 11] :=       t2             -              i             
    mov  ax, [t2]
    mov  [i], ax
    ; [ 12] <=       i              10             t3            
    mov  ax, [i]
    mov  bx, 10
    cmp  ax, bx
    setle al
    movzx ax, al
    mov  [t3], ax
    ; [ 13] LABEL    L2             -              -             
L2:
    ; [ 14] <        ma_variable    200            t4            
    mov  ax, [ma_variable]
    mov  bx, 200
    cmp  ax, bx
    setl al
    movzx ax, al
    mov  [t4], ax
    ; [ 15] +        ma_variable    1              t5            
    mov  ax, [ma_variable]
    mov  bx, 1
    add  ax, bx
    mov  [t5], ax
    ; [ 16] :=       t5             -              ma_variable   
    mov  ax, [t5]
    mov  [ma_variable], ax
    ; [ 17] IN       -              -              float_val     
    ; IN(float_val)
    mov  ah, 01h
    int  21h
    sub  al, '0'
    movzx ax, al
    mov  [float_val], ax
    ; [ 18] OUT_S    Valeur :       -              -             
    ; OUT_STR(Valeur : )
    mov  ah, 09h
    mov  dx, Valeur : 
    int  21h
    ; [ 19] OUT_V    float_val      -              -             
    ; OUT_VAR(float_val)
    mov  ax, [float_val]
    call _print_int
    ; [ 20] HALT     -              -              -             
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
