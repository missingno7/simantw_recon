; Scroll colour and monochrome views, including multi-row updates.
.186
EXTRN __AHINCR:ABS
MAP_TEXT SEGMENT WORD PUBLIC 'CODE'
ASSUME CS:MAP_TEXT

PUBLIC _EditScrollRightColor
_EditScrollRightColor PROC FAR
    push bp
    mov bp, sp
    pusha
    push ds
    push es
    cld
    mov ax, WORD PTR [bp + 12h]
    mul WORD PTR [bp + 16h]
    mov bx, ax
    mov ax, WORD PTR [bp + 14h]
    mul WORD PTR [bp + 18h]
    shl ax, 2
    add ax, 1Fh
    shr ax, 5
    shl ax, 2
    shr ax, 1
    mul bx
    mov cx, ax
    mov ax, WORD PTR [bp + 18h]
    shr ax, 1
    shr ax, 1
    sub cx, ax
    shl ax, 1
    mov bx, ds
    les di, [bp + 6]
    lds si, [bp + 6]
    add si, ax
    cmp dx, 0
    jne L_0049
    test cx, 8000h
    jne L_004E
    jmp SHORT L_0073
L_0049:
    shl dx, 1
    inc dx
    jmp SHORT L_004F
L_004E:
    inc dx
L_004F:
    lodsw
    stosw
    cmp si, 0
    jne L_005D
    mov ax, ds
    add ax, OFFSET __AHINCR
    mov ds, ax
L_005D:
    cmp di, 0
    jne L_0069
    mov ax, es
    add ax, OFFSET __AHINCR
    mov es, ax
L_0069:
    loop L_004F
    mov cx, 8000h
    dec dx
    jne L_004F
    jmp SHORT L_0075
L_0073:
    rep movsw
L_0075:
    mov ds, bx
    mov ax, WORD PTR [bp + 14h]
    mul WORD PTR [bp + 12h]
    dec ax
    mov cx, ax
    mov dx, ax
    les di, [bp + 0Ah]
    lds si, [bp + 0Ah]
    inc si
    rep movsb
    mov ds, bx
    mov cx, dx
    les di, [bp + 0Eh]
    lds si, [bp + 0Eh]
    inc si
    inc si
    rep movsw
    mov ds, bx
    mov bx, WORD PTR [bp + 14h]
    mov dx, bx
    shl dx, 1
    mov cx, WORD PTR [bp + 12h]
    mov ax, 0FFFFh
    les di, [bp + 0Ah]
    add di, bx
    dec di
    lds si, [bp + 0Eh]
    add si, dx
    dec si
    dec si
L_00B5:
    mov es:[di], al
    mov WORD PTR [si], ax
    add di, bx
    add si, dx
    loop L_00B5
    pop es
    pop ds
    popa
    pop bp
    retf
_EditScrollRightColor ENDP

PUBLIC _EditScrollLeftColor
_EditScrollLeftColor PROC FAR
    push bp
    mov bp, sp
    pusha
    push ds
    push es
    std
    mov ax, WORD PTR [bp + 12h]
    mul WORD PTR [bp + 16h]
    mov bx, ax
    mov ax, WORD PTR [bp + 14h]
    mul WORD PTR [bp + 18h]
    shl ax, 2
    add ax, 1Fh
    shr ax, 5
    shl ax, 2
    mul bx
    mov bx, ax
    sub bx, 2
    jae L_002B
    dec dx
L_002B:
    les di, [bp + 6]
    add di, bx
    jae L_0039
    mov ax, es
    add ax, OFFSET __AHINCR
    mov es, ax
L_0039:
    cmp dx, 0
    je L_0049
    mov ax, es
    mov cx, dx
L_0042:
    add ax, OFFSET __AHINCR
    loop L_0042
    mov es, ax
L_0049:
    mov ax, WORD PTR [bp + 18h]
    shr ax, 1
    sub bx, ax
    jae L_0053
    dec dx
L_0053:
    push ds
    lds si, [bp + 6]
    add si, bx
    jae L_0062
    mov ax, ds
    add ax, OFFSET __AHINCR
    mov ds, ax
L_0062:
    cmp dx, 0
    je L_0072
    mov ax, ds
    mov cx, dx
L_006B:
    add ax, OFFSET __AHINCR
    loop L_006B
    mov ds, ax
L_0072:
    shr bx, 1
    mov cx, bx
    cmp dx, 0
    je L_00A0
    inc dx
L_007C:
    lodsw
    stosw
    cmp si, -2
    jne L_008A
    mov ax, ds
    sub ax, OFFSET __AHINCR
    mov ds, ax
