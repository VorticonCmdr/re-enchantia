; Menus  /  CS:D58Ah

; Fatal exit. Restore input and display state and terminate through DOS.
exit_to_dos:
    mov     ds, word ptr cs:[saved_data_segment]
    mov     ax, 20h
    mov     bx, 100h
    mov     si, offset scene_palette
    call    transfer_palette
    mov     dx, 3C4h
    mov     ax, 0F02h
    out     dx, ax
    mov     ax, 0A000h
    mov     es, ax
    xor     di, di
    xor     ax, ax
    mov     cx, 8000h
    rep stosw
    mov     cx, 5Fh
    mov     bx, 6Ch
    mov     di, offset memory_error
    call    draw_icon_strip
    mov     dx, 3D4h
    mov     ax, 0Ch
    out     dx, ax
    inc     al
    out     dx, ax
    push    ax
    push    dx
    mov     dx, 3DAh
    in      al, dx
    test    al, 8
    je      loc_D5D5
loc_D5D0:
    in      al, dx
    test    al, 8
    jne     loc_D5D0
loc_D5D5:
    in      al, dx
    test    al, 8
    je      loc_D5D5
    pop     dx
    pop     ax
    mov     cx, 100h
    xor     al, al
    mov     ds, word ptr cs:[saved_data_segment]
    mov     si, offset scene_palette
    call    write_dac
    mov     byte ptr [last_scancode], 0FFh
loc_D5F1:
    cmp     byte ptr [input_device], 1
    jne     loc_D603
    call    poll_mouse
    test    bx, 3
    jne     loc_D618
    jmp     short loc_D611
loc_D603:
    cmp     byte ptr [input_device], 2
    jne     loc_D611
    call    update_joystick
    or      bl, bl
    jne     loc_D618
loc_D611:
    cmp     byte ptr [last_scancode], 0FFh
    je      loc_D5F1
loc_D618:
    call    restore_keyboard
    call    restore_joystick_timer
    mov     ax, 4C00h
    int     21h

; DS:SI caption coordinates and glyph stream. Ten BP-local bytes. Preserve BP, DS and
; ES. FFh separates rows and FEh ends the caption.
draw_caption:
    push    bp
    mov     bp, sp
    sub     sp, 0Ah
    push    ds
    push    es
    lodsw
    mov     word ptr [bp - 6], ax
    neg     ax
    add     ax, 140h
    shr     ax, 1
    mov     word ptr [bp - 2], ax
    lodsw
    mov     word ptr [bp - 8], ax
    neg     ax
    add     ax, 0C8h
    shr     ax, 1
    mov     word ptr [bp - 4], ax
    push    si
    mov     ax, 70h
    mul     word ptr [bp - 4]
    mov     word ptr [bp - 0Ah], ax
    mov     ax, word ptr [bp - 2]
    shr     ax, 1
    shr     ax, 1
    add     word ptr [bp - 0Ah], ax
    mov     ax, word ptr cs:[other_page]
    xor     ax, 586h
    mov     ds, ax
    mov     es, word ptr cs:[cs_D586]
    mov     si, word ptr [bp - 0Ah]
    mov     ax, word ptr [bp - 6]
    mov     bx, word ptr [bp - 8]
    mov     cx, 1C0h
    call    blit_region_b
    mov     ax, word ptr cs:[other_page]
    xor     ax, 586h
    mov     es, ax
    mov     di, word ptr [bp - 0Ah]
    mov     ax, word ptr [bp - 6]
    mov     bx, word ptr [bp - 8]
    mov     cx, 1C0h
    call    fill_rect
    mov     ds, word ptr cs:[saved_data_segment]
    mov     cx, word ptr [bp - 4]
    add     cx, 5
    mov     bx, word ptr [bp - 2]
    add     bx, 8
    pop     di
    call    draw_icon_strip
    mov     ds, word ptr cs:[saved_data_segment]
    mov     byte ptr [last_scancode], 0FFh
loc_D6AF:
    cmp     byte ptr [input_device], 1
    jne     loc_D6C5
    call    poll_mouse
    test    bl, 1
    jne     loc_D6F1
    test    bl, 2
    jne     loc_D6ED
    jmp     short loc_D6DB
loc_D6C5:
    cmp     byte ptr [input_device], 2
    jne     loc_D6DB
    call    update_joystick
    test    bl, 1
    jne     loc_D6F1
    test    bl, 2
    jne     loc_D6ED
    or      bl, bl
loc_D6DB:
    cmp     byte ptr [last_scancode], 0FFh
    je      loc_D6AF
    mov     al, byte ptr [last_scancode]
    cbw
    mov     bx, ax
    mov     byte ptr [bx + key_down], 0
loc_D6ED:
    stc
    pushf
    jmp     short loc_D6F3
loc_D6F1:
    clc
    pushf
