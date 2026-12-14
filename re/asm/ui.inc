; Ui  /  CS:E89Dh

; Display save slots and decode the selection. CF distinguishes cancellation from
; selection.
draw_save_slots:
    mov     es, word ptr cs:[cs_D582]
    mov     di, offset track_15F8
    mov     ax, 80h
    mov     bx, 64h
    mov     cx, 1C0h
    call    fill_rect
    mov     ds, word ptr cs:[saved_data_segment]
    mov     bx, 64h
    mov     cx, 37h
    mov     di, 0BB88h
    call    draw_icon_strip
loc_E8C2:
    mov     ds, word ptr cs:[saved_data_segment]
    cmp     byte ptr [input_device], 1
    jne     loc_E8EB
    call    poll_mouse
    mov     word ptr [state_B603], cx
    mov     word ptr [state_B605], dx
    test    bx, 2
    je      loc_E8E2
    jmp     near ptr loc_E994
loc_E8E2:
    test    bx, 1
    je      loc_E8EB
    jmp     near ptr loc_E988
loc_E8EB:
    mov     bx, offset key_down
    cmp     byte ptr [bx + 1], 0
    je      loc_E8FB
    mov     byte ptr [bx + 1], 0
    jmp     near ptr loc_E994
loc_E8FB:
    cmp     byte ptr [bx + 1Ch], 0
    je      loc_E908
    mov     byte ptr [bx + 1Ch], 0
    jmp     near ptr loc_E988
loc_E908:
    cmp     byte ptr [bx + 48h], 0
    je      loc_E924
    mov     byte ptr [bx + 48h], 0
    sub     word ptr [state_B605], 0Ah
    cmp     word ptr [state_B605], 14h
    jge     loc_E924
    mov     word ptr [state_B605], 14h
loc_E924:
    cmp     byte ptr [bx + 50h], 0
    je      loc_E940
    mov     byte ptr [bx + 50h], 0
    add     word ptr [state_B605], 0Ah
    cmp     word ptr [state_B605], 5Ah
    jle     loc_E940
    mov     word ptr [state_B605], 5Ah
loc_E940:
    cmp     byte ptr [input_device], 1
    jne     loc_E952
    mov     cx, word ptr [state_B603]
    mov     dx, word ptr [state_B605]
    call    clamp_mouse
loc_E952:
    mov     es, word ptr cs:[cs_D582]
    mov     ax, word ptr [state_B603]
    add     ax, 60h
    mov     bx, word ptr [state_B605]
    add     bx, 32h
    call    update_cursor
    push    ax
    push    dx
    mov     dx, 3DAh
    in      al, dx
    test    al, 8
    je      loc_E976
loc_E971:
    in      al, dx
    test    al, 8
    jne     loc_E971
loc_E976:
    in      al, dx
    test    al, 8
    je      loc_E976
    pop     dx
    pop     ax
    mov     es, word ptr cs:[cs_D582]
    call    select_page_state
    jmp     near ptr loc_E8C2
loc_E988:
    mov     ax, word ptr [state_B605]
    sub     ax, 0Fh
    mov     dl, 0Ah
    div     dl
    clc
loc_E993:
    ret
loc_E994:
    stc
    jmp     short loc_E993

; AX slot mask, BX handle, DS:DI name area. Read occupied names and seek past record
; data. Save CX.
read_slot_names:
    mov     si, ax
    mov     cx, 8
loc_E99C:
    push    cx
    shr     si, 1
    jae     loc_E9B5
    mov     cx, 0Dh
    mov     dx, di
    mov     ah, 3Fh
    int     21h
    jb      loc_E9D3
    mov     dx, word ptr [state_53B1]
    add     di, 0Dh
    jmp     short loc_E9C6
loc_E9B5:
    mov     dx, word ptr [state_53B1]
    add     dx, 0Dh
    push    si
    mov     si, 0BB7Bh
    mov     cx, 0Dh
    rep movsb
    pop     si
loc_E9C6:
    mov     cx, 0
    mov     ax, 4201h
    int     21h
    inc     di
    inc     di
    pop     cx
    loop    loc_E99C
loc_E9D3:
    ret
cs_E9D4 label byte
    dw 0AFF6h
cs_E9D6 label byte
    dw 0AFFBh

; Draw the cursor actor into the current page and retain its update flag. Save DS and
; DI.
update_cursor:
    push    ds
    mov     ds, word ptr cs:[saved_data_segment]
    cmp     byte ptr [actor_slots], 0
    jne     loc_E9E8
    jmp     near ptr loc_EA6C
