; Cues  /  CS:5288h

; DS:SI is the actor, AL the cue. Reject off-screen rectangles and dispatch by effects
; device. Save BX. Priority checks can suppress a cue.
dispatch_sound:
    push    bx
    push    ax
    mov     ax, word ptr [si + 2]
    cmp     ax, 13Fh
    jg      loc_52BC
    add     ax, word ptr [si + 6]
    jle     loc_52BC
    mov     ax, word ptr [si + 4]
    cmp     ax, 0C7h
    jg      loc_52BC
    add     ax, word ptr [si + 8]
    jle     loc_52BC
    pop     ax
    mov     bl, byte ptr [config_option_ad4]
    xor     bh, bh
    shl     bx, 1
    jmp     word ptr cs:[bx + sound_dispatch]
sound_dispatch label byte
    dw offset sound_00
    dw offset sound_01
    dw offset sound_00
    dw offset sound_03
    dw offset sound_04
loc_52BC:
    pop     ax

sound_00:
    pop     bx
    ret

sound_01:
    push    si
    cmp     al, 0FFh
    je      loc_5303
    cmp     al, 0Fh
    jae     loc_52CD
    mov     si, offset speaker_cues
    jmp     short loc_52DF
loc_52CD:
    xor     bh, bh
    mov     bl, byte ptr [current_room]
    mov     bl, byte ptr [bx + room_sound_banks]
    add     bx, bx
    mov     si, word ptr [bx + speaker_banks]
    sub     al, 0Fh
loc_52DF:
    xor     ah, ah
    add     si, ax
    add     si, ax
    add     si, ax
    lodsb
    mov     si, word ptr [si]
    or      si, si
    je      loc_5303
    cmp     byte ptr [state_9924], 0
    je      loc_52FC
    cmp     al, byte ptr cs:[cs_5306]
    jbe     loc_5303
loc_52FC:
    mov     byte ptr cs:[cs_5306], al
    call    start_tone
loc_5303:
    pop     si
    pop     bx
    ret
cs_5306 label byte
    db 0

sound_03:
    push    dx
    push    si
    push    ds
    cmp     al, 0FFh
    je      loc_5370
    xor     ah, ah
    cmp     al, 0Fh
    jae     loc_531E
    mov     bx, word ptr cs:[shared_sfx_seg]
    mov     si, offset shared_sound_cues
    jmp     short loc_5339
loc_531E:
    xor     bh, bh
    mov     bl, byte ptr [current_room]
    mov     bl, byte ptr [bx + room_sound_banks]
    add     bx, bx
    mov     si, word ptr [bx + cue_directory]
    sub     al, 0Fh
    mov     bx, word ptr cs:[room_sfx_seg]
    or      bx, bx
    je      loc_5370
loc_5339:
    add     si, ax
    add     si, ax
    add     si, ax
    add     si, ax
    add     si, ax
    lodsb
    cmp     byte ptr cs:[dsp_mode], 0
    je      loc_5353
    cmp     al, byte ptr cs:[cs_5375]
    jbe     loc_5370
loc_5353:
    mov     byte ptr cs:[cs_5375], al
    push    bx
    lodsb
    mov     bl, al
    lodsw
    mov     dx, ax
    lodsb
    xor     ah, ah
    shl     ax, 1
    mov     si, ax
    pop     ds
    mov     si, word ptr [si]
    lodsw
    sub     ax, dx
    xor     dx, dx
    call    play_sample
loc_5370:
    pop     ds
    pop     si
    pop     dx
    pop     bx
    ret
cs_5375 label byte
    db 0

sound_04:
    push    si
    cmp     al, 0FFh
    jne     loc_5383
    mov     si, offset midi_cues
    call    send_midi_sequence
    jmp     short loc_53B0
loc_5383:
    cmp     al, 0Fh
    jae     loc_538C
    mov     si, offset track_92EF
    jmp     short loc_539E
loc_538C:
    xor     bh, bh
    mov     bl, byte ptr [current_room]
    mov     bl, byte ptr [bx + room_sound_banks]
    add     bx, bx
    mov     si, word ptr [bx + state_92FE]
    sub     al, 0Fh
loc_539E:
    xor     ah, ah
    add     si, ax
    lodsb
    cmp     al, 0FFh
    je      loc_53B0
    mov     byte ptr [state_92EC], al
    mov     si, offset track_92E9
    call    send_midi_sequence
loc_53B0:
    pop     si
    pop     bx
    ret
    db 0

; Use BL to select the actor sequence and install motion tracks in DS. Branches share
; exits with the action handlers.
set_actor_sequence:
    mov     al, bl
    cmp     al, 0
    jne     loc_53E9
    mov     word ptr [motion_track_x], offset track_93DC
    mov     word ptr [motion_track_y], offset track_944D
    mov     word ptr [motion_frames], offset track_94B9
    mov     word ptr [sequence_origin_x], 64h
    mov     word ptr [sequence_origin_y], 7Ah
    call    begin_motion
    mov     byte ptr [state_2C0B], 0
    mov     word ptr [state_2C1A], 0
    jmp     near ptr loc_5639
loc_53E9:
    cmp     al, 1
    jne     loc_541C
    mov     word ptr [motion_track_x], offset track_9525
    mov     word ptr [motion_track_y], offset track_9584
    mov     word ptr [motion_frames], offset track_95DC
    mov     word ptr [sequence_origin_x], 0B7h
    mov     word ptr [sequence_origin_y], 60h
    call    begin_motion
    mov     byte ptr [state_2C0B], 0
    mov     word ptr [state_2C1A], 0
    jmp     near ptr loc_5639
