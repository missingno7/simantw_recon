; Balloon copying, Tandy mask conversion and exchange, in DOS balloon_masks order.
.186
EXTRN _bHelp:BYTE
_DATA SEGMENT WORD PUBLIC 'DATA'
CopyCharGlyphStride DW 0
; Unused word after row bytes, also present in DOS balloon_masks.
    DW 0
TandyRowStride DB 0
TandyPixelStride DB 0
TandyRowCount DB 0
_DATA ENDS
DGROUP GROUP _DATA
PLOT_TEXT SEGMENT WORD PUBLIC 'CODE'
ASSUME CS:PLOT_TEXT, DS:DGROUP
PUBLIC _CopyChar, _CopyCharRep, _MoveTextToBalloon
_CopyChar PROC FAR
    push bp
    mov bp, sp
    pusha
    push ds
    push es
    mov ax, SEG _bHelp
    mov ds, ax
    les di, [bp+0Eh]
    mov ax, es:[di]
    add di, 2
    shr ax, 3
    mov WORD PTR DS:[CopyCharGlyphStride], ax
    add di, 2
    mov ax, [bp+0Ah]
    add di, ax
    mov ax, [bp+0Ch]
    mov dx, WORD PTR DS:[CopyCharGlyphStride]
    shl ax, 1
    mul dl
    add di, ax
    mov dx, WORD PTR DS:[CopyCharGlyphStride]
    sub dx, 1
    lds si, [bp+6]
    mov bx, 10h
    cld
copy_char_row:
    movsb
    add di, dx
    dec bx
    jne copy_char_row
    pop es
    pop ds
    popa
    pop bp
    retf
_CopyChar ENDP

_CopyCharRep PROC FAR
    push bp
    mov bp, sp
    pusha
    push ds
    push es
    mov ax, SEG _bHelp
    mov ds, ax
    les di, [bp+0Eh]
    mov ax, es:[di]
    add di, 2
    shr ax, 3
    mov WORD PTR DS:[CopyCharGlyphStride], ax
    add di, 2
    mov ax, [bp+0Ah]
    add di, ax
    mov ax, [bp+0Ch]
    mov dx, WORD PTR DS:[CopyCharGlyphStride]
    shl ax, 1
    mul dl
    add di, ax
    mov dx, WORD PTR DS:[CopyCharGlyphStride]
    mov cx, [bp+12h]
    sub dx, cx
    lds si, [bp+6]
    mov bx, 10h
    cld
copy_char_rep_row:
    push cx
    lodsb
    rep stosb
    pop cx
    add di, dx
    dec bx
    jne copy_char_rep_row
    pop es
    pop ds
    popa
    pop bp
    retf
_CopyCharRep ENDP

_MoveTextToBalloon PROC FAR
    push bp
    mov bp, sp
    pusha
    push ds
    push es
    mov ax, SEG _bHelp
    mov ds, ax
    les di, [bp+0Ah]
    mov ax, es:[di]
    add di, 2
    shr ax, 3
    mov WORD PTR DS:[CopyCharGlyphStride], ax
    add di, 2
    mov ax, [bp+0Eh]
    add di, ax
    mov ax, [bp+10h]
    mov dx, WORD PTR DS:[CopyCharGlyphStride]
    shl ax, 1
    mul dl
    add di, ax
    mov dx, WORD PTR DS:[CopyCharGlyphStride]
    lds si, [bp+6]
    mov cx, [si]
    add cx, 7
    shr cx, 3
    add si, 2
    mov bx, [si]
    add si, 2
    shl dx, 1
    sub dx, cx
    lds si, [si]
    cld
move_balloon_row:
    push cx
move_balloon_byte:
    lodsb
    xor al, 0FFh
    stosb
    loop move_balloon_byte
    pop cx
    add di, dx
    dec bx
    jne move_balloon_row
    pop es
    pop ds
    popa
    pop bp
    retf
_MoveTextToBalloon ENDP

PUBLIC _MaskMono2Tandy
_MaskMono2Tandy PROC FAR
    push bp
    mov bp, sp
    pusha
    push ds
    push es
    les di, [bp+0Ah]
    mov ax, es:[di]
    add ax, 7
    shr ax, 3
    mov ds:[TandyPixelStride], al
    mov ax, es:[di]
    shl ax, 2
    add ax, 1Fh
    shr ax, 5
    shl ax, 2
    mov ds:[TandyRowStride], al
    add di, 2
    mov ax, es:[di]
    mov ds:[TandyRowCount], al
    add di, 2
    mov bl, ds:[TandyRowStride]
    mul bl
    mov cx, ax
    mov ax, 0
    rep stosb
    mov bl, ds:[TandyPixelStride]
    xor bh, bh
    mov cl, 7
    mov dh, ds:[TandyRowCount]
    mov ch, ds:[TandyPixelStride]
    mov al, ds:[TandyRowStride]
    xor ah, ah
    sub di, ax
    dec di
    mov ah, ds:[TandyPixelStride]
    shl ah, 2
    add ah, ds:[TandyRowStride]
    lds si, [bp+6]
    add si, 4
mask_tandy_pixel:
    mov al, [si]
    shr al, cl
    and al, 1
    mov dl, [bx+si]
    shr dl, cl
    and dl, 1
    je mask_tandy_zero
    sub al, 1
    xor al, 0Fh
    and al, 0Fh
    jmp mask_tandy_merge
mask_tandy_zero:
    mov al, 0Dh
mask_tandy_merge:
    test cl, 1
    je mask_tandy_or
    shl al, 4
mask_tandy_store:
    inc di
mask_tandy_or:
    or es:[di], al
    dec cl
    jge mask_tandy_pixel
    mov cl, 7
    inc si
    dec ch
    jne mask_tandy_pixel
    add si, bx
    mov al, ah
    xor ah, ah
    sub di, ax
    mov ah, al
    mov ch, bl
    dec dh
    jne mask_tandy_pixel
    pop es
    pop ds
    popa
    pop bp
    retf
_MaskMono2Tandy ENDP

PUBLIC _exchange
_exchange PROC FAR
    push bp
    mov bp, sp
    pusha
    push ds
    push es
    mov cx, [bp+0Eh]
    les di, [bp+6]
    lds si, [bp+0Ah]
exchange_next:
    lodsb
    mov ah, es:[di]
    stosb
    mov [si-1], ah
    loop exchange_next
    pop es
    pop ds
    popa
    pop bp
    retf
_exchange ENDP
PLOT_TEXT ENDS
END
