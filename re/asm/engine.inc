; Engine  /  CS:0276h

; Game entry after the timer install. Reload DS, acquire DOS memory, run frames and
; release buffers before returning to startup.
main_loop:
    mov     ds, word ptr cs:[saved_data_segment]
    call    load_menu_assets
    call    empty_hook
    mov     bx, 191h
    mov     ah, 48h
    int     21h
    jae     loc_028D
    jmp     near ptr exit_to_dos
loc_028D:
    mov     word ptr cs:[buffer_seg_12], ax
    mov     bx, 0B17h
    mov     ah, 48h
    int     21h
    jae     loc_029D
    jmp     near ptr exit_to_dos
loc_029D:
    mov     word ptr cs:[scene_buffer_seg], ax
    push    ds
    mov     dx, offset file_std_brd
    mov     ah, 4Eh
    xor     cx, cx
    int     21h
    jb      loc_030F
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
    jb      loc_030F
    mov     word ptr [state_2C4A], ax
    mov     ax, 3D00h
    int     21h
    jb      loc_030F
    mov     bx, ax
    push    si
    mov     si, word ptr [state_2C4A]
    xor     dx, dx
    shl     di, 1
    je      loc_0302
loc_02F0:
    mov     cx, 8000h
    mov     ds, si
    mov     ah, 3Fh
    int     21h
    jb      loc_030F
    add     si, 800h
    dec     di
    ja      loc_02F0
loc_0302:
    pop     cx
    mov     ds, si
    mov     ah, 3Fh
    int     21h
    jb      loc_030F
    mov     ah, 3Eh
    int     21h
loc_030F:
    pop     ds
    mov     ax, word ptr [state_2C4A]
    mov     word ptr cs:[player_sprite_seg], ax
    push    ds
    mov     dx, offset file_mouse_spr
    mov     ah, 4Eh
    xor     cx, cx
    int     21h
    jb      loc_0385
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
    jb      loc_0385
    mov     word ptr [state_2C29], ax
    mov     ax, 3D00h
    int     21h
    jb      loc_0385
    mov     bx, ax
    push    si
    mov     si, word ptr [state_2C29]
    xor     dx, dx
    shl     di, 1
    je      loc_0378
loc_0366:
    mov     cx, 8000h
    mov     ds, si
    mov     ah, 3Fh
    int     21h
    jb      loc_0385
    add     si, 800h
    dec     di
    ja      loc_0366
loc_0378:
    pop     cx
    mov     ds, si
    mov     ah, 3Fh
    int     21h
    jb      loc_0385
    mov     ah, 3Eh
    int     21h
loc_0385:
    pop     ds
    cmp     byte ptr [config_option_ad4], 3
    jne     loc_03FE
    push    ds
    mov     dx, offset standard_sounds
    mov     ah, 4Eh
    xor     cx, cx
    int     21h
    jb      loc_03FD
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
    jb      loc_03FD
    mov     word ptr cs:[shared_sfx_seg], ax
    mov     ax, 3D00h
    int     21h
    jb      loc_03FD
    mov     bx, ax
    push    si
    mov     si, word ptr cs:[shared_sfx_seg]
    xor     dx, dx
    shl     di, 1
    je      loc_03F0
loc_03DE:
    mov     cx, 8000h
    mov     ds, si
    mov     ah, 3Fh
    int     21h
    jb      loc_03FD
    add     si, 800h
    dec     di
    ja      loc_03DE
loc_03F0:
    pop     cx
    mov     ds, si
    mov     ah, 3Fh
    int     21h
    jb      loc_03FD
    mov     ah, 3Eh
    int     21h
loc_03FD:
    pop     ds
