; Saves  /  CS:E19Fh

; Select and restore a save slot. Seventeen BP-local bytes. CF reports the menu
; outcome. Save BP.
load_game_menu:
    push    bp
    mov     bp, sp
    sub     sp, 11h
    mov     word ptr [bp - 2], 0
    mov     ax, word ptr cs:[other_page]
    xor     ax, 586h
    mov     word ptr cs:[cs_D582], ax
    mov     dx, offset save_file_name
    mov     ax, 3D00h
    int     21h
    jae     loc_E1C2
    jmp     near ptr loc_E316
loc_E1C2:
    mov     word ptr [bp - 4], ax
    mov     bx, ax
    mov     cx, 1
    mov     dx, offset state_B602
    mov     ah, 3Fh
    int     21h
    mov     ds, word ptr cs:[saved_data_segment]
    cmp     byte ptr [input_device], 1
    jne     loc_E1F5
    mov     cx, 0Ch
    mov     dx, 14h
    call    clamp_mouse
    mov     ax, 8
    mov     bx, 0Fh
    mov     cx, 6Fh
    mov     dx, 5Eh
    call    clip_rectangle
loc_E1F5:
    mov     word ptr [state_B603], 0Ch
    mov     word ptr [state_B605], 14h
    mov     ds, word ptr cs:[saved_data_segment]
    mov     es, word ptr cs:[saved_data_segment]
    mov     si, offset load_caption
    mov     di, 0BB88h
    mov     cx, 88h
    rep movsb
    mov     bx, word ptr [bp - 4]
    mov     di, 0BB96h
    mov     al, byte ptr [state_B602]
    call    read_slot_names
    mov     ds, word ptr cs:[cs_D582]
    mov     si, offset track_15F8
    mov     es, word ptr cs:[cs_D586]
    mov     ax, 80h
    mov     bx, 64h
    mov     cx, 1C0h
    call    blit_to_virtual
    call    draw_save_slots
    jae     loc_E243
    jmp     near ptr loc_E2CC
loc_E243:
    cbw
    mov     dx, ax
    mov     cl, al
    mov     ax, 1
    shl     al, cl
    test    byte ptr [state_B602], al
    je      loc_E2CC
    push    word ptr [state_2C29]
    mov     ax, word ptr [state_53B1]
    add     ax, 0Dh
    mul     dx
    add     ax, 0Eh
    adc     dx, 0
    mov     bx, word ptr [bp - 4]
    mov     cx, dx
    mov     dx, ax
    mov     ax, 4200h
    int     21h
    mov     cx, word ptr [state_53B1]
    mov     dx, offset actor_slots
    mov     ah, 3Fh
    int     21h
    jb      loc_E2C0
    mov     bx, word ptr [state_3598]
    mov     al, 1
    call    load_room
    pop     word ptr [state_2C29]
    mov     ax, word ptr cs:[actor_sprite_seg]
    mov     cx, 44h
    mov     si, offset actor_02
loc_E295:
    mov     word ptr [si + 1Fh], ax
    add     si, 21h
    loop    loc_E295
    mov     cx, word ptr [state_358A]
    jcxz    loc_E2B5
    mov     si, 3510h
loc_E2A6:
    mov     ax, word ptr cs:[actor_sprite_seg]
    add     ax, word ptr [si + 0Ah]
    mov     word ptr [si + 8], ax
    add     si, 0Ch
    loop    loc_E2A6
loc_E2B5:
    mov     ah, 3Eh
    int     21h
    mov     word ptr [bp - 2], 8000h
    jmp     short loc_E2F3
loc_E2C0:
    mov     ah, 3Eh
    int     21h
    mov     word ptr [bp - 2], 0
    jmp     near ptr exit_to_dos
loc_E2CC:
    mov     ds, word ptr cs:[cs_D586]
    mov     es, word ptr cs:[cs_D582]
    mov     di, offset track_15F8
    mov     ax, 80h
    mov     bx, 64h
    mov     cx, 1C0h
    call    copy_to_vga
    mov     word ptr [bp - 2], 0
    mov     ah, 3Eh
    int     21h
    mov     ds, word ptr cs:[saved_data_segment]
