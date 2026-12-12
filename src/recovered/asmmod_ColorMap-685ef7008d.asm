; Packed colour minimap tables, map generators, tile transfers and tile selection.
.186
_DATA SEGMENT WORD PUBLIC 'DATA'
; A second copy of the MapToolsMenu selector order precedes the colour tables.
; No known direct consumer of this copy. Ownership at this boundary is inferred.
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
EXTRN _ELayerMode:WORD
EXTRN _MapPlane:WORD
EXTRN _MeBase:WORD
EXTRN _MeDir:WORD
EXTRN _MeEgg:WORD
EXTRN _MeType:WORD
EXTRN _PherMapAPtr:DWORD
EXTRN _PherMapBNPtr:DWORD
EXTRN _PherMapBTPtr:DWORD
EXTRN _PherMapRNPtr:DWORD
EXTRN _PherMapRTPtr:DWORD
EXTRN _grndTile:BYTE
EXTRN _lifeTile:WORD
EXTRN __AHINCR:ABS
MAP_TEXT SEGMENT WORD PUBLIC 'CODE'
ASSUME CS:MAP_TEXT, DS:DGROUP

; Expand each source cell through four successive lookup rows.
PUBLIC _Windows_MakeTable4x4
_Windows_MakeTable4x4 PROC FAR
    push bp
    mov bp, sp
    pusha
    push ds
    push es
    lds si, [bp+6]
    les di, [bp+0Ah]
    mov cx, [bp+0Eh]
    mov dx, cx
    shl dx, 1
    dec dx
    dec dx
table_4x4_next:
    mov bx, OFFSET DGROUP:MapSolid0
    lodsb
    xor ah, ah
    shl ax, 1
    add bx, ax
    mov ax, WORD PTR ss:[bx]
    mov bp, di
    stosw
    add di, dx
    mov ax, WORD PTR ss:[bx+40h]
    stosw
    add di, dx
    mov ax, WORD PTR ss:[bx+80h]
    stosw
    add di, dx
    mov ax, WORD PTR ss:[bx+0C0h]
    stosw
    mov di, bp
    inc di
    inc di
    loop table_4x4_next
    pop es
    pop ds
    popa
    pop bp
    retf
_Windows_MakeTable4x4 ENDP

; Decode alternating source bytes through the two adjacent translation rows.
PUBLIC _Windows_MakeTable1x1
_Windows_MakeTable1x1 PROC FAR
    push bp
    mov bp, sp
    pusha
    push ds
    push es
    lds si, [bp+6]
    les di, [bp+0Ah]
    mov bx, OFFSET DGROUP:MapHighNibble
    mov cx, [bp+0Eh]
    shr cx, 1
table_1x1_next:
    lodsb
    xlat ss:[bx]
    mov ah, al
    lodsb
    add bx, WORD PTR 10h
    xlat ss:[bx]
    sub bx, WORD PTR 10h
    or al, ah
    stosb
    loop table_1x1_next
    pop es
    pop ds
    popa
    pop bp
    retf
_Windows_MakeTable1x1 ENDP

; Shared map rendering module: the two routines share an overlaid seven-byte DGROUP block.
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

; Transfer a color tile with selector adjustment when the far destination wraps.
PUBLIC _XferTileColor
_XferTileColor PROC FAR
    push bp
    mov bp, sp
    pusha
    push ds
    push es
    mov ax, [bp+14h]
    mul word ptr [bp+10h]
    shl ax, 2
    add ax, 1Fh
    shr ax, 5
    shl ax, 2
    mov bx, ax
    les di, [bp+6]
    mov ax, [bp+12h]
    sub ax, [bp+0Ch]
    dec ax
    mul word ptr [bp+0Eh]
    mul bx
    add di, ax
    cmp dx, 0
    je color_after_initial_wrap
    mov ax, es
color_wrap_forward:
    add ax, OFFSET __AHINCR
    dec dx
    jne color_wrap_forward
    mov es, ax
color_after_initial_wrap:
    mov ax, [bp+0Ah]
    mul word ptr [bp+10h]
    shr ax, 1
    add di, ax
    jae color_copy_setup
    mov ax, es
    add ax, OFFSET __AHINCR
    mov es, ax
color_copy_setup:
    lds si, [bp+18h]
    mov ax, [bp+16h]
    shl ax, 7
    add si, ax
    mov ax, [bp+10h]
    shr ax, 1
    mov dx, ax
    sub bx, dx
    mov ax, [bp+0Eh]
    mov dh, al
    cld
color_copy_row:
    mov cl, dl
    xor ch, ch
    rep movsb
    cmp di, 0
    jne color_no_wrap
    mov ax, es
    add ax, OFFSET __AHINCR
    mov es, ax