loc_03FE:
    cmp     byte ptr [config_option_ad3], 4
    jne     loc_0480
    push    ds
    mov     dx, offset intro_music_name
    mov     ah, 4Eh
    xor     cx, cx
    int     21h
    jb      loc_0473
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
    jb      loc_0473
    mov     word ptr [state_9928], ax
    mov     ax, 3D00h
    int     21h
    jb      loc_0473
    mov     bx, ax
    push    si
    mov     si, word ptr [state_9928]
    xor     dx, dx
    shl     di, 1
    je      loc_0466
loc_0454:
    mov     cx, 8000h
    mov     ds, si
    mov     ah, 3Fh
    int     21h
    jb      loc_0473
    add     si, 800h
    dec     di
    ja      loc_0454
loc_0466:
    pop     cx
    mov     ds, si
    mov     ah, 3Fh
    int     21h
    jb      loc_0473
    mov     ah, 3Eh
    int     21h
loc_0473:
    pop     ds
    mov     word ptr [state_9926], 0
    mov     si, offset track_0E19
    call    send_midi_sequence
loc_0480:
    cmp     byte ptr [config_option_ad3], 2
    jne     loc_048D
    mov     ax, 1
    call    start_adlib_song
loc_048D:
    mov     bx, 0FA1h
    mov     ah, 48h
    int     21h
    mov     word ptr cs:[packed_buffer_seg], ax
    mov     dx, offset file_core_pal
    mov     ax, 3D00h
    int     21h
    mov     bx, ax
    mov     cx, 300h
    mov     dx, offset scene_palette
    mov     ah, 3Fh
    int     21h
    mov     ah, 3Eh
    int     21h
    mov     dx, offset file_core_dat
    mov     ax, 3D00h
    int     21h
    mov     bx, ax
    mov     cx, 0FA00h
    mov     ds, word ptr cs:[packed_buffer_seg]
    xor     dx, dx
    mov     ah, 3Fh
    int     21h
    mov     ah, 3Eh
    int     21h
    mov     es, word ptr cs:[packed_buffer_seg]
    call    unpack_rnc1
    mov     ds, word ptr cs:[packed_buffer_seg]
    mov     es, word ptr cs:[other_page]
    xor     di, di
    mov     ax, 140h
    mov     bx, 0C8h
    mov     cx, 1C0h
    call    copy_to_vga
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
    mov     cx, 100h
    xor     al, al
    mov     ds, word ptr cs:[saved_data_segment]
    mov     si, offset scene_palette
    call    write_dac
    mov     cx, 834h
    mov     byte ptr [last_scancode], 0FFh
loc_051E:
    push    ax
    push    dx
    mov     dx, 3DAh
    in      al, dx
    test    al, 8
    je      loc_052D
loc_0528:
    in      al, dx
    test    al, 8
    jne     loc_0528
loc_052D:
    in      al, dx
    test    al, 8
    je      loc_052D
    pop     dx
    pop     ax
    cmp     byte ptr ss:[0AD5h], 1
    jne     loc_0545
    call    poll_mouse_buttons
    or      bl, bl
    jne     loc_055B
    jmp     short loc_0554
loc_0545:
    cmp     byte ptr ss:[0AD5h], 2
    jne     loc_0554
    call    update_joystick
    or      bl, bl
    jne     loc_055B
loc_0554:
    cmp     byte ptr [last_scancode], 0FFh
    loope   loc_051E