L_008A:
    cmp di, -2
    jne L_0096
    mov ax, es
    sub ax, OFFSET __AHINCR
    mov es, ax
L_0096:
    loop L_007C
    mov cx, 8000h
    dec dx
    jne L_007C
    jmp SHORT L_00A2
L_00A0:
    rep movsw
L_00A2:
    pop ds
    push ds
    mov ax, WORD PTR [bp + 14h]
    mul WORD PTR [bp + 12h]
    dec ax
    mov dx, ax
    les di, [bp + 0Ah]
    add di, ax
    dec ax
    lds si, [bp + 0Ah]
    add si, ax
    mov cx, ax
    rep movsb
    pop ds
    push ds
    mov cx, dx
    dec cx
    shl dx, 1
    les di, [bp + 0Eh]
    add di, dx
    dec dx
    dec dx
    lds si, [bp + 0Eh]
    add si, dx
    rep movsw
    pop ds
    mov bx, WORD PTR [bp + 14h]
    mov dx, bx
    shl dx, 1
    mov cx, WORD PTR [bp + 12h]
    mov ax, 0FFFFh
    les di, [bp + 0Ah]
    lds si, [bp + 0Eh]
L_00E5:
    mov es:[di], al
    mov WORD PTR [si], ax
    add di, bx
    add si, dx
    loop L_00E5
    pop es
    pop ds
    popa
    pop bp
    retf
_EditScrollLeftColor ENDP

PUBLIC _EditScrollDownColor
_EditScrollDownColor PROC FAR
    push bp
    mov bp, sp
    pusha
    push ds
    push es
    std
    mov ax, WORD PTR [bp + 12h]
    mul WORD PTR [bp + 16h]
    mov bx, ax
    mov ax, WORD PTR [bp + 14h]
    mul WORD PTR [bp + 18h]
    shl ax, 2
    add ax, 1Fh
    shr ax, 5
    shl ax, 2
    mov cx, ax
    mul WORD PTR [bp + 16h]
    push ax
    mov ax, cx
    mul bx
    mov bx, ax
    sub bx, 2
    jae L_0033
    dec dx
L_0033:
    les di, [bp + 6]
    add di, bx
    jae L_0041
    mov ax, es
    add ax, OFFSET __AHINCR
    mov es, ax
L_0041:
    cmp dx, 0
    je L_0051
    mov ax, es
    mov cx, dx
L_004A:
    add ax, OFFSET __AHINCR
    loop L_004A
    mov es, ax
L_0051:
    pop ax
    sub bx, ax
    jae L_0057
    dec dx
L_0057:
    push ds
    lds si, [bp + 6]
    add si, bx
    jae L_0066
    mov ax, ds
    add ax, OFFSET __AHINCR
    mov ds, ax
L_0066:
    cmp dx, 0
    je L_0076
    mov ax, ds
    mov cx, dx
L_006F:
    add ax, OFFSET __AHINCR
    loop L_006F
    mov ds, ax
L_0076:
    shr bx, 1
    mov cx, bx
    cmp dx, 0
    jne L_0087
    mov ax, es
    mov bx, ds
    cmp ax, bx
    je L_00AC
L_0087:
    inc dx
L_0088:
    lodsw
    stosw
    cmp si, -2
    jne L_0096
    mov ax, ds
    sub ax, OFFSET __AHINCR
    mov ds, ax
L_0096:
    cmp di, -2
    jne L_00A2
    mov ax, es
    sub ax, OFFSET __AHINCR
    mov es, ax
L_00A2:
    loop L_0088
    mov cx, 8000h
    dec dx
    jne L_0088
    jmp SHORT L_00AE
L_00AC:
    rep movsw
L_00AE:
    cld
    pop ds
    push ds
    mov ax, WORD PTR [bp + 12h]
    dec ax
    mul WORD PTR [bp + 14h]
    mov cx, ax
    mov dx, WORD PTR [bp + 14h]
    les di, [bp + 0Ah]
    lds si, [bp + 0Ah]
    add si, dx
    rep movsb
    pop ds
    push ds
    mov cx, ax
    les di, [bp + 0Eh]
    lds si, [bp + 0Eh]
    add si, dx
    add si, dx
    rep movsw
    pop ds
    mov bx, ax
    mov ax, 0FFFFh
    les di, [bp + 0Ah]
    add di, bx
    mov cx, dx
    rep stosb
    les di, [bp + 0Eh]
    add di, bx
    add di, bx
    mov cx, dx
    rep stosw
    pop es
    pop ds
    popa
    pop bp
    retf