loc_E9E8:
    mov     dl, byte ptr cs:[cs_0BF7]
    push    dx
    mov     byte ptr cs:[cs_0BF7], 0
    push    bx
    push    ax
    mov     dx, es
    mov     ds, dx
    shr     ax, 1
    shr     ax, 1
    mov     si, ax
    mov     ax, 70h
    mul     bx
    add     si, ax
    mov     ax, ds
    cmp     ax, 0A001h
    jne     loc_EA1F
    mov     es, word ptr cs:[cs_E9D4]
    mov     word ptr cs:[cs_EACF], ds
    mov     word ptr cs:[cs_EACD], si
    jmp     short loc_EA2E
loc_EA1F:
    mov     es, word ptr cs:[cs_E9D6]
    mov     word ptr cs:[cs_EAD3], ds
    mov     word ptr cs:[cs_EAD1], si
loc_EA2E:
    xor     di, di
    mov     ax, 14h
    mov     bx, 10h
    mov     cx, 1C0h
    mov     dx, 14h
    call    copy_screen_rows
    mov     ax, ds
    mov     es, ax
    mov     ds, word ptr cs:[saved_data_segment]
    mov     al, byte ptr [state_2C0B]
    xor     ah, ah
    shl     ax, 1
    mov     si, ax
    mov     ax, word ptr [state_2C29]
    mov     ds, ax
    add     ax, word ptr [si]
    mov     ds, ax
    xor     si, si
    xor     ax, ax
    call    draw_sprite
    add     sp, 4
    pop     dx
    mov     byte ptr cs:[cs_0BF7], dl
loc_EA6A:
    pop     ds
    ret
loc_EA6C:
    mov     ax, es
    cmp     ax, 0A001h
    jne     loc_EA7C
    mov     word ptr cs:[cs_EACF], 0
    jmp     short loc_EA6A
loc_EA7C:
    mov     word ptr cs:[cs_EAD3], 0
    jmp     short loc_EA6A

; ES selects the visible page. Restore the matching cursor background and page state.
select_page_state:
    xor     si, si
    mov     ax, es
    cmp     ax, 0A001h
    jne     loc_EA9E
    mov     ds, word ptr cs:[cs_E9D4]
    mov     ax, word ptr cs:[cs_EACF]
    mov     di, word ptr cs:[cs_EACD]
    jmp     short loc_EAAC
loc_EA9E:
    mov     ds, word ptr cs:[cs_E9D6]
    mov     ax, word ptr cs:[cs_EAD3]
    mov     di, word ptr cs:[cs_EAD1]
loc_EAAC:
    or      ax, ax
    je      loc_EAC1
    mov     es, ax
    mov     ax, 14h
    mov     bx, 10h
    mov     cx, 14h
    mov     dx, 1C0h
    call    copy_screen_rows
loc_EAC1:
    ret

; Reset both saved page-state words. AX returns zero.
clear_page_state:
    xor     ax, ax
    mov     word ptr cs:[cs_EACF], ax
    mov     word ptr cs:[cs_EAD3], ax
    ret
cs_EACD label byte
    dw 0
cs_EACF label byte
    dw 0
cs_EAD1 label byte
    dw 0
cs_EAD3 label byte
    dw 0

; Composite the buffered page and dispatch the current display mode. Reserve two BP-
; local bytes.
composite_page:
    push    bp
    mov     bp, sp
    sub     sp, 2
    push    ds
    mov     es, word ptr cs:[other_page]
    call    select_page_state
    mov     ds, word ptr cs:[background_page]
    mov     es, word ptr cs:[other_page]
    call    update_video_page
    mov     ds, word ptr cs:[saved_data_segment]
loc_EAF6:
    call    draw_sorted_actors
    mov     ds, word ptr cs:[saved_data_segment]
    mov     ax, word ptr [player_width]
    shr     ax, 1
    add     ax, word ptr [player_x]
    cmp     ax, word ptr [state_358D]
    jg      loc_EB14
    call    scroll_backward
    jae     loc_EAF6
    jmp     short loc_EB1F
loc_EB14:
    cmp     ax, word ptr [state_358F]
    jl      loc_EB1F
    call    scroll_forward
    jae     loc_EAF6
loc_EB1F:
    mov     es, word ptr cs:[other_page]
    mov     ds, word ptr cs:[saved_data_segment]
    mov     ax, word ptr [state_2C0C]
    mov     bx, word ptr [state_2C0E]
    call    update_cursor
loc_EB33:
    cmp     byte ptr cs:[vsync_ticks], 5
    jb      loc_EB33
    mov     ds, word ptr cs:[saved_data_segment]
    mov     bl, byte ptr [state_0DEF]
    xor     bh, bh
    add     bx, bx
    jmp     word ptr cs:[bx + mode_table]
