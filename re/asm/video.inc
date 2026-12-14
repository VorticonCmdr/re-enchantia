; Video  /  CS:7275h

cs_7275 label byte
    db 3 dup (0)
virtual_rows label byte
    row_offset = 0
    rept 200
        dw row_offset
        row_offset = row_offset + 112
    endm
screen_rows label byte
    row_offset = 0
    rept 200
        dw row_offset
        row_offset = row_offset + 80
    endm
cs_7598 label byte
    dw 0
cs_759A label byte
    dw 0

; ES selects the VGA page. Walk its saved rectangles and restore the controller mode.
; Save DS.
update_video_page:
    push    ds
    mov     ax, CURSE_DATA
    mov     ds, ax
    mov     ax, es
    cmp     ax, 0A001h
    jne     loc_75AE
    mov     bx, offset page_a_rects
    jmp     short loc_75B1
loc_75AE:
    mov     bx, offset page_b_rects
loc_75B1:
    mov     ax, word ptr [bx]
    mov     word ptr [bx], 0
    pop     ds
    or      ax, ax
    je      loc_7634
    mov     word ptr cs:[cs_759A], ax
    mov     dx, 3C4h
    mov     ax, 0F02h
    out     dx, ax
    mov     dx, 3CEh
    mov     al, 5
    out     dx, al
    inc     dx
    in      al, dx
    and     al, 0FCh
    or      al, 1
    out     dx, al
    inc     bx
    inc     bx
loc_75D6:
    mov     cx, ds
    mov     ax, CURSE_DATA
    mov     ds, ax
    mov     ax, word ptr [bx]
    sar     ax, 1
    sar     ax, 1
    mov     si, word ptr [bx + 2]
    shl     si, 1
    mov     di, si
    mov     si, word ptr cs:[si + screen_rows]
    mov     di, word ptr cs:[di + virtual_rows]
    add     si, ax
    add     di, ax
    mov     dx, word ptr [bx + 4]
    add     dx, 3
    shr     dx, 1
    shr     dx, 1
    test    word ptr [bx], 3
    je      loc_7609
    inc     dx
loc_7609:
    mov     ax, word ptr [bx + 6]
    mov     ds, cx
loc_760E:
    mov     cx, dx
    rep movsb
    add     si, 50h
    add     di, 70h
    sub     si, dx
    sub     di, dx
    dec     ax
    ja      loc_760E
    add     bx, 8
    dec     word ptr cs:[cs_759A]
    ja      loc_75D6
    mov     dx, 3CEh
    mov     al, 5
    out     dx, al
    inc     dx
    in      al, dx
    and     al, 0FCh
    out     dx, al
loc_7634:
    ret
    db 0

; DS:0 chunky pixels to ES:DI. AX width, BX rows, CX destination pitch in pixels.
; Rotate the sequencer mask across four planes.
copy_to_vga:
    shr     ax, 1
    shr     ax, 1
    mov     word ptr cs:[rect_left], ax
    shr     cx, 1
    shr     cx, 1
    sub     cx, ax
    mov     word ptr cs:[rect_width], cx
    mov     dx, 3C4h
    mov     al, 2
    out     dx, al
    inc     dx
    xor     si, si
loc_7652:
    mov     cx, word ptr cs:[rect_left]
loc_7657:
    mov     al, 1
    out     dx, al
    movsb
    dec     di
    shl     al, 1
    out     dx, al
    movsb
    dec     di
    shl     al, 1
    out     dx, al
    movsb
    dec     di
    shl     al, 1
    out     dx, al
    movsb
    loop    loc_7657
    add     di, word ptr cs:[rect_width]
    dec     bx
    ja      loc_7652
    ret
rect_left label byte
    dw 0
rect_width label byte
    dw 0

; DS:SI to ES:0 with source pitch CX. AX width, BX rows. Read one plane at a time
; through the VGA controller.
blit_to_virtual:
    shr     ax, 1
    shr     ax, 1
    mov     word ptr cs:[cs_76B8], ax
    shr     cx, 1
    shr     cx, 1
    sub     cx, ax
    mov     word ptr cs:[cs_76BA], cx
    mov     dx, 3CEh
    mov     al, 4
    out     dx, al
    inc     dx
    xor     di, di
loc_7695:
    mov     cx, word ptr cs:[cs_76B8]