loc_055B:
    mov     byte ptr [last_scancode], 0FFh
    mov     ax, 20h
    mov     bx, 100h
    mov     si, offset scene_palette
    call    transfer_palette
    mov     es, word ptr cs:[other_page]
    xor     di, di
    mov     ax, 140h
    mov     bx, 0C8h
    mov     cx, 1C0h
    call    fill_rect
    mov     ds, word ptr cs:[saved_data_segment]
    mov     dx, offset file_title_pal
    mov     ax, 3D00h
    int     21h
    mov     bx, ax
    mov     cx, 300h
    mov     dx, offset scene_palette
    mov     ah, 3Fh
    int     21h
    mov     ah, 3Eh
    int     21h
    mov     dx, offset file_title_dat
    mov     ax, 3D00h
    int     21h
    mov     bx, ax
    mov     cx, 0FA00h
    mov     ds, word ptr cs:[packed_buffer_seg]
    xor     dx, dx
    mov     ah, 3Fh
    int     21h
    mov     ah, 3Eh
    int     21h
    mov     es, word ptr cs:[packed_buffer_seg]
    call    unpack_rnc1
    mov     ds, word ptr cs:[packed_buffer_seg]
    mov     es, word ptr cs:[other_page]
    xor     di, di
    mov     ax, 140h
    mov     bx, 0C8h
    mov     cx, 1C0h
    call    copy_to_vga
    mov     es, word ptr cs:[packed_buffer_seg]
    mov     ah, 49h
    int     21h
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
    mov     cx, 100h
    xor     al, al
    mov     ds, word ptr cs:[saved_data_segment]
    mov     si, offset scene_palette
    call    write_dac
    mov     byte ptr [last_scancode], 0FFh
    mov     byte ptr cs:[cs_0BF7], 0
loc_061D:
    mov     ax, CURSE_DATA
    mov     ds, ax
    cmp     byte ptr [input_device], 1
    jne     loc_0638
    call    poll_mouse_buttons
    test    bl, 1
    jne     loc_0671
    test    bl, 2
    jne     loc_0664
    jmp     short loc_064C
loc_0638:
    cmp     byte ptr [input_device], 2
    jne     loc_064C
    call    update_joystick
    test    bl, 1
    jne     loc_0671
    test    bl, 2
    jne     loc_0664
loc_064C:
    cmp     byte ptr [last_scancode], 0FFh
    je      loc_061D
    mov     al, byte ptr [last_scancode]
    xor     ah, ah
    mov     bx, ax
    mov     byte ptr [bx + key_down], 0
    cmp     bx, 1
    jne     loc_0671
loc_0664:
    call    load_game_menu
    mov     byte ptr cs:[cs_0BF7], 1
    or      ax, ax
    jne     loc_06BA
loc_0671:
    call    play_intro
    mov     ds, word ptr cs:[saved_data_segment]
    mov     dx, offset file_sprites_pal
    mov     ax, 3D00h
    int     21h
    mov     bx, ax
    mov     cx, 0
    mov     dx, 240h
    mov     ax, 4201h
    int     21h
    mov     cx, 0C0h
    mov     dx, 0D2Fh
    mov     ah, 3Fh
    int     21h
    mov     ah, 3Eh
    int     21h
    mov     cx, 100h
    xor     al, al
    mov     ds, word ptr cs:[saved_data_segment]
    mov     si, offset scene_palette
    call    write_dac
    mov     byte ptr cs:[cs_0BF7], 1
    mov     bx, 0FFFFh
    xor     al, al
    call    load_room
loc_06BA:
    mov     ds, word ptr cs:[saved_data_segment]
    mov     byte ptr [actor_slots], 0
    cmp     byte ptr [input_device], 1
    jne     loc_06E5
    mov     byte ptr [actor_slots], 1
    mov     word ptr [state_2C0C], 98h
    mov     word ptr [state_2C0E], 5Ch
    mov     cx, 98h
    mov     dx, 5Ch
    call    clamp_mouse
loc_06E5:
    call    composite_page
    mov     ax, word ptr [player_x]
    mov     word ptr [state_0AE6], ax
    mov     ax, word ptr [player_y]
    mov     word ptr [state_0AE8], ax
    mov     bx, offset key_down
    cmp     byte ptr [bx + 1Dh], 0
    je      loc_0706
    cmp     byte ptr [bx + 2Eh], 0
    je      loc_0706
    jmp     near ptr loc_0BC7