mode_table label byte
    dw offset mode_00
    dw offset mode_01
    dw offset mode_02

mode_00:
    xor     bx, bx
    jmp     short loc_EB68

mode_01:
    mov     byte ptr [state_0DEF], 2
    mov     bx, 0E0h
    jmp     short loc_EB68

mode_02:
    mov     byte ptr [state_0DEF], 1
    xor     bx, bx
loc_EB68:
    mov     ax, word ptr cs:[other_page]
    shl     ax, 1
    shl     ax, 1
    shl     ax, 1
    shl     ax, 1
    add     bx, ax
    mov     dx, 3DAh
loc_EB79:
    in      al, dx
    test    al, 8
    jne     loc_EB79
    cli
    mov     dx, 3D4h
    mov     al, 0Ch
    mov     ah, bh
    out     dx, ax
    jmp     short $+2
loc_EB89:
    jmp     short $+2
loc_EB8B:
    inc     al
    mov     ah, bl
    out     dx, ax
    jmp     short $+2
loc_EB92:
    jmp     short $+2
loc_EB94:
    sti
    push    ax
    push    dx
    mov     dx, 3DAh
    in      al, dx
    test    al, 8
    je      loc_EBA4
loc_EB9F:
    in      al, dx
    test    al, 8
    jne     loc_EB9F
loc_EBA4:
    in      al, dx
    test    al, 8
    je      loc_EBA4
    pop     dx
    pop     ax
    mov     byte ptr cs:[vsync_ticks], 0
    xor     word ptr cs:[other_page], 586h
    pop     ds
    mov     sp, bp
    pop     bp
    ret

; Sort actors and draw visible sprites from the order list to the other page.
draw_sorted_actors:
    mov     ds, word ptr cs:[saved_data_segment]
    call    sort_actors
    mov     es, word ptr cs:[other_page]
    mov     bx, offset first_actor_ptr
    mov     cx, 45h
loc_EBD0:
    mov     di, word ptr [bx]
    cmp     byte ptr [di], 0
    je      loc_EC0D
    test    byte ptr [di], 2
    jne     loc_EC0D
    cmp     byte ptr [di + 1], 0FFh
    je      loc_EC0D
    push    word ptr [di + 4]
    push    word ptr [di + 2]
    mov     al, byte ptr [di + 1]
    xor     ah, ah
    mov     si, ax
    nosmart    ; preserve the full word immediate
    and     si, 7Fh
    smart
    add     si, si
    mov     di, word ptr [di + 1Fh]
    mov     ds, di
    add     di, word ptr [si]
    mov     ds, di
    xor     si, si
    and     al, 80h
    call    draw_sprite
    add     sp, 4
    mov     ds, word ptr cs:[saved_data_segment]
loc_EC0D:
    add     bx, 4
    loop    loc_EBD0
    mov     si, 3510h
    mov     cx, word ptr [state_358A]
    jcxz    loc_EC89
loc_EC1B:
    push    cx
    push    si
    mov     ax, word ptr [si]
    cmp     ax, 13Fh
    jg      loc_EC82
    add     ax, word ptr [si + 4]
    jle     loc_EC82
    mov     ax, word ptr [si]
    mov     bx, ax
    add     bx, word ptr [si + 4]
    dec     bx
    mov     cx, word ptr [si + 2]
    mov     dx, cx
    add     dx, word ptr [si + 6]
    dec     dx
    mov     di, offset player_slot
    mov     si, 45h
loc_EC40:
    push    si
    cmp     byte ptr [di], 1
    jne     loc_EC7B
    mov     si, word ptr [di + 2]
    cmp     bx, si
    jl      loc_EC7B
    add     si, word ptr [di + 6]
    cmp     ax, si
    jge     loc_EC7B
    mov     si, word ptr [di + 4]
    cmp     dx, si
    jl      loc_EC7B
    add     si, word ptr [di + 8]
    cmp     cx, si
    jge     loc_EC7B
    pop     si
    pop     si
    push    si
    push    cx
    push    ax
    mov     ds, word ptr [si + 8]
    xor     si, si
    xor     ax, ax
    call    draw_sprite
    add     sp, 4
    mov     ds, word ptr cs:[saved_data_segment]
    jmp     short loc_EC82
loc_EC7B:
    add     di, 21h
    pop     si
    dec     si
    ja      loc_EC40
loc_EC82:
    pop     si
    add     si, 0Ch
    pop     cx
    loop    loc_EC1B
loc_EC89:
    ret

; Advance the left strip if another column is available. Redraw both pages. Save DS.
scroll_forward:
    push    ds
    mov     al, byte ptr [state_0AEC]
    sub     al, byte ptr [left_strip]
    cmp     al, 0Ah
    jg      loc_EC99
    jmp     near ptr loc_EF7C