loc_D6F3:
    mov     ds, word ptr cs:[cs_D586]
    mov     ax, word ptr cs:[other_page]
    xor     ax, 586h
    mov     es, ax
    mov     di, word ptr [bp - 0Ah]
    mov     ax, word ptr [bp - 6]
    mov     bx, word ptr [bp - 8]
    mov     cx, 1C0h
    call    blit_region_a
    popf
    pop     es
    pop     ds
    mov     sp, bp
    pop     bp
    ret

; Allocate and populate interface buffers from the menu, icon and font files. Save DS.
; Exit on allocation failure.
load_menu_assets:
    push    ds
    mov     ds, word ptr cs:[saved_data_segment]
    mov     bx, 281h
    mov     ah, 48h
    int     21h
    jae     loc_D729
    jmp     near ptr exit_to_dos
loc_D729:
    mov     word ptr cs:[cs_D580], ax
    mov     bx, 281h
    mov     ah, 48h
    int     21h
    jae     loc_D739
    jmp     near ptr exit_to_dos
loc_D739:
    mov     word ptr cs:[cs_D584], ax
    mov     bx, 460h
    mov     ah, 48h
    int     21h
    jae     loc_D749
    jmp     near ptr exit_to_dos
loc_D749:
    mov     word ptr cs:[cs_D586], ax
    push    ds
    mov     dx, offset file_icons_spr
    mov     ah, 4Eh
    xor     cx, cx
    int     21h
    jb      loc_D7BD
    mov     ah, 2Fh
    int     21h
    mov     si, word ptr es:[bx + 1Ah]
    mov     di, word ptr es:[bx + 1Ch]
    mov     bx, si
    mov     ax, di
    add     bx, 0Fh
    adc     ax, 0
    shr     ax, 1
    rcr     bx, 1
    shr     ax, 1
    rcr     bx, 1
    shr     ax, 1
    rcr     bx, 1
    shr     ax, 1
    rcr     bx, 1
    mov     ah, 48h
    int     21h
    jb      loc_D7BD
    mov     word ptr cs:[cs_D57A], ax
    mov     ax, 3D00h
    int     21h
    jb      loc_D7BD
    mov     bx, ax
    push    si
    mov     si, word ptr cs:[cs_D57A]
    xor     dx, dx
    shl     di, 1
    je      loc_D7B0
loc_D79E:
    mov     cx, 8000h
    mov     ds, si
    mov     ah, 3Fh
    int     21h
    jb      loc_D7BD
    add     si, 800h
    dec     di
    ja      loc_D79E
loc_D7B0:
    pop     cx
    mov     ds, si
    mov     ah, 3Fh
    int     21h
    jb      loc_D7BD
    mov     ah, 3Eh
    int     21h
loc_D7BD:
    pop     ds
    push    ds
    mov     dx, offset file_font_spr
    mov     ah, 4Eh
    xor     cx, cx
    int     21h
    jb      loc_D82E
    mov     ah, 2Fh
    int     21h
    mov     si, word ptr es:[bx + 1Ah]
    mov     di, word ptr es:[bx + 1Ch]
    mov     bx, si
    mov     ax, di
    add     bx, 0Fh
    adc     ax, 0
    shr     ax, 1
    rcr     bx, 1
    shr     ax, 1
    rcr     bx, 1
    shr     ax, 1
    rcr     bx, 1
    shr     ax, 1
    rcr     bx, 1
    mov     ah, 48h
    int     21h
    jb      loc_D82E
    mov     word ptr cs:[cs_D57C], ax
    mov     ax, 3D00h
    int     21h
    jb      loc_D82E
    mov     bx, ax
    push    si
    mov     si, word ptr cs:[cs_D57C]
    xor     dx, dx
    shl     di, 1
    je      loc_D821
loc_D80F:
    mov     cx, 8000h
    mov     ds, si
    mov     ah, 3Fh
    int     21h
    jb      loc_D82E
    add     si, 800h
    dec     di
    ja      loc_D80F
loc_D821:
    pop     cx
    mov     ds, si
    mov     ah, 3Fh
    int     21h
    jb      loc_D82E
    mov     ah, 3Eh
    int     21h
loc_D82E:
    pop     ds
    mov     dx, offset file_menu_dat
    mov     ax, 3D00h
    int     21h
    mov     bx, ax
    mov     cx, 75Dh
    mov     ds, word ptr cs:[cs_D580]
    xor     dx, dx
    mov     ah, 3Fh
    int     21h
    mov     ah, 3Eh
    int     21h
    mov     es, word ptr cs:[cs_D580]
    call    unpack_rnc1
    pop     ds
    ret

; Release the interface buffers via DOS. ES follows the current block.
free_menu_assets:
    mov     es, word ptr cs:[cs_D57C]
    mov     ah, 49h
    int     21h
    mov     es, word ptr cs:[cs_D57A]
    mov     ah, 49h
    int     21h
    mov     es, word ptr cs:[cs_D580]
    mov     ah, 49h
    int     21h
    mov     es, word ptr cs:[cs_D586]
    mov     ah, 49h
    int     21h
    ret

; DS:DI icon sequence. BX and CX locate the strip. Each sprite draw uses two caller-
; cleaned coordinates. Save BX.
draw_icon_strip:
    sub     cx, 0Ah
    push    bx
