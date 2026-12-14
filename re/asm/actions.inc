; Actions  /  CS:83DEh

; Walk 70 actor slots, advancing the motion and sprite tracks of active entries. Save
; DS.
update_actor_slots:
    push    ds
    mov     ds, word ptr cs:[saved_data_segment]
    mov     si, offset actor_slots
    mov     cx, 46h
loc_83EA:
    cmp     byte ptr [si], 0
    jne     loc_83F2
    jmp     near ptr loc_87C7
loc_83F2:
    mov     bx, word ptr [si + 10h]
    or      bx, bx
    jne     loc_83FC
    jmp     near ptr loc_8600
loc_83FC:
    dec     byte ptr [si + 13h]
    jbe     loc_8404
    jmp     near ptr loc_8600
loc_8404:
    mov     al, byte ptr [si + 14h]
    mov     byte ptr [si + 13h], al
loc_840A:
    mov     al, byte ptr [si + 12h]
    inc     byte ptr [si + 12h]
    xlat
    cmp     al, 7Fh
    jne     loc_841B
    mov     byte ptr [si + 12h], 0
    jmp     short loc_840A
loc_841B:
    cmp     al, 7Eh
    jne     loc_8430
    add     bl, byte ptr [si + 12h]
    adc     bh, 0
    mov     bx, word ptr [bx]
    mov     word ptr [si + 10h], bx
    mov     byte ptr [si + 12h], 0
    jmp     short loc_840A
loc_8430:
    cmp     al, 7Dh
    jne     loc_8449
    mov     byte ptr [si], 0
    mov     word ptr [si + 10h], 0
    mov     word ptr [si + 15h], 0
    mov     word ptr [si + 1Ah], 0
    jmp     near ptr loc_87C7
loc_8449:
    cmp     al, 7Ch
    jne     loc_8455
    mov     word ptr [si + 10h], 0
    jmp     near ptr loc_8600
loc_8455:
    cmp     al, 7Bh
    jne     loc_8469
    mov     al, byte ptr [si + 12h]
    inc     byte ptr [si + 12h]
    xlat
    mul     byte ptr [si + 14h]
    mov     byte ptr [si + 13h], al
    jmp     near ptr loc_8600
loc_8469:
    cmp     al, 7Ah
    jne     loc_847C
    mov     al, byte ptr [si + 12h]
    inc     byte ptr [si + 12h]
    xlat
    mov     byte ptr [si + 14h], al
    mov     byte ptr [si + 13h], al
    jmp     short loc_840A
loc_847C:
    cmp     al, 79h
    jne     loc_8486
    sub     byte ptr [si + 12h], 2
    jmp     short loc_840A
loc_8486:
    cmp     al, 78h
    jne     loc_84AF
    mov     al, byte ptr [si + 12h]
    inc     byte ptr [si + 12h]
    xlat
    xor     ah, ah
    call    random_word
    mov     di, ax
    mov     al, byte ptr [si + 12h]
    inc     byte ptr [si + 12h]
    xlat
    xor     ah, ah
    add     ax, di
    mov     byte ptr [si + 13h], al
    mov     byte ptr [si + 18h], al
    mov     byte ptr [si + 1Dh], al
    jmp     near ptr loc_87C7
loc_84AF:
    cmp     al, 0FFh
    jne     loc_84B9
    and     byte ptr [si], 0FDh
    jmp     near ptr loc_8600
loc_84B9:
    cmp     al, 0FEh
    jne     loc_84C3
    or      byte ptr [si], 2
    jmp     near ptr loc_8600
loc_84C3:
    cmp     al, 0FDh
    jne     loc_84D9
    mov     byte ptr [state_3594], 1
    mov     byte ptr [state_3595], 1
    mov     byte ptr [state_3596], 1
    jmp     near ptr loc_840A
loc_84D9:
    cmp     al, 0FCh
    jne     loc_84E5
    mov     byte ptr [state_3595], 1
    jmp     near ptr loc_840A
loc_84E5:
    cmp     al, 0FBh
    jne     loc_84F6
    mov     al, byte ptr [si + 12h]
    inc     byte ptr [si + 12h]
    xlat
    call    dispatch_sound
    jmp     near ptr loc_840A
