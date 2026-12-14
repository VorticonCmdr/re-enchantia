.8086
INCLUDE VALUES.INC
PROBETXT SEGMENT PARA PUBLIC 'CODE'
ASSUME CS:PROBETXT, DS:PROBETXT
PUBLIC encodings
encodings PROC NEAR
    mov ax, bx
    mov bx, ax
    mov bp, sp
    xor ax, ax
    sub ax, ax
    mov ax, 0
    add ax, 127
    add ax, 128
    add bx, -128
    add bx, -129
    and al, BUTTONS_MASK
    mov al, BYTE PTR DS:[1234h]
    mov ax, WORD PTR DS:[1234h]
    mov bx, WORD PTR DS:[1234h]
    mov ax, WORD PTR ES:[1234h]
    mov ax, WORD PTR CS:[bx]
    mov ds, ax
    mov es, ax
    mov dx, GAME_PORT
    in al, dx
    out dx, al
    ret
encodings ENDP
PROBETXT ENDS
END
