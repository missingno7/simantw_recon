; File and memory packers, byte callbacks and the LZSS encoder.
; FAR entry points use a pushed CS for calls inside the same module.
.186
EXTRN __fmalloc:FAR, __ffree:FAR, _read:FAR, _write:FAR, __fmemcpy:FAR
EXTRN _InitTree:FAR, _InsertNode:FAR, _DeleteNode:FAR
EXTRN _pack_threshold:WORD
PUBLIC _PackWriteByte, _PackReadByte, _PackFileToFile, _PackMemoryToMemory, _Encode

PACK SEGMENT WORD PUBLIC 'FAR_DATA'
    EXTRN _pack_buf:BYTE, _match_position:WORD, _match_length:WORD
PACK ENDS
_DATA SEGMENT WORD PUBLIC 'DATA'
_DATA ENDS
; Distinct selector slots for the ring, match length and match position.
CONST SEGMENT WORD PUBLIC 'CONST'
PackBufferSelector DW SEG PACK
MatchLenSeg DW SEG PACK
MatchPosSeg DW SEG PACK
CONST ENDS
_BSS SEGMENT WORD PUBLIC 'BSS'
InputLimitLo DW ?
InputLimitHi DW ?
PackReadProc DD ?
PackBlockLimit DW ?
InputFile DW ?
PackReadCount DW ?
PackReadBufferOffset DW ?
PackReadBufferSegment DW ?
PackWriteProc DD ?
PackReadNextOffset DW ?
PackReadNextSegment DW ?
OutputFile DW ?
PackWriteCount DW ?
BytesWrittenLo DW ?
BytesWrittenHi DW ?
PackOutputOffset DW ?
PackOutputSegment DW ?
PackWriteBufferOffset DW ?
PackWriteBufferSegment DW ?
_BSS ENDS
DGROUP GROUP _DATA, CONST, _BSS
SIMTWO_MODULE SEGMENT WORD PUBLIC 'CODE'
ASSUME CS:SIMTWO_MODULE, DS:DGROUP, SS:DGROUP, ES:PACK

; File mode allocates two buffers. Memory mode passes both pointers.
PackInitBuffers LABEL BYTE
    push bp
    mov bp, sp
    mov bx, word ptr [bp + 6]
    mov ax, word ptr [bp + 8]
    or ax, bx
    jne PackInitBuffers_ReadGiven
    push word ptr [bp + 0Eh]
    call FAR PTR __fmalloc
    pop bx
    mov word ptr [PackReadBufferOffset], ax
    mov word ptr [PackReadBufferSegment], dx
    jmp SHORT PackInitBuffers_ReadReady
PackInitBuffers_ReadGiven:
    mov ax, word ptr [bp + 8]
    mov word ptr [PackReadBufferOffset], bx
    mov word ptr [PackReadBufferSegment], ax
PackInitBuffers_ReadReady:
    mov ax, word ptr [PackReadBufferOffset]
    mov dx, word ptr [PackReadBufferSegment]
    mov word ptr [PackReadNextOffset], ax
    mov word ptr [PackReadNextSegment], dx
    mov ax, word ptr [bp + 0Ch]
    or ax, word ptr [bp + 0Ah]
    jne PackInitBuffers_WriteGiven
    push word ptr [bp + 0Eh]
    call FAR PTR __fmalloc
    pop bx
    jmp SHORT PackInitBuffers_WriteReady
PackInitBuffers_WriteGiven:
    mov ax, word ptr [bp + 0Ah]
    mov dx, word ptr [bp + 0Ch]
PackInitBuffers_WriteReady:
    mov word ptr [PackOutputOffset], ax
    mov word ptr [PackOutputSegment], dx
    mov word ptr [PackWriteBufferOffset], ax
    mov word ptr [PackWriteBufferSegment], dx
    sub ax, ax
    mov word ptr [BytesWrittenHi], ax
    mov word ptr [BytesWrittenLo], ax
    mov word ptr [PackReadCount], ax
    mov word ptr [PackWriteCount], ax
    mov ax, word ptr [bp + 0Eh]
    mov word ptr [PackBlockLimit], ax
    mov sp, bp
    pop bp
    retf