_EditScrollDownColor ENDP

PUBLIC _EditScrollUpColor
_EditScrollUpColor PROC FAR
    push bp
    mov bp, sp
    pusha
    push ds
    push es
    cld
    mov ax, WORD PTR [bp + 12h]
    dec ax
    mul WORD PTR [bp + 16h]
    mov bx, ax
    mov ax, WORD PTR [bp + 14h]
    mul WORD PTR [bp + 18h]
    shl ax, 2
    add ax, 1Fh
    shr ax, 5
    shl ax, 2
    mov cx, ax
    mul bx
    mov bx, dx
    xchg cx, ax
    mul WORD PTR [bp + 16h]
    mov dx, bx
    shr cx, 1
    mov bx, ds
    les di, [bp + 6]
    lds si, [bp + 6]
    add si, ax
    cmp dx, 0
    jne L_0049
    mov dx, cx
    shl dx, 1
    add ax, dx
    jae L_006E
    xor dx, dx
L_0049:
    inc dx
L_004A:
    lodsw
    stosw
    cmp si, 0
    jne L_0058
    mov ax, ds
    add ax, OFFSET __AHINCR
    mov ds, ax
L_0058:
    cmp di, 0
    jne L_0064
    mov ax, es
    add ax, OFFSET __AHINCR
    mov es, ax
L_0064:
    loop L_004A
    mov cx, 8000h
    dec dx
    jne L_004A
    jmp SHORT L_0070
L_006E:
    rep movsw
L_0070:
    std
    mov ds, bx
    mov ax, WORD PTR [bp + 12h]
    dec ax
    mul WORD PTR [bp + 14h]
    mov cx, ax
    les di, [bp + 0Ah]
    add di, cx
    add di, WORD PTR [bp + 14h]
    dec di
    lds si, [bp + 0Ah]
    add si, cx
    dec si
    rep movsb
    mov ds, bx
    mov cx, ax
    les di, [bp + 0Eh]
    add di, cx
    add di, WORD PTR [bp + 14h]
    dec di
    add di, cx
    add di, WORD PTR [bp + 14h]
    dec di
    lds si, [bp + 0Eh]
    add si, cx
    dec si
    add si, cx
    dec si
    rep movsw
    cld
    mov ds, bx
    mov cx, WORD PTR [bp + 14h]
    mov ax, 0FFFFh
    les di, [bp + 0Ah]
    rep stosb
    mov cx, WORD PTR [bp + 14h]
    les di, [bp + 0Eh]
    rep stosw
    pop es
    pop ds
    popa
    pop bp
    retf
_EditScrollUpColor ENDP

; Move each row rightward and fill the new leftmost word of each row.
PUBLIC _EditScrollRightAsm
_EditScrollRightAsm PROC FAR
    push bp
    mov bp, sp
    pusha
    push ds
    push es
    cld
    mov bx, ds
    mov ax, [bp+10h]
    mul WORD PTR [bp+0Eh]
    dec ax
    mov cx, ax
    mov dx, ax
    les di, [bp+6]
    lds si, [bp+6]
    inc si
    rep movsb
    mov ds, bx
    mov cx, dx
    les di, [bp+0Ah]
    lds si, [bp+0Ah]
    inc si
    inc si
    rep movsw
    mov ds, bx
    mov bx, [bp+10h]
    mov cx, [bp+0Eh]
    mov ax, 0FFFFh
    les di, [bp+6]
    add di, bx
    dec di
    dec di
edit_right_fill:
    mov WORD PTR es:[di], ax
    add di, bx
    loop edit_right_fill
    pop es
    pop ds
    popa
    pop bp
    retf
_EditScrollRightAsm ENDP

; Move each row's contents leftward and fill the new right edge with FFFFh.
PUBLIC _EditScrollLeftAsm
_EditScrollLeftAsm PROC FAR
    push bp
    mov bp, sp
    pusha
    push ds
    push es
    std
    push ds
    mov ax, [bp+10h]
    mul WORD PTR [bp+0Eh]
    dec ax
    mov dx, ax
    les di, [bp+6]
    add di, ax
    dec ax
    lds si, [bp+6]
    add si, ax
    mov cx, ax
    rep movsb
    pop ds
    push ds
    mov cx, dx
    dec cx
    shl dx, 1
    les di, [bp+0Ah]
    add di, dx
    dec dx
    dec dx
    lds si, [bp+0Ah]
    add si, dx
    rep movsw
    pop ds
    mov bx, [bp+10h]
    shl bx, 1
    mov cx, [bp+0Eh]
    mov ax, 0FFFFh
    les di, [bp+0Ah]
