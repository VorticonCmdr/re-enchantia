; World  /  CS:BEA8h

room_01:
    cmp     byte ptr [left_strip], 18h
    jne     loc_BEC1
    test    byte ptr [actor_07], 2
    je      loc_BEC1
    and     byte ptr [actor_07], 0FDh
    mov     word ptr [actor_07 + 16], offset track_ADD3
loc_BEC1:
    cmp     byte ptr [left_strip], 0
    jne     loc_BEFC
    cmp     byte ptr [state_3594], 0
    je      loc_BEFC
    cmp     word ptr [player_x], 5Ah
    jge     loc_BEFC
    mov     ax, 1
    call    remove_inventory_item
    mov     word ptr [sequence_origin_x], 37h
    mov     word ptr [sequence_origin_y], 0ADh
    mov     si, offset state_1A36
    mov     word ptr [state_0DFA], si
    call    resolve_motion
    mov     byte ptr [state_3594], 0
    mov     byte ptr [state_3595], 0
loc_BEFC:
    ret

room_03:
    mov     ax, word ptr [scroll_x]
    add     ax, word ptr [actor_17 + 2]
    add     ax, 0FFF5h
    mov     word ptr [state_18F5], ax
    add     ax, 2Ah
    mov     word ptr [state_18F9], ax
    mov     word ptr [state_18FB], 0C7h
    cmp     byte ptr [state_358C], 5
    jne     loc_BF24
    cmp     byte ptr [state_2C3D], 0Ch
    jle     loc_BF44
loc_BF24:
    cmp     byte ptr [state_358C], 0Ah
    je      loc_BF94
    dec     byte ptr [state_ADCE]
    jne     loc_BF94
    mov     ax, 32h
    call    random_word
    inc     al
    mov     byte ptr [state_ADCE], al
    mov     al, 11h
    mov     si, offset player_slot
    call    dispatch_sound
loc_BF44:
    mov     ax, 4
    call    random_word
    mov     cx, ax
    add     cx, 2
loc_BF4F:
    push    cx
    mov     ax, 3
    call    random_word
    mov     ah, 9
    mul     ah
    add     ax, offset lookup_ADDF
    mov     bx, ax
    mov     ax, 18h
    call    random_word
    sub     ax, 0Ch
    add     ax, word ptr [player_width]
    shr     ax, 1
    add     ax, word ptr [player_x]
    mov     word ptr [bx + 3], ax
    mov     ax, 6
    call    random_word
    add     ax, 0Ah
    add     ax, word ptr [player_y]
    mov     word ptr [bx + 5], ax
    call    activate_object
    mov     ax, 0Ch
    call    random_word
    mov     byte ptr [di + 17h], al
    pop     cx
    loop    loc_BF4F
loc_BF94:
    cmp     word ptr [actor_03 + 2], 0FE70h
    jl      loc_BF9F
    jmp     near ptr loc_C03B
loc_BF9F:
    mov     ax, word ptr [player_x]
    add     ax, 64h
    mov     word ptr [actor_03 + 2], ax
    mov     word ptr [actor_03 + 4], 0FFF2h
    mov     word ptr [actor_03 + 16], offset track_AE69
    mov     byte ptr [actor_03 + 18], 0
    mov     byte ptr [actor_03 + 19], 1
    mov     byte ptr [actor_03 + 20], 1
    mov     word ptr [actor_03 + 21], offset track_AE6E
    mov     byte ptr [actor_03 + 23], 0
    mov     byte ptr [actor_03 + 24], 1
    mov     byte ptr [actor_03 + 25], 1
    mov     word ptr [actor_03 + 26], offset track_AE79
    mov     byte ptr [actor_03 + 28], 0
    mov     byte ptr [actor_03 + 29], 1
    mov     byte ptr [actor_03 + 30], 1
    mov     ax, word ptr [player_x]
    add     ax, 61h
    mov     word ptr [actor_06 + 2], ax
    mov     word ptr [actor_06 + 4], 0FFF4h
    mov     word ptr [actor_06 + 16], offset track_AEB0
    mov     byte ptr [actor_06 + 18], 0
    mov     byte ptr [actor_06 + 19], 1
    mov     byte ptr [actor_06 + 20], 1
    mov     word ptr [actor_06 + 21], offset track_AEB2
    mov     byte ptr [actor_06 + 23], 0
    mov     byte ptr [actor_06 + 24], 1
    mov     byte ptr [actor_06 + 25], 1
    mov     word ptr [actor_06 + 26], offset track_AEED
    mov     byte ptr [actor_06 + 28], 0
    mov     byte ptr [actor_06 + 29], 1
    mov     byte ptr [actor_06 + 30], 1
loc_C03B:
    cmp     byte ptr [object_389D + 1], 0
    je      loc_C092
    cmp     byte ptr [left_strip], 0Ah
    jl      loc_C092
    cmp     byte ptr [left_strip], 0Fh
    jg      loc_C092
    cmp     byte ptr [actor_15], 3
    jne     loc_C092
    mov     byte ptr [actor_15], 1
    mov     word ptr [actor_15 + 2], 0FF70h
    mov     word ptr [actor_15 + 4], 64h
    mov     word ptr [actor_15 + 16], offset track_AF2D
    mov     byte ptr [actor_15 + 18], 0
    mov     byte ptr [actor_15 + 19], 1
    mov     byte ptr [actor_15 + 20], 2
    mov     word ptr [actor_15 + 26], offset track_AF32
    mov     byte ptr [actor_15 + 28], 0
    mov     byte ptr [actor_15 + 29], 1
    mov     byte ptr [actor_15 + 30], 2
loc_C092:
    ret

room_30:
    cmp     byte ptr [state_358C], 14h
    jne     loc_C0E8
    cmp     byte ptr [player_sprite], 5Ah
    jne     loc_C0E8
    cmp     word ptr [actor_02 + 16], 0B0EDh
    je      loc_C0E8
    mov     word ptr [actor_02 + 16], offset track_B0ED
    mov     byte ptr [actor_02 + 18], 0
    mov     byte ptr [actor_02 + 19], 2
    mov     byte ptr [actor_02 + 20], 2
    mov     word ptr [actor_02 + 21], offset track_B0F6
    mov     byte ptr [actor_02 + 23], 0
    mov     byte ptr [actor_02 + 24], 2
    mov     byte ptr [actor_02 + 25], 2
    mov     word ptr [actor_02 + 26], offset track_B0FD
    mov     byte ptr [actor_02 + 28], 0
    mov     byte ptr [actor_02 + 29], 2
    mov     byte ptr [actor_02 + 30], 2
loc_C0E8:
    mov     ax, word ptr [actor_05 + 2]
    sub     ax, word ptr [player_x]
    jl      loc_C12A
    cmp     ax, 0Ah
    jg      loc_C12A
    cmp     byte ptr [state_3594], 0
    je      loc_C12A
    mov     word ptr [actor_05 + 16], offset track_B0E5
    mov     byte ptr [actor_05 + 18], 0
    mov     byte ptr [actor_05 + 19], 1
    mov     byte ptr [actor_05 + 20], 1
    mov     word ptr [actor_05 + 21], offset track_B0E8
    mov     byte ptr [actor_05 + 23], 0
    mov     byte ptr [actor_05 + 24], 1
    mov     byte ptr [actor_05 + 25], 1
    jmp     near ptr update_world_action
loc_C12A:
    test    byte ptr [actor_13], 2
    je      loc_C134
    jmp     near ptr loc_C1D7
loc_C134:
    mov     ax, word ptr [actor_13 + 2]
    add     ax, word ptr [actor_13 + 6]
    jg      loc_C145
    or      byte ptr [actor_13], 2
    jmp     near ptr loc_C1D7
loc_C145:
    mov     ax, word ptr [actor_13 + 4]
    sub     ax, 32h
    je      loc_C15B
    jg      loc_C156
    add     word ptr [actor_13 + 4], 4
    jmp     short loc_C15B
loc_C156:
    add     word ptr [actor_13 + 4], -4