loc_84F6:
    cmp     al, 0FAh
    jne     loc_8502
    mov     byte ptr [state_0DEF], 1
    jmp     near ptr loc_840A
loc_8502:
    cmp     al, 0F9h
    jne     loc_850E
    mov     byte ptr [state_0DEF], 0
    jmp     near ptr loc_840A
loc_850E:
    cmp     al, 0F8h
    je      loc_8515
    jmp     near ptr loc_85A8
loc_8515:
    mov     al, byte ptr [si + 12h]
    inc     byte ptr [si + 12h]
    xlat
    mov     byte ptr [state_358C], al
    cmp     al, 0FFh
    jne     loc_853D
    mov     byte ptr [si + 14h], 1
    mov     byte ptr [si + 13h], 1
    mov     byte ptr [si + 19h], 1
    mov     byte ptr [si + 1Eh], 1
    mov     ax, word ptr cs:[player_sprite_seg]
    mov     word ptr [si + 1Fh], ax
    jmp     near ptr loc_840A
loc_853D:
    cmp     al, 0FEh
    jne     loc_855B
    mov     byte ptr [si + 14h], 2
    mov     byte ptr [si + 13h], 2
    mov     byte ptr [si + 19h], 2
    mov     byte ptr [si + 1Eh], 2
    mov     ax, word ptr cs:[actor_sprite_seg]
    mov     word ptr [si + 1Fh], ax
    jmp     near ptr loc_840A
loc_855B:
    mov     byte ptr [si + 14h], 2
    mov     byte ptr [si + 13h], 2
    mov     byte ptr [si + 19h], 2
    mov     byte ptr [si + 1Eh], 2
    cmp     al, byte ptr [state_9974]
    je      loc_859E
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
loc_859E:
    mov     ax, word ptr cs:[scene_buffer_seg]
    mov     word ptr [si + 1Fh], ax
    jmp     near ptr loc_840A
loc_85A8:
    cmp     al, 0F7h
    jne     loc_85D0
loc_85AC:
    mov     al, byte ptr [si + 12h]
    inc     byte ptr [si + 12h]
    xlat
    xor     ah, ah
    call    random_word
    mov     di, ax
    mov     al, byte ptr [si + 12h]
    dec     byte ptr [si + 12h]
    xlat
    xor     ah, ah
    add     ax, di
    cmp     al, byte ptr [si + 1]
    je      loc_85AC
    add     byte ptr [si + 12h], 2
    jmp     short loc_85DE
loc_85D0:
    cmp     al, 0F6h
    jne     loc_85DE
    mov     al, byte ptr [si + 12h]
    inc     byte ptr [si + 12h]
    xlat
    mov     byte ptr [state_9975], al
loc_85DE:
    mov     byte ptr [si + 1], al
    and     al, 7Fh
    cbw
    shl     ax, 1
    mov     di, ax
    mov     ax, word ptr [si + 1Fh]
    mov     es, ax
    add     ax, word ptr es:[di]
    mov     es, ax
    mov     ax, word ptr es:[0]
    mov     word ptr [si + 6], ax
    mov     ax, word ptr es:[2]
    mov     word ptr [si + 8], ax
loc_8600:
    mov     bx, word ptr [si + 15h]
    or      bx, bx
    jne     loc_860A
    jmp     near ptr loc_86DC
loc_860A:
    dec     byte ptr [si + 18h]
    jbe     loc_8612
    jmp     near ptr loc_86DC
loc_8612:
    mov     al, byte ptr [si + 19h]
    mov     byte ptr [si + 18h], al
    mov     word ptr [state_9972], 0
loc_861E:
    mov     al, byte ptr [si + 17h]
    inc     byte ptr [si + 17h]
    xlat
    cmp     al, 80h
    jne     loc_8630
    add     word ptr [state_9972], 64h
    jmp     short loc_861E
loc_8630:
    cmp     al, 7Fh
    jne     loc_863A
    mov     byte ptr [si + 17h], 0
    jmp     short loc_861E
loc_863A:
    cmp     al, 7Eh
    jne     loc_864F
    add     bl, byte ptr [si + 17h]
    adc     bh, 0
    mov     bx, word ptr [bx]
    mov     word ptr [si + 15h], bx
    mov     byte ptr [si + 17h], 0
    jmp     short loc_861E
