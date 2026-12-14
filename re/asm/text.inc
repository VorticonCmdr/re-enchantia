; Text  /  CS:78DEh

random_state label byte
    dw 0FEA1h
cs_78E0 label byte
    dw 3201h
cs_78E2 label byte
    dw 0A1Fh
cs_78E4 label byte
    dw 1201h
text_cursor label byte
    dw 0
text_page label byte
    dw 0B000h

; DS:SI NUL-terminated text to the saved video cursor. Advance SI. Save AX, CX, DI and
; ES.
print_message:
    push    ax
    push    cx
    push    di
    push    es
    les     di, dword ptr cs:[text_cursor]
    mov     ah, 7
loc_78F5:
    lodsb
    or      al, al
    je      loc_78FD
    stosw
    jmp     short loc_78F5
loc_78FD:
    add     word ptr cs:[text_cursor], 0A0h
    cmp     word ptr cs:[text_cursor], 0FA0h
    jl      loc_7914
    mov     word ptr cs:[text_cursor], 0
loc_7914:
    mov     cx, 50h
    xor     ax, ax
    mov     di, word ptr cs:[text_cursor]
    rep stosw
    pop     es
    pop     di
    pop     cx
    pop     ax
    ret
    push    ax
    push    cx
    push    es
    mov     es, word ptr cs:[text_page]
    mov     ah, 0Fh
loc_792F:
    lodsb
    or      al, al
    je      loc_7937
    stosw
    jmp     short loc_792F
loc_7937:
    pop     es
    pop     cx
    pop     ax
    ret

; Clear a row of text cells. Use the CS cursor and text video segment.
clear_text_row:
    push    ax
    push    cx
    push    di
    push    es
    mov     ah, 0A0h
    mul     ah
    mov     di, ax
    mov     es, word ptr cs:[text_page]
    mov     ax, 720h
    mov     cx, 50h
    rep stosw
    pop     es
    pop     di
    pop     cx
    pop     ax
    ret

; Clear 80 by 25 cells at text_page. Save AX, CX, DI and ES.
clear_text_screen:
    push    ax
    push    cx
    push    di
    push    es
    mov     es, word ptr cs:[text_page]
    xor     di, di
    mov     ax, 720h
    mov     cx, 7D0h
    rep stosw
    pop     es
    pop     di
    pop     cx
    pop     ax
    ret
    db 0

; Format signed AX right to left in a CX-wide field at DS:SI. SI returns at the left
; edge of the formatted value. Save DX and DI.
format_decimal:
    push    dx
    push    di
    add     si, cx
    dec     si
    mov     byte ptr cs:[negative_number], 0
    or      ax, ax
    jge     loc_7988
    mov     byte ptr cs:[negative_number], 1
    neg     ax
    dec     cx
loc_7988:
    cwd
    div     bx
    mov     di, dx
    mov     dl, byte ptr cs:[di + digits]
    mov     byte ptr [si], dl
    dec     si
    or      ax, ax
    je      loc_799F
    loop    loc_7988
    inc     si
    pop     di
    pop     dx
    ret
loc_799F:
    cmp     byte ptr cs:[negative_number], 0
    je      loc_79AB
    mov     byte ptr [si], 2Dh
    dec     si
loc_79AB:
    dec     cx
    jcxz    loc_79B4
loc_79AE:
    mov     byte ptr [si], 20h
    dec     si
    loop    loc_79AE
loc_79B4:
    inc     si
    pop     di
    pop     dx
    ret
digits label byte
    db '0123456789ABCDEF'
negative_number label byte
    db 0

; Write hexadecimal digits using the CS alphabet. SI addresses the destination and CX
; bounds the field.
format_hex:
    push    bx
    xor     bx, bx
    shl     ax, 1
    rcl     bl, 1
    shl     ax, 1
    rcl     bl, 1
    shl     ax, 1
    rcl     bl, 1
    shl     ax, 1
    rcl     bl, 1
    mov     bl, byte ptr cs:[bx + hex_digits]
    mov     byte ptr [si], bl
    inc     si
    xor     bx, bx
    shl     ax, 1
    rcl     bl, 1
    shl     ax, 1
    rcl     bl, 1
    shl     ax, 1
    rcl     bl, 1
    shl     ax, 1
    rcl     bl, 1
    mov     bl, byte ptr cs:[bx + hex_digits]
    mov     byte ptr [si], bl
    inc     si
    xor     bx, bx
    shl     ax, 1
    rcl     bl, 1
    shl     ax, 1
    rcl     bl, 1
    shl     ax, 1
    rcl     bl, 1
    shl     ax, 1
    rcl     bl, 1
    mov     bl, byte ptr cs:[bx + hex_digits]
    mov     byte ptr [si], bl
    inc     si
    xor     bx, bx
    shl     ax, 1
    rcl     bl, 1
    shl     ax, 1
    rcl     bl, 1
    shl     ax, 1
    rcl     bl, 1
    shl     ax, 1
    rcl     bl, 1
    mov     bl, byte ptr cs:[bx + hex_digits]
    mov     byte ptr [si], bl
    sub     si, 3
    pop     bx
    ret
hex_digits label byte
    db '0123456789ABCDEF'
