; Stateful LZSS decoder. DGROUP state stays accessible via SS while DS
; alternates between the input stream and the PACK sliding window.
.186
EXTRN _open:FAR, _read:FAR, _close:FAR
PUBLIC _unpackHandle
PUBLIC _UnpackInit, _Unpack, _UnpackSetBuf
PUBLIC _UnpackFileOpen, _UnpackFileRead, _UnpackFileClose
PACK SEGMENT WORD PUBLIC 'FAR_DATA'
    EXTRN _pack_buf:BYTE
PACK ENDS
_DATA SEGMENT WORD PUBLIC 'DATA'
PUBLIC _pack_threshold
RingBuf DW OFFSET _pack_buf, SEG PACK
_pack_threshold DW 2
SrcPtr DD 0
SrcCount DW 0
RingPos DW 0
Flags DW 0
SaveDX DW 0
SaveCX DW 0
MatchLen DW 0
State DW 1             ; 0 next token, 1 flags, 2 literal, 3/4 match, 5 copy
ReadBuf DB 256 DUP (0)
ReadSize DW 256
ReadPtr DW OFFSET DGROUP:ReadBuf, SEG ReadBuf
; File operations change only the handle. Tree operations load the next word.
_unpackHandle DW 0
TreeSelector DW SEG PACK
_DATA ENDS
DGROUP GROUP _DATA
SIMTWO_MODULE SEGMENT WORD PUBLIC 'CODE'
ASSUME CS:SIMTWO_MODULE, DS:DGROUP, SS:DGROUP

_UnpackInit PROC FAR
    push bp
    mov bp, sp
    push di
    mov cx, 0FEEh
    les di, DWORD PTR [RingBuf]
    mov al, 20h
    rep stosb
    mov word ptr [RingPos], 0FEEh
    mov word ptr [Flags], 0
    mov word ptr [State], 0
    mov ax, word ptr [bp + 6]
    mov dx, word ptr [bp + 8]
    mov word ptr [SrcPtr], ax
    mov word ptr [SrcPtr+2], dx
    mov ax, word ptr [bp + 0Ah]
    and ax, ax
    jns SetLimit
    mov ax, 7FFFh
SetLimit:
    mov word ptr [SrcCount], ax
    pop di
    pop bp
    retf
_UnpackInit ENDP

_Unpack PROC FAR
    push bp
    mov bp, sp
    sub sp, 4
    push di
    push si
    mov word ptr [bp - 2], 0
    mov bx, word ptr [RingPos]
    mov dx, word ptr [SaveDX]
    mov cx, word ptr [SaveCX]
    push ds
    mov ax, word ptr [RingBuf+2]
    mov word ptr [bp - 4], ax
    mov ax, word ptr [Flags]
    les di, [bp + 6]
    lds si, DWORD PTR [SrcPtr]
    cmp word ptr ss:[State], 0
    je NextToken
    dec word ptr ss:[State]
    je ReadFlags
    dec word ptr ss:[State]
    je ReadLiteral
    dec word ptr ss:[State]
    je MatchLow
    dec word ptr ss:[State]
    je MatchHigh
    mov ds, word ptr [bp - 4]
    ASSUME DS:PACK
    jmp NEAR PTR CheckCopy
NeedFlags:
    mov di, 1
    jmp NEAR PTR SaveState
NeedLiteral:
    mov di, 2
    jmp NEAR PTR SaveState
NextToken:
    shr ax, 1
    test ah, 1
    jne TestFlag
ReadFlags:
    dec word ptr ss:[SrcCount]
    js NeedFlags
    lodsb
    mov ah, 0FFh
TestFlag:
    test al, 1
    je MatchLow
ReadLiteral:
    dec word ptr ss:[SrcCount]
    js NeedLiteral
    mov dl, [si]
    inc si
    mov byte ptr es:[di], dl
    inc di
    mov ds, word ptr [bp - 4]
    ASSUME DS:PACK
    mov [bx + _pack_buf], dl
    mov ds, word ptr ss:[SrcPtr+2]
    ASSUME DS:NOTHING
    inc bx
    and bx, 0FFFh
    inc word ptr [bp - 2]
    dec word ptr [bp + 0Ah]
    je TokenDone
    jmp SHORT NextToken
MatchLow:
    dec word ptr ss:[SrcCount]
    js NeedLow
    mov cl, [si]
    inc si