PackFreeBuffers LABEL BYTE
    push word ptr [PackReadBufferSegment]
    push word ptr [PackReadBufferOffset]
    call FAR PTR __ffree
    pop bx
    pop bx
    push word ptr [PackOutputSegment]
    push word ptr [PackOutputOffset]
    call FAR PTR __ffree
    pop bx
    pop bx
    retf

_PackWriteByte PROC FAR
    push bp
    mov bp, sp
    mov al, BYTE PTR [bp + 6]
    les bx, DWORD PTR [PackOutputOffset]
    mov byte ptr es:[bx], al
    inc word ptr [PackOutputOffset]
    mov ax, word ptr [PackBlockLimit]
    inc word ptr [PackWriteCount]
    cmp word ptr [PackWriteCount], ax
    jb WriteDone
    push word ptr [PackWriteCount]
    mov ax, word ptr [PackWriteBufferOffset]
    mov dx, word ptr [PackWriteBufferSegment]
    mov word ptr [PackOutputOffset], ax
    mov word ptr [PackOutputSegment], dx
    push dx
    push ax
    call DWORD PTR [PackWriteProc]
    mov word ptr [PackWriteCount], 0
WriteDone:
    mov sp, bp
    pop bp
    retf
_PackWriteByte ENDP
FlushWriteBuffer LABEL BYTE
    cmp word ptr [PackWriteCount], 0
    je FlushWriteBuffer_Clear
    push word ptr [PackWriteCount]
    mov ax, word ptr [PackWriteBufferOffset]
    mov dx, word ptr [PackWriteBufferSegment]
    mov word ptr [PackOutputOffset], ax
    mov word ptr [PackOutputSegment], dx
    push dx
    push ax
    call DWORD PTR [PackWriteProc]
    add sp, 6
FlushWriteBuffer_Clear:
    mov word ptr [PackWriteCount], 0
    retf

_PackReadByte PROC FAR
ReadAgain:
    cmp word ptr [PackReadCount], 0
    jne ReadBuffered
    mov ax, word ptr [PackReadNextOffset]
    mov dx, word ptr [PackReadNextSegment]
    mov word ptr [PackReadBufferOffset], ax
    mov word ptr [PackReadBufferSegment], dx
    mov cx, word ptr [PackBlockLimit]
    mov word ptr [PackReadCount], cx
    push cx
    push dx
    push ax
    call DWORD PTR [PackReadProc]
    add sp, 6
    mov word ptr [PackReadCount], ax
    cmp ax, WORD PTR 0FFFFh
    je ReadEnd
    or ax, ax
    jne ReadAgain
    jmp SHORT ReadEnd
ReadBuffered:
    dec word ptr [PackReadCount]
    les bx, DWORD PTR [PackReadBufferOffset]
    inc word ptr [PackReadBufferOffset]
    mov al, byte ptr es:[bx]
    sub ah, ah
    retf
ReadEnd:
    mov word ptr [PackReadCount], 0
    mov ax, 0FFFFh
    retf
_PackReadByte ENDP

PackReadCallback LABEL BYTE
    push bp
    mov bp, sp
    push si
    mov cx, word ptr [bp + 0Ah]
    sub ax, ax
    cmp word ptr [InputLimitHi], ax
    jg PackReadCallback_Read
    jl PackReadCallback_Clamp
    cmp word ptr [InputLimitLo], cx
    jae PackReadCallback_Read
PackReadCallback_Clamp:
    mov cx, word ptr [InputLimitLo]
PackReadCallback_Read:
    push cx
    push word ptr [bp + 8]
    push word ptr [bp + 6]
    push word ptr [InputFile]
    call FAR PTR _read
    add sp, 8
    mov si, ax
    cmp si, -1
    je PackReadCallback_Return
    sub ax, ax
    sub word ptr [InputLimitLo], si
    sbb word ptr [InputLimitHi], ax
