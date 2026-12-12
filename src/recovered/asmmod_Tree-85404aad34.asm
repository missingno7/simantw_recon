; LZSS binary search trees. PACK follows the ring with left and right
; children and parent arrays. The extra 256 right children are roots.
.186
EXTRN _unpackHandle:WORD
TreeSelector EQU _unpackHandle+2
PACK SEGMENT WORD PUBLIC 'FAR_DATA'
    EXTRN _pack_buf:BYTE, _match_position:WORD, _match_length:WORD
RingBytes EQU 4096+18-1
LeftChild EQU _pack_buf+RingBytes+1
RightChild EQU LeftChild+2*(4096+1)
Roots EQU RightChild+2*(4096+1)
ParentNode EQU Roots+2*256
PACK ENDS
SIMTWO_MODULE SEGMENT WORD PUBLIC 'CODE'
ASSUME CS:SIMTWO_MODULE
PUBLIC _InitTree, _InsertNode, _DeleteNode
_InitTree PROC FAR
    push di
    ASSUME ES:NOTHING
    mov es, WORD PTR TreeSelector
    ASSUME ES:PACK
    mov ax, 1000h
    mov cx, 100h
    lea di, WORD PTR [Roots]
    rep stosw
    lea di, WORD PTR [ParentNode]
    mov cx, 1000h
    rep stosw
    pop di
    retf
_InitTree ENDP

_InsertNode PROC FAR
    push bp
    mov bp, sp
    sub sp, 2
    push di
    push si
    push ds
    ASSUME DS:NOTHING
    mov ds, WORD PTR TreeSelector
    ASSUME DS:PACK
    mov word ptr [bp - 2], 1
    mov di, 0
    mov dx, word ptr [bp + 6]
    add di, dx
    mov cl, byte ptr [di + _pack_buf]
    xor ch, ch
    add cx, 1001h
    mov bx, dx
    shl bx, 1
    mov word ptr [bx + RightChild], 1000h
    mov word ptr [bx + LeftChild], 1000h
    mov WORD PTR _match_length, 0
Descend:
    mov bx, cx
    shl bx, 1
    cmp word ptr [bp - 2], 0
    jl GoLeft
    cmp word ptr [bx + RightChild], 1000h
    je AddRight
    mov cx, word ptr [bx + RightChild]
    mov bx, cx
    shl bx, 1
    jmp SHORT CompareNode
AddRight:
    mov word ptr [bx + RightChild], dx
    mov bx, dx
    shl bx, 1
    mov word ptr [bx + ParentNode], cx
    jmp NEAR PTR InsertDone
GoLeft:
    cmp word ptr [bx + LeftChild], 1000h
    je AddLeft
    mov cx, word ptr [bx + LeftChild]
    mov bx, cx
    shl bx, 1
    jmp SHORT CompareNode
AddLeft:
    mov word ptr [bx + LeftChild], dx
    mov bx, dx
    shl bx, 1
    mov word ptr [bx + ParentNode], cx
    jmp NEAR PTR InsertDone
CompareNode:
    mov bx, 1
    mov si, 0
    add si, cx
CompareByte:
    xor dh, dh
    mov dl, byte ptr [bx + di + _pack_buf]
    xor ah, ah
    mov al, byte ptr [bx + si + _pack_buf]
    sub dx, ax
    jne CheckLength
    inc bx
    cmp bx, 12h
    jl CompareByte
CheckLength:
    mov word ptr [bp - 2], dx
    cmp bx, WORD PTR _match_length
    jle ContinueSearch
    mov WORD PTR _match_position, cx
    mov WORD PTR _match_length, bx
    cmp bx, 12h
    jge ReplaceNode
ContinueSearch:
    mov dx, word ptr [bp + 6]
    jmp NEAR PTR Descend
ReplaceNode:
    mov bx, cx
    shl bx, 1
    mov si, word ptr [bp + 6]
    mov dx, si
    add si, si
    mov ax, word ptr [bx + ParentNode]
    mov word ptr [si + ParentNode], ax
    mov ax, word ptr [bx + LeftChild]
    mov word ptr [si + LeftChild], ax
    mov ax, word ptr [bx + RightChild]
    mov word ptr [si + RightChild], ax
    mov si, word ptr [bx + LeftChild]
    add si, si
    mov word ptr [si + ParentNode], dx
    mov si, word ptr [bx + RightChild]
    add si, si
    mov word ptr [si + ParentNode], dx
    mov si, word ptr [bx + ParentNode]
    add si, si
    cmp cx, word ptr [si + RightChild]
    jne ReplaceLeft
    mov word ptr [si + RightChild], dx
    jmp SHORT UnlinkOld
ReplaceLeft:
    mov word ptr [si + LeftChild], dx
UnlinkOld:
    mov word ptr [bx + ParentNode], 1000h
InsertDone:
    pop ds
    pop si
    pop di
    mov sp, bp
    pop bp
    retf
_InsertNode ENDP

_DeleteNode PROC FAR
    push bp
    mov bp, sp
    sub sp, 2
    push si
    push di
    push ds
    ASSUME DS:NOTHING
    mov ds, WORD PTR TreeSelector
    ASSUME DS:PACK
    mov bx, word ptr [bp + 6]
    shl bx, 1
    mov ax, 1000h
    cmp word ptr [bx + ParentNode], ax
    jne CheckRight
    jmp NEAR PTR DeleteDone
CheckRight:
    cmp word ptr [bx + RightChild], ax
    jne CheckLeft
    mov cx, word ptr [bx + LeftChild]
    mov si, cx
    add si, si
    jmp SHORT Reparent
CheckLeft:
    cmp word ptr [bx + LeftChild], ax
    jne TwoChildren
    mov cx, word ptr [bx + RightChild]
    mov si, cx
    add si, si
    jmp SHORT Reparent
TwoChildren:
    mov cx, word ptr [bx + LeftChild]
    mov si, cx
    shl si, 1
    cmp word ptr [si + RightChild], 1000h
    je AttachRight
FindPredecessor:
    mov si, word ptr [si + RightChild]
    add si, si
    cmp word ptr [si + RightChild], 1000h
    jne FindPredecessor
    mov dx, word ptr [si + LeftChild]
    mov di, word ptr [si + ParentNode]
    mov cx, di
    shl di, 1
    mov word ptr [di + RightChild], dx
    mov di, dx
    shl di, 1
    mov word ptr [di + ParentNode], cx
    mov di, word ptr [bx + LeftChild]
    mov word ptr [si + LeftChild], di
    mov cx, si
    shr cx, 1
    shl di, 1
    mov word ptr [di + ParentNode], cx
AttachRight:
    mov di, word ptr [bx + RightChild]
    mov word ptr [si + RightChild], di
    add di, di
    mov word ptr [di + ParentNode], cx
Reparent:
    mov di, word ptr [bx + ParentNode]
    mov word ptr [si + ParentNode], di
    add di, di
    mov dx, bx
    shr dx, 1
    cmp word ptr [di + RightChild], dx
    jne SetLeft
    mov word ptr [di + RightChild], cx
    jmp SHORT ClearParent
SetLeft:
    mov word ptr [di + LeftChild], cx
ClearParent:
    mov word ptr [bx + ParentNode], ax
DeleteDone:
    pop ds
    pop di
    pop si
    mov sp, bp
    pop bp
    retf
_DeleteNode ENDP
SIMTWO_MODULE ENDS
END