loc_541C:
    cmp     al, 2
    jne     loc_5482
    mov     word ptr [actor_02 + 16], offset track_96B5
    mov     byte ptr [actor_02 + 18], 0
    mov     byte ptr [actor_02 + 19], 1
    mov     byte ptr [actor_02 + 20], 2
    mov     word ptr [actor_02 + 21], offset track_96BC
    mov     byte ptr [actor_02 + 23], 0
    mov     byte ptr [actor_02 + 24], 1
    mov     byte ptr [actor_02 + 25], 2
    mov     word ptr [actor_03 + 16], 1A2Eh
    mov     byte ptr [actor_03 + 18], 0
    mov     byte ptr [actor_03 + 19], 1
    mov     byte ptr [actor_03 + 20], 1
    mov     word ptr [sequence_origin_x], 4
    mov     word ptr [sequence_origin_y], 0BEh
    mov     word ptr [motion_track_x], offset track_93A0
    call    begin_motion
    mov     byte ptr [state_2C0B], 0
    mov     word ptr [state_2C1A], 0
    jmp     near ptr loc_5639
loc_5482:
    cmp     al, 3
    jne     loc_54AA
    call    reset_motion
    mov     word ptr [player_track_x], offset track_93C0
    mov     byte ptr [state_2C3F], 1
    mov     word ptr [player_track_y], offset track_93CA
    mov     byte ptr [state_2C44], 1
    mov     word ptr [player_track_frames], offset track_93D3
    mov     byte ptr [state_2C49], 1
loc_54AA:
    cmp     al, 4
    jne     loc_54F0
    mov     byte ptr [actor_02 + 1], 13h
    mov     ax, word ptr [actor_02 + 2]
    add     ax, 14h
    mov     word ptr [sequence_origin_x], ax
    mov     ax, word ptr [actor_02 + 4]
    add     ax, 32h
    mov     word ptr [sequence_origin_y], ax
    mov     word ptr [motion_track_x], offset track_93A4
    mov     word ptr [motion_track_y], offset track_93AE
    mov     word ptr [motion_frames], offset track_93B7
    call    begin_motion
    mov     byte ptr [state_2C0B], 0
    mov     word ptr [state_2C1A], 0
    mov     al, 7
    mov     si, offset player_slot
    call    dispatch_sound
    jmp     near ptr loc_5639
loc_54F0:
    cmp     al, 9
    je      loc_54F7
    jmp     near ptr loc_559F
loc_54F7:
    call    reset_motion
    cmp     byte ptr [player_sprite], 8
    ja      loc_5525
    mov     word ptr [player_track_x], offset track_9634
    mov     byte ptr [state_2C3F], 8
    mov     word ptr [player_track_y], offset track_963D
    mov     byte ptr [state_2C44], 8
    mov     word ptr [player_track_frames], offset track_9641
    mov     byte ptr [state_2C49], 8
    jmp     near ptr loc_5639
loc_5525:
    cmp     byte ptr [player_sprite], 11h
    ja      loc_5550
    mov     word ptr [player_track_x], offset track_9656
    mov     byte ptr [state_2C3F], 8
    mov     word ptr [player_track_y], offset track_965F
    mov     byte ptr [state_2C44], 8
    mov     word ptr [player_track_frames], offset track_9663
    mov     byte ptr [state_2C49], 8
    jmp     near ptr loc_5639
loc_5550:
    cmp     byte ptr [player_sprite], 1Ah
    ja      loc_557B
    mov     word ptr [player_track_x], offset track_9667
    mov     byte ptr [state_2C3F], 8
    mov     word ptr [player_track_y], offset track_9670
    mov     byte ptr [state_2C44], 8
    mov     word ptr [player_track_frames], offset track_9674
    mov     byte ptr [state_2C49], 8
    jmp     near ptr loc_5639
loc_557B:
    mov     word ptr [player_track_x], offset track_9645
    mov     byte ptr [state_2C3F], 8
    mov     word ptr [player_track_y], offset track_964E
    mov     byte ptr [state_2C44], 8
    mov     word ptr [player_track_frames], offset track_9652
    mov     byte ptr [state_2C49], 8
    jmp     near ptr loc_5639
loc_559F:
    cmp     al, 0Ah
    jne     loc_560B
    call    reset_motion
    cmp     byte ptr [player_sprite], 8
    ja      loc_55C1
    mov     word ptr [player_track_x], offset track_9634
    mov     word ptr [player_track_y], offset track_963D
    mov     word ptr [player_track_frames], offset track_9641
    jmp     short loc_5639
loc_55C1:
    cmp     byte ptr [player_sprite], 11h
    ja      loc_55DC
    mov     word ptr [player_track_x], offset track_9656
    mov     word ptr [player_track_y], offset track_965F
    mov     word ptr [player_track_frames], offset track_9663
    jmp     short loc_5639
loc_55DC:
    cmp     byte ptr [player_sprite], 1Ah
    ja      loc_55F7
    mov     word ptr [player_track_x], offset track_9667
    mov     word ptr [player_track_y], offset track_9670
    mov     word ptr [player_track_frames], offset track_9674
    jmp     short loc_5639
loc_55F7:
    mov     word ptr [player_track_x], offset track_9645
    mov     word ptr [player_track_y], offset track_964E
    mov     word ptr [player_track_frames], offset track_9652
    jmp     short loc_5639
loc_560B:
    cmp     al, 0Bh
    jne     loc_5639
    call    reset_motion
    mov     word ptr [player_track_x], offset track_9678
    mov     word ptr [player_track_y], offset track_968C
    mov     word ptr [player_track_frames], offset track_9697
    mov     word ptr [actor_02 + 16], 1A2Fh
    mov     byte ptr [actor_02 + 18], 0
    mov     byte ptr [actor_02 + 19], 1
    mov     byte ptr [actor_02 + 20], 32h
loc_5639:
    ret