loc_EC99:
    inc     byte ptr [left_strip]
    mov     word ptr [mouse_buttons], 0
    mov     ds, word ptr cs:[background_page]
    mov     es, word ptr cs:[background_page]
    mov     si, 8
    xor     di, di
    mov     ax, 120h
    mov     bx, 0C8h
    mov     cx, 140h
    mov     dx, 140h
    call    copy_screen_rows
    mov     ax, word ptr cs:[other_page]
    dec     ax
    mov     ds, ax
    mov     es, ax
    mov     si, 10h
    mov     di, 8
    mov     ax, 20h
    mov     bx, 0C8h
    mov     cx, 1C0h
    mov     dx, 1C0h
    call    copy_screen_rows
    mov     ds, word ptr cs:[saved_data_segment]
    mov     es, word ptr cs:[buffer_seg_12]
    mov     bx, word ptr [state_0AED]
    mov     al, byte ptr [left_strip]
    add     al, 9
    xlat
    xor     ah, ah
    shl     ax, 1
    mov     bx, ax
    mov     ax, word ptr cs:[packed_buffer_seg]
    mov     ds, ax
    add     ax, word ptr [bx]
    mov     ds, ax
    call    unpack_rnc2
    mov     ds, word ptr cs:[buffer_seg_12]
    mov     es, word ptr cs:[background_page]
    mov     di, 48h
    mov     ax, 20h
    mov     bx, 0C8h
    mov     cx, 140h
    call    copy_to_vga
    mov     ds, word ptr cs:[background_page]
    mov     es, word ptr cs:[other_page]
    xor     si, si
    xor     di, di
    mov     ax, 140h
    mov     bx, 0C8h
    mov     cx, 140h
    mov     dx, 1C0h
    call    copy_screen_rows
    mov     ds, word ptr cs:[saved_data_segment]
    mov     ax, 20h
    sub     word ptr [state_35A0], ax
    sub     word ptr [sequence_origin_x], ax
    sub     word ptr [state_1A3E], ax
    sub     word ptr [state_1A44], ax
    add     word ptr [scroll_x], ax
    mov     bx, offset player_slot
    mov     cx, 45h
loc_ED5E:
    sub     word ptr [bx + 2], ax
    add     bx, 21h
    loop    loc_ED5E
    mov     bx, 3510h
    mov     cx, word ptr [state_358A]
    jcxz    loc_ED76
loc_ED6F:
    sub     word ptr [bx], ax
    add     bx, 0Ch
    loop    loc_ED6F
loc_ED76:
    mov     cx, word ptr [state_2C0C]
    mov     dx, word ptr [state_2C0E]
    call    clamp_mouse
    mov     ds, word ptr cs:[saved_data_segment]
    mov     word ptr [page_a_rects], 0
    mov     word ptr [page_b_rects], 0
    call    clear_page_state
    mov     es, word ptr cs:[other_page]
    call    draw_sorted_actors
    mov     bx, word ptr cs:[other_page]
    shl     bx, 1
    shl     bx, 1
    shl     bx, 1
    shl     bx, 1
    sub     bx, 8
    cli
    mov     dx, 3D4h
    mov     al, 0Ch
    mov     ah, bh
    out     dx, ax
    jmp     short $+2
loc_EDB8:
    jmp     short $+2
loc_EDBA:
    inc     al
    mov     ah, bl
    out     dx, ax
    jmp     short $+2
loc_EDC1:
    jmp     short $+2
loc_EDC3:
    sti
    push    ax
    push    dx
    mov     dx, 3DAh
    in      al, dx
    test    al, 8
    je      loc_EDD3
loc_EDCE:
    in      al, dx
    test    al, 8
    jne     loc_EDCE
loc_EDD3:
    in      al, dx
    test    al, 8
    je      loc_EDD3
    pop     dx
    pop     ax
    inc     bx
    cli
    mov     dx, 3D4h
    mov     al, 0Ch
    mov     ah, bh
    out     dx, ax
    jmp     short $+2
loc_EDE6:
    jmp     short $+2
loc_EDE8:
    inc     al
    mov     ah, bl
    out     dx, ax
    jmp     short $+2
loc_EDEF:
    jmp     short $+2
loc_EDF1:
    sti
    push    ax
    push    dx
    mov     dx, 3DAh
    in      al, dx
    test    al, 8
    je      loc_EE01
loc_EDFC:
    in      al, dx
    test    al, 8
    jne     loc_EDFC