loc_D87E:
    add     cx, 0Ah
    pop     bx
    push    bx
loc_D883:
    mov     ds, word ptr cs:[saved_data_segment]
    mov     al, byte ptr [di]
    inc     di
    or      al, al
    jge     loc_D897
    cmp     al, 0FFh
    je      loc_D87E
    cmp     al, 0FEh
    je      loc_D8C2
loc_D897:
    cbw
    mov     si, ax
    mov     al, byte ptr [si + state_B6B4]
    or      al, al
    jl      loc_D8BD
    push    cx
    push    bx
    cbw
    shl     ax, 1
    mov     si, ax
    mov     ax, word ptr cs:[cs_D57C]
    mov     ds, ax
    add     ax, word ptr [si]
    mov     ds, ax
    xor     si, si
    xor     ax, ax
    call    draw_sprite
    add     sp, 4
loc_D8BD:
    add     bx, 8
    jmp     short loc_D883
loc_D8C2:
    pop     bx
    ret

; Update the selected icon on the menu page using the stored cursor position. Save DS
; and ES.
update_menu_selection:
    push    ds
    push    es
    mov     ds, word ptr cs:[saved_data_segment]
    mov     si, word ptr [selected_icon]
    mov     ds, word ptr cs:[cs_D582]
    mov     es, word ptr cs:[cs_D584]
    mov     ax, 140h
    mov     bx, 20h
    mov     cx, 1C0h
    call    blit_to_virtual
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
    mov     ds, word ptr cs:[saved_data_segment]
    mov     es, word ptr cs:[cs_D582]
    mov     ah, 8
    mov     bl, 4
    cmp     word ptr [selected_icon], 0
    je      loc_D94E
    mov     ds, word ptr cs:[cs_D57E]
    mov     di, 5780h
loc_D916:
    xor     si, si
    sub     di, 1C0h
    push    ax
    push    dx
    mov     dx, 3DAh
    in      al, dx
    test    al, 8
    je      loc_D92B
loc_D926:
    in      al, dx
    test    al, 8
    jne     loc_D926
loc_D92B:
    in      al, dx
    test    al, 8
    je      loc_D92B
    pop     dx
    pop     ax
    push    di
    mov     bh, bl
loc_D935:
    mov     cx, 50h
    rep movsb
    add     si, 20h
    add     di, 20h
    dec     bh
    ja      loc_D935
    pop     di
    add     bl, 4
    dec     ah
    ja      loc_D916
    jmp     short loc_D991
loc_D94E:
    mov     ds, word ptr cs:[cs_D57E]
    mov     si, 0E00h
loc_D956:
    sub     si, 1C0h
    xor     di, di
    push    ax
    push    dx
    mov     dx, 3DAh
    in      al, dx
    test    al, 8
    je      loc_D96B
loc_D966:
    in      al, dx
    test    al, 8
    jne     loc_D966
loc_D96B:
    in      al, dx
    test    al, 8
    je      loc_D96B
    pop     dx
    pop     ax
    mov     cx, 1000h
loc_D975:
    loop    loc_D975
    push    si
    mov     bh, bl
loc_D97A:
    mov     cx, 50h
    rep movsb
    add     si, 20h
    add     di, 20h
    dec     bh
    ja      loc_D97A
    pop     si
    add     bl, 4
    dec     ah
    jg      loc_D956
loc_D991:
    mov     dx, 3CEh
    mov     al, 5
    out     dx, al
    inc     dx
    in      al, dx
    and     al, 0FCh
    out     dx, al
    pop     es
    pop     ds
    ret

; Populate the menu page and configure its visible region. Save DS and ES.
draw_menu_bar:
    push    ds
    push    es
    mov     ds, word ptr cs:[cs_D584]
    mov     es, word ptr cs:[cs_D57E]
    xor     di, di
    mov     ax, 140h
    mov     bx, 20h
    mov     cx, 1C0h
    call    copy_to_vga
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
    mov     ds, word ptr cs:[saved_data_segment]
    mov     es, word ptr cs:[cs_D582]
    mov     ah, 8
    mov     bl, 1Ch
    cmp     word ptr [selected_icon], 0
    jne     loc_D9E5
    jmp     near ptr loc_DA6C
loc_D9E5:
    std
loc_D9E6:
    push    ax
    push    dx
    mov     dx, 3DAh
    in      al, dx
    test    al, 8
    je      loc_D9F5
loc_D9F0:
    in      al, dx
    test    al, 8
    jne     loc_D9F0
loc_D9F5:
    in      al, dx
    test    al, 8
    je      loc_D9F5
    pop     dx
    pop     ax
    mov     ds, word ptr cs:[cs_D582]
    mov     si, 559Fh
    mov     di, offset motion_575F
    mov     bh, bl
loc_DA09:
    mov     cx, 50h
    rep movsb
    sub     si, 20h
    sub     di, 20h
    dec     bh
    ja      loc_DA09
    mov     ds, word ptr cs:[cs_D57E]
    sub     si, 47C0h
    mov     bh, 4