MatchHigh:
    dec word ptr ss:[SrcCount]
    js NeedHigh
    mov dl, [si]
    inc si
    mov ch, dl
    shr ch, 1
    shr ch, 1
    shr ch, 1
    shr ch, 1
    and dl, 0Fh
    add dl, byte ptr ss:[_pack_threshold]
    xor dh, dh
    mov word ptr ss:[MatchLen], dx
    mov ds, word ptr [bp - 4]
    ASSUME DS:PACK
CopyByte:
    xchg bx, cx
    mov dl, [bx + _pack_buf]
    inc bx
    and bx, 0FFFh
    mov byte ptr es:[di], dl
    inc di
    xchg bx, cx
    mov [bx + _pack_buf], dl
    inc bx
    and bx, 0FFFh
    inc word ptr [bp - 2]
    dec word ptr [bp + 0Ah]
    je ResumeCopy
CheckCopy:
    dec word ptr ss:[MatchLen]
    jns CopyByte
    mov ds, word ptr ss:[SrcPtr+2]
    ASSUME DS:NOTHING
    jmp NEAR PTR NextToken
NeedHigh:
    mov di, 4
    jmp SHORT SaveState
NeedLow:
    mov di, 3
    jmp SHORT SaveState
ResumeCopy:
    mov di, 5
    jmp SHORT SaveState
TokenDone:
    mov di, 0
SaveState:
    pop ds
    ASSUME DS:DGROUP
    mov word ptr [State], di
    mov word ptr [Flags], ax
    mov word ptr [RingPos], bx
    mov word ptr [SrcPtr], si
    mov word ptr [SaveDX], dx
    mov word ptr [SaveCX], cx
    mov ax, word ptr [bp - 2]
    pop si
    pop di
    mov sp, bp
    pop bp
    retf
_Unpack ENDP

_UnpackSetBuf PROC FAR
    push bp
    mov bp, sp
    les bx, [bp + 6]
    mov word ptr [ReadPtr], bx
    mov word ptr [ReadPtr+2], es
    mov ax, word ptr [bp + 0Ah]
    mov word ptr [ReadSize], ax
    pop bp
    retf
_UnpackSetBuf ENDP

_UnpackFileOpen PROC FAR
    push bp
    mov bp, sp
    les bx, [bp + 6]
    mov ax, 8000h
    push ax
    push es
    push bx
    call FAR PTR _open
    add sp, 6
    mov word ptr _unpackHandle, ax
    and ax, ax
    jg StartReading
    mov ax, 0
    jmp SHORT OpenDone
StartReading:
    mov ax, word ptr [ReadPtr]
    mov dx, word ptr [ReadPtr+2]
    xor bx, bx
    push bx
    push dx
    push ax
    call FAR PTR _UnpackInit
    add sp, 6
    mov ax, 1
OpenDone:
    pop bp
    retf
_UnpackFileOpen ENDP

_UnpackFileRead PROC FAR
    push bp
    mov bp, sp
    sub sp, 2
    xor ax, ax
    mov word ptr [bp - 2], ax
    cmp word ptr [SrcCount], ax
    jg DecodeChunk
Refill:
    push word ptr [ReadSize]
    les bx, DWORD PTR [ReadPtr]
    mov word ptr [SrcPtr], bx
    mov word ptr [SrcPtr+2], es
    push es
    push bx
    push word ptr _unpackHandle
    call FAR PTR _read
    add sp, 8
    and ax, ax
    jle EndOfFile
    mov word ptr [SrcCount], ax
DecodeChunk:
    mov ax, word ptr [bp + 0Ah]
    sub ax, word ptr [bp - 2]
    push ax
    push word ptr [bp + 8]
    mov ax, word ptr [bp + 6]
    add ax, word ptr [bp - 2]
    push ax
    call FAR PTR _Unpack
    add sp, 6
    add word ptr [bp - 2], ax
    mov ax, word ptr [bp + 0Ah]
    cmp word ptr [bp - 2], ax
    jne Refill
    jmp SHORT ReadDone
EndOfFile:
    mov ax, word ptr [bp - 2]
ReadDone:
    mov sp, bp
    pop bp
    retf
_UnpackFileRead ENDP
_UnpackFileClose PROC FAR
    push word ptr _unpackHandle
    call FAR PTR _close
    pop ax
    retf
_UnpackFileClose ENDP
SIMTWO_MODULE ENDS
END