loc_E2F3:
    mov     ds, word ptr cs:[saved_data_segment]
    cmp     byte ptr [input_device], 1
    jne     loc_E316
    mov     cx, word ptr [selected_x]
    mov     dx, 10h
    call    clamp_mouse
    xor     ax, ax
    xor     bx, bx
    mov     cx, 13Fh
    mov     dx, 0C7h
    call    clip_rectangle
loc_E316:
    mov     ax, word ptr [bp - 2]
    or      ax, ax
    je      loc_E320
    stc
    jmp     short loc_E321
loc_E320:
    clc
loc_E321:
    mov     sp, bp
    pop     bp
    ret

; Save the current state to the selected slot. Menu callback with caller-owned near
; return address.
save_game_menu:
    push    bp
    mov     bp, sp
    sub     sp, 0Ah
    mov     dx, offset save_file_name
    mov     ax, 3D02h
    int     21h
    jb      loc_E33A
    mov     word ptr [bp - 2], ax
    jmp     short loc_E346
loc_E33A:
    mov     dx, offset save_file_name
    xor     cx, cx
    mov     ah, 3Ch
    int     21h
    mov     word ptr [bp - 2], ax
loc_E346:
    mov     bx, ax
    mov     cx, 1
    mov     dx, offset state_B602
    mov     ah, 3Fh
    int     21h
    mov     ds, word ptr cs:[saved_data_segment]
    cmp     byte ptr [input_device], 1
    jne     loc_E376
    mov     cx, 0Ch
    mov     dx, 14h
    call    clamp_mouse
    mov     ax, 8
    mov     bx, 0Fh
    mov     cx, 6Fh
    mov     dx, 5Eh
    call    clip_rectangle
loc_E376:
    mov     word ptr [state_B603], 0Ch
    mov     word ptr [state_B605], 14h
    mov     ds, word ptr cs:[saved_data_segment]
    mov     es, word ptr cs:[saved_data_segment]
    mov     si, offset save_caption
    mov     di, 0BB88h
    mov     cx, 88h
    rep movsb
    mov     bx, word ptr [bp - 2]
    mov     di, 0BB96h
    mov     al, byte ptr [state_B602]
    call    read_slot_names
    mov     ds, word ptr cs:[cs_D582]
    mov     si, offset track_15F8
    mov     es, word ptr cs:[cs_D586]
    mov     ax, 80h
    mov     bx, 64h
    mov     cx, 1C0h
    call    blit_to_virtual
    call    draw_save_slots
    jae     loc_E3C4
    jmp     near ptr loc_E74B
loc_E3C4:
    xor     ah, ah
    mov     dx, ax
    mov     cl, al
    mov     ax, 1
    shl     al, cl
    push    ax
    mov     ax, word ptr [state_53B1]
    add     ax, 0Dh
    mul     dx
    add     ax, 1
    adc     dx, 0
    mov     bx, word ptr [bp - 2]
    mov     cx, dx
    mov     dx, ax
    mov     ax, 4200h
    int     21h
    pop     ax
    test    byte ptr [state_B602], al
    je      loc_E408
    mov     cx, 0Dh
    mov     dx, offset lookup_BADA
    mov     ah, 3Fh
    int     21h
    mov     cx, 0FFFFh
    mov     dx, 0FFF3h
    mov     ax, 4201h
    int     21h
    jmp     short loc_E41E
loc_E408:
    or      byte ptr [state_B602], al
    mov     si, 0BA55h
    mov     ax, CURSE_DATA
    mov     ds, ax
    mov     es, ax
    mov     di, offset lookup_BADA
    mov     cx, 0Dh
    rep movsb
loc_E41E:
    mov     ax, CURSE_DATA
    mov     es, ax
    mov     di, 0BAE7h
    mov     cx, 0Dh
loc_E429:
    cmp     byte ptr [di - 1], 20h
    jne     loc_E433
    dec     di
    dec     cx
    jg      loc_E429
loc_E433:
    mov     word ptr [bp - 0Ah], cx
    add     cx, offset lookup_BADA
    mov     word ptr [bp - 8], cx
    mov     cx, 0Dh
    sub     cx, word ptr [bp - 0Ah]
    jcxz    loc_E449
    mov     al, 2Dh
    rep stosb
loc_E449:
    mov     ds, word ptr cs:[saved_data_segment]
    cmp     byte ptr [input_device], 1
    jne     loc_E46D
    mov     cx, 0Ch
    mov     dx, 14h
    call    clamp_mouse
    mov     ax, 8
    mov     bx, 0Fh
    mov     cx, 6Fh
    mov     dx, 4Ah
    call    clip_rectangle