loc_DA23:
    mov     cx, 50h
    rep movsb
    sub     si, 20h
    sub     di, 20h
    dec     bh
    ja      loc_DA23
    sub     bl, 4
    ja      loc_D9E6
    push    ax
    push    dx
    mov     dx, 3DAh
    in      al, dx
    test    al, 8
    je      loc_DA46
loc_DA41:
    in      al, dx
    test    al, 8
    jne     loc_DA41
loc_DA46:
    in      al, dx
    test    al, 8
    je      loc_DA46
    pop     dx
    pop     ax
    mov     ds, word ptr cs:[cs_D57E]
    mov     si, 0DDFh
    mov     di, offset motion_575F
    mov     bh, 4
loc_DA5A:
    mov     cx, 50h
    rep movsb
    sub     si, 20h
    sub     di, 20h
    dec     bh
    ja      loc_DA5A
    cld
    jmp     short loc_DAD4
loc_DA6C:
    push    ax
    push    dx
    mov     dx, 3DAh
    in      al, dx
    test    al, 8
    je      loc_DA7B
loc_DA76:
    in      al, dx
    test    al, 8
    jne     loc_DA76
loc_DA7B:
    in      al, dx
    test    al, 8
    je      loc_DA7B
    pop     dx
    pop     ax
    mov     ds, word ptr cs:[cs_D582]
    mov     si, 1C0h
    xor     di, di
    mov     bh, bl
loc_DA8E:
    mov     cx, 50h
    rep movsb
    add     si, 20h
    add     di, 20h
    dec     bh
    ja      loc_DA8E
    mov     ds, word ptr cs:[cs_D57E]
    mov     si, di
    mov     bh, 4
loc_DAA6:
    mov     cx, 50h
    rep movsb
    add     si, 20h
    add     di, 20h
    dec     bh
    ja      loc_DAA6
    sub     bl, 4
    ja      loc_DA6C
    mov     ds, word ptr cs:[cs_D57E]
    xor     si, si
    xor     di, di
    mov     bh, 4
loc_DAC5:
    mov     cx, 50h
    rep movsb
    add     si, 20h
    add     di, 20h
    dec     bh
    ja      loc_DAC5
loc_DAD4:
    mov     dx, 3CEh
    mov     al, 5
    out     dx, al
    inc     dx
    in      al, dx
    and     al, 0FCh
    out     dx, al
    pop     es
    pop     ds
    ret

; Process the action bar on the opposite page. Dispatch through the selected callback
; and wait for retrace before flipping. Save DS and ES.
run_menu:
    push    ds
    push    es
    mov     ax, word ptr cs:[other_page]
    xor     ax, 586h
    mov     word ptr cs:[cs_D582], ax
    mov     es, word ptr cs:[cs_D582]
    call    select_page_state
    mov     byte ptr cs:[cs_0BF7], 0
    mov     ds, word ptr cs:[saved_data_segment]
    mov     word ptr [state_1A36], 0
    mov     word ptr [state_1A3C], 0
    mov     word ptr [state_1A42], 0
    call    reset_menu_icons
    mov     ds, word ptr cs:[saved_data_segment]
    mov     word ptr [state_B63A], 1
    mov     word ptr [state_B63C], 0
    mov     byte ptr [state_B607], 0
    cmp     byte ptr [input_device], 1
    jne     loc_DB49
    call    poll_mouse
    mov     word ptr [selected_x], cx
    cmp     dx, 64h
    jge     loc_DB44
    xor     ax, ax
    jmp     short loc_DB4B
loc_DB44:
    mov     ax, 4980h
    jmp     short loc_DB4B
loc_DB49:
    xor     ax, ax
loc_DB4B:
    mov     word ptr [selected_icon], ax
    jmp     short $+2
loc_DB50:
    call    update_menu_selection
loc_DB53:
    mov     ds, word ptr cs:[saved_data_segment]
    inc     byte ptr [state_B607]
    dec     word ptr [state_B63A]
    ja      loc_DB8E
    mov     word ptr [state_B63A], 4
    mov     ax, word ptr [state_B63C]
    mov     bx, ax
    shl     bx, 1
    add     bx, ax
    lea     si, [bx + state_B63E]
    inc     ax
    cmp     ax, 18h
    jl      loc_DB7D
    xor     ax, ax
loc_DB7D:
    mov     word ptr [state_B63C], ax
    mov     dx, 3C8h
    mov     al, 0FFh
    out     dx, al
    inc     dx
    lodsw
    out     dx, al
    mov     al, ah
    out     dx, al
    lodsb
    out     dx, al
loc_DB8E:
    mov     es, word ptr cs:[cs_D582]
    mov     dx, 3C4h
    mov     al, 2
    out     dx, al
    inc     dx
    mov     di, word ptr [selected_x]
    nosmart    ; preserve the full word immediate
    and     di, 0FFE0h
    smart
    shr     di, 1
    shr     di, 1
    add     di, word ptr [selected_icon]
    add     di, 150h
    mov     ah, 0FFh
    mov     al, 8
    out     dx, al
    mov     al, ah
    stosb
    mov     al, 0Fh
    out     dx, al
    mov     cx, 6
    mov     al, ah
    rep stosb
    mov     al, 1
    out     dx, al
    mov     al, ah
    stosb
    mov     cx, 18h
