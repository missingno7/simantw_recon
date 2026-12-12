; Shared map rendering module: the two routines share an overlaid seven-byte DGROUP block.
.186
_DATA SEGMENT WORD PUBLIC 'DATA'
; Local map tables grouped here for reconstruction. Historical OBJ
; boundary is uncertain. Both routines anchor the seven state bytes
; after the tables. The selector order recurs in MapToolsMenu.
MapSubMenus DW -1, 0C00h, 0F00h, 1000h, 1100h, 0D00h, 0E00h, -1
; Packed pixels, four nibbles per word.
MapSolid0 LABEL WORD
    DW 00000h, 01111h, 02222h, 03333h, 04444h, 05555h, 06666h, 07777h
    DW 08888h, 09999h, 0AAAAh, 0BBBBh, 0CCCCh, 0DDDDh, 0EEEEh, 0FFFFh
MapPattern0 LABEL WORD
    DW 03333h, 03333h, 033B3h, 0B3B3h, 0BBB3h, 0BBBBh, 0BB9Bh, 09B9Bh
    DW 0999Bh, 09999h, 09999h, 09999h, 09999h, 09999h, 09999h, 0DDDDh
MapSolid1 LABEL WORD
    DW 00000h, 01111h, 02222h, 03333h, 04444h, 05555h, 06666h, 07777h
    DW 08888h, 09999h, 0AAAAh, 0BBBBh, 0CCCCh, 0DDDDh, 0EEEEh, 0FFFFh
MapPattern1 LABEL WORD
    DW 0333Bh, 0B333h, 0B333h, 03B3Bh, 0B3BBh, 0BB3Bh, 09BBBh, 0B9B9h
    DW 09B99h, 0999Bh, 09999h, 09999h, 09999h, 09999h, 09999h, 0DDDDh
MapSolid2 LABEL WORD
    DW 00000h, 01111h, 02222h, 03333h, 04444h, 05555h, 06666h, 07777h
    DW 08888h, 09999h, 0AAAAh, 0BBBBh, 0CCCCh, 0DDDDh, 0EEEEh, 0FFFFh
MapPattern2 LABEL WORD
    DW 03333h, 03333h, 033B3h, 0B3B3h, 0BBB3h, 0BBBBh, 0BB9Bh, 09B9Bh
    DW 0999Bh, 09999h, 09999h, 09999h, 09999h, 09999h, 09999h, 0DDDDh
MapSolid3 LABEL WORD
    DW 00000h, 01111h, 02222h, 03333h, 04444h, 05555h, 06666h, 07777h
    DW 08888h, 09999h, 0AAAAh, 0BBBBh, 0CCCCh, 0DDDDh, 0EEEEh, 0FFFFh
MapPattern3 LABEL WORD
    DW 0B333h, 033B3h, 0B333h, 03B3Bh, 0B3BBh, 03BBBh, 09BBBh, 0B9B9h
    DW 09B99h, 09B99h, 09999h, 09999h, 09999h, 09999h, 09999h, 0DDDDh
MapHighNibble DB 0,10h,20h,30h,40h,50h,60h,70h,80h,90h,0A0h,0B0h,0C0h,0D0h,0E0h,0F0h
MapLowNibble DB 0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15

OverMapTileBase DW 0
OverMapFillBase LABEL WORD
NestMapBitmapBase LABEL WORD
DW 0
NestMapSpecialTile DB 0
NestMapMarkedTile DB 0
NestMapOrdinaryTile DB 0
_DATA ENDS
DGROUP GROUP _DATA
_TEXT SEGMENT WORD PUBLIC 'CODE'
ASSUME CS:_TEXT, DS:DGROUP
PUBLIC _GenOverMap, _GenNestMap
_GenOverMap PROC FAR
    push bp
    mov bp, sp
    pusha
    push ds
    push es
    les di, [bp+6]
    mov cx, [bp+0Ah]
    mov dx, [bp+0Ch]
    mov ax, [bp+0Eh]
    mov WORD PTR DS:[OverMapTileBase], ax
    mov ax, [bp+10h]
    mov WORD PTR DS:[OverMapFillBase], ax
    mov ax, [bp+12h]
    mov bp, ax
    cld
    mov bh, 40h
over_map_column:
    mov bl, 80h
over_map_cell:
    mov si, cx
    lodsb
    cmp al, 0
    je over_map_fill
    mov si, WORD PTR DS:[OverMapTileBase]
    xor ah, ah
    shr ax, 3
    add si, ax
    lodsb
    stosb
    jmp SHORT over_map_step
over_map_fill:
    cmp bp, 0
    jne over_map_skip
    mov si, dx
    lodsb
    xor ah, ah
    mov si, WORD PTR DS:[OverMapFillBase]
    add si, ax
    lodsb
    stosb
    jmp SHORT over_map_step
over_map_skip:
    inc di
over_map_step:
    add cx, 40h
    add dx, 40h
    dec bl
    jne over_map_cell
    sub cx, 1FFFh
    sub dx, 1FFFh
    dec bh
    jne over_map_column
    pop es
    pop ds
    popa
    pop bp
    retf
_GenOverMap ENDP

_GenNestMap PROC FAR
    push bp
    mov bp, sp
    pusha
    push ds
    push es
    les di, [bp+6]
    mov cx, [bp+0Ah]
    mov dx, [bp+0Ch]
    mov ax, [bp+0Eh]
    mov WORD PTR DS:[NestMapBitmapBase], ax
    mov al, [bp+10h]
    mov DS:[NestMapSpecialTile], al
    mov al, [bp+12h]
    mov DS:[NestMapMarkedTile], al
    mov al, [bp+14h]
    mov DS:[NestMapOrdinaryTile], al
    mov ax, [bp+16h]
    mov bp, ax
    cld
    mov bh, 40h
nest_map_column:
    mov bl, 40h
nest_map_cell:
    mov si, cx
    lodsb
    cmp al, 0
    je nest_map_fill
    cmp al, 0FEh
    je nest_map_special
    cmp al, 0FFh
    je nest_map_special
    test al, 80h
    je nest_map_tertiary
    mov al, DS:[NestMapMarkedTile]
    stosb
    jmp SHORT nest_map_step
nest_map_special:
    mov al, DS:[NestMapSpecialTile]
    stosb
    jmp SHORT nest_map_step
nest_map_tertiary:
    mov al, DS:[NestMapOrdinaryTile]
    stosb
    jmp SHORT nest_map_step
nest_map_fill:
    cmp bp, 0
    jne nest_map_skip
    mov si, dx
    lodsb
    xor ah, ah
    shr ax, 2
    mov si, WORD PTR DS:[NestMapBitmapBase]
    add si, ax
    lodsb
    stosb
    jmp SHORT nest_map_step
nest_map_skip:
    inc di
nest_map_step:
    add cx, 40h
    add dx, 40h
    dec bl
    jne nest_map_cell
    sub cx, 0FFFh
    sub dx, 0FFFh
    dec bh
    jne nest_map_column
    pop es
    pop ds
    popa
    pop bp
    retf
_GenNestMap ENDP
_TEXT ENDS
END
