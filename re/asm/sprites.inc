; Sprites  /  CS:6B82h

; AX,BX,CX,DX are inclusive mouse bounds. Clip to the screen and update the pointer if
; the rectangle is valid. Save SI and DS.
clip_rectangle:
    push    si
    push    ds
    or      ax, ax
    jge     loc_6B8A
    xor     ax, ax
loc_6B8A:
    or      bx, bx
    jge     loc_6B90
    xor     bx, bx
loc_6B90:
    cmp     cx, 13Fh
    jle     loc_6B99
    mov     cx, 13Fh
loc_6B99:
    cmp     dx, 0C7h
    jle     loc_6BA2
    mov     dx, 0C7h
loc_6BA2:
    cmp     ax, cx
    jg      loc_6BF8
    cmp     bx, dx
    jg      loc_6BF8
    mov     si, CURSE_DATA
    mov     ds, si
    mov     word ptr [mouse_left], ax
    mov     word ptr [mouse_top], bx
    mov     word ptr [mouse_right], cx
    mov     word ptr [mouse_bottom], dx
    mov     ax, word ptr [mouse_x]
    cmp     ax, word ptr [mouse_left]
    jge     loc_6BCF
    mov     ax, word ptr [mouse_left]
    mov     word ptr [mouse_x], ax
    jmp     short loc_6BDB
loc_6BCF:
    cmp     ax, word ptr [mouse_right]
    jle     loc_6BDB
    mov     ax, word ptr [mouse_right]
    mov     word ptr [mouse_x], ax
loc_6BDB:
    mov     ax, word ptr [mouse_y]
    cmp     ax, word ptr [mouse_top]
    jge     loc_6BEC
    mov     ax, word ptr [mouse_top]
    mov     word ptr [mouse_y], ax
    jmp     short loc_6BF8
loc_6BEC:
    cmp     ax, word ptr [mouse_bottom]
    jle     loc_6BF8
    mov     ax, word ptr [mouse_bottom]
    mov     word ptr [mouse_y], ax
loc_6BF8:
    pop     ds
    pop     si
    ret
    db 0
scanlines label byte
    row_offset = 0
    rept 200
        dw row_offset
        row_offset = row_offset + 112
    endm

; DS:SI sprite, ES destination, AX drawing mode. Caller pushes Y then X and drops both
; words. Fourteen BP-local bytes. Save AX through DX, DI and BP.
draw_sprite:
    push    bp
    mov     bp, sp
    sub     sp, 0Eh
    push    ax
    push    bx
    push    cx
    push    dx
    push    di
    mov     word ptr [bp - 0Eh], ax
    lodsw
    mov     word ptr [bp - 2], ax
    lodsw
    mov     word ptr [bp - 4], ax
    lea     bx, [si + 6]
    mov     word ptr [bp - 6], bx
    lodsw
    add     ax, bx
    mov     word ptr [bp - 0Ch], ax
    lodsw
    add     ax, bx
    mov     word ptr [bp - 0Ah], ax
    lodsw
    add     ax, bx
    mov     word ptr [bp - 8], ax
    cmp     word ptr [bp - 0Eh], 0
    jne     loc_6DD8
    mov     ax, word ptr [bp + 4]
    cmp     ax, 13Fh
    jle     loc_6DCB
    jmp     near ptr loc_726C
loc_6DCB:
    add     ax, word ptr [bp - 2]
    cmp     ax, 0
    jg      loc_6DD6
    jmp     near ptr loc_726C
loc_6DD6:
    jmp     short loc_6DF5
loc_6DD8:
    mov     ax, word ptr [bp - 2]
    dec     ax
    add     word ptr [bp + 4], ax
    mov     ax, word ptr [bp + 4]
    cmp     ax, 0
    jge     loc_6DEA
    jmp     near ptr loc_726C
loc_6DEA:
    sub     ax, word ptr [bp - 2]
    cmp     ax, 13Fh
    jle     loc_6DF5
    jmp     near ptr loc_726C
loc_6DF5:
    mov     ax, word ptr [bp + 6]
    cmp     ax, 0C7h
    jle     loc_6E00
    jmp     near ptr loc_726C