loc_C15B:
    cmp     word ptr [player_track_x], 0B02Dh
    je      loc_C1D7
    cmp     byte ptr [state_3594], 1
    je      loc_C1D7
    mov     bl, byte ptr [actor_13 + 1]
    sub     bl, 16h
    xor     bh, bh
    shl     bx, 1
    shl     bx, 1
    add     bx, offset lookup_B036
    mov     ax, word ptr [bx]
    add     ax, word ptr [actor_13 + 2]
    mov     word ptr [player_x], ax
    mov     ax, word ptr [bx + 2]
    add     ax, word ptr [actor_13 + 4]
    mov     word ptr [player_y], ax
    mov     ax, word ptr [player_x]
    add     ax, word ptr [scroll_x]
    cmp     ax, 0AFh
    ja      loc_C1D7
    mov     ax, 0AFh
    sub     ax, word ptr [scroll_x]
    mov     word ptr [player_x], ax
    mov     word ptr [player_y], 4Fh
    mov     word ptr [player_track_x], offset track_B02D
    mov     byte ptr [state_2C3D], 0
    mov     byte ptr [state_2C3E], 1
    mov     byte ptr [state_2C3F], 2
    mov     word ptr [player_track_frames], offset track_B032
    mov     byte ptr [state_2C47], 0
    mov     byte ptr [state_2C48], 1
    mov     byte ptr [state_2C49], 2
    jmp     near ptr loc_C4DB
loc_C1D7:
    test    byte ptr [actor_08], 2
    je      loc_C1F0
    mov     word ptr [state_18F5], 2CAh
    mov     word ptr [state_18F9], 339h
    mov     word ptr [state_18FB], 0C7h
loc_C1F0:
    cmp     byte ptr [actor_14], 0
    jne     loc_C1FA
    jmp     near ptr loc_C27A
loc_C1FA:
    cmp     word ptr [actor_14 + 16], 0B0A8h
    je      loc_C251
    mov     ax, word ptr [actor_14 + 2]
    sub     ax, word ptr [player_x]
    jl      loc_C27A
    cmp     ax, 10h
    jg      loc_C27A
    mov     word ptr [actor_14 + 16], offset track_B0A8
    mov     byte ptr [actor_14 + 18], 0
    mov     byte ptr [actor_14 + 19], 1
    mov     byte ptr [actor_14 + 20], 1
    mov     word ptr [actor_14 + 21], offset track_B0D0
    mov     byte ptr [actor_14 + 23], 0
    mov     byte ptr [actor_14 + 24], 1
    mov     byte ptr [actor_14 + 25], 1
    mov     word ptr [actor_14 + 26], offset track_B0D7
    mov     byte ptr [actor_14 + 28], 0
    mov     byte ptr [actor_14 + 29], 1
    mov     byte ptr [actor_14 + 30], 1
    jmp     short loc_C27A
loc_C251:
    mov     ax, word ptr [actor_14 + 4]
    sub     ax, word ptr [player_y]
    jl      loc_C27A
    cmp     ax, word ptr [player_height]
    jg      loc_C27A
    mov     ax, word ptr [actor_14 + 2]
    sub     ax, word ptr [player_x]
    sub     ax, word ptr [player_width]
    add     ax, 4
    jg      loc_C27A
    cmp     byte ptr [state_3594], 0
    je      loc_C27A
    jmp     near ptr update_world_action
loc_C27A:
    dec     byte ptr [state_ADCE]
    cmp     byte ptr [state_ADCE], 0B4h
    jb      loc_C28F
    mov     byte ptr [state_ADCE], 0B4h
    mov     byte ptr [state_0DEF], 0
loc_C28F:
    cmp     byte ptr [state_ADCE], 32h
    ja      loc_C30D
    cmp     byte ptr [left_strip], 15h
    jb      loc_C2C2
    cmp     byte ptr [left_strip], 28h
    ja      loc_C2C2
    mov     ax, 3
    call    random_word
    or      al, al
    jne     loc_C2B6
    mov     al, 6
    mov     si, offset player_slot
    call    dispatch_sound
loc_C2B6:
    cmp     byte ptr [state_0DEF], 0
    jne     loc_C2C2
    mov     byte ptr [state_0DEF], 1
loc_C2C2:
    test    byte ptr [state_ADCE], 1
    je      loc_C30D
    mov     cx, 3
loc_C2CC:
    mov     ax, 2
    call    random_word
    mov     ah, 9
    mul     ah
    add     ax, offset lookup_AF37
    mov     bx, ax
    mov     ax, 104h
    call    random_word
    add     ax, 3E8h
    sub     ax, word ptr [scroll_x]
    mov     word ptr [bx + 3], ax
    mov     ax, 1Eh
    call    random_word
    sub     ax, 0Fh
    mov     word ptr [bx + 5], ax
    mov     si, word ptr [bx + 7]
    mov     ax, 2
    call    random_word
    shl     ax, 1
    add     ax, offset lookup_AFE8
    mov     word ptr [si + 0Ah], ax
    call    activate_object
    loop    loc_C2CC
loc_C30D:
    cmp     byte ptr [actor_15], 0
    jne     loc_C317
    jmp     near ptr loc_C3D7
loc_C317:
    cmp     word ptr [actor_15 + 16], 0B104h
    jne     loc_C322
    jmp     near ptr loc_C3D7
loc_C322:
    cmp     word ptr [actor_15 + 16], 0B11Ch
    jne     loc_C32D
    jmp     near ptr loc_C3D7
loc_C32D:
    mov     ax, word ptr [actor_15 + 2]
    sub     ax, word ptr [player_x]
    sub     ax, 4
    or      ax, ax
    jge     loc_C33D
    neg     ax
loc_C33D:
    cmp     ax, 3
    jle     loc_C345
    jmp     near ptr loc_C3D7
loc_C345:
    mov     ax, word ptr [player_y]
    sub     ax, 59h
    mov     word ptr [actor_15 + 4], ax
    mov     word ptr [actor_15 + 16], offset track_B104
    mov     byte ptr [actor_15 + 18], 0
    mov     byte ptr [actor_15 + 19], 1
    mov     byte ptr [actor_15 + 20], 1
    mov     word ptr [actor_15 + 26], offset track_B10F
    mov     byte ptr [actor_15 + 28], 0
    mov     byte ptr [actor_15 + 29], 1
    mov     byte ptr [actor_15 + 30], 1
    cmp     word ptr [actor_04 + 14], -1
    jne     loc_C3D7
    cmp     byte ptr [actor_04], 1
    jne     loc_C3D7
    mov     ax, 5Eh
    call    add_inventory_item
    mov     word ptr [actor_04 + 16], 1A2Eh
    mov     byte ptr [actor_04 + 18], 0
    mov     byte ptr [actor_04 + 19], 0Ch
    mov     byte ptr [actor_04 + 20], 1
    mov     word ptr [actor_15 + 16], offset track_B11C
    mov     word ptr [actor_15 + 26], offset track_B120
    mov     word ptr [player_track_x], offset track_AFEC
    mov     byte ptr [state_2C3D], 0
    mov     byte ptr [state_2C3E], 8
    mov     byte ptr [state_2C3F], 2
    mov     word ptr [player_track_y], offset track_AFF2
    mov     byte ptr [state_2C42], 0
    mov     byte ptr [state_2C43], 8
    mov     byte ptr [state_2C44], 2
loc_C3D7:
    cmp     word ptr [state_18F5], 0
    jne     loc_C3F7
    cmp     word ptr [actor_06 + 4], 39h
    jne     loc_C3F7
    mov     word ptr [state_18F5], 56Ah
    mov     word ptr [state_18F9], 5A3h
    mov     word ptr [state_18FB], 0C7h
loc_C3F7:
    mov     ax, 0Ah
    call    random_word
    or      ax, ax
    jne     loc_C433
    mov     ax, 2
    call    random_word
    mov     ah, 9
    mul     ah
    add     ax, offset lookup_B125
    mov     bx, ax
    mov     ax, 96h
    call    random_word
    add     ax, 19h
    mov     word ptr [bx + 5], ax
    mov     si, word ptr [bx + 7]
    mov     ax, 4
    call    random_word
    shl     ax, 1
    add     ax, 8
    add     ax, word ptr [si + 6]
    mov     word ptr [si + 0Ah], ax
    call    activate_object
loc_C433:
    cmp     byte ptr [actor_02], 0
    je      loc_C454
    mov     ax, word ptr [player_x]
    add     ax, word ptr [player_width]
    sub     ax, 0Ah
    sub     ax, word ptr [actor_02 + 2]
    jl      loc_C454
    cmp     byte ptr [state_3594], 0
    je      loc_C454
    jmp     near ptr update_world_action
loc_C454:
    cmp     byte ptr [actor_22], 0
    jne     loc_C45E
    jmp     near ptr loc_C4DB - 10000h    ; force E9, same 16-bit IP