loc_E46D:
    mov     word ptr [state_B603], 0Ch
    mov     word ptr [state_B605], 14h
    mov     es, word ptr cs:[cs_D582]
    mov     di, offset track_15F8
    mov     ax, 80h
    mov     bx, 64h
    mov     cx, 1C0h
    call    fill_rect
    mov     bx, 64h
    mov     cx, 37h
    mov     di, 0BA62h
    call    draw_icon_strip
    mov     ds, word ptr cs:[saved_data_segment]
    mov     byte ptr [last_scancode], 0FFh
loc_E4A3:
    mov     ds, word ptr cs:[saved_data_segment]
    mov     es, word ptr cs:[cs_D582]
    cmp     byte ptr [input_device], 1
    jne     loc_E4D1
    call    poll_mouse
    mov     word ptr [state_B603], cx
    mov     word ptr [state_B605], dx
    test    bx, 2
    je      loc_E4C8
    jmp     near ptr loc_E74B
loc_E4C8:
    test    bx, 1
    je      loc_E4D1
    jmp     near ptr loc_E595
loc_E4D1:
    cmp     byte ptr [last_scancode], 0FFh
    jne     loc_E4DB
    jmp     near ptr loc_E57D
loc_E4DB:
    mov     al, byte ptr [last_scancode]
    mov     dl, al
    xor     ah, ah
    mov     bx, offset key_down
    add     bx, ax
    mov     byte ptr [bx], 0
    mov     byte ptr [last_scancode], 0FFh
    cmp     al, 39h
    jne     loc_E4F6
    jmp     near ptr loc_E690
loc_E4F6:
    cmp     al, 0Eh
    jne     loc_E4FD
    jmp     near ptr loc_E637
loc_E4FD:
    cmp     al, 1Ch
    jne     loc_E504
    jmp     near ptr loc_E6F6
loc_E504:
    cmp     al, 52h
    jne     loc_E50B
    jmp     near ptr loc_E595
loc_E50B:
    cmp     al, 4Bh
    jne     loc_E523
    sub     word ptr [state_B603], 10h
    cmp     word ptr [state_B603], 0Ch
    jge     loc_E57D
    mov     word ptr [state_B603], 0Ch
    jmp     short loc_E57D
loc_E523:
    cmp     al, 4Dh
    jne     loc_E53B
    add     word ptr [state_B603], 10h
    cmp     word ptr [state_B603], 6Ch
    jle     loc_E57D
    mov     word ptr [state_B603], 6Ch
    jmp     short loc_E57D
loc_E53B:
    cmp     al, 48h
    jne     loc_E553
    sub     word ptr [state_B605], 0Ah
    cmp     word ptr [state_B605], 14h
    jge     loc_E57D
    mov     word ptr [state_B605], 14h
    jmp     short loc_E57D
loc_E553:
    cmp     al, 50h
    jne     loc_E56B
    add     word ptr [state_B605], 0Ah
    cmp     word ptr [state_B605], 46h
    jle     loc_E57D
    mov     word ptr [state_B605], 46h
    jmp     short loc_E57D
loc_E56B:
    mov     bx, offset menu_key_ascii
    xlat
    cmp     al, 2
    jbe     loc_E57D
    mov     ah, al
    mov     bx, offset state_B6B4
    xlat
    cmp     al, 0FFh
    jne     loc_E5D6
loc_E57D:
    cmp     byte ptr [input_device], 1
    je      loc_E587
    jmp     near ptr loc_E6C0
loc_E587:
    mov     cx, word ptr [state_B603]
    mov     dx, word ptr [state_B605]
    call    clamp_mouse
    jmp     near ptr loc_E6C0
loc_E595:
    mov     ds, word ptr cs:[saved_data_segment]
    mov     ax, word ptr [state_B603]
    mov     dl, 8
    div     dl
    mov     bl, al
    mov     ax, word ptr [state_B605]
    sub     ax, 0Fh
    mov     dl, 0Ah
    div     dl
    mov     ah, 0Fh
    mul     ah
    add     al, bl
    mov     bx, 0BA70h
    xlat
    cmp     al, 20h
    jne     loc_E5BE
    jmp     near ptr loc_E6C0