loc_6E00:
    add     ax, word ptr [bp - 4]
    cmp     ax, 0
    jg      loc_6E0B
    jmp     near ptr loc_726C
loc_6E0B:
    sub     ax, 0C7h
    dec     ax
    jle     loc_6E14
    sub     word ptr [bp - 4], ax
loc_6E14:
    mov     ax, 0
    sub     ax, word ptr [bp + 6]
    jle     loc_6E7C
    sub     word ptr [bp - 4], ax
    mov     word ptr [bp + 6], 0
    push    ax
    push    ax
    push    ax
    mov     cx, ax
    mov     si, word ptr [bp - 6]
loc_6E2C:
    lodsb
    cbw
    or      ax, ax
    je      loc_6E38
    jl      loc_6E2C
    add     si, ax
    jmp     short loc_6E2C
loc_6E38:
    loop    loc_6E2C
    mov     word ptr [bp - 6], si
    pop     cx
    mov     si, word ptr [bp - 8]
loc_6E41:
    lodsb
    cbw
    or      ax, ax
    je      loc_6E4D
    jl      loc_6E41
    add     si, ax
    jmp     short loc_6E41
loc_6E4D:
    loop    loc_6E41
    mov     word ptr [bp - 8], si
    pop     cx
    mov     si, word ptr [bp - 0Ah]
loc_6E56:
    lodsb
    cbw
    or      ax, ax
    je      loc_6E62
    jl      loc_6E56
    add     si, ax
    jmp     short loc_6E56
loc_6E62:
    loop    loc_6E56
    mov     word ptr [bp - 0Ah], si
    pop     cx
    mov     si, word ptr [bp - 0Ch]
loc_6E6B:
    lodsb
    cbw
    or      ax, ax
    je      loc_6E77
    jl      loc_6E6B
    add     si, ax
    jmp     short loc_6E6B
loc_6E77:
    loop    loc_6E6B
    mov     word ptr [bp - 0Ch], si
loc_6E7C:
    cmp     word ptr [bp - 0Eh], 0
    jne     loc_6EA3
    mov     cx, word ptr [bp + 4]
    add     cx, word ptr [bp - 2]
    sub     cx, 13Fh
    dec     cx
    jle     loc_6E92
    sub     word ptr [bp - 2], cx
loc_6E92:
    mov     bx, 0
    sub     bx, word ptr [bp + 4]
    jge     loc_6E9C
    xor     bx, bx
loc_6E9C:
    mov     word ptr cs:[cs_7275], bx
    jmp     short loc_6EC1
loc_6EA3:
    mov     cx, word ptr [bp - 2]
    sub     cx, word ptr [bp + 4]
    add     cx, -1
    jle     loc_6EB1
    sub     word ptr [bp - 2], cx
loc_6EB1:
    mov     bx, word ptr [bp + 4]
    sub     bx, 13Fh
    jge     loc_6EBC
    xor     bx, bx
loc_6EBC:
    mov     word ptr cs:[cs_7275], bx
loc_6EC1:
    cmp     byte ptr cs:[cs_0BF7], 0
    je      loc_6F1E
    push    ds
    mov     ax, es
    cmp     ax, 0A001h
    jne     loc_6ED6
    mov     di, offset page_a_rects
    jmp     short loc_6ED9
loc_6ED6:
    mov     di, offset page_b_rects
loc_6ED9:
    mov     ax, CURSE_DATA
    mov     ds, ax
    mov     ax, word ptr [di]
    inc     word ptr [di]
    shl     ax, 1
    shl     ax, 1
    inc     ax
    shl     ax, 1
    add     di, ax
    mov     ax, word ptr [bp + 6]
    mov     word ptr [di + 2], ax
    mov     ax, word ptr [bp - 2]
    sub     ax, word ptr cs:[cs_7275]
    mov     word ptr [di + 4], ax
    mov     ax, word ptr [bp - 4]
    mov     word ptr [di + 6], ax
    cmp     word ptr [bp - 0Eh], 0
    jne     loc_6F14
    mov     ax, word ptr [bp + 4]
    add     ax, word ptr cs:[cs_7275]
    mov     word ptr [di], ax
    jmp     short loc_6F1D
