; Four monochrome minimap converters. Index the shared pattern by row and pixel.
.186
_DATA SEGMENT WORD PUBLIC 'DATA'
    EXTRN _DMPat:BYTE
_DATA ENDS
DGROUP GROUP _DATA
_TEXT SEGMENT WORD PUBLIC 'CODE'
ASSUME CS:_TEXT, DS:DGROUP

; Convert each source byte into the paired high/low nibbles of four rows.
PUBLIC _WindowsMono_MakeTable4x4a
_WindowsMono_MakeTable4x4a PROC FAR
    push bp
    mov bp, sp
    pusha
    push ds
    push es
    mov bx, [bp+10h]
    and bx, 7
    add bx, OFFSET DGROUP:_DMPat
    lds si, [bp+6]
    les di, [bp+0Ah]
    mov cx, 40h
table4x4a_next:
    xor ah, ah
    lodsb
    shl ax, 3
    add bx, ax
    mov dl, ss:[bx]
    and dl, 0F0h
    mov es:[di], dl
    mov dl, ss:[bx+1]
    and dl, 0F0h
    mov es:[di+40h], dl
    mov dl, ss:[bx+2]
    and dl, 0F0h
    mov es:[di+80h], dl
    mov dl, ss:[bx+3]
    and dl, 0F0h
    mov es:[di+0C0h], dl
    sub bx, ax
    xor ah, ah
    lodsb
    shl ax, 3
    add bx, ax
    mov dl, ss:[bx]
    and dl, 0Fh
    or es:[di], dl
    mov dl, ss:[bx+1]
    and dl, 0Fh
    or es:[di+40h], dl
    mov dl, ss:[bx+2]
    and dl, 0Fh
    or es:[di+80h], dl
    mov dl, ss:[bx+3]
    and dl, 0Fh
    or es:[di+0C0h], dl
    sub bx, ax
    inc di
    loop table4x4a_next
    pop es
    pop ds
    popa
    pop bp
    retf
_WindowsMono_MakeTable4x4a ENDP

; Expand two bitmap source pixels through the high and low nibble lookup tables.
PUBLIC _WindowsMono_MakeTable4x4b
_WindowsMono_MakeTable4x4b PROC FAR
    push bp
    mov bp, sp
    pusha
    push ds
    push es
    mov bx, [bp+10h]
    and bx, 7
    add bx, OFFSET DGROUP:_DMPat
    lds si, [bp+6]
    les di, [bp+0Ah]
    mov cx, 20h
mono_table4_next:
    xor ah, ah
    lodsb
    shl ax, 3
    add bx, ax
    mov dl, ss:[bx]
    and dl, 0F0h
    mov es:[di], dl
    mov dl, ss:[bx+1]
    and dl, 0F0h
    mov es:[di+20h], dl
    mov dl, ss:[bx+2]
    and dl, 0F0h
    mov es:[di+40h], dl
    mov dl, ss:[bx+3]
    and dl, 0F0h
    mov es:[di+60h], dl
    sub bx, ax
    xor ah, ah
    lodsb
    shl ax, 3
    add bx, ax
    mov dl, ss:[bx]
    and dl, 0Fh
    or es:[di], dl
    mov dl, ss:[bx+1]
    and dl, 0Fh
    or es:[di+20h], dl
    mov dl, ss:[bx+2]
    and dl, 0Fh
    or es:[di+40h], dl
    mov dl, ss:[bx+3]
    and dl, 0Fh
    or es:[di+60h], dl
    sub bx, ax
    inc di
    loop mono_table4_next
    pop es
    pop ds
    popa
    pop bp
    retf
_WindowsMono_MakeTable4x4b ENDP

; Split four two-bit planes from each packed source byte into adjacent rows.
PUBLIC _WindowsMono_MakeTable2x2a
_WindowsMono_MakeTable2x2a PROC FAR
    push bp
    mov bp, sp
    pusha
    push ds
    push es
    mov bx, [bp+10h]
    and bx, 7
    add bx, OFFSET DGROUP:_DMPat
    lds si, [bp+6]
    les di, [bp+0Ah]
    mov cx, 20h
table2x2a_next:
    xor ah, ah
    lodsb
    shl ax, 3
    add bx, ax
    mov dl, ss:[bx]
    and dl, 0C0h
    mov es:[di], dl
    mov dl, ss:[bx+1]
    and dl, 0C0h
    mov es:[di+20h], dl
    sub bx, ax
    xor ah, ah
    lodsb
    shl ax, 3
    add bx, ax
    mov dl, ss:[bx]
    and dl, 30h
    or es:[di], dl
    mov dl, ss:[bx+1]
    and dl, 30h
    or es:[di+20h], dl
    sub bx, ax
    xor ah, ah
    lodsb
    shl ax, 3
    add bx, ax
    mov dl, ss:[bx]
    and dl, 0Ch
    or es:[di], dl
    mov dl, ss:[bx+1]
    and dl, 0Ch
    or es:[di+20h], dl
    sub bx, ax
    xor ah, ah
    lodsb
    shl ax, 3
    add bx, ax
    mov dl, ss:[bx]
    and dl, 3
    or es:[di], dl
    mov dl, ss:[bx+1]
    and dl, 3
    or es:[di+20h], dl
    sub bx, ax
    inc di
    loop table2x2a_next
    pop es
    pop ds
    popa
    pop bp
    retf
_WindowsMono_MakeTable2x2a ENDP

; Split four two-bit planes from each packed source byte into adjacent rows.
PUBLIC _WindowsMono_MakeTable2x2b
_WindowsMono_MakeTable2x2b PROC FAR
    push bp
    mov bp, sp
    pusha
    push ds
    push es
    mov bx, [bp+10h]
    and bx, 7
    add bx, OFFSET DGROUP:_DMPat
    lds si, [bp+6]
    les di, [bp+0Ah]
    mov cx, 10h
table2x2b_next:
    xor ah, ah
    lodsb
    shl ax, 3
    add bx, ax
    mov dl, ss:[bx]
    and dl, 0C0h
    mov es:[di], dl
    mov dl, ss:[bx+1]
    and dl, 0C0h
    mov es:[di+10h], dl
    sub bx, ax
    xor ah, ah
    lodsb
    shl ax, 3
    add bx, ax
    mov dl, ss:[bx]
    and dl, 30h
    or es:[di], dl
    mov dl, ss:[bx+1]
    and dl, 30h
    or es:[di+10h], dl
    sub bx, ax
    xor ah, ah
    lodsb
    shl ax, 3
    add bx, ax
    mov dl, ss:[bx]
    and dl, 0Ch
    or es:[di], dl
    mov dl, ss:[bx+1]
    and dl, 0Ch
    or es:[di+10h], dl
    sub bx, ax
    xor ah, ah
    lodsb
    shl ax, 3
    add bx, ax
    mov dl, ss:[bx]
    and dl, 3
    or es:[di], dl
    mov dl, ss:[bx+1]
    and dl, 3
    or es:[di+10h], dl
    sub bx, ax
    inc di
    loop table2x2b_next
    pop es
    pop ds
    popa
    pop bp
    retf
_WindowsMono_MakeTable2x2b ENDP
_TEXT ENDS
END