loc_864F:
    cmp     al, 7Dh
    jne     loc_8668
    mov     byte ptr [si], 0
    mov     word ptr [si + 10h], 0
    mov     word ptr [si + 15h], 0
    mov     word ptr [si + 1Ah], 0
    jmp     near ptr loc_87C7
loc_8668:
    cmp     al, 7Ch
    jne     loc_8673
    mov     word ptr [si + 15h], 0
    jmp     short loc_86DC
loc_8673:
    cmp     al, 7Bh
    jne     loc_8686
    mov     al, byte ptr [si + 17h]
    inc     byte ptr [si + 17h]
    xlat
    mul     byte ptr [si + 19h]
    mov     byte ptr [si + 18h], al
    jmp     short loc_86DC
loc_8686:
    cmp     al, 7Ah
    jne     loc_8699
    mov     al, byte ptr [si + 17h]
    inc     byte ptr [si + 17h]
    xlat
    mov     byte ptr [si + 19h], al
    mov     byte ptr [si + 18h], al
    jmp     short loc_861E
loc_8699:
    cmp     al, 79h
    jne     loc_86A4
    sub     byte ptr [si + 17h], 2
    jmp     near ptr loc_861E
loc_86A4:
    cmp     al, 78h
    jne     loc_86CA
    mov     al, byte ptr [si + 17h]
    inc     byte ptr [si + 17h]
    xlat
    xor     ah, ah
    call    random_word
    mov     di, ax
    mov     al, byte ptr [si + 17h]
    inc     byte ptr [si + 17h]
    xlat
    xor     ah, ah
    add     ax, di
    mov     byte ptr [si + 18h], al
    mov     byte ptr [si + 1Dh], al
    jmp     near ptr loc_87C7
loc_86CA:
    cbw
    or      ax, ax
    jge     loc_86D5
    sub     ax, word ptr [state_9972]
    jmp     short loc_86D9
loc_86D5:
    add     ax, word ptr [state_9972]
loc_86D9:
    add     word ptr [si + 2], ax
loc_86DC:
    mov     bx, word ptr [si + 1Ah]
    or      bx, bx
    jne     loc_86E6
    jmp     near ptr loc_87C7
loc_86E6:
    dec     byte ptr [si + 1Dh]
    jbe     loc_86EE
    jmp     near ptr loc_87C7
loc_86EE:
    mov     al, byte ptr [si + 1Eh]
    mov     byte ptr [si + 1Dh], al
    mov     word ptr [state_9972], 0
loc_86FA:
    mov     al, byte ptr [si + 1Ch]
    inc     byte ptr [si + 1Ch]
    xlat
    cmp     al, 80h
    jne     loc_870C
    add     word ptr [state_9972], 64h
    jmp     short loc_86FA
loc_870C:
    cmp     al, 7Fh
    jne     loc_8716
    mov     byte ptr [si + 1Ch], 0
    jmp     short loc_86FA
loc_8716:
    cmp     al, 7Eh
    jne     loc_872B
    add     bl, byte ptr [si + 1Ch]
    adc     bh, 0
    mov     bx, word ptr [bx]
    mov     word ptr [si + 1Ah], bx
    mov     byte ptr [si + 1Ch], 0
    jmp     short loc_86FA
loc_872B:
    cmp     al, 7Dh
    jne     loc_8744
    mov     byte ptr [si], 0
    mov     word ptr [si + 10h], 0
    mov     word ptr [si + 15h], 0
    mov     word ptr [si + 1Ah], 0
    jmp     near ptr loc_87C7
loc_8744:
    cmp     al, 7Ch
    jne     loc_874F
    mov     word ptr [si + 1Ah], 0
    jmp     short loc_87C7
loc_874F:
    cmp     al, 7Bh
    jne     loc_8762
    mov     al, byte ptr [si + 1Ch]
    inc     byte ptr [si + 1Ch]
    xlat
    mul     byte ptr [si + 1Eh]
    mov     byte ptr [si + 1Dh], al
    jmp     short loc_87C7
loc_8762:
    cmp     al, 7Ah
    jne     loc_8775
    mov     al, byte ptr [si + 1Ch]
    inc     byte ptr [si + 1Ch]
    xlat
    mov     byte ptr [si + 1Eh], al
    mov     byte ptr [si + 1Dh], al
    jmp     short loc_86FA