loc_DBC9:
    add     di, 68h
    mov     al, 8
    out     dx, al
    mov     al, ah
    stosb
    add     di, 6
    mov     al, 1
    out     dx, al
    mov     al, ah
    stosb
    loop    loc_DBC9
    add     di, 68h
    mov     al, 8
    out     dx, al
    mov     al, ah
    stosb
    mov     al, 0Fh
    out     dx, al
    mov     cx, 6
    mov     al, ah
    rep stosb
    mov     al, 1
    out     dx, al
    mov     al, ah
    stosb
    mov     es, word ptr cs:[cs_D582]
    mov     ds, word ptr cs:[saved_data_segment]
    mov     ax, word ptr [selected_x]
    mov     bx, 10h
    cmp     word ptr [selected_icon], 0
    je      loc_DC11
    add     bx, 0A8h
loc_DC11:
    call    update_cursor
    push    ax
    push    dx
    mov     dx, 3DAh
    in      al, dx
    test    al, 8
    je      loc_DC23
loc_DC1E:
    in      al, dx
    test    al, 8
    jne     loc_DC1E
loc_DC23:
    in      al, dx
    test    al, 8
    je      loc_DC23
    pop     dx
    pop     ax
    mov     es, word ptr cs:[cs_D582]
    call    select_page_state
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
    mov     ds, word ptr cs:[saved_data_segment]
    mov     si, 150h
    mov     di, 150h
    add     di, word ptr [selected_icon]
    mov     ax, word ptr [selected_x]
    and     ax, 0FFE0h
    shr     ax, 1
    shr     ax, 1
    add     si, ax
    add     di, ax
    mov     ds, word ptr cs:[cs_D57E]
    mov     cx, 8
    rep movsb
    mov     cx, 18h
loc_DC70:
    add     si, 68h
    add     di, 68h
    movsb
    add     si, 6
    add     di, 6
    movsb
    loop    loc_DC70
    add     si, 68h
    add     di, 68h
    mov     cx, 8
    rep movsb
    mov     dx, 3CEh
    mov     al, 5
    out     dx, al
    inc     dx
    in      al, dx
    and     al, 0FCh
    out     dx, al
    mov     ds, word ptr cs:[saved_data_segment]
    cmp     byte ptr [input_device], 2
    jne     loc_DCDF
    call    update_joystick
    test    bl, 2
    je      loc_DCAD
    jmp     near ptr loc_DE56
loc_DCAD:
    test    bl, 1
    je      loc_DCB5
    jmp     near ptr loc_DE10
loc_DCB5:
    test    byte ptr [state_B607], 7
    jne     loc_DCFF
    or      cx, cx
    je      loc_DCFF
    jl      loc_DCD1
    cmp     word ptr [selected_x], 130h
    jge     loc_DCFF
    add     word ptr [selected_x], 20h
    jmp     short loc_DCFF
loc_DCD1:
    cmp     word ptr [selected_x], 10h
    jle     loc_DCFF
    sub     word ptr [selected_x], 20h
    jmp     short loc_DCFF
loc_DCDF:
    cmp     byte ptr [input_device], 1
    jne     loc_DCFF
    call    poll_mouse
    mov     word ptr [selected_x], cx
    test    bx, 2
    je      loc_DCF6
    jmp     near ptr loc_DE56
loc_DCF6:
    test    bx, 1
    je      loc_DCFF
    jmp     near ptr loc_DE10
loc_DCFF:
    mov     bx, offset key_down
    cmp     byte ptr [bx + 1], 0
    je      loc_DD0B
    jmp     near ptr loc_DE56
loc_DD0B:
    cmp     byte ptr [bx + 1Ch], 0
    je      loc_DD18
    mov     byte ptr [bx + 1Ch], 0
    jmp     near ptr loc_DE10
loc_DD18:
    cmp     byte ptr [bx + 3Bh], 0
    je      loc_DD28
    mov     byte ptr [bx + 3Bh], 0
    mov     word ptr [selected_x], 10h
loc_DD28:
    cmp     byte ptr [bx + 3Ch], 0
    je      loc_DD38
    mov     byte ptr [bx + 3Ch], 0
    mov     word ptr [selected_x], 30h
loc_DD38:
    cmp     byte ptr [bx + 3Dh], 0
    je      loc_DD48
    mov     byte ptr [bx + 3Dh], 0
    mov     word ptr [selected_x], 50h
loc_DD48:
    cmp     byte ptr [bx + 3Eh], 0
    je      loc_DD58
    mov     byte ptr [bx + 3Eh], 0
    mov     word ptr [selected_x], 70h
