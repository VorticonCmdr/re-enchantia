; Scene  /  CS:4A77h

; Copy the initialized object region into a new DOS block. Save DS and ES. Failure
; exits the program.
backup_scene_objects:
    push    ds
    push    es
    mov     ax, CURSE_DATA
    mov     ds, ax
    mov     si, offset initial_objects
    mov     bx, 1DFh
    mov     ah, 48h
    int     21h
    jae     loc_4A8D
    jmp     near ptr exit_to_dos
loc_4A8D:
    mov     word ptr [objects_backup_seg], ax
    mov     es, ax
    xor     di, di
    mov     cx, 1DE1h
    rep movsb
    pop     es
    pop     ds
    ret
    ret

; Restore objects from the saved segment and reset action state. Save DS and ES.
restore_scene_objects:
    push    ds
    push    es
    mov     ax, CURSE_DATA
    mov     es, ax
    mov     di, offset initial_objects
    mov     ds, word ptr es:[53B3h]
    xor     si, si
    mov     cx, 1DE1h
    rep movsb
    mov     ax, es
    mov     ds, ax
    mov     word ptr [action_cursor], 0
    mov     byte ptr [state_3594], 0
    mov     byte ptr [state_3595], 1
    mov     byte ptr [state_3596], 0
    mov     byte ptr [state_3593], 0
    mov     byte ptr [state_35CB], 4
    mov     byte ptr [state_35CC], 4
    mov     byte ptr [state_35CD], 4
    mov     byte ptr [state_35C9], 0
    mov     byte ptr [state_35CA], 0
    pop     es
    pop     ds
    ret
    db 0
actor_sprite_seg label byte
    dw 0

; AL chooses entry mode, BX selects an entrance. Six bytes of BP locals. Set up room
; map, sprites, sound and page state. Save BP, DS and ES.
load_room:
    push    bp
    mov     bp, sp
    sub     sp, 6
    push    ds
    push    es
    mov     byte ptr [bp - 6], al
    mov     ds, word ptr cs:[saved_data_segment]
    mov     es, word ptr cs:[saved_data_segment]
    mov     word ptr [state_3598], bx
    mov     byte ptr [state_2C0B], 0
    mov     word ptr [state_2C1A], 0
    push    bx
    mov     al, 0FFh
    mov     si, offset player_slot
    call    dispatch_sound
    mov     ax, 20h
    mov     bx, 100h
    mov     si, offset scene_palette
    call    transfer_palette
    mov     ax, 0A000h
    mov     es, ax
    mov     dx, 3C4h
    mov     ax, 0F02h
    out     dx, ax
    xor     di, di
    xor     ax, ax
    mov     cx, 8000h
    rep stosw
    mov     ds, word ptr cs:[saved_data_segment]
    mov     es, word ptr cs:[saved_data_segment]
    pop     bx
    cmp     byte ptr [bp - 6], 0
    je      loc_4B55
    mov     al, byte ptr [state_358C]
    jmp     near ptr loc_4C8D
loc_4B55:
    mov     ax, 0Eh
    imul    bx
    add     ax, offset room_entrances
    mov     si, ax
    mov     di, offset player_slot
    cmp     bx, 4Bh
    jne     loc_4B94
    mov     ax, word ptr [player_x]
    add     ax, word ptr [scroll_x]
    sub     ax, 0B7h
    mov     dx, 3FDh
    imul    dx
    mov     cx, 3C9h
    idiv    cx
    add     ax, 4Fh
    cmp     ax, 325h
    jae     loc_4B86
    jmp     near ptr loc_4C2C
loc_4B86:
    cmp     ax, 3BFh
    jb      loc_4B8E
    jmp     near ptr loc_4C2C
loc_4B8E:
    mov     ax, 325h
    jmp     near ptr loc_4C2C
loc_4B94:
    cmp     bx, 4Ch
    jne     loc_4BB2
    mov     ax, word ptr [player_x]
    add     ax, word ptr [scroll_x]
    sub     ax, 4Fh
    mov     dx, 3B9h
    imul    dx
    mov     cx, 40Dh
    idiv    cx
    add     ax, 0B7h
    jmp     short loc_4C2C