color_no_wrap:
    dec dh
    je color_done
    add di, bx
    jae color_row_continue
    mov ax, es
    add ax, OFFSET __AHINCR
    mov es, ax
color_row_continue:
    jmp color_copy_row
color_done:
    pop es
    pop ds
    popa
    pop bp
    retf
_XferTileColor ENDP

; Copy a mono tile row by row, advancing far destination selectors at wrap.
PUBLIC _XferTileMono
_XferTileMono PROC FAR
    push bp
    mov bp, sp
    pusha
    push ds
    push es
    mov ax, [bp+14h]
    mul word ptr [bp+10h]
    add ax, 1Fh
    shr ax, 5
    shl ax, 2
    mov bx, ax
    les di, [bp+6]
    mov ax, [bp+12h]
    sub ax, [bp+0Ch]
    mul word ptr [bp+0Eh]
    dec ax
    mul bx
    add di, ax
    cmp dx, 0
    je mono_after_initial_wrap
    mov ax, es
mono_wrap_forward:
    ASSUME CS:NOTHING
    add ax, OFFSET __AHINCR
    ASSUME CS:MAP_TEXT
    dec dx
    jne mono_wrap_forward
    mov es, ax
mono_after_initial_wrap:
    mov ax, [bp+0Ah]
    mul word ptr [bp+10h]
    shr ax, 3
    add di, ax
    jae mono_copy_setup
    mov ax, es
    ASSUME CS:NOTHING
    add ax, OFFSET __AHINCR
    ASSUME CS:MAP_TEXT
    mov es, ax
mono_copy_setup:
    lds si, [bp+18h]
    mov ax, [bp+16h]
    shl ax, 5
    add si, ax
    mov ax, [bp+10h]
    shr ax, 3
    mov dx, ax
    add bx, dx
    mov ax, [bp+0Eh]
    mov dh, al
    cld
mono_copy_row:
    mov cl, dl
    xor ch, ch
    rep movsb
    cmp di, 0
    jne mono_no_wrap
    mov ax, es
    ASSUME CS:NOTHING
    add ax, OFFSET __AHINCR
    ASSUME CS:MAP_TEXT
    mov es, ax
mono_no_wrap:
    dec dh
    je mono_done
    sub di, bx
    jae mono_row_continue
    mov ax, es
    ASSUME CS:NOTHING
    sub ax, OFFSET __AHINCR
    ASSUME CS:MAP_TEXT
    mov es, ax
mono_row_continue:
    jmp mono_copy_row
mono_done:
    pop es
    pop ds
    popa
    pop bp
    retf
_XferTileMono ENDP

; Transfer color bytes while preserving destination pixels behind the key color.
PUBLIC _XferLifeTileColor
_XferLifeTileColor PROC FAR
    push bp
    mov bp, sp
    pusha
    push ds
    push es
    mov ax, [bp+14h]
    mul word ptr [bp+10h]
    shl ax, 2
    add ax, 1Fh
    shr ax, 5
    shl ax, 2
    mov bx, ax
    les di, [bp+6]
    mov ax, [bp+12h]
    sub ax, [bp+0Ch]
    dec ax
    mul word ptr [bp+0Eh]
    mul bx
    add di, ax
    cmp dx, 0
    je life_color_after_initial_wrap
    mov ax, es
life_color_wrap_forward:
    add ax, OFFSET __AHINCR
    dec dx
    jne life_color_wrap_forward
    mov es, ax
life_color_after_initial_wrap:
    mov ax, [bp+0Ah]
    mul word ptr [bp+10h]
    shr ax, 1
    add di, ax
    jae life_color_copy_setup
    mov ax, es
    add ax, OFFSET __AHINCR
    mov es, ax
life_color_copy_setup:
    lds si, [bp+18h]
    mov ax, [bp+16h]
    shl ax, 7
    add si, ax
    mov ax, [bp+10h]
    shr ax, 1
    mov dx, ax
    sub bx, dx
    mov ax, [bp+0Eh]
    mov dh, al
    cld
life_color_outer:
    mov cl, dl
life_color_prepare_byte:
    xor ch, ch
life_color_byte:
    lodsb
    cmp al, 0DDh
    je life_color_skip
    mov ah, al
    and al, 0Fh
    cmp al, 0Dh
    jne life_color_high_nibble
    or ch, 0Fh
    and ah, 0F0h
life_color_high_nibble:
    mov al, ah
    and al, 0F0h
    cmp al, 0D0h
    jne life_color_merge
    or ch, 0F0h
    and ah, 0Fh
life_color_merge:
    mov al, es:[di]
    and al, ch
    or al, ah
    stosb
    jmp life_color_next_byte
life_color_skip:
    inc di