loc_C45E:
    cmp     word ptr [actor_22 + 16], 0B0A8h
    je      loc_C4B5
    mov     ax, word ptr [actor_22 + 2]
    sub     ax, word ptr [player_x]
    jl      loc_C4DB
    cmp     ax, 0Eh
    jg      loc_C4DB
    mov     word ptr [actor_22 + 16], offset track_B0A8
    mov     byte ptr [actor_22 + 18], 0
    mov     byte ptr [actor_22 + 19], 1
    mov     byte ptr [actor_22 + 20], 1
    mov     word ptr [actor_22 + 21], offset track_B0D0
    mov     byte ptr [actor_22 + 23], 0
    mov     byte ptr [actor_22 + 24], 1
    mov     byte ptr [actor_22 + 25], 1
    mov     word ptr [actor_22 + 26], offset track_B0D7
    mov     byte ptr [actor_22 + 28], 0
    mov     byte ptr [actor_22 + 29], 1
    mov     byte ptr [actor_22 + 30], 1
    jmp     short loc_C4DB
loc_C4B5:
    mov     ax, word ptr [actor_22 + 4]
    sub     ax, word ptr [player_y]
    jl      loc_C4DB
    cmp     ax, word ptr [player_height]
    jg      loc_C4DB
    mov     ax, word ptr [actor_22 + 2]
    sub     ax, word ptr [player_x]
    sub     ax, word ptr [player_width]
    add     ax, 4
    jg      loc_C4DB
    cmp     byte ptr [state_3594], 0
    jne     update_world_action
loc_C4DB:
    ret

; Dispatch the pending world action using player and scene state. Multiple exits update
; motion tracks.
update_world_action:
    cmp     byte ptr [state_3594], 0
    jne     loc_C4E6
    jmp     near ptr loc_C5DF
loc_C4E6:
    mov     byte ptr [state_3594], 0
    mov     byte ptr [state_3595], 0
    mov     byte ptr [state_3596], 0
    mov     word ptr [state_359A], 0
    mov     word ptr [state_0DFA], 0
    mov     word ptr [player_track_x], offset track_AFF7
    mov     byte ptr [state_2C3D], 0
    mov     byte ptr [state_2C3E], 1
    mov     byte ptr [state_2C3F], 1
    mov     word ptr [player_track_y], offset track_B015
    mov     byte ptr [state_2C42], 0
    mov     byte ptr [state_2C43], 1
    mov     byte ptr [state_2C44], 1
    mov     word ptr [player_track_frames], offset track_B021
    mov     byte ptr [state_2C47], 0
    mov     byte ptr [state_2C48], 1
    mov     byte ptr [state_2C49], 1
    mov     ax, word ptr [player_x]
    add     ax, 0FFFEh
    mov     word ptr [actor_07 + 2], ax
    mov     ax, word ptr [player_y]
    add     ax, 0Dh
    mov     word ptr [actor_07 + 4], ax
    mov     word ptr [actor_07 + 16], offset track_B04E
    mov     byte ptr [actor_07 + 18], 0
    mov     byte ptr [actor_07 + 19], 0Ah
    mov     byte ptr [actor_07 + 20], 2
    mov     word ptr [actor_07 + 21], offset track_B054
    mov     byte ptr [actor_07 + 23], 0
    mov     byte ptr [actor_07 + 24], 0Ah
    mov     byte ptr [actor_07 + 25], 2
    mov     word ptr [actor_07 + 26], offset track_B058
    mov     byte ptr [actor_07 + 28], 0
    mov     byte ptr [actor_07 + 29], 0Ah
    mov     byte ptr [actor_07 + 30], 2
    mov     ax, word ptr [player_x]
    sub     ax, 0Ah
    mov     word ptr [actor_13 + 2], ax
    mov     word ptr [actor_13 + 4], 0D2h
    mov     word ptr [actor_13 + 16], offset track_B05C
    mov     byte ptr [actor_13 + 18], 0
    mov     byte ptr [actor_13 + 19], 14h
    mov     byte ptr [actor_13 + 20], 1
    mov     word ptr [actor_13 + 21], offset track_B06A
    mov     byte ptr [actor_13 + 23], 0
    mov     byte ptr [actor_13 + 24], 16h
    mov     byte ptr [actor_13 + 25], 1
    mov     word ptr [actor_13 + 26], offset track_B071
    mov     byte ptr [actor_13 + 28], 0
    mov     byte ptr [actor_13 + 29], 16h
    mov     byte ptr [actor_13 + 30], 1
loc_C5DF:
    ret

room_32:
    mov     ax, word ptr [player_x]
    add     ax, word ptr [scroll_x]
    cmp     ax, 0FAh
    jg      loc_C610
    cmp     byte ptr [actor_02], 1
    jne     loc_C638
    mov     ax, word ptr [actor_02 + 2]
    add     ax, word ptr [scroll_x]
    mov     word ptr [state_18F5], ax
    add     ax, word ptr [actor_02 + 6]
    mov     word ptr [state_18F9], ax
    mov     ax, word ptr [actor_02 + 4]
    add     ax, word ptr [actor_02 + 8]
    mov     word ptr [state_18FB], ax
    jmp     short loc_C638
loc_C610:
    cmp     byte ptr [actor_04], 1
    jne     loc_C638
    mov     ax, word ptr [actor_04 + 2]
    add     ax, word ptr [scroll_x]
    mov     word ptr [state_18F5], ax
    add     ax, word ptr [actor_04 + 6]
    mov     word ptr [state_18F9], ax
    mov     ax, word ptr [actor_04 + 4]
    add     ax, word ptr [actor_04 + 8]
    mov     word ptr [state_18FB], ax
    sub     ax, 0Fh
    mov     word ptr [state_18F7], ax
loc_C638:
    cmp     byte ptr [actor_03], 1
    je      loc_C6B6
    cmp     byte ptr [left_strip], 8
    jle     loc_C649
    jmp     near ptr loc_C713
loc_C649:
    mov     ax, 79h
    call    has_inventory_item
    jae     loc_C654
    jmp     near ptr loc_C713
loc_C654:
    mov     ax, 77h
    call    has_inventory_item
    jae     loc_C65F
    jmp     near ptr loc_C713
loc_C65F:
    mov     ax, 78h
    call    has_inventory_item
    jae     loc_C66A
    jmp     near ptr loc_C713
loc_C66A:
    mov     ax, 73h
    call    has_inventory_item
    jae     loc_C675
    jmp     near ptr loc_C713
loc_C675:
    mov     word ptr [actor_03 + 16], offset track_B181
    mov     byte ptr [actor_03 + 18], 0
    mov     byte ptr [actor_03 + 19], 1
    mov     byte ptr [actor_03 + 20], 2
    mov     word ptr [actor_03 + 21], offset track_B18D
    mov     byte ptr [actor_03 + 23], 0
    mov     byte ptr [actor_03 + 24], 1
    mov     byte ptr [actor_03 + 25], 2
    mov     word ptr [actor_03 + 26], offset track_B197
    mov     byte ptr [actor_03 + 28], 0
    mov     byte ptr [actor_03 + 29], 1
    mov     byte ptr [actor_03 + 30], 2
    jmp     short loc_C713
loc_C6B6:
    mov     ax, word ptr [actor_03 + 4]
    add     ax, word ptr [actor_03 + 8]
    sub     ax, 5
    sub     ax, word ptr [player_y]
    sub     ax, word ptr [player_height]
    jg      loc_C6EF
    mov     ax, word ptr [actor_03 + 2]
    add     ax, word ptr [scroll_x]
    mov     word ptr [state_18F5], ax
    mov     bx, word ptr [actor_03 + 6]
    shr     bx, 1
    add     ax, bx
    add     ax, 0FFFCh
    mov     word ptr [state_18F9], ax
    mov     ax, word ptr [actor_03 + 4]
    add     ax, word ptr [actor_03 + 8]
    dec     ax
    mov     word ptr [state_18FB], ax
    jmp     short loc_C713
loc_C6EF:
    mov     ax, word ptr [actor_03 + 2]
    add     ax, word ptr [scroll_x]
    mov     word ptr [state_18F5], ax
    add     ax, word ptr [actor_03 + 6]
    mov     word ptr [state_18F9], ax
    mov     ax, word ptr [actor_03 + 4]
    add     ax, word ptr [actor_03 + 8]
    sub     ax, 0Ah
    mov     word ptr [state_18F7], ax
    mov     word ptr [state_18FB], 0C7h
loc_C713:
    ret