loc_4BB2:
    cmp     bx, 4Dh
    jne     loc_4BD0
    mov     ax, word ptr [player_x]
    add     ax, word ptr [scroll_x]
    sub     ax, 8Eh
    mov     dx, 3D4h
    imul    dx
    mov     cx, 392h
    idiv    cx
    add     ax, 6Eh
    jmp     short loc_4C2C
loc_4BD0:
    cmp     bx, 4Eh
    jne     loc_4BEE
    mov     ax, word ptr [player_x]
    add     ax, word ptr [scroll_x]
    sub     ax, 6Eh
    mov     dx, 382h
    imul    dx
    mov     cx, 3E4h
    idiv    cx
    add     ax, 8Eh
    jmp     short loc_4C2C
loc_4BEE:
    cmp     bx, 4Fh
    jne     loc_4C0C
    mov     ax, word ptr [player_x]
    add     ax, word ptr [scroll_x]
    sub     ax, 92h
    mov     dx, 3BCh
    imul    dx
    mov     cx, 391h
    idiv    cx
    add     ax, 63h
    jmp     short loc_4C2C
loc_4C0C:
    cmp     bx, 50h
    jne     loc_4C2A
    mov     ax, word ptr [player_x]
    add     ax, word ptr [scroll_x]
    sub     ax, 63h
    mov     dx, 381h
    imul    dx
    mov     cx, 3CCh
    idiv    cx
    add     ax, 92h
    jmp     short loc_4C2C
loc_4C2A:
    jmp     short loc_4C43
loc_4C2C:
    push    ax
    sub     ax, 90h
    jge     loc_4C34
    xor     ax, ax
loc_4C34:
    mov     cl, 5
    shr     ax, cl
    mov     byte ptr [si + 0Ch], al
    shl     ax, cl
    pop     cx
    sub     cx, ax
    mov     word ptr [si + 2], cx
loc_4C43:
    movsw
    movsw
    movsw
    mov     ax, 20h
    stosw
    mov     ax, 30h
    stosw
    xor     ax, ax
    stosw
    stosw
    stosw
    movsw
    stosb
    mov     byte ptr [di], 1
    inc     di
    mov     byte ptr [di], 1
    inc     di
    movsw
    stosb
    mov     byte ptr [di], 1
    inc     di
    mov     byte ptr [di], 1
    inc     di
    movsw
    stosb
    mov     byte ptr [di], 1
    inc     di
    mov     byte ptr [di], 1
    inc     di
    lodsb
    mov     byte ptr [left_strip], al
    xor     ah, ah
    mov     cl, 5
    shl     ax, cl
    mov     word ptr [scroll_x], ax
    mov     ax, word ptr [player_x]
    mov     di, 35B3h
    mov     cx, 0Ah
    rep stosw
    lodsb
    mov     byte ptr [state_358C], al
loc_4C8D:
    cmp     al, 0FFh
    jne     loc_4C9B
    mov     ax, word ptr cs:[player_sprite_seg]
    mov     word ptr [state_2C4A], ax
    jmp     near ptr loc_4D2B
loc_4C9B:
    mov     byte ptr [state_2C3F], 2
    mov     byte ptr [state_2C44], 2
    mov     byte ptr [state_2C49], 2
    cmp     al, 0FEh
    jne     loc_4CD7
    mov     al, byte ptr [player_sprite]
    and     al, 7Fh
    xor     ah, ah
    mov     si, ax
    shl     si, 1
    mov     ax, word ptr cs:[actor_sprite_seg]
    mov     word ptr [state_2C4A], ax
    mov     es, ax
    add     ax, word ptr es:[si]
    mov     es, ax
    mov     ax, word ptr es:[0]
    mov     word ptr [player_width], ax
    mov     ax, word ptr es:[2]
    mov     word ptr [player_height], ax
    jmp     short loc_4D2B