loc_EE01:
    in      al, dx
    test    al, 8
    je      loc_EE01
    pop     dx
    pop     ax
    inc     bx
    cli
    mov     dx, 3D4h
    mov     al, 0Ch
    mov     ah, bh
    out     dx, ax
    jmp     short $+2
loc_EE14:
    jmp     short $+2
loc_EE16:
    inc     al
    mov     ah, bl
    out     dx, ax
    jmp     short $+2
loc_EE1D:
    jmp     short $+2
loc_EE1F:
    sti
    push    ax
    push    dx
    mov     dx, 3DAh
    in      al, dx
    test    al, 8
    je      loc_EE2F
loc_EE2A:
    in      al, dx
    test    al, 8
    jne     loc_EE2A
loc_EE2F:
    in      al, dx
    test    al, 8
    je      loc_EE2F
    pop     dx
    pop     ax
    inc     bx
    cli
    mov     dx, 3D4h
    mov     al, 0Ch
    mov     ah, bh
    out     dx, ax
    jmp     short $+2
loc_EE42:
    jmp     short $+2
loc_EE44:
    inc     al
    mov     ah, bl
    out     dx, ax
    jmp     short $+2
loc_EE4B:
    jmp     short $+2
loc_EE4D:
    sti
    push    ax
    push    dx
    mov     dx, 3DAh
    in      al, dx
    test    al, 8
    je      loc_EE5D
loc_EE58:
    in      al, dx
    test    al, 8
    jne     loc_EE58
loc_EE5D:
    in      al, dx
    test    al, 8
    je      loc_EE5D
    pop     dx
    pop     ax
    inc     bx
    cli
    mov     dx, 3D4h
    mov     al, 0Ch
    mov     ah, bh
    out     dx, ax
    jmp     short $+2
loc_EE70:
    jmp     short $+2
loc_EE72:
    inc     al
    mov     ah, bl
    out     dx, ax
    jmp     short $+2
loc_EE79:
    jmp     short $+2
loc_EE7B:
    sti
    push    ax
    push    dx
    mov     dx, 3DAh
    in      al, dx
    test    al, 8
    je      loc_EE8B
loc_EE86:
    in      al, dx
    test    al, 8
    jne     loc_EE86
loc_EE8B:
    in      al, dx
    test    al, 8
    je      loc_EE8B
    pop     dx
    pop     ax
    inc     bx
    cli
    mov     dx, 3D4h
    mov     al, 0Ch
    mov     ah, bh
    out     dx, ax
    jmp     short $+2
loc_EE9E:
    jmp     short $+2
loc_EEA0:
    inc     al
    mov     ah, bl
    out     dx, ax
    jmp     short $+2
loc_EEA7:
    jmp     short $+2
loc_EEA9:
    sti
    push    ax
    push    dx
    mov     dx, 3DAh
    in      al, dx
    test    al, 8
    je      loc_EEB9
loc_EEB4:
    in      al, dx
    test    al, 8
    jne     loc_EEB4
loc_EEB9:
    in      al, dx
    test    al, 8
    je      loc_EEB9
    pop     dx
    pop     ax
    inc     bx
    cli
    mov     dx, 3D4h
    mov     al, 0Ch
    mov     ah, bh
    out     dx, ax
    jmp     short $+2
loc_EECC:
    jmp     short $+2
loc_EECE:
    inc     al
    mov     ah, bl
    out     dx, ax
    jmp     short $+2
loc_EED5:
    jmp     short $+2
loc_EED7:
    sti
    push    ax
    push    dx
    mov     dx, 3DAh
    in      al, dx
    test    al, 8
    je      loc_EEE7
loc_EEE2:
    in      al, dx
    test    al, 8
    jne     loc_EEE2
loc_EEE7:
    in      al, dx
    test    al, 8
    je      loc_EEE7
    pop     dx
    pop     ax
    inc     bx
    cli
    mov     dx, 3D4h
    mov     al, 0Ch
    mov     ah, bh
    out     dx, ax
    jmp     short $+2
loc_EEFA:
    jmp     short $+2
loc_EEFC:
    inc     al
    mov     ah, bl
    out     dx, ax
    jmp     short $+2
loc_EF03:
    jmp     short $+2
loc_EF05:
    sti
    push    ax
    push    dx
    mov     dx, 3DAh
    in      al, dx
    test    al, 8
    je      loc_EF15
loc_EF10:
    in      al, dx
    test    al, 8
    jne     loc_EF10
loc_EF15:
    in      al, dx
    test    al, 8
    je      loc_EF15
    pop     dx
    pop     ax
    inc     bx
    cli
    mov     dx, 3D4h
    mov     al, 0Ch
    mov     ah, bh
    out     dx, ax
    jmp     short $+2
loc_EF28:
    jmp     short $+2