loc_E5BE:
    cmp     al, 0
    jne     loc_E5C5
    jmp     near ptr loc_E690
loc_E5C5:
    cmp     al, 1
    je      loc_E637
    cmp     al, 2
    jne     loc_E5D0
    jmp     near ptr loc_E6F6
loc_E5D0:
    mov     ah, al
    mov     bx, offset state_B6B4
    xlat
loc_E5D6:
    cmp     word ptr [bp - 0Ah], 0Dh
    jl      loc_E5DF
    jmp     near ptr loc_E4A3
loc_E5DF:
    push    ax
    mov     di, word ptr [bp - 0Ah]
    shl     di, 1
    add     di, 3
    add     di, 3B28h
    mov     ax, 8
    mov     bx, 8
    mov     cx, 1C0h
    call    fill_rect
    pop     ax
    mov     di, word ptr [bp - 8]
    mov     byte ptr [di], ah
    inc     word ptr [bp - 8]
    xor     ah, ah
    shl     ax, 1
    mov     si, ax
    mov     ax, 87h
    push    ax
    mov     ax, word ptr [bp - 0Ah]
    inc     word ptr [bp - 0Ah]
    shl     ax, 1
    shl     ax, 1
    shl     ax, 1
    add     ax, 6Ch
    push    ax
    add     ax, 6A40h
    mov     di, ax
    mov     ax, word ptr cs:[cs_D57C]
    mov     ds, ax
    add     ax, word ptr [si]
    mov     ds, ax
    xor     si, si
    xor     ax, ax
    call    draw_sprite
    add     sp, 4
    jmp     near ptr loc_E4A3
loc_E637:
    mov     ax, word ptr [bp - 0Ah]
    or      ax, ax
    jg      loc_E641
    jmp     near ptr loc_E6C0
loc_E641:
    dec     ax
    mov     word ptr [bp - 0Ah], ax
    mov     di, word ptr [bp - 8]
    mov     byte ptr [di], 20h
    dec     word ptr [bp - 8]
    mov     di, word ptr [bp - 0Ah]
    shl     di, 1
    add     di, 3
    add     di, 3B28h
    mov     ax, 8
    mov     bx, 8
    mov     cx, 1C0h
    call    fill_rect
    mov     ax, word ptr [bp - 0Ah]
    shl     ax, 1
    shl     ax, 1
    shl     ax, 1
    add     ax, 6Ch
    mov     bx, 87h
    push    bx
    push    ax
    mov     ax, word ptr cs:[cs_D57C]
    mov     ds, ax
    add     ax, word ptr ds:[36h]
    mov     ds, ax
    xor     si, si
    xor     ax, ax
    call    draw_sprite
    add     sp, 4
    jmp     near ptr loc_E4A3
loc_E690:
    cmp     word ptr [bp - 0Ah], 0Dh
    jl      loc_E699
    jmp     near ptr loc_E4A3
loc_E699:
    mov     di, word ptr [bp - 0Ah]
    shl     di, 1
    add     di, 3
    add     di, 3B28h
    mov     ax, 8
    mov     bx, 8
    mov     cx, 1C0h
    call    fill_rect
    inc     word ptr [bp - 0Ah]
    mov     di, word ptr [bp - 8]
    mov     byte ptr [di], 20h
    inc     word ptr [bp - 8]
    jmp     near ptr loc_E4A3
loc_E6C0:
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
    je      loc_E6E4
loc_E6DF:
    in      al, dx
    test    al, 8
    jne     loc_E6DF
loc_E6E4:
    in      al, dx
    test    al, 8
    je      loc_E6E4
    pop     dx
    pop     ax
    mov     es, word ptr cs:[cs_D582]
    call    select_page_state
    jmp     near ptr loc_E4A3
loc_E6F6:
    mov     ds, word ptr cs:[saved_data_segment]
    mov     es, word ptr cs:[saved_data_segment]
    cmp     word ptr [bp - 0Ah], 0
    jg      loc_E709
    jmp     near ptr loc_E4A3
loc_E709:
    mov     cx, 0Dh
    sub     cx, word ptr [bp - 0Ah]
    mov     di, word ptr [bp - 8]
    jcxz    loc_E718
    mov     al, 20h
    rep stosb