loc_4CD7:
    mov     byte ptr [state_9974], al
    xor     ah, ah
    shl     ax, 1
    add     ax, offset brad_files
    mov     di, ax
    push    bx
    push    cx
    push    ds
    mov     dx, word ptr [di]
    mov     ax, 3D00h
    int     21h
    mov     bx, ax
    mov     cx, 0FA00h
    mov     ds, word ptr cs:[scene_buffer_seg]
    xor     dx, dx
    mov     ah, 3Fh
    int     21h
    mov     ah, 3Eh
    int     21h
    pop     ds
    pop     cx
    pop     bx
    mov     al, byte ptr [player_sprite]
    and     al, 7Fh
    xor     ah, ah
    mov     si, ax
    shl     si, 1
    mov     ax, word ptr cs:[scene_buffer_seg]
    mov     word ptr [state_2C4A], ax
    mov     es, ax
    add     ax, word ptr es:[si]
    mov     es, ax
    mov     ax, word ptr es:[0]
    mov     word ptr [player_width], ax
    mov     ax, word ptr es:[2]
    mov     word ptr [player_height], ax
loc_4D2B:
    mov     dx, word ptr [current_room]
    shl     bx, 1
    mov     bx, word ptr [bx + layout_indices]
    cmp     bx, dx
    jne     loc_4D3C
    jmp     near ptr loc_50D2
loc_4D3C:
    mov     word ptr [current_room], bx
    cmp     bx, 49h
    jne     loc_4D8D
    mov     word ptr [inventory], 0FFFFh
    mov     word ptr [state_5227], 0FFFFh
    mov     word ptr [state_5229], 0FFFFh
    mov     word ptr [state_522B], 0FFFFh
    mov     word ptr [state_522D], 0FFFFh
    mov     word ptr [state_522F], 0FFFFh
    mov     word ptr [state_5231], 0FFFFh
    mov     word ptr [state_5233], 0FFFFh
    mov     word ptr [state_5235], 0FFFFh
    mov     word ptr [state_5237], 0FFFFh
    mov     word ptr [inventory_state], 0FFFFh
    mov     word ptr [state_523B], 0FFFFh
loc_4D8D:
    cmp     dx, -1
    je      loc_4DD5
    mov     es, word ptr cs:[packed_buffer_seg]
    mov     ah, 49h
    int     21h
    mov     es, word ptr cs:[actor_sprite_seg]
    mov     ah, 49h
    int     21h
    mov     ax, word ptr cs:[collision_box_seg]
    or      ax, ax
    je      loc_4DB9
    mov     es, ax
    mov     ah, 49h
    int     21h
    mov     word ptr cs:[collision_box_seg], 0
loc_4DB9:
    cmp     byte ptr [config_option_ad4], 3
    jne     loc_4DD5
    mov     ax, word ptr cs:[room_sfx_seg]
    or      ax, ax
    je      loc_4DD5
    mov     es, ax
    mov     ah, 49h
    int     21h
    mov     word ptr cs:[room_sfx_seg], 0
loc_4DD5:
    cmp     byte ptr [config_option_ad3], 4
    je      loc_4DDF
    jmp     near ptr loc_4E98
loc_4DDF:
    mov     bx, word ptr [current_room]
    mov     al, byte ptr [bx + room_music]
    cmp     al, byte ptr [current_music]
    jne     loc_4DF0
    jmp     near ptr loc_4E98
loc_4DF0:
    call    pause_midi
    mov     byte ptr [current_music], al
    xor     ah, ah
    shl     ax, 1
    shl     ax, 1
    add     ax, offset music_banks
    mov     si, ax
    push    bx
    push    dx
loc_4E03:
    cmp     byte ptr [state_994A], 0
    jne     loc_4E03
    mov     es, word ptr [state_9928]
    mov     ah, 49h
    int     21h
    lodsb
    mov     byte ptr [state_806E], al
    lodsw
    push    ds
    mov     dx, ax
    mov     ah, 4Eh
    xor     cx, cx
    int     21h
    jb      loc_4E84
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
    jb      loc_4E84
    mov     word ptr [state_9928], ax
    mov     ax, 3D00h
    int     21h
    jb      loc_4E84
    mov     bx, ax
    push    si
    mov     si, word ptr [state_9928]
    xor     dx, dx
    shl     di, 1
    je      loc_4E77