edit_left_fill:
    mov WORD PTR es:[di], ax
    add di, bx
    loop edit_left_fill
    pop es
    pop ds
    popa
    pop bp
    retf
_EditScrollLeftAsm ENDP

; Copy the rows upward and clear the newly opened bottom rows.
PUBLIC _EditScrollDownAsm
_EditScrollDownAsm PROC FAR
    push bp
    mov bp, sp
    pusha
    push ds
    push es
    cld
    push ds
    mov ax, [bp+0Eh]
    dec ax
    mul WORD PTR [bp+10h]
    mov cx, ax
    mov dx, [bp+10h]
    les di, [bp+6]
    lds si, [bp+6]
    add si, dx
    rep movsb
    pop ds
    push ds
    mov cx, ax
    les di, [bp+0Ah]
    lds si, [bp+0Ah]
    add si, dx
    add si, dx
    rep movsw
    pop ds
    les di, [bp+0Ah]
    add di, ax
    add di, ax
    mov ax, 0FFFFh
    shl dx, 1
    sub di, dx
    mov cx, dx
    rep stosw
    pop es
    pop ds
    popa
    pop bp
    retf
_EditScrollDownAsm ENDP

; Move the byte and word portions toward the top, then clear the exposed row.
PUBLIC _EditScrollUpAsm
_EditScrollUpAsm PROC FAR
    push bp
    mov bp, sp
    pusha
    push ds
    push es
    std
    mov bx, ds
    mov ax, [bp+0Eh]
    dec ax
    mul WORD PTR [bp+10h]
    mov cx, ax
    les di, [bp+6]
    add di, cx
    add di, [bp+10h]
    dec di
    lds si, [bp+6]
    add si, cx
    dec si
    rep movsb
    mov ds, bx
    mov cx, ax
    les di, [bp+0Ah]
    add di, cx
    add di, [bp+10h]
    dec di
    add di, cx
    add di, [bp+10h]
    dec di
    lds si, [bp+0Ah]
    add si, cx
    dec si
    add si, cx
    dec si
    rep movsw
    cld
    mov ds, bx
    mov cx, [bp+10h]
    mov ax, 0FFFFh
    mov cx, [bp+10h]
    les di, [bp+0Ah]
    rep stosw
    pop es
    pop ds
    popa
    pop bp
    retf
_EditScrollUpAsm ENDP

; Move overlapping text rows up and fill the exposed area with 0FFFFh words.
PUBLIC _EditMultipleScrollUpAsm
_EditMultipleScrollUpAsm PROC FAR
    push bp
    mov bp, sp
    pusha
    push ds
    push es
    std
    mov bx, ds
    mov ax, WORD PTR [bp+0Eh]
    mul WORD PTR [bp+10h]
    dec ax
    les di, [bp + 6]
    add di, ax
    mov ax, WORD PTR [bp+0Eh]
    sub ax, WORD PTR [bp+14h]
    mul WORD PTR [bp+10h]
    test WORD PTR [bp+16h], 1
    je SHORT L002A
    add ax, WORD PTR [bp+12h]
    jmp SHORT L002D
L002A:
    sub ax, WORD PTR [bp+12h]
L002D:
    mov cx, ax
    mov dx, ax
    lds si, [bp + 6]
    add si, cx
    dec si
    rep movsb
    mov ds, bx
    mov ax, WORD PTR [bp+0Eh]
    mul WORD PTR [bp+10h]
    dec ax
    shl ax, 1
    les di, [bp+0Ah]
    add di, ax
    lds si, [bp+0Ah]
    add si, dx
    dec si
    add si, dx
    dec si
    mov ds, bx
    cmp WORD PTR [bp+14h], 0
    jmp SHORT L0089
    mov cx, ax
    les di, [bp + 6]
    mov ax, WORD PTR [bp+0Eh]
    mul WORD PTR [bp+10h]
    shl ax, 1
    dec ax
    dec ax
    add di, ax
    lds si, [bp + 6]
    add si, cx
    dec si
    add si, cx
    dec si
    rep movsw
    cld
    mov ds, bx
    mov ax, WORD PTR [bp+10h]
    mul WORD PTR [bp+14h]
    mov cx, ax
    les di, [bp+0Ah]
    mov ax, 0FFFFh
    rep stosw
L0089:
    cmp WORD PTR [bp+12h], 0
    je SHORT L00E2
    test WORD PTR [bp+16h], 1
    je SHORT L00C4
    mov dx, WORD PTR [bp+10h]
    shl dx, 1
    mov cx, WORD PTR [bp+0Eh]
    les di, [bp+0Ah]
    add di, WORD PTR [bp+10h]
    add di, WORD PTR [bp+10h]
    sub di, WORD PTR [bp+12h]
    sub di, WORD PTR [bp+12h]
    dec di
    dec di
    mov ax, 0FFFFh