life_color_next_byte:
    dec cl
    jne life_color_prepare_byte
    cmp di, 0
    jne life_color_no_wrap
    mov ax, es
    add ax, OFFSET __AHINCR
    mov es, ax
life_color_no_wrap:
    dec dh
    je life_color_done
    add di, bx
    jae life_color_row_continue
    mov ax, es
    add ax, OFFSET __AHINCR
    mov es, ax
life_color_row_continue:
    jmp life_color_outer
life_color_done:
    pop es
    pop ds
    popa
    pop bp
    retf
_XferLifeTileColor ENDP

; Copy selected live-pixel bits from each source row into a far destination.
PUBLIC _XferLifeTileMono
_XferLifeTileMono PROC FAR
    push bp
    mov bp, sp
    pusha
    push ds
    push es
    mov ax, [bp+14h]
    mul word ptr [bp+10h]
    add ax, 1Fh
    shr ax, 5
    shl ax, 2
    mov bx, ax
    les di, [bp+6]
    mov ax, [bp+12h]
    sub ax, [bp+0Ch]
    mul word ptr [bp+0Eh]
    dec ax
    mul bx
    add di, ax
    cmp dx, 0
    je life_mono_after_initial_wrap
    mov ax, es
life_mono_wrap_forward:
    add ax, OFFSET __AHINCR
    dec dx
    jne life_mono_wrap_forward
    mov es, ax
life_mono_after_initial_wrap:
    mov ax, [bp+0Ah]
    mul word ptr [bp+10h]
    shr ax, 3
    add di, ax
    jae life_mono_copy_setup
    mov ax, es
    add ax, OFFSET __AHINCR
    mov es, ax
life_mono_copy_setup:
    lds si, [bp+18h]
    mov ax, [bp+16h]
    shl ax, 5
    add si, ax
    mov ax, [bp+10h]
    shr ax, 3
    mov dx, ax
    add bx, dx
    mov ax, [bp+0Eh]
    mov dh, al
    mov ax, [bp+16h]
    and ax, 0FF80h
    shl ax, 5
    mov bp, ax
    mov ax, 3000h
    sub ax, bp
    mov bp, ax
    cld
life_mono_outer:
    mov cl, dl
    xor ch, ch
life_mono_pixels:
    add si, bp
    mov ch, [si]
    sub si, bp
    not ch
    lodsb
    xor al, es:[di]
    and al, ch
    xor es:[di], al
    inc di
    dec cl
    jne life_mono_pixels
    cmp di, 0
    jne life_mono_no_wrap
    mov ax, es
    add ax, OFFSET __AHINCR
    mov es, ax
life_mono_no_wrap:
    dec dh
    je life_mono_done
    sub di, bx
    jae life_mono_row_continue
    mov ax, es
    add ax, OFFSET __AHINCR
    mov es, ax
life_mono_row_continue:
    jmp life_mono_outer
life_mono_done:
    pop es
    pop ds
    popa
    pop bp
    retf
_XferLifeTileMono ENDP

PUBLIC _DoCalcTile
_DoCalcTile PROC FAR
    push bp
    mov bp, sp
    pusha
    push ds
    push es
    xor bx, bx
    mov byte ptr DGROUP:_grndTile, bl
    mov word ptr DGROUP:_lifeTile, bx
    mov cx, WORD PTR [bp + 6]
    mov dx, WORD PTR [bp + 8]
    mov ax, word ptr DGROUP:_MapPlane
    cmp ax, 0
    je L_0030
    dec ax
    je L_0030
    dec ax
    je L_002A
    dec ax
    je L_002D
    jmp NEAR PTR L_01F0
L_002A:
    jmp NEAR PTR L_0106
L_002D:
    jmp NEAR PTR L_017D
L_0030:
    and cx, 7Fh
    mov ax, word ptr DGROUP:_ELayerMode
    cmp ax, 0
    je L_0049
    dec ax
    je L_004F
    dec ax
    je L_0055
    dec ax
    je L_005B
    dec ax
    je L_0061
    jmp SHORT L_008E
L_0049:
    les di, DGROUP:_PherMapAPtr
    jmp SHORT L_0065
L_004F:
    les di, DGROUP:_PherMapBNPtr
    jmp SHORT L_0065
L_0055:
    les di, DGROUP:_PherMapBTPtr
    jmp SHORT L_0065
L_005B:
    les di, DGROUP:_PherMapRNPtr
    jmp SHORT L_0065
L_0061:
    les di, DGROUP:_PherMapRTPtr
L_0065:
    mov ax, cx
    shr ax, 1
    shl ax, 5
    add di, ax
    mov ax, dx
    shr ax, 1
    add di, ax
    xor bh, bh
    mov bl, es:[di]
    cmp bl, 10h
    jbe L_008E
    shr bx, 4
    and bx, 1Fh
    add bx, 0F0h
    mov byte ptr DGROUP:_grndTile, bl
    jmp SHORT L_009F