loc_EF2A:
    inc     al
    mov     ah, bl
    out     dx, ax
    jmp     short $+2
loc_EF31:
    jmp     short $+2
loc_EF33:
    sti
    push    ax
    push    dx
    mov     dx, 3DAh
    in      al, dx
    test    al, 8
    je      loc_EF43
loc_EF3E:
    in      al, dx
    test    al, 8
    jne     loc_EF3E
loc_EF43:
    in      al, dx
    test    al, 8
    je      loc_EF43
    pop     dx
    pop     ax
    inc     bx
    mov     byte ptr cs:[vsync_ticks], 0
    mov     ds, word ptr cs:[background_page]
    mov     ax, word ptr cs:[other_page]
    xor     ax, 586h
    mov     es, ax
    xor     si, si
    xor     di, di
    mov     ax, 140h
    mov     bx, 0C8h
    mov     cx, 140h
    mov     dx, 1C0h
    call    copy_screen_rows
    xor     word ptr cs:[other_page], 586h
    clc
loc_EF7A:
    pop     ds
    ret
loc_EF7C:
    stc
    jmp     short loc_EF7A

; Move toward strip zero when possible and refresh both pages. Save DS.
scroll_backward:
    push    ds
    cmp     byte ptr [left_strip], 0
    jne     loc_EF8A
    jmp     near ptr loc_F297
loc_EF8A:
    dec     byte ptr [left_strip]
    mov     word ptr [mouse_buttons], 0
    mov     dx, 3C4h
    mov     ax, 0F02h
    out     dx, ax
    jmp     short $+2
loc_EF9D:
    jmp     short $+2
loc_EF9F:
    mov     dx, 3CEh
    mov     al, 5
    out     dx, al
    jmp     short $+2
loc_EFA7:
    jmp     short $+2
loc_EFA9:
    inc     dx
    in      al, dx
    and     al, 0FCh
    or      al, 1
    out     dx, al
    jmp     short $+2
loc_EFB2:
    jmp     short $+2
loc_EFB4:
    std
    mov     es, word ptr cs:[background_page]
    mov     ds, word ptr cs:[background_page]
    mov     si, 3E77h
    mov     di, 3E7Fh
    mov     bx, 0C8h
loc_EFC8:
    mov     cx, 48h
    rep movsb
    sub     si, 8
    sub     di, 8
    dec     bx
    ja      loc_EFC8
    cld
    and     al, 0FCh
    out     dx, al
    jmp     short $+2
loc_EFDC:
    jmp     short $+2
loc_EFDE:
    mov     ds, word ptr cs:[other_page]
    mov     es, word ptr cs:[other_page]
    mov     si, 48h
    mov     di, 50h
    mov     ax, 20h
    mov     bx, 0C8h
    mov     cx, 1C0h
    mov     dx, 1C0h
    call    copy_screen_rows
    mov     ds, word ptr cs:[saved_data_segment]
    mov     es, word ptr cs:[buffer_seg_12]
    mov     bx, word ptr [state_0AED]
    mov     al, byte ptr [left_strip]
    xlat
    xor     ah, ah
    shl     ax, 1
    mov     bx, ax
    mov     ax, word ptr cs:[packed_buffer_seg]
    mov     ds, ax
    add     ax, word ptr [bx]
    mov     ds, ax
    call    unpack_rnc2
    mov     ds, word ptr cs:[buffer_seg_12]
    mov     es, word ptr cs:[background_page]
    xor     di, di
    mov     ax, 20h
    mov     bx, 0C8h
    mov     cx, 140h
    call    copy_to_vga
    mov     ds, word ptr cs:[background_page]
    mov     es, word ptr cs:[other_page]
    xor     si, si
    xor     di, di
    mov     ax, 140h
    mov     bx, 0C8h
    mov     cx, 140h
    mov     dx, 1C0h
    call    copy_screen_rows
    mov     ds, word ptr cs:[saved_data_segment]
    mov     ax, 20h
    add     word ptr [state_35A0], ax
    add     word ptr [sequence_origin_x], ax
    add     word ptr [state_1A3E], ax
    add     word ptr [state_1A44], ax
    sub     word ptr [scroll_x], ax
    mov     bx, offset player_slot
    mov     cx, 45h
loc_F079:
    add     word ptr [bx + 2], ax
    add     bx, 21h
    loop    loc_F079
    mov     bx, 3510h
    mov     cx, word ptr [state_358A]
    jcxz    loc_F091
loc_F08A:
    add     word ptr [bx], ax
    add     bx, 0Ch
    loop    loc_F08A