PackReadCallback_Return:
    mov ax, si
    pop si
    mov sp, bp
    pop bp
    retf

PackWriteCallback LABEL BYTE
    push bp
    mov bp, sp
    mov ax, word ptr [bp + 0Ah]
    sub dx, dx
    add word ptr [BytesWrittenLo], ax
    adc word ptr [BytesWrittenHi], dx
    push ax
    push word ptr [bp + 8]
    push word ptr [bp + 6]
    push word ptr [OutputFile]
    call FAR PTR _write
    mov sp, bp
    pop bp
    retf

_PackFileToFile PROC FAR
    push bp
    mov bp, sp
    mov ax, 400h
    push ax
    sub ax, ax
    push ax
    push ax
    push ax
    push ax
    push cs
    call NEAR PTR PackInitBuffers
    mov sp, bp
    mov word ptr [PackReadProc], OFFSET PackReadCallback
    mov word ptr [PackReadProc+2], SEG PackReadCallback
    mov word ptr [PackWriteProc], OFFSET PackWriteCallback
    mov word ptr [PackWriteProc+2], SEG PackWriteCallback
    mov ax, word ptr [bp + 6]
    mov word ptr [InputFile], ax
    mov ax, word ptr [bp + 8]
    mov word ptr [OutputFile], ax
    mov ax, word ptr [bp + 0Ah]
    mov dx, word ptr [bp + 0Ch]
    mov word ptr [InputLimitLo], ax
    mov word ptr [InputLimitHi], dx
    push cs
    call NEAR PTR _Encode
    push cs
    call NEAR PTR PackFreeBuffers
    mov ax, word ptr [BytesWrittenLo]
    mov dx, word ptr [BytesWrittenHi]
    mov sp, bp
    pop bp
    retf
_PackFileToFile ENDP
; All input is already buffered. Refilling signals end of input.
PackMemoryReadCallback LABEL BYTE
    mov ax, 0FFFFh
    retf

PackMemoryWriteCallback LABEL BYTE
    push bp
    mov bp, sp
    mov ax, word ptr [InputLimitLo]
    mov dx, word ptr [InputLimitHi]
    mov cx, word ptr [bp + 0Ah]
    sub bx, bx
    add word ptr [BytesWrittenLo], cx
    adc word ptr [BytesWrittenHi], bx
    cmp word ptr [BytesWrittenHi], dx
    jg PackMemoryWriteCallback_Return
    jl PackMemoryWriteCallback_Copy
    cmp word ptr [BytesWrittenLo], ax
    ja PackMemoryWriteCallback_Return
PackMemoryWriteCallback_Copy:
    push cx
    push word ptr [bp + 8]
    push word ptr [bp + 6]
    push word ptr [PackOutputSegment]
    push word ptr [PackOutputOffset]
    call FAR PTR __fmemcpy
PackMemoryWriteCallback_Return:
    mov sp, bp
    pop bp
    retf

_PackMemoryToMemory PROC FAR
    push bp
    mov bp, sp
    push word ptr [bp + 0Eh]
    push word ptr [bp + 0Ch]
    push word ptr [bp + 0Ah]
    push word ptr [bp + 8]
    push word ptr [bp + 6]
    push cs
    call NEAR PTR PackInitBuffers
    mov sp, bp
    mov ax, word ptr [bp + 0Eh]
    sub dx, dx
    mov word ptr [InputLimitLo], ax
    mov word ptr [InputLimitHi], dx
    mov word ptr [PackReadCount], ax
    mov word ptr [PackReadProc], OFFSET PackMemoryReadCallback
    mov word ptr [PackReadProc+2], SEG PackMemoryReadCallback
    mov word ptr [PackWriteProc], OFFSET PackMemoryWriteCallback
    mov word ptr [PackWriteProc+2], SEG PackMemoryWriteCallback
    push cs
    call NEAR PTR _Encode
    mov ax, word ptr [BytesWrittenLo]
    mov dx, word ptr [BytesWrittenHi]
    mov sp, bp
    pop bp
    retf