loc_6F14:
    mov     ax, word ptr [bp + 4]
    sub     ax, word ptr [bp - 2]
    inc     ax
    mov     word ptr [di], ax
loc_6F1D:
    pop     ds
loc_6F1E:
    mov     di, word ptr [bp + 6]
    shl     di, 1
    mov     di, word ptr cs:[di + scanlines]
    mov     ax, word ptr [bp + 4]
    sar     ax, 1
    sar     ax, 1
    add     di, ax
    push    word ptr [bp - 0Ch]
    push    word ptr [bp - 0Ah]
    push    word ptr [bp - 8]
    push    word ptr [bp - 6]
    cmp     word ptr [bp - 0Eh], 0
    jne     loc_6F50
    or      bx, bx
    jg      loc_6FB1
    or      cx, cx
    jle     loc_6F4E
    jmp     near ptr loc_7039
loc_6F4E:
    jmp     short loc_6F61
loc_6F50:
    or      bx, bx
    jle     loc_6F57
    jmp     near ptr loc_7137
loc_6F57:
    or      cx, cx
    jle     loc_6F5E
    jmp     near ptr loc_71C0
loc_6F5E:
    jmp     near ptr loc_70E2
loc_6F61:
    mov     dx, 3C4h
    mov     al, 2
    out     dx, al
    mov     cx, word ptr [bp + 4]
    and     cx, 3
    mov     al, 1
    shl     al, cl
    mov     cx, 4
loc_6F74:
    pop     si
    push    cx
    push    di
    mov     dx, 3C5h
    out     dx, al
    push    ax
    mov     bx, word ptr [bp - 4]
    xor     ah, ah
    mov     dx, di
loc_6F83:
    mov     di, dx
    lodsb
    or      al, al
    je      loc_6F9A
    jg      loc_6F91
    neg     al
loc_6F8E:
    add     di, ax
    lodsb
loc_6F91:
    mov     cx, ax
    rep movsb
    lodsb
    neg     al
    jne     loc_6F8E
loc_6F9A:
    add     dx, 70h
    dec     bx
    ja      loc_6F83
    pop     ax
    pop     di
    shl     al, 1
    cmp     al, 10h
    jne     loc_6FAB
    mov     al, 1
    inc     di
loc_6FAB:
    pop     cx
    loop    loc_6F74
    jmp     near ptr loc_726C
loc_6FB1:
    mov     dx, 3C4h
    mov     al, 2
    out     dx, al
    mov     cx, word ptr [bp + 4]
    and     cx, 3
    mov     al, 1
    shl     al, cl
    mov     cx, 4
    mov     bx, word ptr cs:[cs_7275]
    add     bx, 3
loc_6FCC:
    pop     si
    push    cx
    push    di
    mov     dx, 3C5h
    out     dx, al
    push    ax
    mov     cx, word ptr [bp - 4]
    xor     ah, ah
    push    bx
    shr     bx, 1
    shr     bx, 1
    mov     dx, di
loc_6FE0:
    mov     di, dx
    push    bx
    push    cx
    lodsb
    or      al, al
    je      loc_701F
    jl      loc_700C
loc_6FEB:
    or      bx, bx
    je      loc_7003
    cmp     ax, bx
    ja      loc_6FFB
    add     si, ax
    add     di, ax
    sub     bx, ax
    jmp     short loc_7007
loc_6FFB:
    sub     ax, bx
    add     si, bx
    add     di, bx
    xor     bx, bx
loc_7003:
    mov     cx, ax
    rep movsb
loc_7007:
    lodsb
    or      al, al
    je      loc_701F
loc_700C:
    neg     al
    add     di, ax
    or      bx, bx
    je      loc_701A
    sub     bx, ax
    jge     loc_701A
    xor     bx, bx
loc_701A:
    lodsb
    or      al, al
    jne     loc_6FEB
loc_701F:
    add     dx, 70h
    pop     cx
    pop     bx
    loop    loc_6FE0
    pop     bx
    dec     bx
    pop     ax
    pop     di
    shl     al, 1
    cmp     al, 10h
    jne     loc_7033
    mov     al, 1
    inc     di
loc_7033:
    pop     cx
    loop    loc_6FCC
    jmp     near ptr loc_726C