loc_DD58:
    cmp     byte ptr [bx + 3Fh], 0
    je      loc_DD68
    mov     byte ptr [bx + 3Fh], 0
    mov     word ptr [selected_x], 90h
loc_DD68:
    cmp     byte ptr [bx + 40h], 0
    je      loc_DD78
    mov     byte ptr [bx + 40h], 0
    mov     word ptr [selected_x], 0B0h
loc_DD78:
    cmp     byte ptr [bx + 41h], 0
    je      loc_DD88
    mov     byte ptr [bx + 41h], 0
    mov     word ptr [selected_x], 0D0h
loc_DD88:
    cmp     byte ptr [bx + 42h], 0
    je      loc_DD98
    mov     byte ptr [bx + 42h], 0
    mov     word ptr [selected_x], 0F0h
loc_DD98:
    cmp     byte ptr [bx + 43h], 0
    je      loc_DDA8
    mov     byte ptr [bx + 43h], 0
    mov     word ptr [selected_x], 110h
loc_DDA8:
    cmp     byte ptr [bx + 44h], 0
    je      loc_DDB8
    mov     byte ptr [bx + 44h], 0
    mov     word ptr [selected_x], 130h
loc_DDB8:
    test    byte ptr [state_B607], 7
    jne     loc_DDF9
    cmp     byte ptr [bx + 4Bh], 0
    je      loc_DDD4
    sub     word ptr [selected_x], 20h
    jge     loc_DDED
    mov     word ptr [selected_x], 0
    jmp     short loc_DDED
loc_DDD4:
    cmp     byte ptr [bx + 4Dh], 0
    je      loc_DDF9
    add     word ptr [selected_x], 20h
    cmp     word ptr [selected_x], 13Fh
    jle     loc_DDED
    mov     word ptr [selected_x], 13Fh
loc_DDED:
    mov     ax, word ptr [selected_x]
    and     ax, 0FFE0h
    add     ax, 10h
    mov     word ptr [selected_x], ax
loc_DDF9:
    cmp     byte ptr [input_device], 1
    je      loc_DE03
    jmp     near ptr loc_DB53
loc_DE03:
    mov     cx, word ptr [selected_x]
    mov     dx, 10h
    call    clamp_mouse
    jmp     near ptr loc_DB53
loc_DE10:
    mov     ax, word ptr [selected_x]
    shr     ax, 1
    shr     ax, 1
    shr     ax, 1
    shr     ax, 1
    shr     ax, 1
    mov     bx, ax
    shl     ax, 1
    mov     si, ax
    mov     ax, word ptr [si + menu_callbacks]
    or      ax, ax
    je      loc_DE53
    call    ax
    jb      loc_DE56
    mov     es, word ptr cs:[cs_D582]
    mov     ds, word ptr cs:[saved_data_segment]
    mov     di, word ptr [selected_icon]
    mov     ds, word ptr cs:[cs_D57E]
    xor     si, si
    mov     ax, 140h
    mov     bx, 20h
    mov     cx, 1C0h
    mov     dx, 1C0h
    call    copy_screen_rows
loc_DE53:
    jmp     near ptr loc_DB53
loc_DE56:
    cmp     ax, 8000h
    je      loc_DE5E
    call    draw_menu_bar
loc_DE5E:
    mov     ds, word ptr cs:[saved_data_segment]
    mov     es, word ptr cs:[cs_D582]
    mov     ds, word ptr cs:[saved_data_segment]
    mov     ax, word ptr [state_2C0C]
    mov     bx, word ptr [state_2C0E]
    call    update_cursor
    mov     byte ptr cs:[cs_0BF7], 1
    push    ax
    push    dx
    mov     dx, 3DAh
    in      al, dx
    test    al, 8
    je      loc_DE8C
loc_DE87:
    in      al, dx
    test    al, 8
    jne     loc_DE87
loc_DE8C:
    in      al, dx
    test    al, 8
    je      loc_DE8C
    pop     dx
    pop     ax
    pop     es
    pop     ds
    ret

; Reset the menu entries and callback defaults. Return CF clear. Save DS and ES.
reset_menu_icons:
    push    ds
    push    es
    mov     ds, word ptr cs:[saved_data_segment]
    mov     es, word ptr cs:[saved_data_segment]
    mov     word ptr [state_B638], 0FFFFh
    mov     di, offset menu_inventory
    xor     ax, ax
    mov     cx, 0Ah
loc_DEB0:
    stosw
    inc     ax
    loop    loc_DEB0
    call    bind_menu_actions
    cmp     word ptr [player_track_x], 0
    je      loc_DEF7
    mov     ds, word ptr cs:[saved_data_segment]
    mov     es, word ptr cs:[cs_D57E]
    mov     ax, 4
    push    ax
    mov     ax, 24h
    push    ax
    mov     si, offset menu_sprite
    xor     ax, ax
    call    draw_sprite
    add     sp, 4
    mov     ax, 4
    push    ax
    mov     ax, 44h
    push    ax
    mov     si, offset menu_sprite
    xor     ax, ax
    call    draw_sprite
    add     sp, 4
    mov     ax, offset reset_menu_icons
    mov     word ptr [state_B60E], ax
    mov     word ptr [state_B610], ax