loc_0706:
    cmp     byte ptr [state_3595], 0
    je      loc_0788
    cmp     byte ptr [bx + 1], 0
    je      loc_0788
    mov     byte ptr [bx + 1], 0
    cmp     byte ptr [input_device], 1
    jne     loc_0752
    mov     al, byte ptr [state_2C0B]
    push    ax
    push    word ptr [state_2C0C]
    push    word ptr [state_2C0E]
    mov     byte ptr [state_2C0B], 0
    call    run_menu
    pop     word ptr [state_2C0E]
    pop     word ptr [state_2C0C]
    pop     ax
    cmp     byte ptr [state_2C0B], 0
    jne     loc_0745
    mov     byte ptr [state_2C0B], al
loc_0745:
    mov     cx, word ptr [state_2C0C]
    mov     dx, word ptr [state_2C0E]
    call    clamp_mouse
    jmp     short loc_06E5
loc_0752:
    mov     byte ptr [actor_slots], 1
    mov     byte ptr [state_2C0B], 0
    call    run_menu
    mov     byte ptr [actor_slots], 0
    cmp     byte ptr [state_2C0B], 0
    je      loc_0785
    mov     byte ptr [actor_slots], 1
    mov     word ptr [state_2C1A], 1A2Eh
    mov     byte ptr [state_2C1C], 0
    mov     byte ptr [state_2C1D], 0Fh
    mov     byte ptr [state_2C1E], 1
loc_0785:
    jmp     near ptr loc_06E5
loc_0788:
    cmp     byte ptr [bx + 19h], 0
    je      loc_0798
    mov     byte ptr [bx + 19h], 0
    mov     si, offset pause_caption
    call    draw_caption
loc_0798:
    cmp     byte ptr [bx + 1Fh], 0
    je      loc_07AB
loc_079E:
    neg     byte ptr [state_0DFC]
    add     byte ptr [state_0DFC], 1
    mov     byte ptr [bx + 1Fh], 0
loc_07AB:
    cmp     byte ptr [state_0DFC], 0
    je      loc_07C4
loc_07B2:
    cmp     byte ptr [bx + 1Fh], 0
    jne     loc_079E
    cmp     byte ptr [bx + 39h], 0
    je      loc_07B2
loc_07BE:
    cmp     byte ptr [bx + 39h], 0
    jne     loc_07BE
loc_07C4:
    cmp     byte ptr [bx + 24h], 0
    je      loc_07DF
    mov     byte ptr [bx + 24h], 0
    cmp     byte ptr [state_0AD1], 1
    jne     loc_07DF
    mov     byte ptr [input_device], 2
    mov     byte ptr [actor_slots], 0
loc_07DF:
    cmp     byte ptr [bx + 32h], 0
    je      loc_081B
    mov     byte ptr [bx + 32h], 0
    cmp     byte ptr [state_0AD2], 0
    je      loc_081B
    cmp     byte ptr [input_device], 1
    je      loc_081B
    mov     byte ptr [input_device], 1
    mov     byte ptr [actor_slots], 1
    mov     byte ptr [state_2C0B], 0
    mov     word ptr [state_2C0C], 98h
    mov     word ptr [state_2C0E], 5Ch
    mov     cx, 98h
    mov     dx, 5Ch
    call    clamp_mouse
loc_081B:
    cmp     byte ptr [bx + 25h], 0
    je      loc_082F
    mov     byte ptr [bx + 25h], 0
    mov     byte ptr [input_device], 0
    mov     byte ptr [actor_slots], 0
loc_082F:
    cmp     byte ptr [state_3594], 0
    je      loc_0870
    cmp     byte ptr [input_device], 0
    jne     loc_0870
    xor     si, si
    cmp     byte ptr [bx + 4Bh], 0
    je      loc_0849
    nosmart    ; preserve the full word immediate
    or      si, 1
    smart
loc_0849:
    shl     si, 1
    cmp     byte ptr [bx + 4Dh], 0
    je      loc_0855
    nosmart    ; preserve the full word immediate
    or      si, 1
    smart