room_33:
    cmp     byte ptr [actor_02 + 1], 13h
    je      loc_C736
    mov     ax, word ptr [actor_02 + 4]
    add     ax, word ptr [actor_02 + 8]
    mov     word ptr [state_18FB], ax
    mov     ax, word ptr [actor_02 + 2]
    add     ax, word ptr [scroll_x]
    mov     word ptr [state_18F5], ax
    add     ax, word ptr [actor_02 + 6]
    mov     word ptr [state_18F9], ax
loc_C736:
    ret

room_34:
    cmp     word ptr [actor_02 + 16], 0
    jne     loc_C793
    cmp     word ptr [player_x], 41h
    jb      loc_C793
    cmp     word ptr [player_x], 0C8h
    ja      loc_C793
    cmp     word ptr [player_y], 6Eh
    jb      loc_C793
    mov     word ptr [actor_02 + 16], offset track_B19C
    mov     byte ptr [actor_02 + 18], 0
    mov     byte ptr [actor_02 + 19], 1
    mov     byte ptr [actor_02 + 20], 1
    mov     word ptr [actor_02 + 21], offset track_B1A8
    mov     byte ptr [actor_02 + 23], 0
    mov     byte ptr [actor_02 + 24], 1
    mov     byte ptr [actor_02 + 25], 1
    mov     word ptr [actor_02 + 26], offset track_B1B2
    mov     byte ptr [actor_02 + 28], 0
    mov     byte ptr [actor_02 + 29], 1
    mov     byte ptr [actor_02 + 30], 1
loc_C793:
    ret

room_35:
    cmp     byte ptr [actor_02], 0
    je      loc_C79E
    jmp     near ptr loc_C869
loc_C79E:
    mov     ax, 6Fh
    call    has_inventory_item
    jae     loc_C7B1
    mov     ax, 70h
    call    has_inventory_item
    jae     loc_C7B1
    jmp     near ptr loc_C869
loc_C7B1:
    mov     ax, word ptr [player_x]
    add     ax, word ptr [scroll_x]
    cmp     ax, 140h
    jb      loc_C7EC
    cmp     ax, 258h
    jae     loc_C7C5
    jmp     near ptr loc_C869
loc_C7C5:
    mov     ax, 258h
    sub     ax, word ptr [scroll_x]
    mov     word ptr [actor_02 + 2], ax
    add     ax, 0FF7Fh
    add     ax, word ptr [scroll_x]
    mov     word ptr [objects_35 + 3], ax
    mov     byte ptr [objects_35 + 2], 1Fh
    mov     word ptr [actor_02 + 16], offset track_B1BC
    mov     word ptr [actor_02 + 21], offset track_B1DA
    jmp     short loc_C811
loc_C7EC:
    mov     ax, 140h
    sub     ax, word ptr [scroll_x]
    mov     word ptr [actor_02 + 2], ax
    add     ax, 81h
    add     ax, word ptr [scroll_x]
    mov     word ptr [objects_35 + 3], ax
    mov     byte ptr [objects_35 + 2], 9Fh
    mov     word ptr [actor_02 + 16], offset track_B227
    mov     word ptr [actor_02 + 21], offset track_B245
loc_C811:
    mov     ax, 6Fh
    call    remove_inventory_item
    mov     ax, 70h
    call    remove_inventory_item
    mov     byte ptr [actor_02], 3
    mov     ax, word ptr [player_y]
    add     ax, 1Eh
    mov     word ptr [actor_02 + 4], ax
    add     ax, 6
    mov     word ptr [objects_35 + 5], ax
    mov     byte ptr [objects_35 + 1], 1
    mov     byte ptr [actor_02 + 18], 0
    mov     byte ptr [actor_02 + 19], 1
    mov     byte ptr [actor_02 + 20], 1
    mov     byte ptr [actor_02 + 23], 0
    mov     byte ptr [actor_02 + 24], 1
    mov     byte ptr [actor_02 + 25], 1
    mov     word ptr [actor_02 + 26], offset track_B201
    mov     byte ptr [actor_02 + 28], 0
    mov     byte ptr [actor_02 + 29], 1
    mov     byte ptr [actor_02 + 30], 1
loc_C869:
    mov     ax, 3
    call    random_word
    push    ax
    push    ax
    mov     ah, 9
    mul     ah
    add     ax, offset lookup_B26C
    mov     bx, ax
    pop     ax
    mov     ah, 3
    mul     ah
    mov     byte ptr [bx + 2], al
    mov     ax, 3
    call    random_word
    add     al, 33h
    add     byte ptr [bx + 2], al
    mov     ax, 118h
    call    random_word
    add     ax, 28h
    sub     ax, word ptr [scroll_x]
    mov     word ptr [bx + 3], ax
    pop     ax
    inc     ax
    mov     ah, 0Fh
    mul     ah
    push    ax
    call    random_word
    pop     dx
    sub     ax, dx
    mov     word ptr [bx + 5], ax
    call    activate_object
    ret

room_36:
    cmp     byte ptr [actor_02 + 1], 2
    jne     loc_C8D9
    cmp     byte ptr [actor_03 + 1], 2
    jne     loc_C8E0
    mov     word ptr [state_18F5], 97h
    mov     word ptr [state_18F7], 9Fh
    mov     word ptr [state_18F9], 0BAh
    mov     word ptr [state_18FB], 0A5h
    jmp     short loc_C8F8
loc_C8D9:
    cmp     byte ptr [actor_03 + 1], 2
    jne     loc_C8F8
loc_C8E0:
    mov     word ptr [state_18F5], 9Ah
    mov     word ptr [state_18F7], 87h
    mov     word ptr [state_18F9], 0B6h
    mov     word ptr [state_18FB], 9Fh
loc_C8F8:
    ret

room_38:
    mov     ax, word ptr [state_35C5]
    sub     ax, 96h
    cwd
    mov     bx, 0Ah
    idiv    bx
    sub     word ptr [player_x], ax
    cmp     word ptr [player_track_x], 9808h
    je      loc_C976
    cmp     byte ptr [state_358C], 0FFh
    jne     loc_C976
    cmp     byte ptr [player_sprite], 8
    ja      loc_C947
    cmp     ax, 4
    jl      loc_C976
    mov     word ptr [state_359A], 0
    mov     word ptr [state_0DFA], 0
    mov     word ptr [player_track_x], 0
    mov     word ptr [player_track_y], 0
    mov     word ptr [player_track_frames], 0
    mov     byte ptr [player_sprite], 0
loc_C947:
    cmp     byte ptr [player_sprite], 80h
    jb      loc_C976
    cmp     ax, 0FFFCh
    jg      loc_C976
    mov     word ptr [state_359A], 0
    mov     word ptr [state_0DFA], 0
    mov     word ptr [player_track_x], 0
    mov     word ptr [player_track_y], 0
    mov     word ptr [player_track_frames], 0
    mov     byte ptr [player_sprite], 80h
loc_C976:
    mov     ax, word ptr [state_35B7]
    sub     ax, 96h
    cwd
    mov     bx, 0Ah
    idiv    bx
    sub     word ptr [actor_03 + 2], ax
    sub     word ptr [actor_04 + 2], ax
    sub     word ptr [actor_05 + 2], ax
    sub     word ptr [actor_06 + 2], ax
    cmp     word ptr [actor_03 + 2], 1E0h
    jg      loc_C9AA
    cmp     word ptr [actor_03 + 2], 0FF60h
    jg      loc_C9E5
    add     word ptr [actor_03 + 2], 258h
    jmp     short loc_C9B0
loc_C9AA:
    sub     word ptr [actor_03 + 2], 258h
loc_C9B0:
    mov     ax, 3
    call    random_word
    add     ax, 4
    mov     byte ptr [actor_03 + 1], al
    mov     ax, 32h
    call    random_word
    add     ax, 0FFFBh
    mov     word ptr [actor_03 + 4], ax
    mov     ax, 2
    call    random_word
    shl     ax, 1
    add     ax, offset lookup_B2E0
    mov     word ptr [actor_03 + 21], ax
    mov     byte ptr [actor_03 + 23], 0
    mov     byte ptr [actor_03 + 24], 1
    mov     byte ptr [actor_03 + 25], 1
loc_C9E5:
    cmp     word ptr [actor_04 + 2], 1E0h
    jg      loc_C9FD
    cmp     word ptr [actor_04 + 2], 0FF60h
    jg      loc_CA38
    add     word ptr [actor_04 + 2], 258h
    jmp     short loc_CA03
loc_C9FD:
    sub     word ptr [actor_04 + 2], 258h