L_008E:
    mov ax, cx
    shl ax, 6
    add ax, dx
    add ax, 28E8h
    mov si, ax
    mov al, ds:[si]
    mov byte ptr DGROUP:_grndTile, al
L_009F:
    mov ax, cx
    shl ax, 6
    add ax, dx
    add ax, 68E8h
    mov si, ax
    mov bl, ds:[si]
    xor bh, bh
    cmp bx, 0
    je L_0103
    cmp bx, 0FFh
    jne L_00E0
    mov ax, 380h
    add ax, word ptr DGROUP:_MeBase
    add ax, word ptr DGROUP:_MeType
    cmp word ptr DGROUP:_MeType, 8
    jb L_00D6
    add ax, word ptr DGROUP:_MeDir
    mov word ptr DGROUP:_lifeTile, ax
    jmp NEAR PTR L_01F0
L_00D6:
    add ax, word ptr DGROUP:_MeEgg
    mov word ptr DGROUP:_lifeTile, ax
    jmp NEAR PTR L_01F0
L_00E0:
    cmp bx, 0FEh
    jne L_00FB
    mov ax, 388h
    add ax, word ptr DGROUP:_MeType
    add ax, word ptr DGROUP:_MeBase
    add ax, word ptr DGROUP:_MeDir
    mov word ptr DGROUP:_lifeTile, ax
    jmp NEAR PTR L_01F0
L_00FB:
    add bx, 100h
    mov word ptr DGROUP:_lifeTile, bx
L_0103:
    jmp NEAR PTR L_01F0
L_0106:
    and cx, 3Fh
    mov ax, cx
    shl ax, 6
    add ax, dx
    mov bx, ax
    add ax, 48E8h
    mov si, ax
    mov al, ds:[si]
    add al, 90h
    mov byte ptr DGROUP:_grndTile, al
    add bx, 88E8h
    mov si, bx
    mov bl, ds:[si]
    xor bh, bh
    cmp bx, 0
    je L_017B
    cmp bx, 0FFh
    jne L_0159
    mov ax, 300h
    add ax, word ptr DGROUP:_MeBase
    add ax, word ptr DGROUP:_MeType
    cmp word ptr DGROUP:_MeType, 8
    jb L_014F
    add ax, word ptr DGROUP:_MeDir
    mov word ptr DGROUP:_lifeTile, ax
    jmp NEAR PTR L_01F0
L_014F:
    add ax, word ptr DGROUP:_MeEgg
    mov word ptr DGROUP:_lifeTile, ax
    jmp NEAR PTR L_01F0
L_0159:
    cmp bx, 0FEh
    jne L_0173
    mov ax, 308h
    add ax, word ptr DGROUP:_MeType
    add ax, word ptr DGROUP:_MeBase
    add ax, word ptr DGROUP:_MeDir
    mov word ptr DGROUP:_lifeTile, ax
    jmp SHORT L_01F0
L_0173:
    add bx, 200h
    mov word ptr DGROUP:_lifeTile, bx
L_017B:
    jmp SHORT L_01F0
L_017D:
    and cx, 3Fh
    mov ax, cx
    shl ax, 6
    add ax, dx
    mov bx, ax
    add ax, 58E8h
    mov si, ax
    mov al, ds:[si]
    add al, 90h
    mov byte ptr DGROUP:_grndTile, al
    add bx, 98E8h
    mov si, bx
    mov bl, ds:[si]
    xor bh, bh
    cmp bx, 0
    je L_01F0
    cmp bx, 0FFh
    jne L_01CE
    mov ax, 300h
    add ax, word ptr DGROUP:_MeBase
    add ax, word ptr DGROUP:_MeType
    cmp word ptr DGROUP:_MeType, 8
    jb L_01C5
    add ax, word ptr DGROUP:_MeDir
    mov word ptr DGROUP:_lifeTile, ax
    jmp SHORT L_01F0
L_01C5:
    add ax, word ptr DGROUP:_MeEgg
    mov word ptr DGROUP:_lifeTile, ax
    jmp SHORT L_01F0
L_01CE:
    cmp bx, 0FEh
    jne L_01E8
    mov ax, 308h
    add ax, word ptr DGROUP:_MeType
    add ax, word ptr DGROUP:_MeBase
    add ax, word ptr DGROUP:_MeDir
    mov word ptr DGROUP:_lifeTile, ax
    jmp SHORT L_01F0
L_01E8:
    add bx, 200h
    mov word ptr DGROUP:_lifeTile, bx
L_01F0:
    pop es
    pop ds
    popa
    pop bp
    retf
_DoCalcTile ENDP
MAP_TEXT ENDS
END