loc_E718:
    mov     bx, word ptr [bp - 2]
    mov     cx, 0Dh
    mov     dx, offset lookup_BADA
    mov     ah, 40h
    int     21h
    mov     cx, word ptr [state_53B1]
    mov     dx, offset actor_slots
    mov     ah, 40h
    int     21h
    jb      loc_E78C
    mov     cx, 0
    mov     dx, 0
    mov     ax, 4200h
    int     21h
    mov     cx, 1
    mov     dx, offset state_B602
    mov     ah, 40h
    int     21h
    mov     ah, 3Eh
    int     21h
loc_E74B:
    mov     ds, word ptr cs:[cs_D586]
    mov     es, word ptr cs:[cs_D582]
    mov     di, offset track_15F8
    mov     ax, 80h
    mov     bx, 64h
    mov     cx, 1C0h
    call    copy_to_vga
    mov     ds, word ptr cs:[saved_data_segment]
    cmp     byte ptr [input_device], 1
    jne     loc_E787
    mov     cx, word ptr [selected_x]
    mov     dx, 10h
    call    clamp_mouse
    xor     ax, ax
    xor     bx, bx
    mov     cx, 13Fh
    mov     dx, 0C7h
    call    clip_rectangle
loc_E787:
    clc
    mov     sp, bp
    pop     bp
    ret
loc_E78C:
    mov     ah, 3Eh
    int     21h
    jmp     near ptr exit_to_dos

; Delete a selected save slot. Menu callback with caller-owned near return address.
delete_game_menu:
    push    bp
    mov     bp, sp
    sub     sp, 2
    mov     dx, offset save_file_name
    mov     ax, 3D02h
    int     21h
    jae     loc_E7A6
    jmp     near ptr loc_E891
loc_E7A6:
    mov     word ptr [bp - 2], ax
    mov     bx, ax
    mov     cx, 1
    mov     dx, offset state_B602
    mov     ah, 3Fh
    int     21h
    mov     ds, word ptr cs:[saved_data_segment]
    cmp     byte ptr [input_device], 1
    jne     loc_E7D9
    mov     cx, 0Ch
    mov     dx, 14h
    call    clamp_mouse
    mov     ax, 8
    mov     bx, 0Fh
    mov     cx, 6Fh
    mov     dx, 5Eh
    call    clip_rectangle
loc_E7D9:
    mov     word ptr [state_B603], 0Ch
    mov     word ptr [state_B605], 14h
    mov     ds, word ptr cs:[saved_data_segment]
    mov     es, word ptr cs:[saved_data_segment]
    mov     si, offset delete_caption
    mov     di, 0BB88h
    mov     cx, 88h
    rep movsb
    mov     bx, word ptr [bp - 2]
    mov     di, 0BB98h
    mov     al, byte ptr [state_B602]
    call    read_slot_names
    mov     ds, word ptr cs:[cs_D582]
    mov     es, word ptr cs:[cs_D586]
    mov     si, offset track_15F8
    mov     ax, 80h
    mov     bx, 64h
    mov     cx, 1C0h
    call    blit_to_virtual
    call    draw_save_slots
    jb      loc_E855
    mov     cl, al
    mov     ax, 1
    shl     al, cl
    test    byte ptr [state_B602], al
    je      loc_E855
    xor     al, 7Fh
    and     byte ptr [state_B602], al
    mov     bx, word ptr [bp - 2]
    mov     cx, 0
    mov     dx, 0
    mov     ax, 4200h
    int     21h
    mov     cx, 1
    mov     dx, offset state_B602
    mov     ah, 40h
    int     21h
    jb      loc_E896
    mov     ah, 3Eh
    int     21h
loc_E855:
    mov     ds, word ptr cs:[cs_D586]
    mov     es, word ptr cs:[cs_D582]
    mov     di, offset track_15F8
    mov     ax, 80h
    mov     bx, 64h
    mov     cx, 1C0h
    call    copy_to_vga
    mov     ds, word ptr cs:[saved_data_segment]
    cmp     byte ptr [input_device], 1
    jne     loc_E891
    mov     cx, word ptr [selected_x]
    mov     dx, 10h
    call    clamp_mouse
    xor     ax, ax
    xor     bx, bx
    mov     cx, 13Fh
    mov     dx, 0C7h
    call    clip_rectangle
loc_E891:
    clc
    mov     sp, bp
    pop     bp
    ret
loc_E896:
    mov     ah, 3Eh
    int     21h
    jmp     near ptr exit_to_dos