loc_CA03:
    mov     ax, 3
    call    random_word
    add     ax, 4
    mov     byte ptr [actor_04 + 1], al
    mov     ax, 32h
    call    random_word
    add     ax, 2Dh
    mov     word ptr [actor_04 + 4], ax
    mov     ax, 2
    call    random_word
    shl     ax, 1
    add     ax, offset lookup_B2E0
    mov     word ptr [actor_04 + 21], ax
    mov     byte ptr [actor_04 + 23], 0
    mov     byte ptr [actor_04 + 24], 1
    mov     byte ptr [actor_04 + 25], 1
loc_CA38:
    cmp     word ptr [actor_05 + 2], 1E0h
    jg      loc_CA50
    cmp     word ptr [actor_05 + 2], 0FF60h
    jg      loc_CA8B
    add     word ptr [actor_05 + 2], 258h
    jmp     short loc_CA56
loc_CA50:
    sub     word ptr [actor_05 + 2], 258h
loc_CA56:
    mov     ax, 3
    call    random_word
    add     ax, 4
    mov     byte ptr [actor_05 + 1], al
    mov     ax, 32h
    call    random_word
    add     ax, 5Fh
    mov     word ptr [actor_05 + 4], ax
    mov     ax, 2
    call    random_word
    shl     ax, 1
    add     ax, offset lookup_B2E0
    mov     word ptr [actor_05 + 21], ax
    mov     byte ptr [actor_05 + 23], 0
    mov     byte ptr [actor_05 + 24], 1
    mov     byte ptr [actor_05 + 25], 1
loc_CA8B:
    cmp     word ptr [actor_06 + 2], 1E0h
    jg      loc_CAA3
    cmp     word ptr [actor_06 + 2], 0FF60h
    jg      loc_CADE
    add     word ptr [actor_06 + 2], 258h
    jmp     short loc_CAA9
loc_CAA3:
    sub     word ptr [actor_06 + 2], 258h
loc_CAA9:
    mov     ax, 3
    call    random_word
    add     ax, 4
    mov     byte ptr [actor_06 + 1], al
    mov     ax, 32h
    call    random_word
    add     ax, 91h
    mov     word ptr [actor_06 + 4], ax
    mov     ax, 2
    call    random_word
    shl     ax, 1
    add     ax, offset lookup_B2E0
    mov     word ptr [actor_06 + 21], ax
    mov     byte ptr [actor_06 + 23], 0
    mov     byte ptr [actor_06 + 24], 1
    mov     byte ptr [actor_06 + 25], 1
loc_CADE:
    ret
    dw 0

room_39:
    cmp     word ptr [actor_03 + 4], -46h
    jl      loc_CB02
    mov     ax, word ptr [player_y]
    sub     ax, 7Fh
    sar     ax, 1
    add     ax, 5Ch
    mov     word ptr [state_18F5], ax
    add     ax, 32h
    mov     word ptr [state_18F9], ax
    mov     word ptr [state_18FB], 0C7h
loc_CB02:
    cmp     byte ptr [state_3594], 0
    jne     loc_CB0C
    jmp     near ptr loc_CBA8
loc_CB0C:
    cmp     word ptr [player_x], 0A0h
    jge     loc_CB35
    mov     ax, word ptr [player_y]
    sub     ax, 66h
    mov     dx, 2Dh
    imul    dx
    mov     bx, 31h
    idiv    bx
    add     ax, 48h
    cmp     ax, word ptr [player_x]
    jg      loc_CBA8
    mov     word ptr [player_track_y], offset track_0E36
    jmp     short loc_CB54
loc_CB35:
    mov     ax, word ptr [player_y]
    sub     ax, 66h
    mov     dx, 45h
    imul    dx
    mov     bx, 31h
    idiv    bx
    add     ax, 0B1h
    cmp     ax, word ptr [player_x]
    jl      loc_CBA8
    mov     word ptr [player_track_y], offset track_0E26
loc_CB54:
    mov     byte ptr [state_3596], 0
    mov     byte ptr [state_3595], 0
    mov     byte ptr [state_3594], 0
    mov     word ptr [state_359A], 0
    mov     word ptr [state_0DFA], 0
    mov     word ptr [player_track_x], offset track_B2E4
    mov     byte ptr [state_2C3D], 0
    mov     byte ptr [state_2C3E], 1
    mov     byte ptr [state_2C3F], 1
    mov     byte ptr [state_2C42], 0
    mov     byte ptr [state_2C43], 1
    mov     byte ptr [state_2C44], 1
    mov     word ptr [player_track_frames], offset track_0E46
    mov     byte ptr [state_2C47], 0
    mov     byte ptr [state_2C48], 1
    mov     byte ptr [state_2C49], 1
loc_CBA8:
    cmp     byte ptr [actor_09], 1
    jne     loc_CBCF
    cmp     word ptr [player_x], 0A0h
    jl      loc_CBCF
    mov     word ptr [state_18F5], 103h
    mov     word ptr [state_18F9], 13Fh
    mov     word ptr [state_18F7], 0A3h
    mov     word ptr [state_18FB], 0AFh
loc_CBCF:
    ret

room_40:
    cmp     byte ptr [actor_02], 1
    jne     loc_CC4A
    cmp     byte ptr [state_3594], 0
    je      loc_CC4A
    cmp     word ptr [player_y], 48h
    jl      loc_CC4A
    mov     ax, word ptr [player_x]
    add     ax, word ptr [scroll_x]
    sub     ax, 0A5h
    jge     loc_CBF3
    neg     ax
loc_CBF3:
    cmp     ax, 5
    ja      loc_CC4A
    cmp     word ptr [player_y], 64h
    ja      loc_CC4A
    mov     word ptr [state_0DFA], 0
    mov     byte ptr [state_3594], 0
    mov     byte ptr [state_3595], 0
    mov     word ptr [state_359A], 0
    mov     byte ptr [state_3596], 0
    mov     word ptr [player_track_x], offset track_B2FC
    mov     byte ptr [state_2C3D], 0
    mov     byte ptr [state_2C3E], 1
    mov     byte ptr [state_2C3F], 1
    mov     word ptr [player_track_y], 0
    mov     word ptr [player_track_frames], offset track_B30F
    mov     byte ptr [state_2C47], 0
    mov     byte ptr [state_2C48], 1
    mov     byte ptr [state_2C49], 1
loc_CC4A:
    ret

room_41:
    test    byte ptr [state_35C9], 80h
    jne     loc_CCB2
    cmp     byte ptr [actor_02], 0
    je      loc_CCB2
    cmp     byte ptr [actor_02 + 1], 11h
    jne     loc_CCB2
    mov     ax, word ptr [player_x]
    sub     ax, word ptr [actor_02 + 2]
    sub     ax, 14h
    jge     loc_CC6E
    neg     ax
loc_CC6E:
    cmp     ax, 78h
    jge     loc_CCB2
    mov     word ptr [actor_02 + 16], offset track_B32A
    mov     byte ptr [actor_02 + 18], 0
    mov     byte ptr [actor_02 + 19], 1
    mov     byte ptr [actor_02 + 20], 2
    mov     word ptr [actor_02 + 21], offset track_B338
    mov     byte ptr [actor_02 + 23], 0
    mov     byte ptr [actor_02 + 24], 1
    mov     byte ptr [actor_02 + 25], 2
    mov     word ptr [actor_02 + 26], offset track_B33C
    mov     byte ptr [actor_02 + 28], 0
    mov     byte ptr [actor_02 + 29], 1
    mov     byte ptr [actor_02 + 30], 2
loc_CCB2:
    cmp     byte ptr [actor_03 + 1], 27h
    je      loc_CCBC
    jmp     near ptr loc_CD3E
loc_CCBC:
    cmp     byte ptr [player_sprite], 1Ch
    jne     loc_CD3E
    cmp     word ptr [player_track_x], 0
    jne     loc_CD3E
    mov     word ptr [player_track_x], offset track_B321
    mov     byte ptr [state_2C3D], 0
    mov     byte ptr [state_2C3E], 2
    mov     word ptr [player_track_y], offset track_B327
    mov     byte ptr [state_2C42], 0
    mov     byte ptr [state_2C43], 2
    mov     word ptr [actor_03 + 16], offset track_B344
    mov     byte ptr [actor_03 + 18], 0
    mov     byte ptr [actor_03 + 19], 2
    mov     byte ptr [actor_03 + 20], 2
    mov     word ptr [actor_03 + 21], offset track_B352
    mov     byte ptr [actor_03 + 23], 0
    mov     byte ptr [actor_03 + 24], 2
    mov     byte ptr [actor_03 + 25], 2
    mov     word ptr [actor_03 + 26], offset track_B35E
    mov     byte ptr [actor_03 + 28], 0
    mov     byte ptr [actor_03 + 29], 2
    mov     byte ptr [actor_03 + 30], 2
    mov     word ptr [actor_04 + 16], 1A2Ch
    mov     byte ptr [actor_04 + 18], 0
    mov     byte ptr [actor_04 + 19], 2
    mov     byte ptr [actor_04 + 20], 2