loc_0855:
    shl     si, 1
    cmp     byte ptr [bx + 48h], 0
    je      loc_0861
    nosmart    ; preserve the full word immediate
    or      si, 1
    smart
loc_0861:
    shl     si, 1
    cmp     byte ptr [bx + 50h], 0
    je      loc_086D
    nosmart    ; preserve the full word immediate
    or      si, 1
    smart
loc_086D:
    call    dispatch_direction
loc_0870:
    cmp     byte ptr [input_device], 1
    jne     loc_08E2
    call    poll_mouse_buttons
    call    update_mouse_position
    mov     word ptr [state_2C0C], cx
    mov     word ptr [state_2C0E], dx
    cmp     byte ptr [state_3595], 0
    je      loc_08C2
    test    bx, 2
    je      loc_08C2
    mov     al, byte ptr [state_2C0B]
    push    ax
    push    word ptr [state_2C0C]
    push    word ptr [state_2C0E]
    call    run_menu
    pop     word ptr [state_2C0E]
    pop     word ptr [state_2C0C]
    pop     ax
    cmp     byte ptr [state_2C0B], 0
    jne     loc_08B4
    mov     byte ptr [state_2C0B], al
loc_08B4:
    mov     cx, word ptr [state_2C0C]
    mov     dx, word ptr [state_2C0E]
    call    clamp_mouse
    jmp     near ptr loc_06E5
loc_08C2:
    test    bx, 1
    je      loc_08DF
    cmp     byte ptr [state_3594], 0
    je      loc_08DF
    call    prepare_actor_list
    mov     si, word ptr [state_0DFA]
    or      si, si
    je      loc_08DF
    call    resolve_motion
    jmp     short $+2
loc_08DF:
    jmp     near ptr loc_096D
loc_08E2:
    cmp     byte ptr [input_device], 2
    je      loc_08EC
    jmp     near ptr loc_096D
loc_08EC:
    call    update_joystick
    jae     loc_08FA
    mov     byte ptr [input_device], 0
    xor     cx, cx
    xor     dx, dx
loc_08FA:
    cmp     byte ptr [state_3595], 0
    je      loc_093B
    or      bl, bl
    je      loc_093B
    mov     byte ptr [actor_slots], 1
    mov     byte ptr [state_2C0B], 0
    call    run_menu
    mov     byte ptr [actor_slots], 0
    cmp     byte ptr [state_2C0B], 0
    je      loc_0938
    mov     byte ptr [actor_slots], 1
    mov     word ptr [state_2C1A], 1A2Eh
    mov     byte ptr [state_2C1C], 0
    mov     byte ptr [state_2C1D], 0Fh
    mov     byte ptr [state_2C1E], 1
loc_0938:
    jmp     near ptr loc_06E5
loc_093B:
    cmp     byte ptr [state_3594], 0
    je      loc_096D
    xor     si, si
    or      cx, cx
    jge     loc_094C
    nosmart    ; preserve the full word immediate
    or      si, 1
    smart
loc_094C:
    shl     si, 1
    or      cx, cx
    jle     loc_0956
    nosmart    ; preserve the full word immediate
    or      si, 1
    smart
loc_0956:
    shl     si, 1
    or      dx, dx
    jge     loc_0960
    nosmart    ; preserve the full word immediate
    or      si, 1
    smart
loc_0960:
    shl     si, 1
    or      dx, dx
    jle     loc_096A
    nosmart    ; preserve the full word immediate
    or      si, 1
    smart
loc_096A:
    call    dispatch_direction
loc_096D:
    cmp     word ptr [state_359A], 0
    je      loc_099A
    mov     ax, word ptr [state_35A6]
    add     word ptr [state_359E], ax
    mov     ax, word ptr [state_35A8]
    adc     word ptr [player_x], ax
    mov     ax, word ptr [state_35AA]
    add     word ptr [state_35A2], ax
    mov     ax, word ptr [state_35AC]
    adc     word ptr [player_y], ax
    sub     word ptr [state_359A], 1
    je      loc_099A
    jmp     near ptr loc_0A59