_PackMemoryToMemory ENDP

; Encode up to eight tokens per block. The first byte flags literals.
; A match uses a twelve-bit ring offset and a four-bit biased length.
_Encode PROC FAR
    push bp
    mov bp, sp
    sub sp, 2Ah
    push di
    push si
    call FAR PTR _InitTree
    mov BYTE PTR [bp - 26h], 0
    mov BYTE PTR [bp - 1], 1
    mov word ptr [bp - 0Ah], 1
    mov word ptr [bp - 0Ch], 0FEEh
    sub ax, ax
    mov word ptr [bp - 10h], ax
    mov word ptr [bp - 14h], ax
    mov word ptr [bp - 4], ax
    jmp SHORT CheckFill
FillSpaces:
    mov es, word ptr [PackBufferSelector]
    mov bx, word ptr [bp - 4]
    mov byte ptr es:[bx + _pack_buf], 20h
    inc word ptr [bp - 4]
CheckFill:
    cmp word ptr [bp - 4], 0FEEh
    jl FillSpaces
    sub si, si
ReadAhead:
    push cs
    call NEAR PTR _PackReadByte
    mov word ptr [bp - 12h], ax
    inc ax
    je CheckAhead
    mov al, [bp - 12h]
    mov es, word ptr [PackBufferSelector]
    mov byte ptr es:[si + _pack_buf + 0FEEh], al
    inc si
    cmp si, 12h
    jl ReadAhead
CheckAhead:
    or si, si
    jne SeedTree
    jmp NEAR PTR EncodeDone
SeedTree:
    mov word ptr [bp - 8], si
    mov di, 1
SeedPrevious:
    mov ax, 0FEEh
    sub ax, di
    push ax
    call FAR PTR _InsertNode
    pop bx
    inc di
    cmp di, 12h
    jle SeedPrevious
    mov ax, 0FEEh
    push ax
    call FAR PTR _InsertNode
    pop bx
NextToken:
    ; Clamp the candidate match to bytes remaining in the window.
    mov ax, word ptr [bp - 8]
    mov bx, OFFSET _match_length
    mov es, word ptr [MatchLenSeg]
    mov word ptr [bp - 2Ah], bx
    mov word ptr [bp - 28h], es
    cmp word ptr es:[bx], ax
    jle CheckRepeat
    mov word ptr es:[bx], ax
CheckRepeat:
    mov ax, word ptr [bp - 0Eh]
    cmp word ptr [bp - 12h], ax
    jne NewByte
    inc word ptr [bp - 10h]
    cmp word ptr [bp - 10h], 0Fh
    jle ChooseToken
    mov word ptr [bp - 10h], 0Fh
    jmp SHORT ChooseToken
NewByte:
    mov ax, word ptr [bp - 12h]
    mov word ptr [bp - 0Eh], ax
    mov word ptr [bp - 10h], 0
ChooseToken:
    mov ax, word ptr [bp - 10h]
    add ax, word ptr _pack_threshold
    les bx, [bp - 2Ah]
    cmp ax, word ptr es:[bx]
    jl EmitMatch
    mov word ptr es:[bx], 1
    mov al, [bp - 1]
    or [bp - 26h], al
    mov di, word ptr [bp - 0Ah]
    mov es, word ptr [PackBufferSelector]
    mov bx, word ptr [bp - 0Ch]
    mov al, byte ptr es:[bx + _pack_buf]
    mov [bp + di - 26h], al
    inc di
    jmp SHORT ShiftMask