loc_DEF7:
    clc
    pop     es
    pop     ds
    ret

; Bind icon numbers below 23 through menu_handlers, otherwise use item_callback.
; Refresh the strip. Save DS and ES.
bind_menu_actions:
    push    ds
    push    es
    mov     es, word ptr cs:[cs_D57E]
    mov     ds, word ptr cs:[cs_D580]
    xor     di, di
    mov     ax, 140h
    mov     bx, 20h
    mov     cx, 1C0h
    call    copy_to_vga
    mov     ds, word ptr cs:[saved_data_segment]
    mov     es, word ptr cs:[saved_data_segment]
    mov     si, offset menu_inventory
    mov     di, offset menu_callbacks
    mov     cx, 0Ah
loc_DF28:
    lodsw
    cmp     ax, 0FFFFh
    je      loc_DF48
    cmp     ax, 17h
    jge     loc_DF40
    shl     ax, 1
    mov     bx, ax
    mov     ax, word ptr [bx + menu_handlers]
    stosw
    loop    loc_DF28
    jmp     short loc_DF4E
loc_DF40:
    mov     ax, word ptr [item_callback]
    stosw
    loop    loc_DF28
    jmp     short loc_DF4E
loc_DF48:
    mov     ax, offset reset_menu_icons
loc_DF4B:
    stosw
    loop    loc_DF4B
loc_DF4E:
    mov     es, word ptr cs:[cs_D57E]
    mov     bx, offset menu_inventory
    mov     cx, 0Ah
loc_DF59:
    mov     si, word ptr [bx]
    cmp     si, -1
    je      loc_DFCF
    mov     ax, 4
    push    ax
    mov     ax, cx
    neg     ax
    add     ax, 0Ah
    mov     ah, 20h
    mul     ah
    add     ax, 4
    push    ax
    cmp     si, 1Ah
    jl      loc_DF85
    sub     si, 1Ah
    shl     si, 1
    mov     al, byte ptr [si + state_524E]
    xor     ah, ah
    mov     si, ax
loc_DF85:
    add     si, si
    mov     ax, word ptr cs:[cs_D57A]
    mov     ds, ax
    add     ax, word ptr [si]
    mov     ds, ax
    xor     si, si
    xor     ax, ax
    call    draw_sprite
    add     sp, 4
    mov     ds, word ptr cs:[saved_data_segment]
    mov     si, word ptr [bx]
    sub     si, 1Ah
    jl      loc_DFCB
    cmp     si, word ptr [state_B638]
    jne     loc_DFCB
    mov     ax, 4
    push    ax
    mov     ax, cx
    neg     ax
    add     ax, 0Ah
    mov     ah, 20h
    mul     ah
    add     ax, 4
    push    ax
    mov     si, offset menu_sprite
    xor     ax, ax
    call    draw_sprite
    add     sp, 4
loc_DFCB:
    inc     bx
    inc     bx
    loop    loc_DF59
loc_DFCF:
    clc
    pop     es
    pop     ds
    ret

; Action-bar callback. BX is the selected column. Carry controls the return to the menu
; dispatcher.
menu_root:
    mov     es, word ptr cs:[saved_data_segment]
    mov     di, offset menu_inventory
    mov     si, offset inventory
    mov     cx, 0Ah
    mov     bx, 1Ah
loc_DFE4:
    lodsw
    cmp     ax, 0FFFFh
    je      loc_DFF1
    add     ax, bx
    stosw
    loop    loc_DFE4
    jmp     short loc_DFF3
loc_DFF1:
    rep stosw
loc_DFF3:
    mov     word ptr [item_callback], offset reset_menu_icons
    jmp     near ptr bind_menu_actions

; Action-bar callback. BX is the selected column. Carry controls the return to the menu
; dispatcher.
menu_world:
    mov     cx, 0Ah
    mov     dl, 2
    mov     di, offset menu_inventory
    call    scan_object_bounds
    mov     word ptr [item_callback], offset select_scene_object
    jmp     near ptr bind_menu_actions

; Action-bar callback. BX is the selected column. Carry controls the return to the menu
; dispatcher.
menu_items:
    mov     es, word ptr cs:[saved_data_segment]
    mov     di, offset menu_inventory
    mov     si, offset inventory_state
    mov     cx, 0Ah
    mov     bx, 17h
loc_E021:
    lodsw
    cmp     ax, 0FFFFh
    je      loc_E02E
    add     ax, bx
    stosw
    loop    loc_E021
    jmp     short loc_E030
loc_E02E:
    rep stosw
loc_E030:
    mov     word ptr [item_callback], offset select_inventory
    jmp     near ptr bind_menu_actions