loc_769A:
    xor     al, al
    out     dx, al
    movsb
    dec     si
    inc     al
    out     dx, al
    movsb
    dec     si
    inc     al
    out     dx, al
    movsb
    dec     si
    inc     al
    out     dx, al
    movsb
    loop    loc_769A
    add     si, word ptr cs:[cs_76BA]
    dec     bx
    ja      loc_7695
    ret
cs_76B8 label byte
    dw 0
cs_76BA label byte
    dw 0

; Copy screen rows with VGA latches. AX width, BX height, CX and DX strides. DS:SI
; source and ES:DI destination.
copy_screen_rows:
    shr     ax, 1
    shr     ax, 1
    mov     word ptr cs:[cs_770E], ax
    shr     cx, 1
    shr     cx, 1
    sub     cx, ax
    mov     word ptr cs:[cs_7710], cx
    shr     dx, 1
    shr     dx, 1
    sub     dx, ax
    mov     word ptr cs:[cs_7712], dx
    mov     dx, 3C4h
    mov     ax, 0F02h
    out     dx, ax
    mov     dx, 3CEh
    mov     al, 5
    out     dx, al
    inc     dx
    in      al, dx
    and     al, 0FCh
    or      al, 1
    out     dx, al
loc_76EE:
    mov     cx, word ptr cs:[cs_770E]
    rep movsb
    add     si, word ptr cs:[cs_7710]
    add     di, word ptr cs:[cs_7712]
    dec     bx
    ja      loc_76EE
    mov     dx, 3CEh
    mov     al, 5
    out     dx, al
    inc     dx
    in      al, dx
    and     al, 0FCh
    out     dx, al
    ret
cs_770E label byte
    dw 0
cs_7710 label byte
    dw 0
cs_7712 label byte
    dw 0

; Clear a rectangle at ES:DI. AX width, BX height, CX pitch. Restore VGA graphics mode
; on exit.
fill_rect:
    shr     ax, 1
    shr     ax, 1
    shr     cx, 1
    shr     cx, 1
    sub     cx, ax
    mov     si, cx
    shr     ax, 1
    mov     cx, ax
    mov     dx, 3CEh
    xor     ax, ax
    out     dx, ax
    mov     ax, 0F01h
    out     dx, ax
    mov     dx, 3C4h
    mov     ax, 0F02h
    out     dx, ax
    mov     dx, cx
loc_7737:
    mov     cx, dx
    rep stosw
    add     di, si
    dec     bx
    ja      loc_7737
    mov     dx, 3CFh
    xor     al, al
    out     dx, al
    ret

; Copy a region plane by plane. AX width, BL rows, CX pitch. Preserve the initial DI
; across plane changes.
blit_region_a:
    shr     ax, 1
    shr     ax, 1
    mov     word ptr cs:[cs_7791], ax
    mov     byte ptr cs:[cs_7793], bl
    shr     cx, 1
    shr     cx, 1
    sub     cx, ax
    mov     bx, cx
    mov     dx, 3C4h
    mov     al, 2
    out     dx, al
    inc     dx
    xor     si, si
    mov     byte ptr cs:[cs_7794], 4
    mov     al, 1
loc_776D:
    mov     dx, 3C5h
    out     dx, al
    push    di
    mov     ah, byte ptr cs:[cs_7793]
    mov     dx, word ptr cs:[cs_7791]
loc_777C:
    mov     cx, dx
    rep movsb
    add     di, bx
    dec     ah
    ja      loc_777C
    pop     di
    shl     al, 1
    dec     byte ptr cs:[cs_7794]
    ja      loc_776D
    ret
cs_7791 label byte
    dw 0
cs_7793 label byte
    db 0
cs_7794 label byte
    db 0

; Copy the opposite direction plane by plane. AX width, BL rows, CX pitch. Rewind SI
; between planes.
blit_region_b:
    shr     ax, 1
    shr     ax, 1
    mov     word ptr cs:[cs_77DF], ax
    mov     byte ptr cs:[cs_77E1], bl
    shr     cx, 1
    shr     cx, 1
    sub     cx, ax
    mov     bx, cx
    mov     dx, 3CEh
    mov     al, 4
    out     dx, al
    inc     dx
    xor     di, di
    xor     al, al
    mov     byte ptr cs:[cs_77E2], 4