loc_CD3E:
    cmp     byte ptr [actor_02], 1
    jne     loc_CDA5
    cmp     byte ptr [actor_02 + 1], 11h
    jne     loc_CD7D
    cmp     word ptr [actor_02 + 16], 0B32Ah
    je      loc_CD7D
    mov     ax, word ptr [actor_02 + 2]
    add     ax, word ptr [scroll_x]
    mov     word ptr [state_18F5], ax
    add     ax, word ptr [actor_02 + 6]
    sub     ax, 8
    mov     word ptr [state_18F9], ax
    mov     ax, word ptr [actor_02 + 4]
    add     ax, word ptr [actor_02 + 8]
    sub     ax, 8
    mov     word ptr [state_18FB], ax
    sub     ax, 0Ah
    mov     word ptr [state_18F7], ax
    jmp     short loc_CDA5
loc_CD7D:
    mov     ax, word ptr [actor_02 + 2]
    add     ax, word ptr [scroll_x]
    mov     word ptr [state_18F5], ax
    add     ax, word ptr [actor_02 + 6]
    sub     ax, 8
    mov     word ptr [state_18F9], ax
    mov     ax, word ptr [actor_02 + 4]
    add     ax, word ptr [actor_02 + 8]
    dec     ax
    dec     ax
    mov     word ptr [state_18FB], ax
    sub     ax, 10h
    mov     word ptr [state_18F7], ax
    jmp     short $+2
loc_CDA5:
    ret

room_42:
    mov     ax, word ptr [player_x]
    add     ax, word ptr [scroll_x]
    cmp     ax, 384h
    ja      loc_CE0C
    cmp     byte ptr [actor_05], 1
    jne     loc_CE34
    cmp     byte ptr [actor_05 + 1], 24h
    jne     loc_CDE3
    mov     ax, word ptr [actor_05 + 2]
    add     ax, word ptr [scroll_x]
    mov     word ptr [state_18F5], ax
    add     ax, word ptr [actor_05 + 6]
    mov     word ptr [state_18F9], ax
    mov     ax, word ptr [actor_05 + 4]
    add     ax, word ptr [actor_05 + 8]
    mov     word ptr [state_18FB], ax
    sub     ax, 6
    mov     word ptr [state_18F7], ax
    jmp     short loc_CE34
loc_CDE3:
    mov     ax, word ptr [actor_05 + 2]
    add     ax, word ptr [scroll_x]
    mov     word ptr [state_18F5], ax
    add     ax, word ptr [actor_05 + 6]
    sub     ax, 4
    mov     word ptr [state_18F9], ax
    mov     ax, word ptr [actor_05 + 4]
    add     ax, 6
    mov     word ptr [state_18F7], ax
    sub     ax, 6
    add     ax, word ptr [actor_05 + 8]
    mov     word ptr [state_18FB], ax
    jmp     short loc_CE34
loc_CE0C:
    cmp     byte ptr [actor_02], 1
    jne     loc_CE34
    mov     ax, word ptr [actor_02 + 2]
    add     ax, word ptr [scroll_x]
    mov     word ptr [state_18F5], ax
    add     ax, word ptr [actor_02 + 6]
    add     ax, word ptr [actor_03 + 6]
    mov     word ptr [state_18F9], ax
    mov     word ptr [state_18FB], 0A5h
    mov     word ptr [state_18F7], 8Eh
loc_CE34:
    ret

room_43:
    test    byte ptr [state_35CA], 1
    je      loc_CE3F
    jmp     near ptr loc_CED8
loc_CE3F:
    mov     ax, word ptr [actor_02 + 2]
    or      ax, ax
    jge     loc_CE49
    jmp     near ptr loc_CED8
loc_CE49:
    add     ax, word ptr [actor_02 + 6]
    cmp     ax, 140h
    jle     loc_CE55
    jmp     near ptr loc_CED8
loc_CE55:
    or      byte ptr [state_35CA], 1
    mov     word ptr [actor_02 + 16], offset track_B36A
    mov     byte ptr [actor_02 + 18], 0
    mov     byte ptr [actor_02 + 19], 0Ah
    mov     byte ptr [actor_02 + 20], 2
    mov     word ptr [actor_02 + 21], offset track_B377
    mov     byte ptr [actor_02 + 23], 0
    mov     byte ptr [actor_02 + 24], 0Ah
    mov     byte ptr [actor_02 + 25], 2
    mov     word ptr [actor_02 + 26], offset track_B381
    mov     byte ptr [actor_02 + 28], 0
    mov     byte ptr [actor_02 + 29], 0Ah
    mov     byte ptr [actor_02 + 30], 2
    mov     word ptr [actor_04 + 16], offset track_B38B
    mov     byte ptr [actor_04 + 18], 0
    mov     byte ptr [actor_04 + 19], 0Ch
    mov     byte ptr [actor_04 + 20], 2
    mov     word ptr [actor_04 + 21], offset track_B390
    mov     byte ptr [actor_04 + 23], 0
    mov     byte ptr [actor_04 + 24], 0Ch
    mov     byte ptr [actor_04 + 25], 2
    mov     word ptr [actor_04 + 26], offset track_B393
    mov     byte ptr [actor_04 + 28], 0
    mov     byte ptr [actor_04 + 29], 0Ch
    mov     byte ptr [actor_04 + 30], 2
loc_CED8:
    cmp     byte ptr [actor_02], 1
    jne     loc_CF25
    mov     ax, word ptr [actor_02 + 2]
    add     ax, word ptr [scroll_x]
    mov     word ptr [state_18F5], ax
    add     ax, word ptr [actor_02 + 6]
    cmp     byte ptr [actor_02 + 1], 20h
    je      loc_CF0C
    sub     ax, 8
    mov     word ptr [state_18F9], ax
    mov     ax, word ptr [actor_02 + 4]
    add     ax, word ptr [actor_02 + 8]
    mov     word ptr [state_18FB], ax
    sub     ax, 0Ch
    mov     word ptr [state_18F7], ax
    jmp     short loc_CF25
loc_CF0C:
    sub     ax, 0Ch
    mov     word ptr [state_18F9], ax
    mov     ax, word ptr [actor_02 + 4]
    add     ax, 10h
    mov     word ptr [state_18F7], ax
    sub     ax, 10h
    add     ax, word ptr [actor_02 + 8]
    mov     word ptr [state_18FB], ax
loc_CF25:
    ret

room_44:
    cmp     byte ptr [actor_06 + 1], 22h
    jne     loc_CF33
    mov     word ptr [state_358F], 0
loc_CF33:
    ret

room_45:
    cmp     word ptr [actor_12 + 2], 258h
    jl      loc_CFA8
    mov     word ptr [actor_09 + 2], 0FFECh
    mov     word ptr [actor_09 + 4], 98h
    mov     byte ptr [actor_09 + 18], 0
    mov     byte ptr [actor_09 + 23], 0
    mov     byte ptr [actor_09 + 28], 0
    mov     word ptr [actor_10 + 2], 0FFE2h
    mov     word ptr [actor_10 + 4], 99h
    mov     byte ptr [actor_10 + 18], 0
    mov     byte ptr [actor_10 + 23], 0
    mov     byte ptr [actor_10 + 28], 0
    mov     word ptr [actor_11 + 2], 0FFD8h
    mov     word ptr [actor_11 + 4], 9Bh
    mov     byte ptr [actor_11 + 18], 0
    mov     byte ptr [actor_11 + 23], 0
    mov     byte ptr [actor_11 + 28], 0
    mov     word ptr [actor_12 + 2], 0FFCEh
    mov     word ptr [actor_12 + 4], 9Dh
    mov     byte ptr [actor_12 + 18], 0
    mov     byte ptr [actor_12 + 23], 0
    mov     byte ptr [actor_12 + 28], 0
loc_CFA8:
    ret