loc_8775:
    cmp     al, 79h
    jne     loc_8780
    sub     byte ptr [si + 1Ch], 2
    jmp     near ptr loc_86FA
loc_8780:
    cmp     al, 78h
    jne     loc_87A2
    mov     al, byte ptr [si + 1Ch]
    inc     byte ptr [si + 1Ch]
    xlat
    xor     ah, ah
    call    random_word
    mov     di, ax
    mov     al, byte ptr [si + 1Ch]
    inc     byte ptr [si + 1Ch]
    xlat
    xor     ah, ah
    add     ax, di
    mov     byte ptr [si + 1Dh], al
    jmp     short loc_87C7
loc_87A2:
    cbw
    or      ax, ax
    jge     loc_87AD
    sub     ax, word ptr [state_9972]
    jmp     short loc_87B1
loc_87AD:
    add     ax, word ptr [state_9972]
loc_87B1:
    add     ax, word ptr [si + 4]
    mov     word ptr [si + 4], ax
    cmp     ax, 12Ch
    jl      loc_87C7
    add     ax, word ptr [si + 8]
    cmp     ax, 0FF9Ch
    jg      loc_87C7
    mov     byte ptr [si], 0
loc_87C7:
    add     si, 21h
    loop    loc_87CE
    jmp     short loc_87D1
loc_87CE:
    jmp     near ptr loc_83EA
loc_87D1:
    mov     ax, word ptr [state_3588]
    mov     ah, 21h
    mul     ah
    add     ax, offset actor_slots
    mov     si, ax
    mov     cx, 46h
    sub     cx, word ptr [state_3588]
loc_87E4:
    cmp     byte ptr [si], 0
    je      loc_881B
    mov     ax, word ptr [si + 2]
    cmp     ax, 180h
    jge     loc_8809
    add     ax, word ptr [si + 6]
    cmp     ax, 0FFC0h
    jl      loc_8809
    mov     ax, word ptr [si + 4]
    cmp     ax, 0FAh
    jge     loc_8809
    add     ax, word ptr [si + 8]
    cmp     ax, 0FFCEh
    jge     loc_881B
loc_8809:
    mov     byte ptr [si], 0
    mov     word ptr [si + 10h], 0
    mov     word ptr [si + 15h], 0
    mov     word ptr [si + 1Ah], 0
loc_881B:
    add     si, 21h
    loop    loc_87E4
    pop     ds
    ret

; Reset the motion parameters and player timing fields in DS.
reset_motion:
    mov     byte ptr [state_3595], 0
    mov     byte ptr [state_3594], 0
    mov     word ptr [state_359A], 0
    mov     word ptr [state_0DFA], 0
    mov     byte ptr [state_3596], 0
    mov     byte ptr [state_2C3D], 0
    mov     byte ptr [state_2C3E], 1
    mov     byte ptr [state_2C3F], 2
    mov     byte ptr [state_2C42], 0
    mov     byte ptr [state_2C43], 1
    mov     byte ptr [state_2C44], 2
    mov     byte ptr [state_2C47], 0
    mov     byte ptr [state_2C48], 1
    mov     byte ptr [state_2C49], 2
    ret

; Start the configured motion, sharing a failure exit with the action handlers. Save SI
; on the local setup path.
begin_motion:
    push    si
    call    reset_motion
    mov     ax, 1
    cmp     word ptr [motion_track_x], 0
    je      loc_8883
    mov     si, offset state_1A36
    mov     word ptr [state_0DFA], si
    call    resolve_motion
loc_8883:
    mov     byte ptr [state_2C0B], 1
    mov     word ptr [state_2C1A], 9976h
    mov     byte ptr [state_2C1C], 0
    mov     byte ptr [state_2C1D], 0Fh
    mov     byte ptr [state_2C1E], 1
    stc
    pop     si
    ret
loc_88A0:
    mov     byte ptr [state_2C0B], 2
    mov     word ptr [state_2C1A], 9976h
    mov     byte ptr [state_2C1C], 0
    mov     byte ptr [state_2C1D], 0Fh
    mov     byte ptr [state_2C1E], 1
    stc
    ret