loc_F091:
    mov     cx, word ptr [state_2C0C]
    mov     dx, word ptr [state_2C0E]
    call    clamp_mouse
    mov     ds, word ptr cs:[saved_data_segment]
    mov     word ptr [page_a_rects], 0
    mov     word ptr [page_b_rects], 0
    call    clear_page_state
    mov     es, word ptr cs:[other_page]
    call    draw_sorted_actors
    mov     bx, word ptr cs:[other_page]
    shl     bx, 1
    shl     bx, 1
    shl     bx, 1
    shl     bx, 1
    add     bx, 8
    cli
    mov     dx, 3D4h
    mov     al, 0Ch
    mov     ah, bh
    out     dx, ax
    jmp     short $+2
loc_F0D3:
    jmp     short $+2
loc_F0D5:
    inc     al
    mov     ah, bl
    out     dx, ax
    jmp     short $+2
loc_F0DC:
    jmp     short $+2
loc_F0DE:
    sti
    push    ax
    push    dx
    mov     dx, 3DAh
    in      al, dx
    test    al, 8
    je      loc_F0EE
loc_F0E9:
    in      al, dx
    test    al, 8
    jne     loc_F0E9
loc_F0EE:
    in      al, dx
    test    al, 8
    je      loc_F0EE
    pop     dx
    pop     ax
    dec     bx
    cli
    mov     dx, 3D4h
    mov     al, 0Ch
    mov     ah, bh
    out     dx, ax
    jmp     short $+2
loc_F101:
    jmp     short $+2
loc_F103:
    inc     al
    mov     ah, bl
    out     dx, ax
    jmp     short $+2
loc_F10A:
    jmp     short $+2
loc_F10C:
    sti
    push    ax
    push    dx
    mov     dx, 3DAh
    in      al, dx
    test    al, 8
    je      loc_F11C
loc_F117:
    in      al, dx
    test    al, 8
    jne     loc_F117
loc_F11C:
    in      al, dx
    test    al, 8
    je      loc_F11C
    pop     dx
    pop     ax
    dec     bx
    cli
    mov     dx, 3D4h
    mov     al, 0Ch
    mov     ah, bh
    out     dx, ax
    jmp     short $+2
loc_F12F:
    jmp     short $+2
loc_F131:
    inc     al
    mov     ah, bl
    out     dx, ax
    jmp     short $+2
loc_F138:
    jmp     short $+2
loc_F13A:
    sti
    push    ax
    push    dx
    mov     dx, 3DAh
    in      al, dx
    test    al, 8
    je      loc_F14A
loc_F145:
    in      al, dx
    test    al, 8
    jne     loc_F145
loc_F14A:
    in      al, dx
    test    al, 8
    je      loc_F14A
    pop     dx
    pop     ax
    dec     bx
    cli
    mov     dx, 3D4h
    mov     al, 0Ch
    mov     ah, bh
    out     dx, ax
    jmp     short $+2
loc_F15D:
    jmp     short $+2
loc_F15F:
    inc     al
    mov     ah, bl
    out     dx, ax
    jmp     short $+2
loc_F166:
    jmp     short $+2
loc_F168:
    sti
    push    ax
    push    dx
    mov     dx, 3DAh
    in      al, dx
    test    al, 8
    je      loc_F178
loc_F173:
    in      al, dx
    test    al, 8
    jne     loc_F173
loc_F178:
    in      al, dx
    test    al, 8
    je      loc_F178
    pop     dx
    pop     ax
    dec     bx
    cli
    mov     dx, 3D4h
    mov     al, 0Ch
    mov     ah, bh
    out     dx, ax
    jmp     short $+2
loc_F18B:
    jmp     short $+2
loc_F18D:
    inc     al
    mov     ah, bl
    out     dx, ax
    jmp     short $+2
loc_F194:
    jmp     short $+2
loc_F196:
    sti
    push    ax
    push    dx
    mov     dx, 3DAh
    in      al, dx
    test    al, 8
    je      loc_F1A6
loc_F1A1:
    in      al, dx
    test    al, 8
    jne     loc_F1A1
loc_F1A6:
    in      al, dx
    test    al, 8
    je      loc_F1A6
    pop     dx
    pop     ax
    dec     bx
    cli
    mov     dx, 3D4h
    mov     al, 0Ch
    mov     ah, bh
    out     dx, ax
    jmp     short $+2
loc_F1B9:
    jmp     short $+2
loc_F1BB:
    inc     al
    mov     ah, bl
    out     dx, ax
    jmp     short $+2
loc_F1C2:
    jmp     short $+2
loc_F1C4:
    sti
    push    ax
    push    dx
    mov     dx, 3DAh
    in      al, dx
    test    al, 8
    je      loc_F1D4
loc_F1CF:
    in      al, dx
    test    al, 8
    jne     loc_F1CF
