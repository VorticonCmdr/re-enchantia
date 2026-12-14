; Boot  /  CS:0000h

saved_data_segment label byte
    dw 0
saved_code_segment label byte
    dw 0
display_page label byte
    dw 0A001h
draw_page label byte
    dw 0A587h
other_page label byte
    dw 0A587h
background_page label byte
    dw 0AB0Ch, 0AEF4h
player_sprite_seg label byte
    dw 0
scene_buffer_seg label byte
    dw 0
buffer_seg_12 label byte
    dw 0
buffer_seg_14 label byte
    dw 0
packed_buffer_seg label byte
    dw 0
collision_box_seg label byte
    dw 0
include startup.asm

; Unchain VGA memory after BIOS mode 13h. Preserve the sequencer and graphics-
; controller write order.
setup_planar_vga:
    mov     ax, 13h
    int     10h
    mov     dx, 3C4h
    mov     al, 4
    out     dx, al
    inc     dx
    in      al, dx
    and     al, 0F7h
    or      al, 4
    out     dx, al
    mov     dx, 3CEh
    mov     al, 5
    out     dx, al
    inc     dx
    in      al, dx
    and     al, 0EFh
    out     dx, al
    dec     dx
    mov     al, 6
    out     dx, al
    inc     dx
    in      al, dx
    and     al, 0FDh
    out     dx, al
    mov     dx, 3C4h
    mov     ax, 0F02h
    out     dx, ax
    mov     ax, 0A000h
    mov     es, ax
    xor     di, di
    xor     ax, ax
    mov     cx, 8000h
    rep stosw
    mov     dx, 3D4h
    mov     al, 14h
    out     dx, al
    inc     dx
    in      al, dx
    and     al, 0BFh
    out     dx, al
    dec     dx
    mov     al, 17h
    out     dx, al
    inc     dx
    in      al, dx
    or      al, 40h
    out     dx, al
    dec     dx
    mov     ax, 3813h
    out     dx, ax
    mov     bx, word ptr cs:[display_page]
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

; Probe the mouse driver before choosing input and installing the timer vectors.
probe_mouse_driver:
    mov     ax, 3533h
    int     21h
    mov     ax, es
    or      ax, ax
    je      loc_00FD
    cmp     byte ptr es:[bx], 0CFh
    jne     loc_010B
loc_00FD:
    cmp     byte ptr [input_device], 1
    jne     loc_011D
    mov     byte ptr [input_device], 0
    jmp     short loc_011D
loc_010B:
    xor     ax, ax
    int     33h
    or      ax, ax
    je      loc_011D
    mov     byte ptr [state_0AD2], 1
    mov     byte ptr [actor_slots], 1
loc_011D:
    mov     ah, 3Bh
    mov     dx, offset data_directory
    int     21h
    call    install_joystick_timer
    mov     ax, 305h
    mov     bx, 31Fh
    int     16h
    call    install_keyboard
    cmp     byte ptr [config_option_ad4], 1
    jne     loc_013C
    call    stop_tone
loc_013C:
    cmp     byte ptr [config_option_ad3], 2
    jne     loc_014D
    call    reset_opl
    jae     loc_014D
    mov     byte ptr [config_option_ad3], 0
loc_014D:
    cmp     byte ptr [config_option_ad4], 3
    jne     loc_015E
    call    detect_dsp_irq
    jae     loc_015E
    mov     byte ptr [config_option_ad4], 0
loc_015E:
    cmp     byte ptr [config_option_ad3], 4
    je      loc_016C
    cmp     byte ptr [config_option_ad4], 4
    jne     loc_0189
loc_016C:
    call    detect_midi_irq
    jae     loc_0189
    cmp     byte ptr [config_option_ad3], 4
    jne     loc_017D
    mov     byte ptr [config_option_ad3], 0
loc_017D:
    cmp     byte ptr [config_option_ad4], 4
    jne     loc_0189
    mov     byte ptr [config_option_ad4], 0
loc_0189:
    push    ds
    mov     ax, 3508h
    int     21h
    mov     word ptr cs:[old_timer], bx
    mov     word ptr cs:[old_timer_segment], es
    mov     ds, word ptr cs:[saved_code_segment]
    mov     dx, offset timer_interrupt
    mov     ax, 2508h
    int     21h
    mov     al, 36h
    out     43h, al
    jmp     short $+2
loc_01AC:
    jmp     short $+2
loc_01AE:
    mov     ax, 4250h
    out     40h, al
    jmp     short $+2
loc_01B5:
    jmp     short $+2
loc_01B7:
    mov     al, ah
    out     40h, al
    jmp     short $+2
loc_01BD:
    jmp     short $+2
loc_01BF:
    pop     ds
    call    main_loop
    push    ds
    mov     al, 36h
    out     43h, al
    jmp     short $+2
loc_01CA:
    jmp     short $+2
loc_01CC:
    xor     al, al
    out     40h, al
    jmp     short $+2
loc_01D2:
    jmp     short $+2
loc_01D4:
    out     40h, al
    jmp     short $+2
loc_01D8:
    jmp     short $+2
loc_01DA:
    lds     dx, dword ptr cs:[old_timer]
    mov     ax, 2508h
    int     21h
    pop     ds
    cmp     byte ptr [config_option_ad4], 1
    jne     loc_01EF
    call    stop_tone
loc_01EF:
    cmp     byte ptr [config_option_ad3], 2
    jne     loc_01F9
    call    reset_opl
loc_01F9:
    cmp     byte ptr [config_option_ad4], 3
    jne     loc_0203
    call    restore_dsp_irq
loc_0203:
    cmp     byte ptr [config_option_ad3], 4
    je      loc_0211
    cmp     byte ptr [config_option_ad4], 4
    jne     loc_0214
loc_0211:
    call    wait_for_midi
loc_0214:
    call    restore_keyboard
    mov     ax, 305h
    mov     bx, 0Fh
    int     16h
    call    restore_joystick_timer
    mov     ax, CURSE_DATA
    mov     ds, ax
    mov     ah, 3Bh
    mov     dx, offset parent_directory
    int     21h
    mov     ax, 3
    int     10h
    mov     ax, 4C00h
    int     21h

; IRQ0, interrupt frame. Save AX and DS. Advance speaker and music on tick boundaries.
; Chain on accumulator carry, otherwise send EOI and IRET.
timer_interrupt:
    sti
    push    ax
    push    ds
    mov     ds, word ptr cs:[saved_data_segment]
    cmp     byte ptr [config_option_ad4], 1
    jne     loc_024A
    call    advance_speaker
loc_024A:
    cmp     byte ptr [config_option_ad3], 2
    jne     loc_0254
    call    advance_adlib_song
loc_0254:
    pop     ds
    inc     byte ptr cs:[vsync_ticks]
    add     word ptr cs:[tick_counter], 4250h
    jae     loc_0269
    pop     ax
    jmp     dword ptr cs:[old_timer]
loc_0269:
    mov     al, 20h
    out     20h, al
    pop     ax
    iret
tick_counter label byte
    dw 0
old_timer label byte
    dw 0
old_timer_segment label byte
    dw 0
vsync_ticks label byte
    db 0