L00B2:
    mov bx, WORD PTR [bp+12h]
    shl bx, 1
L00B7:
    mov WORD PTR es:[bx + di], ax
    dec bx
    dec bx
    jne SHORT L00B7
    add di, dx
    loop SHORT L00B2
    jmp SHORT L00E2
L00C4:
    mov dx, WORD PTR [bp+10h]
    shl dx, 1
    mov cx, WORD PTR [bp+0Eh]
    mov ax, 0FFFFh
    les di, [bp+0Ah]
L00D2:
    mov bx, WORD PTR [bp+12h]
    shl bx, 1
L00D7:
    mov WORD PTR es:[bx + di], ax
    dec bx
    dec bx
    jne SHORT L00D7
    add di, dx
    loop SHORT L00D2
L00E2:
    pop es
    pop ds
    popa
    pop bp
    retf
_EditMultipleScrollUpAsm ENDP

; Move overlapping text rows down and fill the exposed area with 0FFFFh words.
PUBLIC _EditMultipleScrollDownAsm
_EditMultipleScrollDownAsm PROC FAR
    push bp
    mov bp, sp
    pusha
    push ds
    push es
    cld
    mov bx, ds
    les di, [bp + 6]
    mov ax, WORD PTR [bp+0Eh]
    mul WORD PTR [bp+10h]
    mov ax, WORD PTR [bp+0Eh]
    sub ax, WORD PTR [bp+14h]
    mul WORD PTR [bp+10h]
    test WORD PTR [bp+16h], 1
    je SHORT L0027
    add ax, WORD PTR [bp+12h]
    jmp SHORT L002A
L0027:
    sub ax, WORD PTR [bp+12h]
L002A:
    mov cx, ax
    mov dx, ax
    lds si, [bp + 6]
    add si, cx
    dec si
    rep movsb
    mov ds, bx
    mov ax, WORD PTR [bp+0Eh]
    mul WORD PTR [bp+10h]
    dec ax
    shl ax, 1
    les di, [bp+0Ah]
    add di, ax
    lds si, [bp+0Ah]
    add si, dx
    dec si
    add si, dx
    dec si
    mov ds, bx
    cmp WORD PTR [bp+14h], 0
    jmp SHORT L0086
    mov cx, ax
    les di, [bp + 6]
    mov ax, WORD PTR [bp+0Eh]
    mul WORD PTR [bp+10h]
    shl ax, 1
    dec ax
    dec ax
    add di, ax
    lds si, [bp + 6]
    add si, cx
    dec si
    add si, cx
    dec si
    rep movsw
    cld
    mov ds, bx
    mov ax, WORD PTR [bp+10h]
    mul WORD PTR [bp+14h]
    mov cx, ax
    les di, [bp+0Ah]
    mov ax, 0FFFFh
    rep stosw
L0086:
    cmp WORD PTR [bp+12h], 0
    je SHORT L00DF
    test WORD PTR [bp+16h], 1
    je SHORT L00C1
    mov dx, WORD PTR [bp+10h]
    shl dx, 1
    mov cx, WORD PTR [bp+0Eh]
    les di, [bp+0Ah]
    add di, WORD PTR [bp+10h]
    add di, WORD PTR [bp+10h]
    sub di, WORD PTR [bp+12h]
    sub di, WORD PTR [bp+12h]
    dec di
    dec di
    mov ax, 0FFFFh
L00AF:
    mov bx, WORD PTR [bp+12h]
    shl bx, 1
L00B4:
    mov WORD PTR es:[bx + di], ax
    dec bx
    dec bx
    jne SHORT L00B4
    add di, dx
    loop SHORT L00AF
    jmp SHORT L00DF
L00C1:
    mov dx, WORD PTR [bp+10h]
    shl dx, 1
    mov cx, WORD PTR [bp+0Eh]
    mov ax, 0FFFFh
    les di, [bp+0Ah]
L00CF:
    mov bx, WORD PTR [bp+12h]
    shl bx, 1
L00D4:
    mov WORD PTR es:[bx + di], ax
    dec bx
    dec bx
    jne SHORT L00D4
    add di, dx
    loop SHORT L00CF
L00DF:
    pop es
    pop ds
    popa
    pop bp
    retf
_EditMultipleScrollDownAsm ENDP
MAP_TEXT ENDS
END