loc_099A:
    mov     si, word ptr [state_0DFA]
    or      si, si
    jne     loc_09A5
    jmp     near ptr loc_0A59
loc_09A5:
    mov     si, word ptr [si]
    or      si, si
    je      loc_09B5
    mov     word ptr [state_0DFA], si
    call    resolve_motion
    jmp     near ptr loc_0A59
loc_09B5:
    mov     si, word ptr [state_0DFA]
    mov     word ptr [state_0DFA], 0
    cmp     word ptr [motion_track_x], 0
    jne     loc_09C9
    jmp     near ptr loc_0A54
loc_09C9:
    mov     ax, word ptr [player_width]
    shr     ax, 1
    dec     ax
    neg     ax
    add     ax, word ptr [si + 2]
    mov     word ptr [player_x], ax
    mov     ax, word ptr [si + 4]
    sub     ax, word ptr [player_height]
    inc     ax
    mov     word ptr [player_y], ax
    mov     si, offset motion_track_x
    mov     di, offset player_track_x
    mov     ax, ds
    mov     es, ax
    mov     cx, 0Fh
    rep movsb
    mov     word ptr [motion_track_x], 0
    mov     word ptr [motion_track_y], 0
    mov     word ptr [motion_frames], 0
    mov     si, offset queued_motion
    mov     cx, 46h
loc_0A09:
    xor     bx, bx
    xchg    word ptr [si], bx
    or      bx, bx
    je      loc_0A52
    mov     dx, word ptr [si + 2]
    xor     ax, ax
    xchg    word ptr [si + 4], ax
    or      ax, ax
    je      loc_0A27
    mov     word ptr [bx + 10h], ax
    mov     byte ptr [bx + 12h], 0
    mov     word ptr [bx + 13h], dx
loc_0A27:
    xor     ax, ax
    xchg    word ptr [si + 6], ax
    or      ax, ax
    je      loc_0A3A
    mov     word ptr [bx + 15h], ax
    mov     byte ptr [bx + 17h], 0
    mov     word ptr [bx + 18h], dx
loc_0A3A:
    xor     ax, ax
    xchg    word ptr [si + 8], ax
    or      ax, ax
    je      loc_0A4D
    mov     word ptr [bx + 1Ah], ax
    mov     byte ptr [bx + 1Ch], 0
    mov     word ptr [bx + 1Dh], dx
loc_0A4D:
    add     si, 0Ah
    loop    loc_0A09
loc_0A52:
    jmp     short loc_0A59
loc_0A54:
    xor     si, si
    call    dispatch_direction
loc_0A59:
    call    update_actor_slots
    cmp     byte ptr [state_9975], 0FFh
    je      loc_0A6E
    mov     bl, byte ptr [state_9975]
    mov     byte ptr [state_9975], 0FFh
    jmp     short loc_0AE5
loc_0A6E:
    cmp     byte ptr [state_3596], 0
    jne     loc_0A78
    jmp     near ptr loc_0BA6
loc_0A78:
    mov     ax, word ptr [player_y]
    mov     word ptr [state_0AEA], ax
    mov     byte ptr cs:[cs_0BF6], 1
loc_0A84:
    mov     ax, word ptr [player_x]
    add     ax, word ptr [scroll_x]
    mov     cx, ax
    add     cx, word ptr [player_width]
    dec     cx
    mov     bx, word ptr [player_y]
    mov     dx, bx
    add     bx, word ptr [player_height]
    add     dx, word ptr [player_height]
    dec     dx
    mov     si, 6
    mov     di, 4
    cmp     byte ptr [state_358C], 14h
    jne     loc_0AB4
    mov     si, 3
    mov     di, 2
loc_0AB4:
    add     ax, si
    sub     cx, si
    sub     bx, di
    call    scan_collision_boxes
    or      ax, ax
    jne     loc_0AC4
    jmp     near ptr loc_0B82