; AX item ID. CF clear if present. No mutation. Save CX, DI and ES.
has_inventory_item:
    push    cx
    push    di
    push    es
    mov     cx, ds
    mov     es, cx
    mov     cx, 0Ah
    mov     di, offset inventory
loc_88C9:
    cmp     ax, word ptr [di]
    je      loc_88D4
    inc     di
    inc     di
    loop    loc_88C9
    stc
    jmp     short loc_88D5
loc_88D4:
    clc
loc_88D5:
    pop     es
    pop     di
    pop     cx
    ret

; AX item ID. Use the first vacant slot. CF set when full. Save CX and DI.
add_inventory_item:
    push    cx
    push    di
    mov     di, offset inventory
    mov     cx, 0Ah
loc_88E1:
    cmp     word ptr [di], -1
    je      loc_88ED
    inc     di
    inc     di
    loop    loc_88E1
    stc
    jmp     short loc_88F0
loc_88ED:
    mov     word ptr [di], ax
    clc
loc_88F0:
    pop     di
    pop     cx
    ret

; AX item ID. Compact remaining entries on removal. CF set if absent. Save CX, SI, DI
; and ES.
remove_inventory_item:
    push    cx
    push    si
    push    di
    push    es
    mov     cx, ds
    mov     es, cx
    mov     cx, 0Ah
    mov     di, offset inventory
loc_8901:
    cmp     ax, word ptr [di]
    je      loc_890C
    inc     di
    inc     di
    loop    loc_8901
    stc
    jmp     short loc_8919
loc_890C:
    dec     cx
    jcxz    loc_8914
    lea     si, [di + 2]
    rep movsw
loc_8914:
    mov     word ptr [di], 0FFFFh
    clc
loc_8919:
    pop     es
    pop     di
    pop     si
    pop     cx
    ret

; Filter object bounds against the player. CX limits the list at ES:DI. Ten BP-local
; bytes. Save BP.
scan_object_bounds:
    push    bp
    mov     bp, sp
    sub     sp, 0Ah
    mov     ax, CURSE_DATA
    mov     es, ax
    mov     word ptr [bp - 0Ah], cx
    mov     ax, word ptr [player_x]
    mov     word ptr [bp - 2], ax
    add     ax, word ptr [player_width]
    dec     ax
    mov     word ptr [bp - 4], ax
    mov     ax, word ptr [player_y]
    add     ax, word ptr [player_height]
    dec     ax
    mov     word ptr [bp - 8], ax
    sub     ax, 3
    mov     word ptr [bp - 6], ax
    sub     word ptr [bp - 2], 5
    sub     word ptr [bp - 6], 4
    add     word ptr [bp - 4], 5
    add     word ptr [bp - 8], 4
    mov     bx, offset item_icons
    mov     si, offset actor_02
    mov     cx, 44h
loc_8964:
    cmp     byte ptr [si], 0
    je      loc_89C6
    test    byte ptr [si], 4
    jne     loc_8973
    test    byte ptr [si], 2
    jne     loc_89C6
loc_8973:
    mov     bx, word ptr [si + 0Eh]
    cmp     bx, -1
    je      loc_89C6
    cmp     bx, 400h
    jge     loc_89C6
    shl     bx, 1
    mov     al, byte ptr [bx + item_icons]
    shr     bx, 1
    test    al, dl    ; TASM encodes AL in the ModR/M reg field
    je      loc_89C6
    cmp     byte ptr [state_3593], 0
    jne     loc_89BD
    mov     ax, word ptr [si + 2]
    cmp     ax, word ptr [bp - 4]
    jg      loc_89C6
    add     ax, word ptr [si + 6]
    cmp     ax, word ptr [bp - 2]
    jle     loc_89C6
    mov     ax, word ptr [si + 4]
    sub     ax, word ptr [si + 0Ch]
    cmp     ax, word ptr [bp - 8]
    jg      loc_89C6
    add     ax, word ptr [si + 8]
    add     ax, word ptr [si + 0Ch]
    add     ax, word ptr [si + 0Ch]
    cmp     ax, word ptr [bp - 6]
    jle     loc_89C6
loc_89BD:
    mov     ax, bx
    add     ax, 1Ah
    stosw
    dec     word ptr [bp - 0Ah]