loc_F1D4:
    in      al, dx
    test    al, 8
    je      loc_F1D4
    pop     dx
    pop     ax
    dec     bx
    cli
    mov     dx, 3D4h
    mov     al, 0Ch
    mov     ah, bh
    out     dx, ax
    jmp     short $+2
loc_F1E7:
    jmp     short $+2
loc_F1E9:
    inc     al
    mov     ah, bl
    out     dx, ax
    jmp     short $+2
loc_F1F0:
    jmp     short $+2
loc_F1F2:
    sti
    push    ax
    push    dx
    mov     dx, 3DAh
    in      al, dx
    test    al, 8
    je      loc_F202
loc_F1FD:
    in      al, dx
    test    al, 8
    jne     loc_F1FD
loc_F202:
    in      al, dx
    test    al, 8
    je      loc_F202
    pop     dx
    pop     ax
    dec     bx
    cli
    mov     dx, 3D4h
    mov     al, 0Ch
    mov     ah, bh
    out     dx, ax
    jmp     short $+2
loc_F215:
    jmp     short $+2
loc_F217:
    inc     al
    mov     ah, bl
    out     dx, ax
    jmp     short $+2
loc_F21E:
    jmp     short $+2
loc_F220:
    sti
    push    ax
    push    dx
    mov     dx, 3DAh
    in      al, dx
    test    al, 8
    je      loc_F230
loc_F22B:
    in      al, dx
    test    al, 8
    jne     loc_F22B
loc_F230:
    in      al, dx
    test    al, 8
    je      loc_F230
    pop     dx
    pop     ax
    dec     bx
    cli
    mov     dx, 3D4h
    mov     al, 0Ch
    mov     ah, bh
    out     dx, ax
    jmp     short $+2
loc_F243:
    jmp     short $+2
loc_F245:
    inc     al
    mov     ah, bl
    out     dx, ax
    jmp     short $+2
loc_F24C:
    jmp     short $+2
loc_F24E:
    sti
    push    ax
    push    dx
    mov     dx, 3DAh
    in      al, dx
    test    al, 8
    je      loc_F25E
loc_F259:
    in      al, dx
    test    al, 8
    jne     loc_F259
loc_F25E:
    in      al, dx
    test    al, 8
    je      loc_F25E
    pop     dx
    pop     ax
    dec     bx
    mov     byte ptr cs:[vsync_ticks], 0
    mov     ds, word ptr cs:[background_page]
    mov     ax, word ptr cs:[other_page]
    xor     ax, 586h
    mov     es, ax
    xor     si, si
    xor     di, di
    mov     ax, 140h
    mov     bx, 0C8h
    mov     cx, 140h
    mov     dx, 1C0h
    call    copy_screen_rows
    xor     word ptr cs:[other_page], 586h
    clc
loc_F295:
    pop     ds
    ret
loc_F297:
    stc
    jmp     short loc_F295

; Rebuild actor sort keys in DS using the list of slot pointers, then order the
; entries.
sort_actors:
    mov     ds, word ptr cs:[saved_data_segment]
    mov     es, word ptr cs:[saved_data_segment]
    mov     di, offset actor_order
    mov     cx, 45h
loc_F2AA:
    mov     si, word ptr [di + 2]
    mov     ax, word ptr [si + 4]
    add     ax, word ptr [si + 8]
    add     ax, word ptr [si + 0Ah]
    stosw
    inc     di
    inc     di
    loop    loc_F2AA
    mov     dx, 45h
loc_F2BE:
    mov     cx, dx
    add     dx, cx
    add     dx, cx
    shr     dx, 1
    shr     dx, 1
    cmp     dx, 0Ah
    jg      loc_F2D5
    cmp     dx, 9
    jl      loc_F2D5
    mov     dx, 0Bh
loc_F2D5:
    xor     bl, bl
    mov     cx, 45h
    sub     cx, dx
    mov     si, offset actor_order
    mov     di, dx
    shl     di, 1
    shl     di, 1
    add     di, si
loc_F2E7:
    cmpsw
    jg      loc_F2F2
    inc     si
    inc     si
    inc     di
    inc     di
    loop    loc_F2E7
    jmp     short loc_F305
loc_F2F2:
    dec     di
    dec     di
    mov     ax, word ptr [di]
    xchg    word ptr [si - 2], ax
    stosw
    mov     ax, word ptr [di]
    xchg    word ptr [si], ax
    stosw
    inc     si
    inc     si
    mov     bl, 1
    loop    loc_F2E7
loc_F305:
    cmp     dx, 1
    jg      loc_F2BE
    or      bl, bl
    jne     loc_F2D5
    ret
    db 0