loc_4E65:
    mov     cx, 8000h
    mov     ds, si
    mov     ah, 3Fh
    int     21h
    jb      loc_4E84
    add     si, 800h
    dec     di
    ja      loc_4E65
loc_4E77:
    pop     cx
    mov     ds, si
    mov     ah, 3Fh
    int     21h
    jb      loc_4E84
    mov     ah, 3Eh
    int     21h
loc_4E84:
    pop     ds
    jae     loc_4E8A
    jmp     near ptr exit_to_dos
loc_4E8A:
    pop     dx
    pop     bx
    mov     word ptr [state_9926], 0
    mov     si, 806Ch
    call    send_midi_sequence
loc_4E98:
    mov     bx, word ptr [current_room]
    shl     bx, 1
    mov     bx, word ptr [bx + strip_directory]
    mov     cl, byte ptr [bx]
    mov     byte ptr [state_0AEC], cl
    inc     bx
    mov     word ptr [state_0AED], bx
    sub     cl, 0Ah
    sub     cl, byte ptr [left_strip]
    jge     loc_4EC8
    mov     al, cl
    neg     al
    sub     byte ptr [left_strip], al
    mov     cl, 5
    xor     ah, ah
    shl     ax, cl
    add     word ptr [player_x], ax
loc_4EC8:
    mov     si, word ptr [current_room]
    shl     si, 1
    shl     si, 1
    shl     si, 1
    add     si, offset room_files
    lodsw
    mov     dx, ax
    mov     ax, 3D00h
    int     21h
    jae     loc_4EE3
    jmp     near ptr loc_525C
loc_4EE3:
    mov     bx, ax
    mov     cx, 240h
    mov     dx, offset scene_palette
    mov     ah, 3Fh
    int     21h
    mov     cx, 2
    mov     dx, offset state_8084
    mov     ah, 3Fh
    int     21h
    mov     cx, bx
    mov     bx, word ptr [state_8084]
    mov     ah, 48h
    int     21h
    jae     loc_4F08
    jmp     near ptr exit_to_dos
loc_4F08:
    mov     word ptr cs:[packed_buffer_seg], ax
    mov     di, ax
    mov     bx, cx
loc_4F10:
    mov     cx, 0FA00h
    mov     ds, di
    xor     dx, dx
    mov     ah, 3Fh
    int     21h
    add     di, 0FA0h
    cmp     ax, cx
    je      loc_4F10
    mov     ah, 3Eh
    int     21h
    mov     ds, word ptr cs:[saved_data_segment]
    lodsw
    push    si
    push    ds
    mov     dx, ax
    mov     ah, 4Eh
    xor     cx, cx
    int     21h
    jb      loc_4F9D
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
    jb      loc_4F9D
    mov     word ptr cs:[actor_sprite_seg], ax
    mov     ax, 3D00h
    int     21h
    jb      loc_4F9D
    mov     bx, ax
    push    si
    mov     si, word ptr cs:[actor_sprite_seg]
    xor     dx, dx
    shl     di, 1
    je      loc_4F90
loc_4F7E:
    mov     cx, 8000h
    mov     ds, si
    mov     ah, 3Fh
    int     21h
    jb      loc_4F9D
    add     si, 800h
    dec     di
    ja      loc_4F7E
loc_4F90:
    pop     cx
    mov     ds, si
    mov     ah, 3Fh
    int     21h
    jb      loc_4F9D
    mov     ah, 3Eh
    int     21h
loc_4F9D:
    pop     ds
    jae     loc_4FA3
    jmp     near ptr exit_to_dos