loc_89C6:
    add     si, 21h
    loop    loc_8964
    mov     cx, word ptr [bp - 0Ah]
    jcxz    loc_89D5
    mov     ax, 0FFFFh
    rep stosw
loc_89D5:
    mov     sp, bp
    pop     bp
    ret
    db 0

; Build the temporary list in DS and update the interaction pointer. Save DS and ES.
prepare_actor_list:
    push    ds
    push    es
    mov     ds, word ptr cs:[saved_data_segment]
    mov     es, word ptr cs:[saved_data_segment]
    mov     di, 9978h
    mov     bx, word ptr [state_0DF2]
    or      bx, bx
    jne     loc_89F4
    jmp     near ptr loc_8A90
loc_89F4:
    mov     cx, word ptr [player_x]
    mov     dx, word ptr [player_y]
    add     dx, word ptr [player_height]
    mov     si, word ptr [state_0DF6]
    mov     ds, word ptr cs:[collision_box_seg]
    xor     ax, ax
loc_8A0B:
    cmp     cx, word ptr [si]
    jl      loc_8A20
    cmp     dx, word ptr [si + 2]
    jl      loc_8A20
    cmp     cx, word ptr [si + 4]
    jg      loc_8A20
    cmp     dx, word ptr [si + 6]
    jg      loc_8A20
    jmp     short loc_8A2A
loc_8A20:
    add     si, 8
    inc     ax
    cmp     ax, bx
    jl      loc_8A0B
    jmp     short loc_8A90
loc_8A2A:
    mov     ds, word ptr cs:[saved_data_segment]
    push    ax
    mov     cx, word ptr [state_2C0C]
    mov     dx, word ptr [state_2C0E]
    mov     si, word ptr [state_0DF6]
    mov     ds, word ptr cs:[collision_box_seg]
    xor     ax, ax
loc_8A43:
    cmp     cx, word ptr [si]
    jl      loc_8A87
    cmp     dx, word ptr [si + 2]
    jl      loc_8A87
    cmp     cx, word ptr [si + 4]
    jg      loc_8A87
    cmp     dx, word ptr [si + 6]
    jg      loc_8A87
    pop     si
    cmp     ax, si
    je      loc_8A90
    mov     ds, word ptr cs:[collision_box_seg]
    add     si, si
    add     si, word ptr [state_0DF8]
    mov     si, word ptr [si]
    add     si, word ptr [state_0DF8]
    add     ax, ax
    add     si, ax
    mov     si, word ptr [si]
    add     si, word ptr [state_0DF8]
    lodsw
    mov     cx, ax
    jcxz    loc_8A90
    mov     ax, di
loc_8A7D:
    add     ax, 6
    stosw
    movsw
    movsw
    loop    loc_8A7D
    jmp     short loc_8A90
loc_8A87:
    add     si, 8
    inc     ax
    cmp     ax, bx
    jl      loc_8A43
    pop     ax
loc_8A90:
    mov     ds, word ptr cs:[saved_data_segment]
    mov     si, offset state_2C0C
    xor     ax, ax
    stosw
    movsw
    movsw
    mov     word ptr [state_0DFA], 9978h
    pop     es
    pop     ds
    ret

; Clear the 68 scene slots and populate them from the room directory. DS is restored at
; exit.
rebuild_actor_slots:
    push    ds
    mov     ds, word ptr cs:[saved_data_segment]
    mov     es, word ptr cs:[saved_data_segment]
    mov     cx, 44h
    mov     si, offset actor_02
loc_8AB7:
    mov     byte ptr [si], 0
    add     si, 21h
    loop    loc_8AB7
    mov     byte ptr [state_ADCE], 1
    mov     byte ptr [state_ADCF], 1
    mov     word ptr [state_3588], 2
    mov     word ptr [state_358A], 0
    mov     word ptr [state_99B4], offset actor_02
    mov     word ptr [state_99B6], 3510h
    xor     ah, ah
    mov     al, byte ptr [left_strip]
    mov     cl, 5
    shl     ax, cl
    mov     word ptr [state_99B8], ax
    mov     bx, word ptr [current_room]
    shl     bx, 1
    mov     bx, word ptr [bx + room_objects]
loc_8AF7:
    cmp     byte ptr [bx], 0FFh
    je      loc_8B67
    cmp     byte ptr [bx], 0
    je      loc_8B22
    cmp     byte ptr [config_option_ad6], 0
    jne     loc_8B0D
    test    byte ptr [bx], 80h
    jne     loc_8B1D