room_46:
    cmp     word ptr [actor_08 + 4], 1Eh
    jge     loc_CFBE
    mov     word ptr [actor_08 + 4], 1Eh
    mov     word ptr [actor_08 + 26], 0
    jmp     short loc_CFD1
loc_CFBE:
    cmp     word ptr [actor_08 + 4], 59h
    jle     loc_CFD1
    mov     word ptr [actor_08 + 4], 59h
    mov     word ptr [actor_08 + 26], 0
loc_CFD1:
    ret

room_56:
    cmp     byte ptr [actor_11], 0
    jne     loc_CFDC
    jmp     near ptr loc_D10C
loc_CFDC:
    cmp     byte ptr [actor_16], 1
    je      loc_CFE6
    jmp     near ptr loc_D09C
loc_CFE6:
    mov     byte ptr [actor_11], 0
    mov     word ptr [actor_12 + 16], 1A2Eh
    mov     byte ptr [actor_12 + 18], 0
    mov     byte ptr [actor_12 + 19], 12h
    mov     byte ptr [actor_12 + 20], 1
    mov     word ptr [actor_13 + 16], 1A2Eh
    mov     byte ptr [actor_13 + 18], 0
    mov     byte ptr [actor_13 + 19], 12h
    mov     byte ptr [actor_13 + 20], 1
    mov     word ptr [actor_14 + 16], 1A2Eh
    mov     byte ptr [actor_14 + 18], 0
    mov     byte ptr [actor_14 + 19], 12h
    mov     byte ptr [actor_14 + 20], 1
    mov     word ptr [actor_15 + 16], 1A2Eh
    mov     byte ptr [actor_15 + 18], 0
    mov     byte ptr [actor_15 + 19], 12h
    mov     byte ptr [actor_15 + 20], 1
    mov     word ptr [actor_16 + 16], 1A2Eh
    mov     byte ptr [actor_16 + 18], 0
    mov     byte ptr [actor_16 + 19], 12h
    mov     byte ptr [actor_16 + 20], 1
    and     byte ptr [state_5379], 0FDh
    and     byte ptr [state_537F], 0FDh
    and     byte ptr [state_5381], 0FDh
    and     byte ptr [state_536F], 0FDh
    mov     si, offset track_B3C2
    mov     bx, 0B396h
    mov     di, offset track_B39F
    mov     cx, 6
loc_D074:
    lodsw
    mov     word ptr [bx + 3], ax
    lodsw
    mov     word ptr [bx + 5], ax
    mov     al, 0Ah
    sub     al, cl
    mov     ah, al
    add     al, ah
    add     al, ah
    mov     byte ptr [di + 8], al
    mov     byte ptr [di + 0Ch], al
    mov     byte ptr [di + 10h], al
    push    cx
    push    si
    push    di
    call    activate_object
    pop     di
    pop     si
    pop     cx
    loop    loc_D074
    jmp     short loc_D10C
loc_D09C:
    mov     byte ptr [actor_13], 3
    mov     byte ptr [actor_14], 3
    mov     byte ptr [actor_15], 3
    mov     ax, 101h
    mov     bx, 0A3h
    cmp     byte ptr [actor_06], 1
    jne     loc_D10C
    cmp     byte ptr [actor_06 + 1], 1Eh
    jne     loc_D10C
    mov     byte ptr [actor_13], 1
    add     ax, 0FF49h
    add     bx, -0Ah
    cmp     byte ptr [actor_07], 1
    jne     loc_D10C
    cmp     byte ptr [actor_07 + 1], 1Bh
    jne     loc_D10C
    mov     byte ptr [actor_14], 1
    add     ax, 0FFD8h
    add     bx, 23h
    cmp     byte ptr [actor_08], 1
    jne     loc_D10C
    cmp     byte ptr [actor_08 + 1], 22h
    jne     loc_D10C
    mov     byte ptr [actor_15], 1
    add     ax, 0EFh
    cmp     byte ptr [actor_09], 1
    jne     loc_D10C
    cmp     byte ptr [actor_09 + 1], 0Eh
    jne     loc_D10C
    mov     byte ptr [actor_16], 1
loc_D10C:
    mov     word ptr [actor_11 + 2], ax
    mov     word ptr [actor_11 + 4], bx
    ret

room_57:
    mov     byte ptr [state_3593], 1
    cmp     word ptr [player_y], 7Dh
    jge     loc_D123
    jmp     near ptr loc_D36B
loc_D123:
    cmp     word ptr [player_x], 0C5h
    jl      loc_D1A7
    cmp     byte ptr [state_3594], 0
    jne     loc_D135
    jmp     near ptr loc_D36B
loc_D135:
    mov     byte ptr [state_3594], 0
    mov     byte ptr [state_3595], 0
    mov     byte ptr [state_3596], 0
    mov     word ptr [sequence_origin_x], 0D4h
    mov     word ptr [sequence_origin_y], 90h
    mov     byte ptr [state_2C3D], 0
    mov     byte ptr [state_2C42], 0
    mov     byte ptr [state_2C47], 0
    mov     word ptr [motion_track_x], offset track_B479
    mov     word ptr [motion_track_y], offset track_B487
    mov     word ptr [motion_frames], offset track_B490
    mov     bx, offset queued_motion
    mov     word ptr [bx], offset actor_06
    mov     word ptr [bx + 2], 211h
    mov     word ptr [bx + 4], offset track_B499
    mov     word ptr [bx + 6], offset track_B4AB
    mov     word ptr [bx + 8], offset track_B4BC
    add     bx, 0Ah
    mov     word ptr [bx], offset actor_02
    mov     word ptr [bx + 2], 201h
    mov     word ptr [bx + 4], offset track_B3EA
    mov     si, offset state_1A36
    mov     word ptr [state_0DFA], si
    jmp     near ptr resolve_motion
loc_D1A7:
    cmp     byte ptr [state_358C], 18h
    jne     loc_D202
    cmp     byte ptr [player_sprite], 2Fh
    jne     loc_D202
    cmp     word ptr [player_x], 28h
    jg      loc_D1E9
    mov     word ptr [player_track_x], offset track_B3E0
    mov     byte ptr [state_2C3D], 0
    mov     byte ptr [state_2C3E], 1
    mov     byte ptr [state_2C3F], 2
    mov     word ptr [player_track_frames], offset track_B3E5
    mov     byte ptr [state_2C47], 0
    mov     byte ptr [state_2C48], 1
    mov     byte ptr [state_2C49], 2
    jmp     near ptr loc_D2E8
loc_D1E9:
    mov     ax, word ptr [player_x]
    sub     ax, 25h
    shr     ax, 1
    shr     ax, 1
    cmp     ax, 0Ah
    jle     loc_D1FB
    mov     ax, 0Ah
loc_D1FB:
    sub     word ptr [player_x], ax
    jmp     near ptr loc_D2E8
loc_D202:
    cmp     word ptr [player_x], 28h
    jg      loc_D20C
    jmp     near ptr loc_D2E8
loc_D20C:
    cmp     word ptr [actor_05 + 16], 0
    je      loc_D216
    jmp     near ptr loc_D2E8
loc_D216:
    mov     word ptr [actor_02 + 16], offset track_B3E7
    mov     byte ptr [actor_02 + 18], 0
    mov     byte ptr [actor_02 + 19], 7
    mov     byte ptr [actor_02 + 20], 2
    mov     word ptr [actor_03 + 16], offset track_B3EC
    mov     byte ptr [actor_03 + 18], 0
    mov     byte ptr [actor_03 + 19], 1
    mov     byte ptr [actor_03 + 20], 2
    mov     word ptr [actor_03 + 21], offset track_B3FB
    mov     byte ptr [actor_03 + 23], 0
    mov     byte ptr [actor_03 + 24], 1
    mov     byte ptr [actor_03 + 25], 2
    mov     word ptr [actor_03 + 26], offset track_B40A
    mov     byte ptr [actor_03 + 28], 0
    mov     byte ptr [actor_03 + 29], 1
    mov     byte ptr [actor_03 + 30], 2
    mov     word ptr [actor_05 + 16], offset track_B429
    mov     byte ptr [actor_05 + 18], 0
    mov     byte ptr [actor_05 + 19], 9
    mov     byte ptr [actor_05 + 20], 1
    mov     word ptr [actor_05 + 21], offset track_B445
    mov     byte ptr [actor_05 + 23], 0
    mov     byte ptr [actor_05 + 24], 9
    mov     byte ptr [actor_05 + 25], 1
    mov     word ptr [actor_05 + 26], offset track_B460
    mov     byte ptr [actor_05 + 28], 0
    mov     byte ptr [actor_05 + 29], 9
    mov     byte ptr [actor_05 + 30], 1
    mov     word ptr [actor_04 + 16], offset track_B419
    mov     byte ptr [actor_04 + 18], 0
    mov     byte ptr [actor_04 + 19], 0Bh
    mov     byte ptr [actor_04 + 20], 2
    mov     word ptr [actor_04 + 21], offset track_B41F
    mov     byte ptr [actor_04 + 23], 0
    mov     byte ptr [actor_04 + 24], 0Bh
    mov     byte ptr [actor_04 + 25], 2
    mov     word ptr [actor_04 + 26], offset track_B424
    mov     byte ptr [actor_04 + 28], 0
    mov     byte ptr [actor_04 + 29], 0Bh
    mov     byte ptr [actor_04 + 30], 2