loc_4FA3:
    cmp     byte ptr [state_358C], 0FEh
    jne     loc_4FD0
    mov     al, byte ptr [player_sprite]
    and     al, 7Fh
    cbw
    shl     ax, 1
    mov     si, ax
    mov     ax, word ptr cs:[actor_sprite_seg]
    mov     word ptr [state_2C4A], ax
    mov     es, ax
    add     ax, word ptr es:[si]
    mov     es, ax
    mov     ax, word ptr es:[0]
    mov     word ptr [player_width], ax
    mov     ax, word ptr es:[2]
    mov     word ptr [player_height], ax
loc_4FD0:
    pop     si
    lodsw
    or      ax, ax
    je      loc_504F
    cmp     byte ptr [config_option_ad4], 3
    jne     loc_504F
    push    si
    push    ds
    mov     dx, ax
    mov     ah, 4Eh
    xor     cx, cx
    int     21h
    jb      loc_504D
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
    jb      loc_504D
    mov     word ptr cs:[room_sfx_seg], ax
    mov     ax, 3D00h
    int     21h
    jb      loc_504D
    mov     bx, ax
    push    si
    mov     si, word ptr cs:[room_sfx_seg]
    xor     dx, dx
    shl     di, 1
    je      loc_5040
loc_502E:
    mov     cx, 8000h
    mov     ds, si
    mov     ah, 3Fh
    int     21h
    jb      loc_504D
    add     si, 800h
    dec     di
    ja      loc_502E
loc_5040:
    pop     cx
    mov     ds, si
    mov     ah, 3Fh
    int     21h
    jb      loc_504D
    mov     ah, 3Eh
    int     21h
loc_504D:
    pop     ds
    pop     si
loc_504F:
    mov     dx, offset file_boxdet_dat
    mov     ax, 3D00h
    int     21h
    mov     dx, word ptr [current_room]
    shl     dx, 1
    mov     bx, ax
    mov     cx, 0
    mov     ax, 4200h
    int     21h
    mov     cx, 2
    mov     dx, offset state_0DF0
    mov     ah, 3Fh
    int     21h
    cmp     word ptr [state_0DF0], 0
    jne     loc_5081
    mov     word ptr cs:[collision_box_seg], 0
    jmp     short loc_50C8
loc_5081:
    mov     cx, 0
    mov     dx, word ptr [state_0DF0]
    mov     ax, 4200h
    int     21h
    mov     cx, 2
    mov     dx, offset state_0DF0
    mov     ah, 3Fh
    int     21h
    mov     ax, 0Ah
    mul     word ptr [state_0DF0]
    mov     cx, ax
    add     ax, 0Fh
    shr     ax, 1
    shr     ax, 1
    shr     ax, 1
    shr     ax, 1
    mov     dx, bx
    mov     bx, ax
    mov     ah, 48h
    int     21h
    jae     loc_50B8
    jmp     near ptr exit_to_dos
loc_50B8:
    mov     word ptr cs:[collision_box_seg], ax
    push    ds
    mov     bx, dx
    mov     ds, ax
    xor     dx, dx
    mov     ah, 3Fh
    int     21h
    pop     ds
loc_50C8:
    mov     ah, 3Eh
    int     21h
    mov     word ptr [state_0DF2], 0
loc_50D2:
    mov     word ptr [bp - 4], 9
    xor     bh, bh
    mov     bl, byte ptr [left_strip]
    add     bx, 9
    add     bx, word ptr [state_0AED]
loc_50E4:
    push    bx
    mov     ds, word ptr cs:[saved_data_segment]
    mov     es, word ptr cs:[buffer_seg_12]
    xor     di, di
    mov     al, byte ptr [bx]
    cmp     al, 0FFh
    je      loc_510B
    cbw
    shl     ax, 1
    mov     si, ax
    mov     ax, word ptr cs:[packed_buffer_seg]
    mov     ds, ax
    add     ax, word ptr [si]
    mov     ds, ax
    call    unpack_rnc2
    jmp     short loc_5114
loc_510B:
    xor     di, di
    xor     ax, ax
    mov     cx, 0C80h
    rep stosw
