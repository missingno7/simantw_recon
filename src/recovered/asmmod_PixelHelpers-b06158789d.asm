; Backward search, inverted monochrome expansion, inversion and debugger trap.
.286
SIMTWO_MODULE SEGMENT WORD PUBLIC 'CODE'
ASSUME CS:SIMTWO_MODULE
; Search COUNT bytes backwards from a far pointer for a byte value; return a far
PUBLIC _MemRChr
_MemRChr PROC FAR
    push bp
    mov bp, sp
    push di
    std
    les di, [bp+6]
    mov al, [bp+10]
    mov cx, [bp+12]
    repne scasb
    cld
    jne notfound
    mov dx, es
    mov ax, di
    inc ax
    jmp short done
notfound:
    xor dx, dx
    xor ax, ax
done:
    pop di
    pop bp
    retf
_MemRChr ENDP

; Copyright (c) 1991 Daniel Goldman. All Rights Reserved
NoticeKey EQU 095h
Notice LABEL BYTE
    DB 'C' XOR NoticeKey, 'o' XOR NoticeKey, 'p' XOR NoticeKey, 'y' XOR NoticeKey, 'r' XOR NoticeKey, 'i' XOR NoticeKey
    DB 'g' XOR NoticeKey, 'h' XOR NoticeKey, 't' XOR NoticeKey, ' ' XOR NoticeKey, '(' XOR NoticeKey, 'c' XOR NoticeKey
    DB ')' XOR NoticeKey, ' ' XOR NoticeKey, '1' XOR NoticeKey, '9' XOR NoticeKey, '9' XOR NoticeKey, '1' XOR NoticeKey
    DB ' ' XOR NoticeKey, 'D' XOR NoticeKey, 'a' XOR NoticeKey, 'n' XOR NoticeKey, 'i' XOR NoticeKey, 'e' XOR NoticeKey
    DB 'l' XOR NoticeKey, ' ' XOR NoticeKey, 'G' XOR NoticeKey, 'o' XOR NoticeKey, 'l' XOR NoticeKey, 'd' XOR NoticeKey
    DB 'm' XOR NoticeKey, 'a' XOR NoticeKey, 'n' XOR NoticeKey, '.' XOR NoticeKey, ' ' XOR NoticeKey, 'A' XOR NoticeKey
    DB 'l' XOR NoticeKey, 'l' XOR NoticeKey, ' ' XOR NoticeKey, 'R' XOR NoticeKey, 'i' XOR NoticeKey, 'g' XOR NoticeKey
    DB 'h' XOR NoticeKey, 't' XOR NoticeKey, 's' XOR NoticeKey, ' ' XOR NoticeKey, 'R' XOR NoticeKey, 'e' XOR NoticeKey
    DB 's' XOR NoticeKey, 'e' XOR NoticeKey, 'r' XOR NoticeKey, 'v' XOR NoticeKey, 'e' XOR NoticeKey, 'd' XOR NoticeKey
; Left and right pixels occupy the high and low nibble respectively.
WhitePixel EQU 0Fh
BlackPixel EQU 0
MonoPair LABEL BYTE
    DB (WhitePixel SHL 4) OR WhitePixel
    DB (WhitePixel SHL 4) OR BlackPixel
    DB (BlackPixel SHL 4) OR WhitePixel
    DB (BlackPixel SHL 4) OR BlackPixel
PUBLIC _ConvertMonoToTandy
_ConvertMonoToTandy PROC FAR
    push bp
    mov bp, sp
    push si
    push di
    push ds
    les di, [bp+6]
    lds si, [bp+0Ah]
    mov dx, [bp+0Eh]
    inc dx
    shr dx, 1
convert_width_setup:
    mov cx, dx
convert_width_loop:
    mov ah, [si]
    inc si
    mov bh, ah
    xor bl, bl
    rol bx, 1
    rol bx, 1
    mov ah, bh
    xor bh, bh
    mov al, BYTE PTR CS:[bx+MonoPair]
    stosb
    dec cx
    je convert_finish_row
convert_pixel_2:
    mov bh, ah
    xor bl, bl
    rol bx, 1
    rol bx, 1
    mov ah, bh
    xor bh, bh
    mov al, BYTE PTR CS:[bx+MonoPair]
    stosb
    dec cx
    je convert_finish_row
convert_pixel_3:
    mov bh, ah
    xor bl, bl
    rol bx, 1
    rol bx, 1
    mov ah, bh
    xor bh, bh
    mov al, BYTE PTR CS:[bx+MonoPair]
    stosb
    dec cx
    je convert_finish_row
convert_pixel_4:
    mov bh, ah
    xor bl, bl
    rol bx, 1
    rol bx, 1
    mov ah, bh
    xor bh, bh
    mov al, BYTE PTR CS:[bx+MonoPair]
    stosb
    dec cx
    je convert_finish_row
    jmp SHORT convert_width_loop
convert_finish_row:
    dec WORD PTR [bp+10h]
    jne convert_width_setup
    pop ds
    pop di
    pop si
    pop bp
    retf
_ConvertMonoToTandy ENDP

; Invert COUNT bytes in place through a far pointer (hand-written assembly).
PUBLIC _invert
_invert PROC FAR
    push bp
    mov bp, sp
    push di
    mov cx, [bp+10]
    les di, [bp+6]
next:
    mov al, es:[di]
    not al
    stosb
    loop next
    pop di
    pop bp
    retf
_invert ENDP

PUBLIC _DoInt3
_DoInt3 PROC NEAR
    int 3
_DoInt3 ENDP
SIMTWO_MODULE ENDS
END