loc_D2E8:
    cmp     word ptr [player_x], 28h
    jle     loc_D36B
    cmp     byte ptr [actor_05], 1
    jne     loc_D36B
    cmp     byte ptr [state_358C], 9
    jne     loc_D30B
    cmp     byte ptr [player_sprite], 82h
    jl      loc_D30B
    cmp     byte ptr [player_sprite], 83h
    jle     loc_D36B
loc_D30B:
    mov     ax, word ptr [player_x]
    add     ax, word ptr [player_width]
    sub     ax, word ptr [actor_05 + 2]
    jle     loc_D36B
    sub     ax, word ptr [player_width]
    sub     ax, word ptr [actor_05 + 6]
    jge     loc_D36B
    cmp     byte ptr [player_sprite], 2Fh
    je      loc_D36B
    mov     byte ptr [state_3594], 0
    mov     byte ptr [state_3595], 0
    mov     byte ptr [state_3596], 0
    mov     word ptr [state_359A], 0
    mov     word ptr [state_0DFA], 0
    mov     word ptr [player_y], 82h
    mov     word ptr [player_track_x], offset track_B3DA
    mov     byte ptr [state_2C3D], 0
    mov     byte ptr [state_2C3E], 1
    mov     byte ptr [state_2C3F], 2
    mov     word ptr [player_track_y], 0
    mov     word ptr [player_track_frames], 0
loc_D36B:
    ret

room_58:
    cmp     byte ptr [actor_02], 3
    je      loc_D376
    jmp     near ptr loc_D40E
loc_D376:
    cmp     word ptr [player_y], 82h
    jle     loc_D381
    jmp     near ptr loc_D40E
loc_D381:
    cmp     byte ptr [state_3594], 0
    jne     loc_D38B
    jmp     near ptr loc_D40E
loc_D38B:
    mov     byte ptr [objects_58 + 1], 0
    mov     byte ptr [state_3594], 0
    mov     byte ptr [state_3595], 0
    mov     byte ptr [state_3596], 0
    mov     word ptr [state_359A], 0
    mov     word ptr [state_0DFA], 0
    mov     ax, word ptr [player_x]
    add     ax, 80h
    mov     word ptr [actor_02 + 2], ax
    mov     ax, word ptr [player_y]
    add     ax, 0FF96h
    mov     word ptr [actor_02 + 4], ax
    mov     word ptr [player_track_x], offset track_B4EE
    mov     byte ptr [state_2C3D], 0
    mov     byte ptr [state_2C3E], 1
    mov     byte ptr [state_2C3F], 1
    mov     word ptr [player_track_y], offset track_B4FA
    mov     byte ptr [state_2C42], 0
    mov     byte ptr [state_2C43], 1
    mov     byte ptr [state_2C44], 1
    mov     word ptr [player_track_frames], offset track_B503
    mov     byte ptr [state_2C47], 0
    mov     byte ptr [state_2C48], 1
    mov     byte ptr [state_2C49], 1
    mov     word ptr [actor_02 + 16], offset track_B4CD
    mov     word ptr [actor_02 + 21], offset track_B4D4
    mov     word ptr [actor_02 + 26], offset track_B4E1
loc_D40E:
    test    byte ptr [player_slot], 2
    je      loc_D41B
    mov     word ptr [actor_02 + 10], 0C8h
loc_D41B:
    ret

room_63:
    cmp     byte ptr [actor_02], 1
    je      loc_D426
    jmp     near ptr loc_D526
loc_D426:
    mov     word ptr [state_18F5], 0BEh
    mov     word ptr [state_18F9], 105h
    mov     word ptr [state_18FB], 9Eh
    cmp     word ptr [player_x], 50h
    jg      loc_D49C
    mov     ax, word ptr [player_y]
    add     ax, 0FF86h
    jge     loc_D449
    neg     ax
loc_D449:
    cmp     ax, 5
    jge     loc_D49C
    inc     word ptr [state_35CE]
    jge     loc_D457
    jmp     near ptr loc_D526
loc_D457:
    cmp     word ptr [state_35CE], 64h
    jle     loc_D464
    mov     word ptr [state_35CE], 64h
loc_D464:
    cmp     word ptr [actor_02 + 16], 0B526h
    jne     loc_D46F
    jmp     near ptr loc_D526
loc_D46F:
    mov     word ptr [actor_02 + 16], offset track_B526
    mov     byte ptr [actor_02 + 18], 0
    mov     byte ptr [actor_02 + 19], 1
    mov     byte ptr [actor_02 + 20], 4
    mov     word ptr [actor_03 + 16], offset track_B533
    mov     byte ptr [actor_03 + 18], 0
    mov     byte ptr [actor_03 + 19], 1
    mov     byte ptr [actor_03 + 20], 2
    jmp     near ptr loc_D526
loc_D49C:
    dec     word ptr [state_35CE]
    jle     loc_D4A5
    jmp     near ptr loc_D526
loc_D4A5:
    mov     word ptr [state_35CE], 0FFECh
    cmp     word ptr [actor_02 + 16], 0B526h
    jne     loc_D4DD
    mov     word ptr [actor_02 + 16], offset track_B531
    mov     byte ptr [actor_02 + 18], 0
    mov     byte ptr [actor_02 + 19], 1
    mov     byte ptr [actor_02 + 20], 4
    mov     word ptr [actor_03 + 16], offset track_B535
    mov     byte ptr [actor_03 + 18], 0
    mov     byte ptr [actor_03 + 19], 1
    mov     byte ptr [actor_03 + 20], 2
loc_D4DD:
    cmp     word ptr [actor_03 + 16], 0
    jne     loc_D526
    cmp     word ptr [player_x], 0E6h
    jge     loc_D50A
    cmp     byte ptr [actor_03 + 1], 0Ah
    jne     loc_D526
    mov     word ptr [actor_03 + 16], offset track_B520
    mov     byte ptr [actor_03 + 18], 0
    mov     byte ptr [actor_03 + 19], 1
    mov     byte ptr [actor_03 + 20], 2
    jmp     short loc_D526
loc_D50A:
    cmp     byte ptr [actor_03 + 1], 8
    jne     loc_D526
    mov     word ptr [actor_03 + 16], offset track_B523
    mov     byte ptr [actor_03 + 18], 0
    mov     byte ptr [actor_03 + 19], 1
    mov     byte ptr [actor_03 + 20], 2
loc_D526:
    cmp     byte ptr [actor_09], 1
    jne     loc_D578
    cmp     byte ptr [actor_09 + 1], 1Eh
    je      loc_D578
    cmp     byte ptr [actor_09 + 1], 24h
    je      loc_D578
    cmp     byte ptr [actor_09 + 18], 8
    jl      loc_D578
    mov     cx, 0Ah
loc_D545:
    mov     ax, 18h
    call    random_word
    add     ax, 4
    add     ax, word ptr [player_x]
    mov     word ptr [state_B53C], ax
    mov     ax, 2Fh
    call    random_word
    inc     ax
    add     ax, word ptr [player_y]
    mov     word ptr [state_B53E], ax
    mov     ax, 4
    call    random_word
    add     al, 25h
    mov     byte ptr [state_B53B], al
    mov     bx, 0B539h
    push    cx
    call    activate_object
    pop     cx
    loop    loc_D545
loc_D578:
    ret
    db 0
cs_D57A label byte
    dw 0
cs_D57C label byte
    dw 0
cs_D57E label byte
    dw 0AEF4h
cs_D580 label byte
    dw 0
cs_D582 label byte
    dw 0
cs_D584 label byte
    dw 0
cs_D586 label byte
    dw 0, 0AFFBh