loc_8B0D:
    inc     word ptr [state_3588]
    mov     di, word ptr [state_99B4]
    add     word ptr [state_99B4], 21h
    call    expand_object
loc_8B1D:
    add     bx, 9
    jmp     short loc_8AF7
loc_8B22:
    inc     word ptr [state_358A]
    mov     di, word ptr [state_99B6]
    add     word ptr [state_99B6], 0Ch
    mov     ax, word ptr [bx + 3]
    sub     ax, word ptr [state_99B8]
    stosw
    mov     ax, word ptr [bx + 5]
    stosw
    mov     al, byte ptr [bx + 2]
    xor     ah, ah
    shl     ax, 1
    mov     si, ax
    push    ds
    mov     ax, word ptr cs:[actor_sprite_seg]
    mov     ds, ax
    add     ax, word ptr [si]
    mov     ds, ax
    push    si
    xor     si, si
    movsw
    movsw
    pop     si
    mov     ax, word ptr cs:[actor_sprite_seg]
    mov     ds, ax
    add     ax, word ptr [si]
    stosw
    mov     ax, word ptr [si]
    stosw
    pop     ds
    add     bx, 9
    jmp     short loc_8AF7
loc_8B67:
    mov     word ptr [state_99B8], 0
    pop     ds
    ret

; BX object. Find an available DI slot or set CF on rejection or exhaustion. Success
; enters expand_object. Save CX.
activate_object:
    cmp     byte ptr [config_option_ad6], 0
    jne     loc_8B7D
    test    byte ptr [bx], 80h
    je      loc_8B7D
    stc
    ret
loc_8B7D:
    push    cx
    mov     al, 21h
    mul     byte ptr [state_3588]
    add     ax, offset actor_slots
    mov     di, ax
    mov     cx, 46h
    sub     cx, word ptr [state_3588]
loc_8B90:
    cmp     byte ptr [di], 0
    je      loc_8B9D
    add     di, 21h
    loop    loc_8B90
    pop     cx
    stc
    ret
loc_8B9D:
    pop     cx
    jmp     short $+2

; DS:BX nine-byte object to ES:DI actor. Resolve the sprite paragraph and three tracks.
; Save CX, SI and ES.
expand_object:
    push    cx
    push    si
    push    es
    push    di
    mov     es, word ptr cs:[saved_data_segment]
    mov     al, byte ptr [bx + 1]
    stosb
    mov     al, byte ptr [bx + 2]
    mov     cl, al
    stosb
    mov     ax, word ptr [bx + 3]
    sub     ax, word ptr [state_99B8]
    stosw
    mov     ax, word ptr [bx + 5]
    stosw
    mov     al, cl
    and     al, 7Fh
    xor     ah, ah
    shl     ax, 1
    mov     si, ax
    push    ds
    mov     ax, word ptr cs:[actor_sprite_seg]
    mov     ds, ax
    add     ax, word ptr [si]
    mov     ds, ax
    xor     si, si
    movsw
    movsw
    pop     ds
    mov     si, word ptr [bx + 7]
    movsw
    movsw
    movsw
    movsw
    xor     al, al
    stosb
    movsw
    movsw
    stosb
    movsw
    movsw
    stosb
    movsw
    mov     ax, word ptr cs:[actor_sprite_seg]
    stosw
    pop     di
    test    byte ptr [bx], 2
    je      loc_8C0E
    mov     si, word ptr [di + 10h]
    xor     cx, cx
loc_8BFA:
    inc     cx
    lodsb
    cmp     al, 7Fh
    jne     loc_8BFA
    mov     ax, cx
    call    random_word
    mov     byte ptr [di + 12h], al
    mov     byte ptr [di + 17h], al
    mov     byte ptr [di + 1Ch], al
loc_8C0E:
    test    byte ptr [bx], 4
    je      loc_8C22
    mov     al, byte ptr [di + 14h]
    call    random_word
    mov     byte ptr [di + 13h], al
    mov     byte ptr [di + 18h], al
    mov     byte ptr [di + 1Dh], al
loc_8C22:
    pop     es
    pop     si
    pop     cx
    ret