; Action-bar callback. BX is the selected column. Carry controls the return to the menu
; dispatcher.
menu_options:
    mov     es, word ptr cs:[saved_data_segment]
    mov     di, offset menu_inventory
    mov     ax, 0Fh
    stosw
    inc     ax
    stosw
    inc     ax
    stosw
    inc     ax
    stosw
    inc     ax
    stosw
    inc     ax
    stosw
    inc     ax
    stosw
    inc     ax
    stosw
    mov     ax, 0FFFFh
    stosw
    stosw
    jmp     near ptr bind_menu_actions

; Action-bar callback. BX is the selected column. Carry controls the return to the menu
; dispatcher.
menu_option:
    mov     word ptr [state_B634], bx
    cmp     bx, 1
    je      menu_callback
    cmp     bx, 4
    je      menu_callback
    cmp     bx, 5
    je      menu_callback
    cmp     bx, 6
    je      menu_callback
    cmp     bx, 7
    je      menu_callback
    cmp     bx, 3
    je      menu_callback
    jmp     short $+2
loc_E07F:
    mov     es, word ptr cs:[saved_data_segment]
    mov     cx, 0Ah
    mov     dl, 1
    mov     di, offset menu_inventory
    cmp     word ptr [state_B634], 1
    je      loc_E09E
    cmp     word ptr [state_B634], 6
    je      loc_E09E
    xor     ax, ax
    stosw
    dec     cx
loc_E09E:
    call    scan_object_bounds
    mov     word ptr [item_callback], offset use_selected_action
    call    bind_menu_actions
    cmp     word ptr [state_B634], 1
    je      loc_E0BE
    cmp     word ptr [state_B634], 6
    je      loc_E0BE
    mov     word ptr [menu_callbacks], offset menu_callback
loc_E0BE:
    clc
    ret

; Action-bar callback. BX is the selected column. Carry controls the return to the menu
; dispatcher.
menu_callback:
    mov     es, word ptr cs:[saved_data_segment]
    mov     di, offset menu_inventory
    mov     si, offset inventory
    mov     cx, 0Ah
    mov     bx, 1Ah
loc_E0D1:
    lodsw
    cmp     ax, 0FFFFh
    je      loc_E0DE
    add     ax, bx
    stosw
    loop    loc_E0D1
    jmp     short loc_E0E0
loc_E0DE:
    rep stosw
loc_E0E0:
    mov     word ptr [item_callback], offset use_selected_action
    jmp     near ptr bind_menu_actions

; Action-bar callback. BX is the selected column. Carry controls the return to the menu
; dispatcher.
menu_action_03:
    mov     cx, 0Ah
    mov     dl, 1
    mov     di, offset menu_inventory
    call    scan_object_bounds
    mov     word ptr [item_callback], offset select_action_384A
    jmp     near ptr bind_menu_actions

; Action-bar callback. BX is the selected column. Carry controls the return to the menu
; dispatcher.
menu_action_05:
    mov     es, word ptr cs:[saved_data_segment]
    mov     di, offset menu_inventory
    mov     si, offset inventory
    mov     cx, 0Ah
    mov     bx, 1Ah
loc_E10E:
    lodsw
    cmp     ax, 0FFFFh
    je      loc_E11B
    add     ax, bx
    stosw
    loop    loc_E10E
    jmp     short loc_E11D
loc_E11B:
    rep stosw
loc_E11D:
    mov     word ptr [item_callback], offset select_action_2FCA
    jmp     near ptr bind_menu_actions

; Action-bar callback. BX is the selected column. Carry controls the return to the menu
; dispatcher.
menu_action_07:
    mov     es, word ptr cs:[saved_data_segment]
    mov     di, offset menu_inventory
    mov     word ptr [di], 0Ah
    mov     word ptr [di + 2], 0Bh
    mov     word ptr [di + 4], 0Ch
    add     di, 6
    mov     ax, 0FFFFh
    mov     cx, 7
    rep stosw
    jmp     near ptr bind_menu_actions

; Action-bar callback. BX is the selected column. Carry controls the return to the menu
; dispatcher.
menu_action_06:
    mov     cx, 0Ah
    mov     dl, 5
    mov     di, offset menu_inventory
    call    scan_object_bounds
    mov     word ptr [item_callback], offset select_action_3143
    jmp     near ptr bind_menu_actions

; Action-bar callback. BX is the selected column. Carry controls the return to the menu
; dispatcher.
menu_action_08:
    clc
    ret

; Action-bar callback. BX is the selected column. Carry controls the return to the menu
; dispatcher.
menu_action_09:
    mov     ax, word ptr [action_cursor]
    mov     bx, 0Ah
    mov     cx, 3
    mov     si, 0B772h
    call    format_decimal
    mov     ax, 64h
    mul     word ptr [action_cursor]
    mov     bx, 1DEh
    div     bx
    mov     bx, 0Ah
    mov     cx, 3
    mov     si, 0B78Ch
    call    format_decimal
    mov     bx, 0B74Eh
    mov     si, word ptr [bx]
loc_E18C:
    push    bx
    call    draw_caption
    pop     bx
    jb      loc_E19D
    add     bx, 2
    mov     si, word ptr [bx]
    cmp     si, -1
    jne     loc_E18C
loc_E19D:
    clc
    ret