loc_7039:
    mov     dx, 3C4h
    mov     al, 2
    out     dx, al
    mov     cx, word ptr [bp + 4]
    and     cx, 3
    mov     al, 1
    shl     al, cl
    mov     cx, 4
    mov     bx, word ptr [bp - 2]
    add     bx, 3
loc_7052:
    pop     si
    push    cx
    push    di
    mov     dx, 3C5h
    out     dx, al
    push    ax
    mov     cx, word ptr [bp - 4]
    xor     ah, ah
    push    bx
    shr     bx, 1
    shr     bx, 1
    je      loc_70CA
    mov     dx, di
loc_7068:
    mov     di, dx
    push    bx
    push    cx
    lodsb
    or      al, al
    je      loc_70C3
    jl      loc_70A8
loc_7073:
    cmp     ax, bx
    jle     loc_708D
    mov     cx, bx
    rep movsb
    add     si, ax
    sub     si, bx
loc_707F:
    lodsb
    cbw
    or      ax, ax
    je      loc_708B
    jl      loc_707F
    add     si, ax
    jmp     short loc_707F
loc_708B:
    jmp     short loc_70C3
loc_708D:
    mov     cx, ax
    rep movsb
    sub     bx, ax
    jg      loc_70A3
loc_7095:
    lodsb
    cbw
    or      ax, ax
    je      loc_70A1
    jl      loc_7095
    add     si, ax
    jmp     short loc_7095
loc_70A1:
    jmp     short loc_70C3
loc_70A3:
    lodsb
    or      al, al
    je      loc_70C3
loc_70A8:
    neg     al
    add     di, ax
    sub     bx, ax
    jg      loc_70BE
loc_70B0:
    lodsb
    cbw
    or      ax, ax
    je      loc_70BC
    jl      loc_70B0
    add     si, ax
    jmp     short loc_70B0
loc_70BC:
    jmp     short loc_70C3
loc_70BE:
    lodsb
    or      al, al
    jne     loc_7073
loc_70C3:
    add     dx, 70h
    pop     cx
    pop     bx
    loop    loc_7068
loc_70CA:
    pop     bx
    dec     bx
    pop     ax
    pop     di
    shl     al, 1
    cmp     al, 10h
    jne     loc_70D7
    mov     al, 1
    inc     di
loc_70D7:
    pop     cx
    loop    loc_70DC
    jmp     short loc_70DF
loc_70DC:
    jmp     near ptr loc_7052
loc_70DF:
    jmp     near ptr loc_726C
loc_70E2:
    mov     dx, 3C4h
    mov     al, 2
    out     dx, al
    mov     cx, word ptr [bp + 4]
    and     cx, 3
    mov     al, 1
    shl     al, cl
    mov     cx, 4
loc_70F5:
    pop     si
    push    cx
    push    di
    mov     dx, 3C5h
    out     dx, al
    push    ax
    mov     bx, word ptr [bp - 4]
    xor     ah, ah
    mov     dx, di
loc_7104:
    mov     di, dx
    lodsb
    or      al, al
    je      loc_7122
    jl      loc_7119
loc_710D:
    mov     cx, ax
loc_710F:
    movsb
    dec     di
    dec     di
    loop    loc_710F
    lodsb
    or      al, al
    je      loc_7122
loc_7119:
    neg     al
    sub     di, ax
    lodsb
    or      al, al
    jne     loc_710D
loc_7122:
    add     dx, 70h
    dec     bx
    ja      loc_7104
    pop     ax
    pop     di
    shr     al, 1
    jae     loc_7131
    mov     al, 8
    dec     di
loc_7131:
    pop     cx
    loop    loc_70F5
    jmp     near ptr loc_726C
loc_7137:
    mov     dx, 3C4h
    mov     al, 2
    out     dx, al
    mov     cx, word ptr [bp + 4]
    and     cx, 3
    mov     al, 1
    shl     al, cl
    mov     cx, 4
    mov     bx, word ptr cs:[cs_7275]
    add     bx, 3