EmitMatch:
    mov di, word ptr [bp - 0Ah]
    mov es, word ptr [MatchPosSeg]
    mov al, byte ptr es:[_match_position]
    mov [bp + di - 26h], al
    mov cl, 4
    mov ax, word ptr es:[_match_position]
    sar ax, cl
    and al, 0F0h
    les bx, [bp - 2Ah]
    mov cl, byte ptr es:[bx]
    sub cl, byte ptr _pack_threshold
    dec cl
    or al, cl
    inc di
    mov [bp + di - 26h], al
    inc di
ShiftMask:
    shl BYTE PTR [bp - 1], 1
    cmp BYTE PTR [bp - 1], 0
    jne AdvanceWindow
    mov word ptr [bp - 4], 0
    mov word ptr [bp - 0Ah], di
    jmp SHORT CheckBlock
WriteByte:
    mov si, word ptr [bp - 4]
    mov al, [bp + si - 26h]
    push ax
    push cs
    call NEAR PTR _PackWriteByte
    pop bx
    inc word ptr [bp - 4]
CheckBlock:
    cmp word ptr [bp - 4], di
    jl WriteByte
    mov BYTE PTR [bp - 26h], 0
    mov BYTE PTR [bp - 1], 1
    mov di, 1
AdvanceWindow:
    les bx, [bp - 2Ah]
    mov ax, word ptr es:[bx]
    mov word ptr [bp - 6], ax
    mov word ptr [bp - 4], 0
    mov word ptr [bp - 0Ah], di
    mov si, word ptr [bp - 14h]
    mov di, word ptr [bp - 12h]
    jmp SHORT CheckAdvance
ReadNext:
    push cs
    call NEAR PTR _PackReadByte
    mov di, ax
    cmp di, -1
    je DrainLookahead
    push si
    call FAR PTR _DeleteNode
    pop bx
    mov ax, di
    mov es, word ptr [PackBufferSelector]
    mov byte ptr es:[si + _pack_buf], al
    cmp si, 11h
    jge SlideWindow
    mov byte ptr es:[si + _pack_buf + 1000h], al
SlideWindow:
    ; Wrap both indices, then insert the new lookahead string.
    lea ax, [si + 1]
    and ah, 0Fh
    mov si, ax
    mov ax, word ptr [bp - 0Ch]
    inc ax
    and ah, 0Fh
    mov word ptr [bp - 0Ch], ax
    push ax
    call FAR PTR _InsertNode
    pop bx
    inc word ptr [bp - 4]
CheckAdvance:
    mov ax, word ptr [bp - 6]
    cmp word ptr [bp - 4], ax
    jl ReadNext
DrainLookahead:
    mov word ptr [bp - 12h], di
    mov word ptr [bp - 14h], si
    jmp SHORT CheckDrain
DropByte:
    push word ptr [bp - 14h]
    call FAR PTR _DeleteNode
    pop bx
    mov ax, word ptr [bp - 14h]
    inc ax
    and ah, 0Fh
    mov word ptr [bp - 14h], ax
    mov ax, word ptr [bp - 0Ch]
    inc ax
    and ah, 0Fh
    mov word ptr [bp - 0Ch], ax
    dec word ptr [bp - 8]
    je CheckDrain
    push ax
    call FAR PTR _InsertNode
    pop bx
CheckDrain:
    mov ax, word ptr [bp - 4]
    inc word ptr [bp - 4]
    cmp ax, word ptr [bp - 6]
    jl DropByte
    cmp word ptr [bp - 8], 0
    jle FlushBlock
    jmp NEAR PTR NextToken
FlushBlock:
    mov di, word ptr [bp - 0Ah]
    cmp di, 1
    jle FlushOutput
    sub si, si
WriteTail:
    cmp si, di
    jge FlushOutput
    mov al, [bp + si - 26h]
    push ax
    push cs
    call NEAR PTR _PackWriteByte
    pop bx
    inc si
    jmp SHORT WriteTail
FlushOutput:
    push cs
    call NEAR PTR FlushWriteBuffer
EncodeDone:
    pop si
    pop di
    mov sp, bp
    pop bp
    retf
_Encode ENDP
SIMTWO_MODULE ENDS
END