loc_5114:
    mov     ds, word ptr cs:[buffer_seg_12]
    mov     es, word ptr cs:[background_page]
    mov     di, word ptr [bp - 4]
    shl     di, 1
    shl     di, 1
    shl     di, 1
    mov     ax, 20h
    mov     bx, 0C8h
    mov     cx, 140h
    call    copy_to_vga
    pop     bx
    dec     bx
    dec     word ptr [bp - 4]
    jge     loc_50E4
    mov     ds, word ptr cs:[saved_data_segment]
    cmp     byte ptr [bp - 6], 0
    jne     loc_5185
    mov     word ptr [state_358D], 40h
    mov     word ptr [state_358F], 0DFh
    mov     byte ptr [state_3594], 0
    mov     byte ptr [state_3595], 0
    mov     byte ptr [state_3596], 0
    mov     byte ptr [state_3593], 0
    mov     word ptr [state_359A], 0
    mov     word ptr [state_35B0], 0
    mov     word ptr [state_35AE], 0
    mov     word ptr [state_0DFA], 0
    mov     byte ptr [state_0DEF], 0
    call    rebuild_actor_slots
loc_5185:
    mov     ds, word ptr cs:[saved_data_segment]
    mov     bx, 0FFFFh
    mov     ah, 48h
    int     21h
    mov     word ptr [state_8084], bx
    mov     ds, word ptr cs:[background_page]
    mov     es, word ptr cs:[other_page]
    xor     si, si
    xor     di, di
    mov     ax, 140h
    mov     bx, 0C8h
    mov     cx, 140h
    mov     dx, 1C0h
    call    copy_screen_rows
    mov     ax, es
    xor     ax, 586h
    mov     es, ax
    xor     si, si
    xor     di, di
    mov     ax, 140h
    mov     bx, 0C8h
    mov     cx, 140h
    mov     dx, 1C0h
    call    copy_screen_rows
    mov     ds, word ptr cs:[saved_data_segment]
    mov     word ptr [page_a_rects], 0
    mov     word ptr [page_b_rects], 0
    call    clear_page_state
    mov     byte ptr cs:[cs_0BF7], 1
    mov     es, word ptr cs:[other_page]
    call    draw_sorted_actors
    mov     ds, word ptr cs:[saved_data_segment]
    cmp     byte ptr [input_device], 1
    jne     loc_5209
    mov     es, word ptr cs:[other_page]
    mov     ax, word ptr [state_2C0C]
    mov     bx, word ptr [state_2C0E]
    call    update_cursor
loc_5209:
    mov     dx, 3D4h
    mov     bx, word ptr cs:[other_page]
    shl     bx, 1
    shl     bx, 1
    shl     bx, 1
    shl     bx, 1
    mov     al, 0Ch
    mov     ah, bh
    out     dx, ax
    inc     al
    mov     ah, bl
    out     dx, ax
    xor     word ptr cs:[other_page], 586h
    push    ax
    push    dx
    mov     dx, 3DAh
    in      al, dx
    test    al, 8
    je      loc_5239
loc_5234:
    in      al, dx
    test    al, 8
    jne     loc_5234
loc_5239:
    in      al, dx
    test    al, 8
    je      loc_5239
    pop     dx
    pop     ax
    mov     byte ptr cs:[vsync_ticks], 0
    mov     ds, word ptr cs:[saved_data_segment]
    mov     si, offset scene_palette
    mov     cx, 100h
    xor     al, al
    call    write_dac
    pop     es
    pop     ds
    mov     sp, bp
    pop     bp
    ret
loc_525C:
    jmp     near ptr exit_to_dos

; Release the packed, sprite and other scene segments through DOS function 49h. ES
; follows the block being freed.
free_scene_memory:
    mov     es, word ptr cs:[packed_buffer_seg]
    mov     ah, 49h
    int     21h
    mov     es, word ptr cs:[actor_sprite_seg]
    mov     ah, 49h
    int     21h
    mov     es, word ptr cs:[room_sfx_seg]
    mov     ah, 49h
    int     21h
    mov     es, word ptr cs:[collision_box_seg]
    mov     ah, 49h
    int     21h
    ret
shared_sfx_seg label byte
    dw 0
room_sfx_seg label byte
    dw 0