loc_7152:
    pop     si
    push    cx
    push    di
    mov     dx, 3C5h
    out     dx, al
    push    ax
    mov     cx, word ptr [bp - 4]
    xor     ah, ah
    push    bx
    shr     bx, 1
    shr     bx, 1
    mov     dx, di
loc_7166:
    mov     di, dx
    push    bx
    push    cx
    lodsb
    or      al, al
    je      loc_71A8
    jl      loc_7195
loc_7171:
    or      bx, bx
    je      loc_7189
    cmp     ax, bx
    ja      loc_7181
    add     si, ax
    sub     di, ax
    sub     bx, ax
    jmp     short loc_7190
loc_7181:
    sub     ax, bx
    add     si, bx
    sub     di, bx
    xor     bx, bx
loc_7189:
    mov     cx, ax
loc_718B:
    movsb
    dec     di
    dec     di
    loop    loc_718B
loc_7190:
    lodsb
    or      al, al
    je      loc_71A8
loc_7195:
    neg     al
    sub     di, ax
    or      bx, bx
    je      loc_71A3
    sub     bx, ax
    jge     loc_71A3
    xor     bx, bx
loc_71A3:
    lodsb
    or      al, al
    jne     loc_7171
loc_71A8:
    add     dx, 70h
    pop     cx
    pop     bx
    loop    loc_7166
    pop     bx
    dec     bx
    pop     ax
    pop     di
    shr     al, 1
    jae     loc_71BA
    mov     al, 8
    dec     di
loc_71BA:
    pop     cx
    loop    loc_7152
    jmp     near ptr loc_726C
loc_71C0:
    mov     dx, 3C4h
    mov     al, 2
    out     dx, al
    mov     cx, word ptr [bp + 4]
    and     cx, 3
    mov     al, 1
    shl     al, cl
    mov     cx, 4
    mov     bx, word ptr [bp - 2]
    add     bx, 3
loc_71D9:
    pop     si
    push    cx
    push    di
    mov     dx, 3C5h
    out     dx, al
    push    ax
    mov     cx, word ptr [bp - 4]
    xor     ah, ah
    push    bx
    shr     bx, 1
    shr     bx, 1
    je      loc_7257
    mov     dx, di
loc_71EF:
    mov     di, dx
    push    bx
    push    cx
    lodsb
    or      al, al
    je      loc_7250
    jl      loc_7235
loc_71FA:
    cmp     ax, bx
    jle     loc_7217
    mov     cx, bx
loc_7200:
    movsb
    dec     di
    dec     di
    loop    loc_7200
    add     si, ax
    sub     si, bx
loc_7209:
    lodsb
    cbw
    or      ax, ax
    je      loc_7215
    jl      loc_7209
    add     si, ax
    jmp     short loc_7209
loc_7215:
    jmp     short loc_7250
loc_7217:
    mov     cx, ax
loc_7219:
    movsb
    dec     di
    dec     di
    loop    loc_7219
    sub     bx, ax
    jg      loc_7230
loc_7222:
    lodsb
    cbw
    or      ax, ax
    je      loc_722E
    jl      loc_7222
    add     si, ax
    jmp     short loc_7222
loc_722E:
    jmp     short loc_7250
loc_7230:
    lodsb
    or      al, al
    je      loc_7250
loc_7235:
    neg     al
    sub     di, ax
    sub     bx, ax
    jg      loc_724B
loc_723D:
    lodsb
    cbw
    or      ax, ax
    je      loc_7249
    jl      loc_723D
    add     si, ax
    jmp     short loc_723D
loc_7249:
    jmp     short loc_7250
loc_724B:
    lodsb
    or      al, al
    jne     loc_71FA
loc_7250:
    add     dx, 70h
    pop     cx
    pop     bx
    loop    loc_71EF
loc_7257:
    pop     bx
    dec     bx
    pop     ax
    pop     di
    shr     al, 1
    jae     loc_7262
    mov     al, 8
    dec     di
loc_7262:
    pop     cx
    loop    loc_7267
    jmp     short loc_726A
loc_7267:
    jmp     near ptr loc_71D9
loc_726A:
    jmp     short $+2
loc_726C:
    pop     di
    pop     dx
    pop     cx
    pop     bx
    pop     ax
    mov     sp, bp
    pop     bp
    ret