loc_0AC4:
    test    al, 8
    je      loc_0ACE
    call    set_actor_sequence
    jmp     near ptr loc_0BA0
loc_0ACE:
    test    al, 4
    je      loc_0AE1
    mov     ax, 20h
    mov     bx, 100h
    mov     si, offset scene_palette
    call    transfer_palette
    jmp     near ptr loc_0BC7
loc_0AE1:
    test    al, 2
    je      loc_0AEF
loc_0AE5:
    xor     bh, bh
    xor     al, al
    call    load_room
    jmp     near ptr loc_06E5
loc_0AEF:
    test    al, 1
    jne     loc_0AF6
    jmp     near ptr loc_0B82
loc_0AF6:
    cmp     byte ptr cs:[cs_0BF6], 0
    je      loc_0B3A
    mov     byte ptr cs:[cs_0BF6], 0
    cmp     bl, 1
    jne     loc_0B1F
    cmp     word ptr [player_track_frames], 0
    jne     loc_0B3A
    inc     word ptr [state_0AEA]
    inc     word ptr [state_0AE8]
    inc     word ptr [player_y]
    jmp     near ptr loc_0A84
loc_0B1F:
    cmp     bl, 2
    jne     loc_0B3A
    cmp     word ptr [player_track_frames], 0
    jne     loc_0B3A
    dec     word ptr [state_0AEA]
    dec     word ptr [state_0AE8]
    dec     word ptr [player_y]
    jmp     near ptr loc_0A84
loc_0B3A:
    mov     ax, word ptr [state_0AE8]
    cmp     ax, word ptr [player_y]
    je      loc_0B5B
    mov     word ptr [state_35A4], ax
    mov     word ptr [state_35A2], 0
    mov     word ptr [player_y], ax
    mov     ax, word ptr [state_0AE6]
    cmp     ax, word ptr [player_x]
    je      loc_0B82
    jmp     near ptr loc_0A84
loc_0B5B:
    mov     ax, word ptr [state_0AE6]
    cmp     ax, word ptr [player_x]
    je      loc_0B82
    mov     word ptr [state_35A0], ax
    mov     word ptr [state_359E], 0
    mov     word ptr [player_x], ax
    mov     ax, word ptr [state_0AEA]
    mov     word ptr [state_35A4], ax
    mov     word ptr [state_35A2], 0
    mov     word ptr [player_y], ax
    jmp     near ptr loc_0A84
loc_0B82:
    mov     ax, word ptr [state_0AE6]
    cmp     ax, word ptr [player_x]
    jne     loc_0BA0
    mov     ax, word ptr [state_0AE8]
    cmp     ax, word ptr [player_y]
    jne     loc_0BA0
    dec     word ptr [state_359C]
    jg      loc_0BA6
    mov     word ptr [state_359A], 0
loc_0BA0:
    mov     word ptr [state_359C], 2
loc_0BA6:
    mov     ds, word ptr cs:[saved_data_segment]
    mov     es, word ptr cs:[saved_data_segment]
    std
    mov     di, offset state_35C5
    mov     si, 35C3h
    mov     cx, 9
    rep movsw
    mov     ax, word ptr [player_x]
    stosw
    cld
    call    update_room
    jmp     near ptr loc_06E5
loc_0BC7:
    mov     ds, word ptr cs:[saved_data_segment]
    call    free_scene_memory
    call    free_menu_assets
    mov     es, word ptr [state_2C29]
    mov     ah, 49h
    int     21h
    mov     es, word ptr cs:[player_sprite_seg]
    mov     ah, 49h
    int     21h
    mov     es, word ptr cs:[scene_buffer_seg]
    mov     ah, 49h
    int     21h
    mov     es, word ptr cs:[buffer_seg_14]
    mov     ah, 49h
    int     21h
    ret
cs_0BF6 label byte
    db 0
cs_0BF7 label byte
    db 1