loc_77BB:
    mov     dx, 3CFh
    out     dx, al
    push    si
    mov     ah, byte ptr cs:[cs_77E1]
    mov     dx, word ptr cs:[cs_77DF]
loc_77CA:
    mov     cx, dx
    rep movsb
    add     si, bx
    dec     ah
    ja      loc_77CA
    pop     si
    inc     al
    dec     byte ptr cs:[cs_77E2]
    ja      loc_77BB
    ret
cs_77DF label byte
    dw 0
cs_77E1 label byte
    db 0
cs_77E2 label byte
    dw 0

; DS:SI RGB triplets, AX steps, BX colors. Build fixed-point deltas and fade in sync
; with retrace. CF set on allocation failure. Save CX, DX, SI, DI, DS and ES.
transfer_palette:
    push    cx
    push    dx
    push    si
    push    di
    push    ds
    push    es
    mov     word ptr cs:[cs_787C], ax
    mov     word ptr cs:[cs_787A], bx
    mov     bx, 0F0h
    mov     ah, 48h
    int     21h
    jae     loc_77FF
    stc
    jmp     short loc_7873
loc_77FF:
    mov     es, ax
    xor     di, di
    mov     cx, word ptr cs:[cs_787A]
    add     cx, cx
    add     cx, word ptr cs:[cs_787A]
loc_780F:
    lodsb
    mov     ah, al
    xor     al, al
    stosw
    cwd
    div     word ptr cs:[cs_787C]
    stosw
    loop    loc_780F
    mov     ax, es
    mov     ds, ax
    mov     bx, word ptr cs:[cs_787C]
    mov     dx, 3DAh
loc_782A:
    xor     si, si
    mov     di, 0C00h
    mov     cx, word ptr cs:[cs_787A]
    add     cx, cx
    add     cx, word ptr cs:[cs_787A]
loc_783B:
    lodsw
    sub     ax, word ptr [si]
    mov     word ptr [si - 2], ax
    inc     si
    inc     si
    mov     al, ah
    stosb
    loop    loc_783B
    push    ax
    push    dx
    mov     dx, 3DAh
    in      al, dx
    test    al, 8
    je      loc_7857
loc_7852:
    in      al, dx
    test    al, 8
    jne     loc_7852
loc_7857:
    in      al, dx
    test    al, 8
    je      loc_7857
    pop     dx
    pop     ax
    mov     si, 0C00h
    xor     al, al
    mov     cx, word ptr cs:[cs_787A]
    call    write_dac
    dec     bx
    ja      loc_782A
    mov     ah, 49h
    int     21h
    clc
loc_7873:
    pop     es
    pop     ds
    pop     di
    pop     si
    pop     dx
    pop     cx
    ret
cs_787A label byte
    dw 0
cs_787C label byte
    dw 0

; AL first index, CX colors, DS:SI RGB triples. Advance SI by three per color and
; stream to the VGA DAC. Save DX.
write_dac:
    push    dx
    mov     dx, 3C8h
    out     dx, al
    inc     dx
loc_7884:
    lodsb
    out     dx, al
    lodsb
    out     dx, al
    lodsb
    out     dx, al
    loop    loc_7884
    pop     dx
    ret

; Nonzero AX modulus. Update the four-word CS state and return the remainder in AX.
; Save BX, CX and DX.
random_word:
    push    bx
    push    cx
    push    dx
    push    ax
    mov     ax, word ptr cs:[random_state]
    mov     bx, word ptr cs:[cs_78E0]
    mov     cx, word ptr cs:[cs_78E2]
    mov     dx, word ptr cs:[cs_78E4]
    shl     dx, 1
    rcl     cx, 1
    rcl     dx, 1
    rcl     cx, 1
    rcl     dx, 1
    rcl     cx, 1
    rcl     dx, 1
    clc
    sub     cx, 7
    jae     loc_78BA
    dec     dx
loc_78BA:
    xor     ax, cx
    xor     bx, dx
    mov     word ptr cs:[random_state], cx
    mov     word ptr cs:[cs_78E0], bx
    mov     word ptr cs:[cs_78E2], ax
    mov     word ptr cs:[cs_78E4], dx
    mov     ax, bx
    xor     dx, dx
    pop     bx
    div     bx
    mov     ax, dx
    pop     dx
    pop     cx
    pop     bx
    ret
