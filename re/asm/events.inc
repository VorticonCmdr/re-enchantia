; Events  /  CS:989Eh

loc_989E:
    cmp     byte ptr [state_358C], 0
    je      loc_98A8
    jmp     near ptr loc_88A0
loc_98A8:
    mov     byte ptr [object_3621 + 1], 0
    mov     word ptr [actor_11 + 16], 1A2Eh
    mov     byte ptr [actor_11 + 18], 0
    mov     byte ptr [actor_11 + 19], 3
    mov     byte ptr [actor_11 + 20], 1
    mov     ax, 1
    call    remove_inventory_item
    call    add_inventory_item
    mov     word ptr [player_track_x], offset track_99CB
    mov     word ptr [player_track_y], offset track_99E8
    mov     word ptr [player_track_frames], offset track_99FE
    add     word ptr [action_cursor], 5
    cmp     byte ptr [player_sprite], 0
    jne     loc_98EC
    jmp     near ptr begin_motion
loc_98EC:
    call    begin_motion
    mov     byte ptr [state_2C3D], 3
    mov     byte ptr [state_2C42], 3
    mov     byte ptr [state_2C47], 3
    stc
    ret
loc_9900:
    cmp     byte ptr [actor_04 + 1], 3
    je      loc_990A
    jmp     near ptr loc_88A0
loc_990A:
    mov     word ptr [actor_04 + 16], offset track_9A59
    mov     byte ptr [actor_04 + 19], 0Ah
    mov     word ptr [actor_04 + 26], offset track_9A64
    mov     byte ptr [actor_04 + 29], 0Ah
    mov     byte ptr [object_35E2 + 2], 0Ah
    add     word ptr [object_35E2 + 5], 1Bh
    mov     byte ptr [object_360F + 2], 2Ah
    mov     byte ptr [actor_09], 1
    mov     word ptr [sequence_origin_x], 0D2h
    mov     word ptr [sequence_origin_y], 9Dh
    mov     word ptr [motion_track_x], offset track_9A14
    mov     word ptr [motion_track_y], offset track_9A26
    add     word ptr [action_cursor], 5
    jmp     near ptr begin_motion
loc_9954:
    mov     byte ptr [object_35EB + 2], 10h
    add     word ptr [object_35EB + 3], 11h
    mov     word ptr [sequence_origin_x], 37h
    mov     word ptr [sequence_origin_y], 9Ch
    mov     word ptr [motion_track_x], offset track_9A2C
    mov     word ptr [motion_track_y], offset track_9A46
    mov     bx, offset queued_motion
    mov     word ptr [bx], offset actor_05
    mov     word ptr [bx + 2], 215h
    mov     word ptr [bx + 4], offset track_9A6C
    mov     word ptr [bx + 6], offset track_9A73
    add     word ptr [action_cursor], 5
    jmp     near ptr begin_motion
loc_9994:
    cmp     word ptr [current_room], 3
    je      loc_999E
    jmp     near ptr loc_88A0
loc_999E:
    mov     ax, 6
    call    remove_inventory_item
    mov     ax, 7
    call    remove_inventory_item
    mov     ax, word ptr [player_x]
    mov     word ptr [actor_02 + 2], ax
    mov     ax, word ptr [player_y]
    mov     word ptr [actor_02 + 4], ax
    mov     word ptr [actor_02 + 16], offset track_9A91
    mov     byte ptr [actor_02 + 18], 0
    mov     byte ptr [actor_02 + 19], 7
    mov     byte ptr [actor_02 + 20], 2
    mov     word ptr [actor_02 + 21], offset track_9A95
    mov     byte ptr [actor_02 + 23], 0
    mov     byte ptr [actor_02 + 24], 7
    mov     byte ptr [actor_02 + 25], 2
    mov     word ptr [actor_02 + 26], offset track_9A9B
    mov     byte ptr [actor_02 + 28], 0
    mov     byte ptr [actor_02 + 29], 7
    mov     byte ptr [actor_02 + 30], 2
    mov     word ptr [actor_19 + 16], offset track_9BC8
    mov     byte ptr [actor_19 + 18], 0
    mov     byte ptr [actor_19 + 19], 7
    mov     byte ptr [actor_19 + 20], 2
    mov     word ptr [actor_19 + 21], offset track_9BCC
    mov     byte ptr [actor_19 + 23], 0
    mov     byte ptr [actor_19 + 24], 7
    mov     byte ptr [actor_19 + 25], 2
    mov     word ptr [actor_19 + 26], offset track_9BCE
    mov     byte ptr [actor_19 + 28], 0
    mov     byte ptr [actor_19 + 29], 7
    mov     byte ptr [actor_19 + 30], 2
    mov     word ptr [player_track_x], offset track_9A78
    mov     word ptr [player_track_y], offset track_9A87
    add     word ptr [action_cursor], 5
    jmp     near ptr begin_motion
loc_9A48:
    cmp     byte ptr [actor_03], 0
    jne     loc_9A52
    jmp     near ptr loc_88A0
loc_9A52:
    mov     word ptr [actor_03 + 16], offset track_9B21
    mov     byte ptr [actor_03 + 18], 0
    mov     byte ptr [actor_03 + 19], 0Fh
    mov     word ptr [actor_03 + 21], offset track_9B26
    mov     byte ptr [actor_03 + 23], 0
    mov     byte ptr [actor_03 + 24], 0Fh
    mov     word ptr [actor_03 + 26], offset track_9B2B
    mov     byte ptr [actor_03 + 28], 0
    mov     byte ptr [actor_03 + 29], 0Fh
    mov     ax, word ptr [actor_03 + 2]
    add     ax, 0FFF0h
    mov     word ptr [sequence_origin_x], ax
    mov     ax, word ptr [actor_03 + 4]
    add     ax, 18h
    mov     word ptr [sequence_origin_y], ax
    mov     word ptr [motion_track_x], offset track_9AA1
    mov     word ptr [motion_track_y], offset track_9AB2
    add     word ptr [action_cursor], 5
    jmp     near ptr begin_motion
loc_9AA8:
    mov     ax, 11h
    call    remove_inventory_item
    mov     byte ptr [actor_12], 1
    mov     word ptr [actor_12 + 16], offset track_9B35
    mov     byte ptr [actor_12 + 18], 0
    mov     byte ptr [actor_12 + 19], 1
    mov     byte ptr [actor_12 + 20], 2
    mov     word ptr [actor_12 + 21], offset track_9B50
    mov     byte ptr [actor_12 + 23], 0
    mov     byte ptr [actor_12 + 24], 1
    mov     byte ptr [actor_12 + 25], 1
    mov     word ptr [actor_09 + 16], 1A2Eh
    mov     byte ptr [actor_09 + 18], 0
    mov     byte ptr [actor_09 + 19], 3Ah
    mov     byte ptr [actor_09 + 20], 1
    mov     word ptr [actor_10 + 16], 1A2Eh
    mov     byte ptr [actor_10 + 18], 0
    mov     byte ptr [actor_10 + 19], 32h
    mov     byte ptr [actor_10 + 20], 1
    mov     byte ptr [actor_13], 0
    mov     word ptr [actor_07 + 21], offset track_9B85
    mov     byte ptr [actor_07 + 23], 0
    mov     byte ptr [actor_07 + 24], 32h
    mov     byte ptr [actor_07 + 25], 1
    mov     word ptr [actor_07 + 26], offset track_9B8F
    mov     byte ptr [actor_07 + 28], 0
    mov     byte ptr [actor_07 + 29], 32h
    mov     byte ptr [actor_07 + 30], 1
    mov     word ptr [actor_08 + 21], offset track_9B85
    mov     byte ptr [actor_08 + 23], 8
    mov     byte ptr [actor_08 + 24], 40h
    mov     byte ptr [actor_08 + 25], 1
    mov     word ptr [actor_08 + 26], offset track_9B8F
    mov     byte ptr [actor_08 + 28], 8
    mov     byte ptr [actor_08 + 29], 40h
    mov     byte ptr [actor_08 + 30], 1
    mov     ax, word ptr [actor_07 + 2]
    add     ax, 0Ch
    mov     word ptr [sequence_origin_x], ax
    mov     ax, word ptr [actor_07 + 4]
    add     ax, 34h
    mov     word ptr [sequence_origin_y], ax
    mov     word ptr [motion_track_x], offset track_9ABC
    mov     word ptr [motion_track_y], offset track_9AD6
    add     word ptr [action_cursor], 5
    jmp     near ptr begin_motion
loc_9B86:
    mov     ax, 12h
    call    remove_inventory_item
    mov     word ptr [state_358D], 0A0h
    mov     word ptr [actor_12 + 14], 40Bh
    mov     ax, word ptr [actor_16 + 2]
    add     ax, 26h
    mov     word ptr [sequence_origin_x], ax
    mov     ax, word ptr [actor_16 + 4]
    add     ax, 28h
    mov     word ptr [sequence_origin_y], ax
    mov     word ptr [motion_track_x], offset track_99C8
    add     word ptr [action_cursor], 5
    jmp     near ptr begin_motion
loc_9BB8:
    mov     ax, 17h
    call    remove_inventory_item
    mov     ax, 1
    call    remove_inventory_item
    mov     word ptr [actor_18 + 10], 64h
    mov     word ptr [actor_18 + 16], offset track_9B99
    mov     byte ptr [actor_18 + 18], 0
    mov     byte ptr [actor_18 + 20], 2
    mov     word ptr [actor_18 + 26], offset track_9BA0
    mov     byte ptr [actor_18 + 28], 0
    mov     byte ptr [actor_18 + 30], 2
    mov     byte ptr [actor_14], 3
    mov     word ptr [actor_14 + 10], 64h
    mov     word ptr [actor_14 + 16], offset track_9BA7
    mov     byte ptr [actor_14 + 18], 0
    mov     byte ptr [actor_14 + 20], 2
    mov     word ptr [actor_14 + 21], offset track_9BB2
    mov     byte ptr [actor_14 + 23], 0
    mov     byte ptr [actor_14 + 25], 2
    mov     word ptr [actor_14 + 26], offset track_9BBD
    mov     byte ptr [actor_14 + 28], 0
    mov     byte ptr [actor_14 + 30], 2
    mov     ax, word ptr [actor_18 + 2]
    add     ax, 44h
    mov     word ptr [sequence_origin_x], ax
    add     ax, 0FFF9h
    mov     word ptr [actor_14 + 2], ax
    mov     ax, word ptr [actor_18 + 4]
    add     ax, 1Eh
    mov     word ptr [sequence_origin_y], ax
    add     ax, 0FFEAh
    mov     word ptr [actor_14 + 4], ax
    mov     word ptr [motion_track_x], offset track_9AEB
    mov     word ptr [motion_track_y], offset track_9B03
    mov     word ptr [motion_frames], offset track_9B12
    call    begin_motion
    mov     ax, word ptr [state_359A]
    add     al, 0Eh
    mov     byte ptr [actor_18 + 19], al
    mov     byte ptr [actor_18 + 29], al
    mov     byte ptr [actor_14 + 19], al
    mov     byte ptr [actor_14 + 24], al
    mov     byte ptr [actor_14 + 29], al
    add     word ptr [action_cursor], 5
    stc
    ret
loc_9C73:
    mov     ax, 3Fh
    call    remove_inventory_item
    mov     byte ptr [object_3AE1 + 1], 1
    mov     word ptr [actor_10 + 16], 1A2Ch
    mov     byte ptr [actor_10 + 18], 0
    mov     byte ptr [actor_10 + 20], 1
    mov     ax, word ptr [actor_08 + 2]
    mov     word ptr [sequence_origin_x], ax
    mov     ax, word ptr [actor_08 + 4]
    add     ax, 0Fh
    mov     word ptr [sequence_origin_y], ax
    mov     word ptr [motion_track_x], offset track_9BD6
    mov     word ptr [motion_track_y], offset track_9C0C
    mov     word ptr [motion_frames], offset track_9C2F
    call    begin_motion
    add     al, 24h
    mov     byte ptr [actor_10 + 19], al
    add     word ptr [action_cursor], 5
    stc
    ret
loc_9CBE:
    cmp     word ptr [current_room], 6
    je      loc_9CC8
    jmp     near ptr loc_88A0
loc_9CC8:
    mov     ax, 35h
    call    remove_inventory_item
    mov     ax, 334h
    sub     ax, word ptr [scroll_x]
    mov     word ptr [sequence_origin_x], ax
    mov     word ptr [sequence_origin_y], 0A0h
    mov     word ptr [motion_track_x], offset track_9C4B
    mov     word ptr [motion_track_y], offset track_9C8D
    mov     word ptr [motion_frames], offset track_9CC2
    mov     word ptr [actor_07 + 16], offset track_9CF7
    mov     byte ptr [actor_07 + 18], 0
    mov     byte ptr [actor_07 + 20], 2
    mov     word ptr [actor_07 + 21], offset track_9D02
    mov     byte ptr [actor_07 + 23], 0
    mov     byte ptr [actor_07 + 25], 2
    mov     word ptr [actor_07 + 26], offset track_9D2B
    mov     byte ptr [actor_07 + 28], 0
    mov     byte ptr [actor_07 + 30], 2
    mov     word ptr [actor_10 + 16], 1A2Ch
    mov     byte ptr [actor_10 + 18], 0
    mov     byte ptr [actor_10 + 20], 1
    mov     word ptr [actor_10 + 21], offset track_9D54
    mov     byte ptr [actor_10 + 23], 0
    mov     byte ptr [actor_10 + 25], 1
    mov     word ptr [actor_10 + 26], offset track_9D67
    mov     byte ptr [actor_10 + 28], 0
    mov     byte ptr [actor_10 + 30], 1
    mov     word ptr [actor_08 + 16], 1A2Ch
    mov     byte ptr [actor_08 + 18], 0
    mov     byte ptr [actor_08 + 20], 1
    mov     word ptr [actor_08 + 21], offset track_9D83
    mov     byte ptr [actor_08 + 23], 0
    mov     byte ptr [actor_08 + 25], 1
    mov     word ptr [actor_08 + 26], offset track_9D7B
    mov     byte ptr [actor_08 + 28], 0
    mov     byte ptr [actor_08 + 30], 1
    mov     word ptr [actor_09 + 16], 1A2Ch
    mov     byte ptr [actor_09 + 18], 0
    mov     byte ptr [actor_09 + 20], 1
    mov     word ptr [actor_09 + 21], offset track_9D8A
    mov     byte ptr [actor_09 + 23], 0
    mov     byte ptr [actor_09 + 25], 1
    mov     word ptr [actor_09 + 26], offset track_9D7B
    mov     byte ptr [actor_09 + 28], 0
    mov     byte ptr [actor_09 + 30], 1
    call    begin_motion
    add     al, 8
    mov     byte ptr [actor_07 + 19], al
    mov     byte ptr [actor_07 + 24], al
    mov     byte ptr [actor_07 + 29], al
    add     al, 20h
    mov     byte ptr [actor_10 + 19], al
    mov     byte ptr [actor_10 + 24], al
    mov     byte ptr [actor_10 + 29], al
    add     al, 0Ah
    mov     byte ptr [actor_08 + 19], al
    mov     byte ptr [actor_08 + 24], al
    mov     byte ptr [actor_08 + 29], al
    mov     byte ptr [actor_09 + 19], al
    mov     byte ptr [actor_09 + 24], al
    mov     byte ptr [actor_09 + 29], al
    add     word ptr [action_cursor], 5
    stc
    ret
loc_9DE4:
    cmp     byte ptr [actor_02 + 1], 6
    je      loc_9DEE
    jmp     near ptr loc_88A0
loc_9DEE:
    mov     word ptr [actor_02 + 16], offset track_9DC0
    mov     ax, word ptr [actor_03 + 2]
    add     ax, 0FFF1h
    mov     word ptr [sequence_origin_x], ax
    mov     ax, word ptr [actor_03 + 4]
    add     ax, 21h
    mov     word ptr [sequence_origin_y], ax
    mov     word ptr [motion_track_x], offset track_9D91
    mov     word ptr [motion_track_y], offset track_9DB2
    call    begin_motion
    add     al, 0Ch
    mov     byte ptr [actor_02 + 19], al
    add     word ptr [action_cursor], 5
    stc
    ret
loc_9E21:
    cmp     word ptr [current_room], 9
    je      loc_9E2B
    jmp     near ptr loc_88A0
loc_9E2B:
    cmp     byte ptr [actor_02], 0
    je      loc_9E35
    jmp     near ptr loc_88A0
loc_9E35:
    mov     ax, 2Fh
    call    remove_inventory_item
    mov     byte ptr [state_3593], 1
    mov     word ptr [motion_track_x], offset track_9DCE
    mov     word ptr [motion_track_y], offset track_9DE5
    mov     word ptr [sequence_origin_x], 76h
    mov     word ptr [sequence_origin_y], 0A7h
    mov     word ptr [actor_03 + 16], offset track_9DF6
    mov     byte ptr [actor_03 + 18], 0
    mov     byte ptr [actor_03 + 20], 1
    mov     word ptr [actor_03 + 21], offset track_9E18
    mov     byte ptr [actor_03 + 23], 0
    mov     byte ptr [actor_03 + 25], 1
    mov     word ptr [actor_03 + 26], offset track_9E2B
    mov     byte ptr [actor_03 + 28], 0
    mov     byte ptr [actor_03 + 30], 1
    mov     word ptr [actor_04 + 16], 1A2Ch
    mov     byte ptr [actor_04 + 18], 0
    mov     byte ptr [actor_04 + 20], 2
    mov     word ptr [actor_05 + 16], 1A2Ch
    mov     byte ptr [actor_05 + 18], 0
    mov     byte ptr [actor_05 + 20], 2
    mov     word ptr [actor_06 + 16], 1A2Ch
    mov     byte ptr [actor_06 + 18], 0
    mov     byte ptr [actor_06 + 20], 2
    call    begin_motion
    add     al, 8
    mov     byte ptr [actor_03 + 19], al
    mov     byte ptr [actor_03 + 24], al
    mov     byte ptr [actor_03 + 29], al
    mov     bx, 9E3Eh
    add     al, 11h
    mov     si, offset track_9E6A
    mov     di, offset actor_03
    mov     cx, 7
    call    position_object
    add     al, 20h
    mov     byte ptr [actor_04 + 19], al
    mov     si, offset track_9EA2
    mov     di, offset actor_04
    mov     cx, 8
    call    position_object
    add     al, 0Ch
    mov     byte ptr [actor_05 + 19], al
    mov     si, offset track_9EA2
    mov     di, offset actor_05
    mov     cx, 8
    call    position_object
    add     al, 0Ch
    mov     byte ptr [actor_06 + 19], al
    mov     si, offset track_9EA2
    mov     di, offset actor_06
    mov     cx, 8
    call    position_object
    add     word ptr [action_cursor], 5
    stc
    ret

; Resolve relative positions at DS:SI against DI and activate the objects selected by
; BX. Save AX and DX.
position_object:
    push    ax
    mov     dl, al
loc_9F14:
    lodsw
    add     ax, word ptr [di + 2]
    mov     word ptr [bx + 3], ax
    lodsw
    add     ax, word ptr [di + 4]
    mov     word ptr [bx + 5], ax
    push    di
    mov     di, word ptr [bx + 7]
    lodsw
    mov     word ptr [di + 0Ah], ax
    lodsw
    mov     word ptr [di + 0Eh], ax
    call    activate_object
    mov     byte ptr [di + 13h], dl
    pop     di
    loop    loc_9F14
    pop     ax
    ret
loc_9F39:
    mov     ax, bx
    call    remove_inventory_item
    dec     byte ptr [state_35CB]
    jge     loc_9F47
    jmp     near ptr loc_A047
loc_9F47:
    mov     al, 9
    mul     byte ptr [state_35CB]
    mov     bx, 3D8Eh
    add     bx, ax
    mov     byte ptr [bx + 1], 0
    mov     al, 21h
    mul     byte ptr [state_35CB]
    mov     bx, offset actor_03
    add     bx, ax
    mov     byte ptr [bx], 0
    cmp     byte ptr [state_35CB], 0
    jle     loc_9F6E
    jmp     near ptr loc_A047
loc_9F6E:
    cmp     byte ptr [state_35CC], 0
    jle     loc_9F78
    jmp     near ptr loc_A047
loc_9F78:
    cmp     byte ptr [state_35CD], 0
    jle     loc_9F82
    jmp     near ptr loc_A047
loc_9F82:
    jmp     near ptr loc_A00A
loc_9F85:
    mov     ax, bx
    call    remove_inventory_item
    dec     byte ptr [state_35CC]
    jge     loc_9F93
    jmp     near ptr loc_A047
loc_9F93:
    mov     al, 9
    mul     byte ptr [state_35CC]
    mov     bx, 3DB2h
    add     bx, ax
    mov     byte ptr [bx + 1], 0
    mov     al, 21h
    mul     byte ptr [state_35CC]
    mov     bx, offset actor_07
    add     bx, ax
    mov     byte ptr [bx], 0
    cmp     byte ptr [state_35CB], 0
    jle     loc_9FBA
    jmp     near ptr loc_A047
loc_9FBA:
    cmp     byte ptr [state_35CC], 0
    jle     loc_9FC4
    jmp     near ptr loc_A047
loc_9FC4:
    cmp     byte ptr [state_35CD], 0
    jg      loc_A047
    jmp     short loc_A00A
loc_9FCD:
    mov     ax, bx
    call    remove_inventory_item
    dec     byte ptr [state_35CD]
    jl      loc_A047
    mov     al, 9
    mul     byte ptr [state_35CD]
    mov     bx, 3DD6h
    add     bx, ax
    mov     byte ptr [bx + 1], 0
    mov     al, 21h
    mul     byte ptr [state_35CD]
    mov     bx, offset actor_11
    add     bx, ax
    mov     byte ptr [bx], 0
    cmp     byte ptr [state_35CB], 0
    jg      loc_A047
    cmp     byte ptr [state_35CC], 0
    jg      loc_A047
    cmp     byte ptr [state_35CD], 0
    jg      loc_A047
loc_A00A:
    mov     ax, 37h
    call    add_inventory_item
    mov     ax, word ptr [actor_02 + 2]
    add     ax, 0FFF6h
    mov     word ptr [sequence_origin_x], ax
    mov     ax, word ptr [actor_02 + 4]
    add     ax, 22h
    mov     word ptr [sequence_origin_y], ax
    mov     word ptr [motion_track_x], offset track_9EFD
    mov     word ptr [motion_track_y], offset track_9F0A
    mov     bx, offset queued_motion
    mov     word ptr [bx], offset actor_02
    mov     word ptr [bx + 2], 203h
    mov     word ptr [bx + 4], offset track_9F10
    add     word ptr [action_cursor], 5
    jmp     near ptr begin_motion
loc_A047:
    mov     ax, word ptr [actor_02 + 2]
    add     ax, 0FFF6h
    mov     word ptr [sequence_origin_x], ax
    mov     ax, word ptr [actor_02 + 4]
    add     ax, 22h
    mov     word ptr [sequence_origin_y], ax
    mov     word ptr [motion_track_x], offset track_9EE2
    mov     word ptr [motion_track_y], offset track_9EEF
    mov     bx, offset queued_motion
    mov     word ptr [bx], offset actor_02
    mov     word ptr [bx + 2], 203h
    mov     word ptr [bx + 4], offset track_9EF5
    add     word ptr [action_cursor], 5
    jmp     near ptr begin_motion
loc_A07E:
    mov     ax, 38h
    call    remove_inventory_item
    mov     byte ptr [state_3593], 0
    mov     word ptr [player_track_x], offset track_9F1D
    mov     word ptr [player_track_y], offset track_9F25
    mov     word ptr [player_track_frames], offset track_9F42
    mov     byte ptr [objects_11 + 2], 6
    mov     ax, 7Ch
    mov     word ptr [objects_11 + 3], ax
    mov     word ptr [actor_02 + 2], ax
    mov     ax, 79h
    mov     word ptr [objects_11 + 5], ax
    mov     word ptr [actor_02 + 4], ax
    mov     ax, 0Ah
    mov     word ptr [actor_02 + 10], ax
    mov     si, word ptr [objects_11 + 7]
    mov     word ptr [si], ax
    mov     word ptr [actor_02 + 16], offset track_9F5F
    mov     byte ptr [actor_02 + 18], 0
    mov     byte ptr [actor_02 + 19], 3Ah
    mov     byte ptr [actor_02 + 20], 1
    add     word ptr [action_cursor], 5
    jmp     near ptr begin_motion
loc_A0DB:
    cmp     byte ptr [actor_02 + 1], 6
    je      loc_A0E5
    jmp     near ptr loc_88A0
loc_A0E5:
    mov     ax, word ptr [player_x]
    sub     ax, word ptr [actor_02 + 2]
    jge     loc_A0F0
    neg     ax
loc_A0F0:
    cmp     ax, 3Ch
    jle     loc_A0F8
    jmp     near ptr loc_88A0
loc_A0F8:
    mov     ax, word ptr [player_y]
    add     ax, word ptr [player_height]
    sub     ax, word ptr [actor_02 + 4]
    sub     ax, word ptr [actor_02 + 8]
    jge     loc_A10B
    neg     ax
loc_A10B:
    cmp     ax, 5
    jle     loc_A113
    jmp     near ptr loc_88A0
loc_A113:
    mov     ax, 3Dh
    call    remove_inventory_item
    or      byte ptr [state_52BF], 2
    mov     ax, word ptr [actor_02 + 2]
    add     ax, 0FFFFh
    mov     word ptr [sequence_origin_x], ax
    add     ax, 6
    mov     word ptr [actor_04 + 2], ax
    mov     ax, word ptr [actor_02 + 4]
    add     ax, 27h
    mov     word ptr [sequence_origin_y], ax
    add     ax, 0FFDDh
    mov     word ptr [actor_04 + 4], ax
    mov     word ptr [actor_04 + 16], offset track_9FA1
    mov     byte ptr [actor_04 + 18], 0
    mov     byte ptr [actor_04 + 20], 1
    mov     word ptr [actor_04 + 21], offset track_9FA8
    mov     byte ptr [actor_04 + 23], 0
    mov     byte ptr [actor_04 + 25], 1
    mov     word ptr [actor_04 + 26], offset track_9FBC
    mov     byte ptr [actor_04 + 28], 0
    mov     byte ptr [actor_04 + 30], 1
    mov     word ptr [actor_02 + 10], 0B4h
    mov     word ptr [actor_02 + 16], offset track_9FD0
    mov     byte ptr [actor_02 + 18], 0
    mov     byte ptr [actor_02 + 20], 1
    mov     word ptr [actor_02 + 21], offset track_9FD2
    mov     byte ptr [actor_02 + 23], 0
    mov     byte ptr [actor_02 + 25], 1
    mov     word ptr [actor_02 + 26], offset track_9FD4
    mov     byte ptr [actor_02 + 28], 0
    mov     byte ptr [actor_02 + 30], 1
    mov     word ptr [motion_track_x], offset track_9F64
    mov     word ptr [motion_track_y], offset track_9F7D
    mov     word ptr [motion_frames], offset track_9F8F
    call    begin_motion
    add     al, 8
    mov     byte ptr [actor_04 + 19], al
    mov     byte ptr [actor_04 + 24], al
    mov     byte ptr [actor_04 + 29], al
    add     al, 12h
    mov     byte ptr [actor_02 + 19], al
    mov     byte ptr [actor_02 + 24], al
    mov     byte ptr [actor_02 + 29], al
    add     word ptr [action_cursor], 5
    stc
    ret
loc_A1D4:
    cmp     byte ptr [state_358C], 0Eh
    je      loc_A1E5
    cmp     byte ptr [state_3594], 0
    jne     loc_A1E5
    jmp     near ptr loc_88A0
loc_A1E5:
    mov     ax, 25h
    call    remove_inventory_item
    mov     ax, 40h
    call    remove_inventory_item
    mov     ax, 47h
    call    add_inventory_item
    jmp     near ptr loc_A2B4
loc_A1FA:
    cmp     byte ptr [state_358C], 0Eh
    je      loc_A20B
    cmp     byte ptr [state_3594], 0
    jne     loc_A20B
    jmp     near ptr loc_88A0
loc_A20B:
    mov     ax, 25h
    call    remove_inventory_item
    mov     ax, 31h
    call    remove_inventory_item
    mov     ax, 48h
    call    add_inventory_item
    jmp     near ptr loc_A2B4
loc_A220:
    cmp     byte ptr [state_358C], 0Eh
    je      loc_A231
    cmp     byte ptr [state_3594], 0
    jne     loc_A231
    jmp     near ptr loc_88A0
loc_A231:
    mov     ax, 40h
    call    remove_inventory_item
    mov     ax, 31h
    call    remove_inventory_item
    mov     ax, 49h
    call    add_inventory_item
    jmp     short loc_A2B4
loc_A245:
    cmp     byte ptr [state_358C], 0Eh
    je      loc_A256
    cmp     byte ptr [state_3594], 0
    jne     loc_A256
    jmp     near ptr loc_88A0
loc_A256:
    mov     ax, 31h
    call    remove_inventory_item
    mov     ax, 47h
    call    remove_inventory_item
    mov     ax, 4Ah
    call    add_inventory_item
    jmp     short loc_A2B4
loc_A26A:
    cmp     byte ptr [state_358C], 0Eh
    je      loc_A27B
    cmp     byte ptr [state_3594], 0
    jne     loc_A27B
    jmp     near ptr loc_88A0
loc_A27B:
    mov     ax, 40h
    call    remove_inventory_item
    mov     ax, 48h
    call    remove_inventory_item
    mov     ax, 4Ah
    call    add_inventory_item
    jmp     short loc_A2B4
loc_A28F:
    cmp     byte ptr [state_358C], 0Eh
    je      loc_A2A0
    cmp     byte ptr [state_3594], 0
    jne     loc_A2A0
    jmp     near ptr loc_88A0
loc_A2A0:
    mov     ax, 25h
    call    remove_inventory_item
    mov     ax, 49h
    call    remove_inventory_item
    mov     ax, 4Ah
    call    add_inventory_item
    jmp     short $+2
loc_A2B4:
    add     word ptr [action_cursor], 5
    cmp     byte ptr [state_358C], 0FFh
    jne     loc_A2CF
    mov     word ptr [player_track_x], offset track_9FD6
    mov     word ptr [player_track_y], offset track_9FE3
    jmp     near ptr begin_motion
loc_A2CF:
    mov     word ptr [player_track_x], offset track_9FED
    jmp     near ptr begin_motion
loc_A2D8:
    cmp     byte ptr [state_358C], 0Eh
    je      loc_A2E2
    jmp     near ptr loc_88A0
loc_A2E2:
    mov     ax, 4Ah
    call    remove_inventory_item
    mov     ax, 1
    call    remove_inventory_item
    mov     ax, 1Bh
    call    remove_inventory_item
    mov     ax, 22h
    call    remove_inventory_item
    mov     ax, 27h
    call    remove_inventory_item
    mov     ax, 29h
    call    remove_inventory_item
    mov     ax, 2Bh
    call    remove_inventory_item
    mov     ax, 2Eh
    call    remove_inventory_item
    mov     ax, 1Ch
    call    remove_inventory_item
    mov     ax, 1Eh
    call    remove_inventory_item
    mov     ax, 20h
    call    remove_inventory_item
    mov     ax, 23h
    call    remove_inventory_item
    mov     ax, 28h
    call    remove_inventory_item
    mov     ax, 2Dh
    call    remove_inventory_item
    mov     ax, 1Dh
    call    remove_inventory_item
    mov     ax, 1Fh
    call    remove_inventory_item
    mov     ax, 21h
    call    remove_inventory_item
    mov     ax, 26h
    call    remove_inventory_item
    mov     ax, 2Ah
    call    remove_inventory_item
    mov     ax, 2Ch
    call    remove_inventory_item
    mov     word ptr [player_track_x], offset track_9FF8
    mov     word ptr [player_track_frames], offset track_A00A
    mov     word ptr [actor_02 + 26], offset track_A016
    mov     byte ptr [actor_02 + 28], 0
    mov     byte ptr [actor_02 + 29], 15h
    mov     byte ptr [actor_02 + 30], 2
    add     word ptr [action_cursor], 5
    jmp     near ptr begin_motion
loc_A383:
    cmp     byte ptr [state_3594], 0
    jne     loc_A38D
    jmp     near ptr loc_88A0
loc_A38D:
    mov     ax, 39h
    call    remove_inventory_item
    jae     loc_A398
    jmp     near ptr loc_88A0
loc_A398:
    mov     ax, 37h
    call    remove_inventory_item
    mov     ax, 46h
    call    add_inventory_item
    mov     word ptr [player_track_x], offset track_9FD6
    mov     word ptr [player_track_y], offset track_9FE3
    add     word ptr [action_cursor], 5
    jmp     near ptr begin_motion
loc_A3B8:
    cmp     word ptr [current_room], 0Dh
    je      loc_A3C2
    jmp     near ptr loc_88A0
loc_A3C2:
    mov     ax, word ptr [actor_03 + 2]
    add     ax, 13h
    mov     word ptr [sequence_origin_x], ax
    mov     ax, word ptr [actor_03 + 4]
    add     ax, 2Ah
    mov     word ptr [sequence_origin_y], ax
    mov     word ptr [motion_track_x], offset track_A018
    mov     word ptr [motion_track_y], offset track_A02A
    call    begin_motion
    mov     byte ptr [state_3596], 1
    cmp     byte ptr [actor_04], 0
    je      loc_A404
    mov     ax, 3Fh
    call    add_inventory_item
    mov     byte ptr [object_3ED8 + 1], 0
    mov     byte ptr [actor_04], 0
    add     word ptr [action_cursor], 5
loc_A404:
    stc
    ret
loc_A406:
    cmp     word ptr [actor_05 + 4], 4Ch
    je      loc_A410
    jmp     near ptr loc_88A0
loc_A410:
    mov     ax, 1C5h
    sub     ax, word ptr [scroll_x]
    mov     word ptr [sequence_origin_x], ax
    mov     word ptr [sequence_origin_y], 71h
    mov     word ptr [motion_track_x], offset track_A035
    mov     word ptr [motion_track_y], offset track_A04D
    mov     bx, offset queued_motion
    mov     word ptr [bx], offset actor_05
    mov     word ptr [bx + 2], 205h
    mov     word ptr [bx + 4], offset track_A0D2
    mov     word ptr [bx + 6], offset track_A0DC
    mov     word ptr [bx + 8], offset track_A0ED
    add     bx, 0Ah
    mov     word ptr [bx], offset actor_21
    mov     word ptr [bx + 2], 229h
    mov     word ptr [bx + 4], offset track_A196
    mov     word ptr [bx + 6], offset track_A19A
    mov     word ptr [bx + 8], offset track_A19E
    add     word ptr [action_cursor], 5
    jmp     near ptr begin_motion
loc_A46A:
    mov     ax, word ptr [actor_02 + 2]
    sub     ax, word ptr [player_x]
    cmp     ax, 28h
    jle     loc_A479
    jmp     near ptr loc_88A0
loc_A479:
    mov     ax, 56h
    call    remove_inventory_item
    mov     ax, 3CEh
    sub     ax, word ptr [scroll_x]
    mov     word ptr [sequence_origin_x], ax
    mov     word ptr [sequence_origin_y], 7Ah
    mov     word ptr [motion_track_x], offset track_A061
    mov     word ptr [motion_track_y], offset track_A072
    add     word ptr [action_cursor], 5
    jmp     near ptr begin_motion
loc_A4A3:
    xor     byte ptr [state_35C9], 8
    mov     si, offset actor_09
    jmp     short loc_A4CB
loc_A4AD:
    xor     byte ptr [state_35C9], 10h
    mov     si, offset actor_10
    jmp     short loc_A4CB
loc_A4B7:
    xor     byte ptr [state_35C9], 20h
    mov     si, offset actor_11
    jmp     short loc_A4CB
loc_A4C1:
    xor     byte ptr [state_35C9], 40h
    mov     si, offset actor_12
    jmp     short $+2
loc_A4CB:
    mov     ax, word ptr [si + 2]
    add     ax, 4
    mov     word ptr [sequence_origin_x], ax
    mov     ax, word ptr [si + 4]
    add     ax, 13h
    mov     word ptr [sequence_origin_y], ax
    mov     word ptr [motion_track_x], offset track_A082
    mov     word ptr [motion_track_y], offset track_A08C
    mov     bx, offset queued_motion
    mov     word ptr [bx], si
    mov     word ptr [bx + 2], 107h
    cmp     byte ptr [si + 1], 14h
    jne     loc_A500
    mov     word ptr [bx + 4], offset track_A105
    jmp     short loc_A505
loc_A500:
    mov     word ptr [bx + 4], offset track_A107
loc_A505:
    mov     al, byte ptr [state_35C9]
    shr     al, 1
    shr     al, 1
    shr     al, 1
    and     al, 0Fh
    cmp     al, 0Bh
    je      loc_A517
    jmp     near ptr begin_motion
loc_A517:
    add     bx, 0Ah
    mov     word ptr [bx], offset actor_08
    mov     word ptr [bx + 2], 20Bh
    mov     word ptr [bx + 4], offset track_A12C
    jmp     near ptr begin_motion
loc_A52B:
    mov     ax, word ptr [actor_15 + 2]
    sub     ax, word ptr [player_x]
    jge     loc_A536
    neg     ax
loc_A536:
    cmp     ax, 1Eh
    jbe     loc_A53E
    jmp     near ptr loc_88A0
loc_A53E:
    mov     ax, 57h
    call    remove_inventory_item
    mov     ax, word ptr [actor_15 + 2]
    add     ax, 2
    mov     word ptr [sequence_origin_x], ax
    mov     word ptr [sequence_origin_y], 72h
    mov     word ptr [motion_track_x], offset track_A09A
    mov     word ptr [motion_track_y], offset track_A09F
    mov     ax, 54Ah
    sub     ax, word ptr [scroll_x]
    mov     word ptr [actor_04 + 2], ax
    mov     word ptr [actor_04 + 4], 5Ch
    mov     word ptr [actor_04 + 10], 64h
    mov     byte ptr [actor_04], 3
    mov     word ptr [actor_04 + 16], 1A2Ch
    mov     byte ptr [actor_04 + 18], 0
    mov     byte ptr [actor_04 + 20], 1
    call    begin_motion
    add     al, 4
    mov     byte ptr [actor_04 + 19], al
    add     word ptr [action_cursor], 5
    stc
    ret
loc_A599:
    mov     ax, word ptr [player_x]
    add     ax, word ptr [scroll_x]
    sub     ax, 551h
    jg      loc_A5A7
    neg     ax
loc_A5A7:
    cmp     ax, 1Eh
    jle     loc_A5AF
    jmp     near ptr loc_88A0
loc_A5AF:
    mov     ax, 5Eh
    call    remove_inventory_item
    mov     ax, 558h
    sub     ax, word ptr [scroll_x]
    mov     word ptr [sequence_origin_x], ax
    mov     word ptr [sequence_origin_y], 71h
    mov     word ptr [motion_track_x], offset track_A0A4
    mov     word ptr [motion_track_y], offset track_A0AF
    mov     ax, 56Ch
    sub     ax, word ptr [scroll_x]
    mov     word ptr [actor_15 + 2], ax
    mov     word ptr [actor_15 + 4], 57h
    mov     byte ptr [actor_15], 3
    mov     word ptr [actor_15 + 16], offset track_A136
    mov     byte ptr [actor_15 + 18], 0
    mov     byte ptr [actor_15 + 20], 1
    mov     word ptr [actor_15 + 21], offset track_A146
    mov     byte ptr [actor_15 + 23], 0
    mov     byte ptr [actor_15 + 25], 1
    mov     word ptr [actor_15 + 26], offset track_A152
    mov     byte ptr [actor_15 + 28], 0
    mov     byte ptr [actor_15 + 30], 1
    mov     word ptr [actor_06 + 21], offset track_A163
    mov     byte ptr [actor_06 + 23], 0
    mov     byte ptr [actor_06 + 25], 1
    mov     word ptr [actor_06 + 26], offset track_A169
    mov     byte ptr [actor_06 + 28], 0
    mov     byte ptr [actor_06 + 30], 1
    mov     word ptr [actor_23 + 16], offset track_A1AE
    mov     byte ptr [actor_23 + 18], 0
    mov     byte ptr [actor_23 + 20], 2
    mov     word ptr [actor_23 + 21], offset track_A1B6
    mov     byte ptr [actor_23 + 23], 0
    mov     byte ptr [actor_23 + 25], 2
    mov     word ptr [actor_23 + 26], offset track_A1BA
    mov     byte ptr [actor_23 + 28], 0
    mov     byte ptr [actor_23 + 30], 2
    mov     ax, 55Ch
    sub     ax, word ptr [scroll_x]
    mov     word ptr [actor_19 + 2], ax
    mov     word ptr [actor_19 + 4], 70h
    mov     ax, 5B1h
    sub     ax, word ptr [scroll_x]
    mov     word ptr [actor_20 + 2], ax
    mov     word ptr [actor_20 + 4], 6Fh
    mov     word ptr [actor_19 + 16], offset track_A196
    mov     byte ptr [actor_19 + 18], 0
    mov     byte ptr [actor_19 + 20], 2
    mov     word ptr [actor_19 + 21], offset track_A1A6
    mov     byte ptr [actor_19 + 23], 0
    mov     byte ptr [actor_19 + 25], 2
    mov     word ptr [actor_19 + 26], offset track_A1A2
    mov     byte ptr [actor_19 + 28], 0
    mov     byte ptr [actor_19 + 30], 2
    mov     word ptr [actor_20 + 16], offset track_A196
    mov     byte ptr [actor_20 + 18], 0
    mov     byte ptr [actor_20 + 20], 2
    mov     word ptr [actor_20 + 21], offset track_A1AA
    mov     byte ptr [actor_20 + 23], 0
    mov     byte ptr [actor_20 + 25], 2
    mov     word ptr [actor_20 + 26], offset track_A1A2
    mov     byte ptr [actor_20 + 28], 0
    mov     byte ptr [actor_20 + 30], 2
    mov     bx, 0A17Bh
    mov     ax, 562h
    sub     ax, word ptr [scroll_x]
    mov     word ptr [bx + 3], ax
    mov     word ptr [bx + 5], 37h
    call    activate_object
    push    di
    mov     ax, 5A5h
    sub     ax, word ptr [scroll_x]
    mov     word ptr [bx + 3], ax
    mov     word ptr [bx + 5], 43h
    call    activate_object
    push    di
    mov     ax, 57Eh
    sub     ax, word ptr [scroll_x]
    mov     word ptr [bx + 3], ax
    mov     word ptr [bx + 5], 50h
    call    activate_object
    push    di
    mov     ax, 599h
    sub     ax, word ptr [scroll_x]
    mov     word ptr [bx + 3], ax
    mov     word ptr [bx + 5], 4Fh
    call    activate_object
    push    di
    mov     ax, 56Ah
    sub     ax, word ptr [scroll_x]
    mov     word ptr [bx + 3], ax
    mov     word ptr [bx + 5], 46h
    call    activate_object
    push    di
    call    begin_motion
    add     al, 6
    mov     byte ptr [actor_15 + 19], al
    mov     byte ptr [actor_15 + 24], al
    mov     byte ptr [actor_15 + 29], al
    add     al, 4
    mov     byte ptr [actor_06 + 24], al
    mov     byte ptr [actor_06 + 29], al
    pop     si
    mov     byte ptr [si + 13h], al
    mov     byte ptr [si + 18h], al
    mov     byte ptr [si + 1Dh], al
    add     al, 2
    pop     si
    mov     byte ptr [si + 13h], al
    mov     byte ptr [si + 18h], al
    mov     byte ptr [si + 1Dh], al
    add     al, 2
    pop     si
    mov     byte ptr [si + 13h], al
    mov     byte ptr [si + 18h], al
    mov     byte ptr [si + 1Dh], al
    add     al, 2
    mov     byte ptr [actor_23 + 19], al
    mov     byte ptr [actor_23 + 24], al
    mov     byte ptr [actor_23 + 29], al
    pop     si
    mov     byte ptr [si + 13h], al
    mov     byte ptr [si + 18h], al
    mov     byte ptr [si + 1Dh], al
    add     al, 2
    pop     si
    mov     byte ptr [si + 13h], al
    mov     byte ptr [si + 18h], al
    mov     byte ptr [si + 1Dh], al
    add     al, 6
    mov     byte ptr [actor_19 + 19], al
    mov     byte ptr [actor_19 + 24], al
    mov     byte ptr [actor_19 + 29], al
    mov     byte ptr [actor_20 + 19], al
    mov     byte ptr [actor_20 + 24], al
    mov     byte ptr [actor_20 + 29], al
    add     word ptr [action_cursor], 5
    stc
    ret
loc_A7BC:
    mov     ax, 61Fh
    sub     ax, word ptr [scroll_x]
    sub     ax, word ptr [player_x]
    jge     loc_A7CB
    neg     ax
loc_A7CB:
    cmp     ax, 28h
    jle     loc_A7D3
    jmp     near ptr loc_88A0
loc_A7D3:
    mov     ax, 5Fh
    call    remove_inventory_item
    mov     word ptr [actor_18 + 14], 60h
    mov     word ptr [actor_18 + 12], 1Eh
    mov     ax, 626h
    sub     ax, word ptr [scroll_x]
    mov     word ptr [sequence_origin_x], ax
    mov     word ptr [sequence_origin_y], 70h
    mov     word ptr [motion_track_x], offset track_A0B9
    mov     word ptr [motion_track_y], offset track_A0C7
    mov     bx, offset queued_motion
    mov     word ptr [bx], offset actor_18
    mov     word ptr [bx + 2], 109h
    mov     word ptr [bx + 4], offset track_A179
    add     word ptr [action_cursor], 5
    jmp     near ptr begin_motion
loc_A81A:
    mov     ax, word ptr [player_x]
    add     ax, word ptr [player_width]
    sub     ax, 6
    sub     ax, word ptr [actor_04 + 2]
    jl      loc_A83E
    mov     ax, word ptr [player_y]
    add     ax, word ptr [player_height]
    sub     ax, word ptr [actor_04 + 4]
    sub     ax, word ptr [actor_04 + 8]
    jge     loc_A83E
    jmp     near ptr loc_88A0
loc_A83E:
    mov     ax, 6Eh
    call    remove_inventory_item
    mov     byte ptr [objects_34 + 1], 0
    mov     ax, 14Ch
    sub     ax, word ptr [scroll_x]
    mov     word ptr [sequence_origin_x], ax
    mov     word ptr [sequence_origin_y], 8Dh
    mov     word ptr [motion_track_x], offset track_A1BE
    mov     word ptr [motion_track_y], offset track_A1CC
    mov     byte ptr [actor_05], 0
    mov     byte ptr [actor_06], 0
    mov     byte ptr [object_450A + 2], 1Dh
    add     word ptr [object_450A + 3], 37h
    add     word ptr [object_450A + 5], -27h
    mov     byte ptr [object_4513 + 1], 0
    mov     byte ptr [object_451C + 1], 0
    mov     word ptr [queued_motion], offset actor_04
    mov     word ptr [state_009E], 115h
    mov     word ptr [state_00A0], offset track_A1D6
    mov     word ptr [state_00A2], offset track_A1FC
    mov     word ptr [state_00A4], offset track_A215
    add     word ptr [action_cursor], 5
    jmp     near ptr begin_motion
loc_A8AE:
    mov     ax, 8Dh
    sub     ax, word ptr [scroll_x]
    mov     word ptr [sequence_origin_x], ax
    mov     word ptr [sequence_origin_y], 0A5h
    mov     word ptr [motion_track_x], offset track_96DE
    mov     word ptr [motion_track_y], offset track_96E7
    mov     word ptr [queued_motion], offset actor_08
    mov     word ptr [state_009E], offset track_2805
    mov     word ptr [state_00A0], 1A2Fh
    jmp     near ptr begin_motion
loc_A8DF:
    mov     ax, 6Ah
    call    remove_inventory_item
    mov     byte ptr [objects_32 + 1], 0
    mov     ax, 8Dh
    sub     ax, word ptr [scroll_x]
    mov     word ptr [sequence_origin_x], ax
    mov     word ptr [sequence_origin_y], 0A5h
    mov     word ptr [motion_track_x], offset track_96DE
    mov     word ptr [motion_track_y], offset track_96E7
    mov     word ptr [queued_motion], offset actor_02
    mov     word ptr [state_009E], 20Dh
    cmp     byte ptr [actor_02 + 1], 4
    je      loc_A92D
    mov     word ptr [state_00A0], offset track_A245
    mov     word ptr [state_00A2], offset track_A265
    mov     word ptr [state_00A4], offset track_A27F
    jmp     short loc_A94A
loc_A92D:
    mov     ax, 63h
    call    add_inventory_item
    mov     byte ptr [state_5314], 90h
    mov     word ptr [state_00A0], offset track_A22E
    mov     word ptr [state_00A2], offset track_A23B
    mov     word ptr [state_00A4], offset track_A240
loc_A94A:
    add     word ptr [action_cursor], 5
    jmp     near ptr begin_motion
loc_A952:
    mov     ax, 64h
    call    remove_inventory_item
    mov     ax, 68h
    call    add_inventory_item
    mov     ax, 228h
    sub     ax, word ptr [scroll_x]
    mov     word ptr [sequence_origin_x], ax
    mov     word ptr [sequence_origin_y], 0A3h
    mov     word ptr [motion_track_x], offset track_A2C0
    mov     word ptr [motion_track_y], offset track_A2CF
    add     word ptr [action_cursor], 5
    jmp     near ptr begin_motion
loc_A982:
    cmp     word ptr [current_room], 21h
    je      loc_A98C
    jmp     near ptr loc_88A0
loc_A98C:
    mov     ax, word ptr [player_x]
    sub     ax, word ptr [actor_02 + 2]
    jge     loc_A997
    neg     ax
loc_A997:
    cmp     ax, 28h
    jle     loc_A99F
    jmp     near ptr loc_88A0
loc_A99F:
    mov     ax, 68h
    call    remove_inventory_item
    mov     byte ptr [objects_33 + 2], 13h
    add     word ptr [objects_33 + 3], -2
    add     word ptr [objects_33 + 5], 15h
    mov     word ptr [objects_33 + 7], offset track_A314
    mov     byte ptr [object_4581 + 1], 1
    add     word ptr [object_4581 + 5], 18h
    mov     ax, 168h
    sub     ax, word ptr [scroll_x]
    mov     word ptr [sequence_origin_x], ax
    mov     word ptr [sequence_origin_y], 9Ah
    mov     word ptr [motion_track_x], offset track_A299
    mov     word ptr [motion_track_y], offset track_A2A8
    mov     word ptr [motion_frames], offset track_A2B4
    mov     word ptr [actor_02 + 14], 0FFFFh
    mov     word ptr [queued_motion], offset actor_02
    mov     word ptr [state_009E], 10Dh
    mov     word ptr [state_00A0], offset track_A2DB
    mov     word ptr [state_00A2], offset track_A2E6
    mov     word ptr [state_00A4], offset track_A2EF
    mov     word ptr [state_00A6], offset actor_03
    mov     word ptr [state_00A8], 121h
    mov     word ptr [state_00AA], offset track_A2F8
    mov     word ptr [state_00AE], offset track_A2FE
    mov     word ptr [state_00B0], offset actor_04
    mov     word ptr [state_00B2], 121h
    mov     word ptr [state_00B4], offset track_A306
    mov     word ptr [state_00B8], offset track_A309
    mov     word ptr [state_00BA], offset actor_05
    mov     word ptr [state_00BC], 121h
    mov     word ptr [state_00BE], offset track_A30C
    mov     word ptr [state_00C2], offset track_A30F
    mov     word ptr [state_00C4], offset actor_06
    mov     word ptr [state_00C6], 121h
    mov     word ptr [state_00C8], offset track_A312
    add     word ptr [action_cursor], 5
    jmp     near ptr begin_motion
loc_AA6C:
    mov     ax, 6Fh
    call    remove_inventory_item
    jae     loc_AA77
    jmp     near ptr loc_88A0
loc_AA77:
    mov     ax, 6Dh
    call    remove_inventory_item
    mov     ax, 70h
    call    add_inventory_item
    mov     word ptr [objects_35 + 7], offset track_A33D
    mov     word ptr [actor_02 + 14], 70h
    mov     word ptr [player_track_x], offset track_96DE
    mov     word ptr [player_track_y], offset track_96E7
    add     word ptr [action_cursor], 5
    jmp     near ptr begin_motion
loc_AAA3:
    cmp     word ptr [player_y], 0A1h
    jl      loc_AAAE
    jmp     near ptr loc_AB33
loc_AAAE:
    mov     ax, 1ABh
    sub     ax, word ptr [scroll_x]
    mov     word ptr [sequence_origin_x], ax
    mov     word ptr [sequence_origin_y], 0AEh
    mov     ax, word ptr [actor_08 + 4]
    add     ax, word ptr [actor_08 + 8]
    sub     ax, word ptr [player_y]
    sub     ax, word ptr [player_height]
    jl      loc_AB33
    mov     ax, word ptr [player_x]
    add     ax, word ptr [player_width]
    sub     ax, word ptr [actor_08 + 2]
    jl      loc_AAE9
    mov     ax, word ptr [player_x]
    sub     ax, word ptr [actor_08 + 2]
    sub     ax, word ptr [actor_08 + 6]
    jl      loc_AB03
loc_AAE9:
    mov     ax, word ptr [sequence_origin_x]
    mov     word ptr [state_1A3E], ax
    mov     ax, word ptr [sequence_origin_y]
    mov     word ptr [state_1A40], ax
    mov     word ptr [state_1A36], 1A3Ch
    mov     ax, word ptr [player_x]
    mov     word ptr [sequence_origin_x], ax
    jmp     short loc_AB33
loc_AB03:
    mov     ax, word ptr [sequence_origin_x]
    mov     word ptr [state_1A44], ax
    mov     ax, word ptr [sequence_origin_y]
    mov     word ptr [state_1A40], ax
    mov     word ptr [state_1A46], ax
    mov     word ptr [state_1A36], 1A3Ch
    mov     word ptr [state_1A3C], 1A42h
    mov     ax, word ptr [actor_08 + 2]
    sub     ax, 10h
    mov     word ptr [sequence_origin_x], ax
    mov     word ptr [state_1A3E], ax
    mov     ax, word ptr [player_y]
    add     ax, 2Fh
    mov     word ptr [sequence_origin_y], ax
loc_AB33:
    mov     ax, 70h
    call    remove_inventory_item
    cmp     byte ptr [objects_32 + 1], 0
    je      loc_AB47
    mov     byte ptr [objects_32 + 2], 4
    jmp     short loc_AB4C
loc_AB47:
    mov     byte ptr [object_4525 + 1], 1
loc_AB4C:
    mov     word ptr [motion_track_x], offset track_A326
    mov     word ptr [motion_track_y], offset track_A335
    add     word ptr [action_cursor], 5
    jmp     near ptr begin_motion
loc_AB60:
    mov     ax, word ptr [player_x]
    add     ax, 8
    sub     ax, word ptr [actor_07 + 2]
    sub     ax, word ptr [actor_07 + 6]
    jge     loc_AB84
    mov     ax, word ptr [player_y]
    add     ax, word ptr [player_height]
    sub     ax, word ptr [actor_07 + 4]
    sub     ax, word ptr [actor_07 + 8]
    jge     loc_AB84
    jmp     near ptr loc_88A0
loc_AB84:
    mov     ax, 69h
    call    remove_inventory_item
    mov     byte ptr [object_4627 + 1], 1
    mov     byte ptr [object_4627 + 2], 47h
    add     word ptr [object_4627 + 5], 7
    mov     ax, 2F0h
    sub     ax, word ptr [scroll_x]
    mov     word ptr [sequence_origin_x], ax
    mov     word ptr [sequence_origin_y], 0ACh
    mov     word ptr [motion_track_x], offset track_A362
    mov     word ptr [motion_track_y], offset track_A370
    mov     word ptr [queued_motion], offset actor_03
    mov     word ptr [state_009E], 209h
    mov     word ptr [state_00A0], offset track_A34F
    mov     word ptr [state_00A4], offset track_A355
    add     word ptr [action_cursor], 5
    jmp     near ptr begin_motion
loc_ABD5:
    cmp     byte ptr [actor_03], 1
    je      loc_ABDF
    jmp     near ptr loc_88A0
loc_ABDF:
    mov     ax, word ptr [player_x]
    add     ax, word ptr [scroll_x]
    cmp     ax, 2DFh
    jl      loc_ABF2
    cmp     word ptr [player_y], 7Bh
    jge     loc_AC11
loc_ABF2:
    mov     ax, word ptr [player_x]
    sub     ax, word ptr [actor_07 + 2]
    sub     ax, word ptr [actor_07 + 6]
    jge     loc_AC11
    add     ax, 32h
    jge     loc_AC07
    jmp     near ptr loc_88A0
loc_AC07:
    cmp     word ptr [player_y], 7Bh
    jge     loc_AC11
    jmp     near ptr loc_88A0
loc_AC11:
    mov     ax, 6Ch
    call    remove_inventory_item
    mov     ax, 6Ah
    call    add_inventory_item
    mov     byte ptr [object_4627 + 1], 0
    mov     ax, 2F0h
    sub     ax, word ptr [scroll_x]
    mov     word ptr [sequence_origin_x], ax
    mov     word ptr [sequence_origin_y], 0ACh
    mov     word ptr [motion_track_x], offset track_A379
    mov     word ptr [motion_track_y], offset track_A390
    mov     word ptr [queued_motion], offset actor_03
    mov     word ptr [state_009E], 23Bh
    mov     word ptr [state_00A0], offset track_A359
    mov     word ptr [state_00A4], offset track_A35F
    add     word ptr [action_cursor], 5
    jmp     near ptr begin_motion
loc_AC5E:
    mov     ax, 38Eh
    sub     ax, word ptr [scroll_x]
    mov     word ptr [sequence_origin_x], ax
    mov     word ptr [sequence_origin_y], 8Ch
    mov     word ptr [motion_track_x], offset track_A3A2
    mov     word ptr [motion_track_y], offset track_A3B8
    mov     word ptr [queued_motion], offset actor_06
    mov     word ptr [state_009E], 109h
    mov     word ptr [state_00A0], 1A2Ch
    jmp     near ptr begin_motion
loc_AC8F:
    mov     ax, 75h
    call    has_inventory_item
    jae     loc_ACA5
    mov     ax, 76h
    call    has_inventory_item
    jb      loc_ACA2
    jmp     near ptr loc_AE29
loc_ACA2:
    jmp     near ptr loc_88A0
loc_ACA5:
    mov     ax, 75h
    call    remove_inventory_item
    jae     loc_ACB0
    jmp     near ptr loc_AE29
loc_ACB0:
    jae     loc_ACB5
    jmp     near ptr loc_AE29
loc_ACB5:
    test    byte ptr [state_5339], 2
    jne     loc_ACBF
    jmp     near ptr loc_AD5D
loc_ACBF:
    cmp     word ptr [player_x], 77h
    jge     loc_ACC9
    jmp     near ptr loc_ADE7
loc_ACC9:
    cmp     word ptr [player_x], 8Bh
    jle     loc_ACD4
    jmp     near ptr loc_ADE7
loc_ACD4:
    cmp     word ptr [player_y], 5Ah
    jge     loc_ACDE
    jmp     near ptr loc_ADE7
loc_ACDE:
    cmp     word ptr [player_y], 64h
    jle     loc_ACE8
    jmp     near ptr loc_ADE7
loc_ACE8:
    and     byte ptr [state_5337], 0FDh
    mov     word ptr [objects_36 + 7], offset track_A3FE
    mov     byte ptr [objects_36 + 2], 9
    mov     word ptr [objects_36 + 3], 83h
    mov     word ptr [objects_36 + 5], 9Ch
    mov     ax, word ptr [player_width]
    shr     ax, 1
    add     ax, 7Ah
    mov     word ptr [sequence_origin_x], ax
    mov     ax, word ptr [player_height]
    add     ax, 5Dh
    mov     word ptr [sequence_origin_y], ax
    mov     word ptr [motion_track_x], offset track_A3C7
    mov     word ptr [motion_track_y], offset track_A3CD
    mov     word ptr [motion_frames], offset track_A3D0
    mov     word ptr [actor_02 + 10], 0FE70h
    mov     word ptr [actor_02 + 2], 82h
    mov     word ptr [actor_02 + 4], 71h
    mov     word ptr [queued_motion], offset actor_02
    mov     word ptr [state_009E], 201h
    mov     word ptr [state_00A0], offset track_A3DF
    mov     word ptr [state_00A2], offset track_A3E5
    mov     word ptr [state_00A4], offset track_A3E9
    jmp     near ptr begin_motion
loc_AD5D:
    cmp     word ptr [player_x], 92h
    jge     loc_AD68
    jmp     near ptr loc_ADE7
loc_AD68:
    cmp     word ptr [player_x], 0A6h
    jg      loc_ADE7
    cmp     word ptr [player_y], 5Ah
    jl      loc_ADE7
    cmp     word ptr [player_y], 64h
    jg      loc_ADE7
    and     byte ptr [state_5337], 0FDh
    mov     byte ptr [objects_36 + 2], 0Ah
    mov     word ptr [objects_36 + 3], 0A0h
    mov     word ptr [objects_36 + 5], 84h
    mov     ax, word ptr [player_width]
    shr     ax, 1
    add     ax, 9Bh
    mov     word ptr [sequence_origin_x], ax
    mov     ax, word ptr [player_height]
    add     ax, 5Ah
    mov     word ptr [sequence_origin_y], ax
    mov     word ptr [motion_track_x], offset track_A3D3
    mov     word ptr [motion_track_y], offset track_A3D9
    mov     word ptr [motion_frames], offset track_A3DC
    mov     word ptr [actor_02 + 2], 0A1h
    mov     word ptr [actor_02 + 4], 5Ch
    mov     word ptr [queued_motion], offset actor_02
    mov     word ptr [state_009E], 201h
    mov     word ptr [state_00A0], offset track_A3ED
    mov     word ptr [state_00A2], offset track_A3F4
    mov     word ptr [state_00A4], offset track_A3F9
    jmp     near ptr begin_motion
loc_ADE7:
    mov     word ptr [player_track_x], offset track_A422
    mov     word ptr [player_track_y], offset track_A42A
    mov     word ptr [player_track_frames], offset track_A42F
    mov     ax, word ptr [player_x]
    add     ax, 0FFE3h
    mov     word ptr [actor_02 + 2], ax
    mov     word ptr [objects_36 + 3], ax
    mov     ax, word ptr [player_y]
    add     ax, 44h
    mov     word ptr [actor_02 + 4], ax
    mov     word ptr [objects_36 + 5], ax
    mov     word ptr [actor_02 + 16], offset track_A434
    mov     byte ptr [actor_02 + 18], 0
    mov     byte ptr [actor_02 + 19], 3
    mov     byte ptr [actor_02 + 20], 2
    jmp     near ptr begin_motion
loc_AE29:
    mov     ax, 76h
    call    has_inventory_item
    jae     loc_AE3F
    mov     ax, 75h
    call    has_inventory_item
    jb      loc_AE3C
    jmp     near ptr loc_AC8F
loc_AE3C:
    jmp     near ptr loc_88A0
loc_AE3F:
    mov     ax, 76h
    call    remove_inventory_item
    jae     loc_AE4A
    jmp     near ptr loc_88A0
loc_AE4A:
    test    byte ptr [state_5337], 2
    jne     loc_AE54
    jmp     near ptr loc_AEF2
loc_AE54:
    cmp     word ptr [player_x], 77h
    jge     loc_AE5E
    jmp     near ptr loc_AF7C
loc_AE5E:
    cmp     word ptr [player_x], 8Bh
    jle     loc_AE69
    jmp     near ptr loc_AF7C
loc_AE69:
    cmp     word ptr [player_y], 5Ah
    jge     loc_AE73
    jmp     near ptr loc_AF7C
loc_AE73:
    cmp     word ptr [player_y], 64h
    jle     loc_AE7D
    jmp     near ptr loc_AF7C
loc_AE7D:
    and     byte ptr [state_5339], 0FDh
    mov     word ptr [object_46EF + 7], offset track_A3FE
    mov     byte ptr [object_46EF + 2], 9
    mov     word ptr [object_46EF + 3], 83h
    mov     word ptr [object_46EF + 5], 9Ch
    mov     ax, word ptr [player_width]
    shr     ax, 1
    add     ax, 7Ah
    mov     word ptr [sequence_origin_x], ax
    mov     ax, word ptr [player_height]
    add     ax, 5Dh
    mov     word ptr [sequence_origin_y], ax
    mov     word ptr [motion_track_x], offset track_A3C7
    mov     word ptr [motion_track_y], offset track_A3CD
    mov     word ptr [motion_frames], offset track_A3D0
    mov     word ptr [actor_03 + 10], 0FE70h
    mov     word ptr [actor_03 + 2], 82h
    mov     word ptr [actor_03 + 4], 71h
    mov     word ptr [queued_motion], offset actor_03
    mov     word ptr [state_009E], 201h
    mov     word ptr [state_00A0], offset track_A3DF
    mov     word ptr [state_00A2], offset track_A3E5
    mov     word ptr [state_00A4], offset track_A3E9
    jmp     near ptr begin_motion
loc_AEF2:
    cmp     word ptr [player_x], 92h
    jge     loc_AEFD
    jmp     near ptr loc_AF7C
loc_AEFD:
    cmp     word ptr [player_x], 0A6h
    jg      loc_AF7C
    cmp     word ptr [player_y], 5Ah
    jl      loc_AF7C
    cmp     word ptr [player_y], 64h
    jg      loc_AF7C
    and     byte ptr [state_5339], 0FDh
    mov     byte ptr [object_46EF + 2], 0Ah
    mov     word ptr [object_46EF + 3], 0A0h
    mov     word ptr [object_46EF + 5], 84h
    mov     ax, word ptr [player_width]
    shr     ax, 1
    add     ax, 9Bh
    mov     word ptr [sequence_origin_x], ax
    mov     ax, word ptr [player_height]
    add     ax, 5Ah
    mov     word ptr [sequence_origin_y], ax
    mov     word ptr [motion_track_x], offset track_A3D3
    mov     word ptr [motion_track_y], offset track_A3D9
    mov     word ptr [motion_frames], offset track_A3DC
    mov     word ptr [actor_03 + 2], 0A1h
    mov     word ptr [actor_03 + 4], 5Ch
    mov     word ptr [queued_motion], offset actor_03
    mov     word ptr [state_009E], 201h
    mov     word ptr [state_00A0], offset track_A3ED
    mov     word ptr [state_00A2], offset track_A3F4
    mov     word ptr [state_00A4], offset track_A3F9
    jmp     near ptr begin_motion
loc_AF7C:
    mov     word ptr [player_track_x], offset track_A422
    mov     word ptr [player_track_y], offset track_A42A
    mov     word ptr [player_track_frames], offset track_A42F
    mov     ax, word ptr [player_x]
    add     ax, 0FFE3h
    mov     word ptr [actor_03 + 2], ax
    mov     word ptr [object_46EF + 3], ax
    mov     ax, word ptr [player_y]
    add     ax, 44h
    mov     word ptr [actor_03 + 4], ax
    mov     word ptr [object_46EF + 5], ax
    mov     word ptr [actor_03 + 16], offset track_A434
    mov     byte ptr [actor_03 + 18], 0
    mov     byte ptr [actor_03 + 19], 3
    mov     byte ptr [actor_03 + 20], 2
    jmp     near ptr begin_motion
loc_AFBE:
    cmp     word ptr [current_room], 27h
    je      loc_AFC8
    jmp     near ptr loc_88A0
loc_AFC8:
    mov     ax, 78h
    call    remove_inventory_item
    mov     word ptr [sequence_origin_x], 27h
    mov     word ptr [sequence_origin_y], 9Bh
    mov     word ptr [motion_track_x], offset track_A438
    mov     word ptr [motion_track_y], offset track_A441
    mov     word ptr [queued_motion], offset actor_06
    mov     word ptr [state_009E], 107h
    mov     word ptr [state_00A0], 1A2Ch
    add     word ptr [action_cursor], 5
    jmp     near ptr begin_motion
loc_B000:
    cmp     word ptr [current_room], 27h
    je      loc_B00A
    jmp     near ptr loc_88A0
loc_B00A:
    cmp     byte ptr [actor_06], 1
    je      loc_B014
    jmp     near ptr loc_88A0
loc_B014:
    mov     ax, 77h
    call    remove_inventory_item
    mov     word ptr [sequence_origin_x], 27h
    mov     word ptr [sequence_origin_y], 9Bh
    mov     word ptr [motion_track_x], offset track_A447
    mov     word ptr [motion_track_y], offset track_A450
    cmp     byte ptr [actor_06], 1
    jne     loc_B062
    mov     word ptr [queued_motion], offset actor_06
    mov     word ptr [state_009E], 107h
    mov     word ptr [state_00A0], 1A2Eh
    mov     word ptr [state_00A6], offset actor_05
    mov     word ptr [state_00A8], 107h
    mov     word ptr [state_00AA], 1A2Ch
    add     word ptr [action_cursor], 5
loc_B062:
    jmp     near ptr begin_motion
loc_B065:
    mov     word ptr [sequence_origin_x], 16h
    mov     word ptr [sequence_origin_y], 9Bh
    mov     word ptr [motion_track_x], offset track_A456
    mov     word ptr [motion_track_y], offset track_A467
    mov     word ptr [queued_motion], offset actor_03
    mov     word ptr [state_009E], 10Dh
    mov     word ptr [state_00A4], offset track_A565
    mov     word ptr [state_00A6], offset actor_02
    mov     word ptr [state_00A8], 10Dh
    mov     word ptr [state_00AA], offset track_A4EC
    add     word ptr [action_cursor], 5
    jmp     near ptr begin_motion
loc_B0A9:
    cmp     word ptr [current_room], 27h
    je      loc_B0B3
    jmp     near ptr loc_88A0
loc_B0B3:
    cmp     word ptr [actor_03 + 4], 0
    jne     loc_B0BD
    jmp     near ptr loc_88A0
loc_B0BD:
    mov     ax, 79h
    call    remove_inventory_item
    mov     word ptr [sequence_origin_x], 67h
    mov     word ptr [sequence_origin_y], 0B1h
    mov     word ptr [motion_track_x], offset track_A46D
    mov     word ptr [motion_track_y], offset track_A47A
    mov     word ptr [queued_motion], offset actor_07
    mov     word ptr [state_009E], 207h
    mov     word ptr [state_00A0], offset track_A5B6
    mov     word ptr [state_00A2], offset track_A5C1
    mov     word ptr [state_00A4], offset track_A5CA
    add     word ptr [action_cursor], 5
    jmp     near ptr begin_motion
loc_B101:
    cmp     word ptr [current_room], 27h
    je      loc_B10B
    jmp     near ptr loc_88A0
loc_B10B:
    cmp     byte ptr [actor_07], 1
    je      loc_B115
    jmp     near ptr loc_88A0
loc_B115:
    mov     ax, 73h
    call    remove_inventory_item
    mov     word ptr [sequence_origin_x], 70h
    mov     word ptr [sequence_origin_y], 0ABh
    mov     word ptr [motion_track_x], offset track_A482
    mov     word ptr [motion_track_y], offset track_A498
    mov     word ptr [motion_frames], offset track_A4B9
    mov     bx, offset queued_motion
    mov     word ptr [bx], offset actor_08
    mov     word ptr [bx + 2], 205h
    mov     word ptr [bx + 4], offset track_A5E5
    mov     word ptr [bx + 6], offset track_A5ED
    add     bx, 0Ah
    mov     word ptr [bx], offset actor_07
    mov     word ptr [bx + 2], 10Fh
    mov     word ptr [bx + 4], offset track_A5D3
    mov     word ptr [bx + 6], offset track_A5D6
    add     word ptr [action_cursor], 5
    jmp     near ptr begin_motion
loc_B16D:
    mov     ax, 3
    call    remove_inventory_item
    mov     ax, 63h
    call    remove_inventory_item
    or      byte ptr [state_35C9], 2
    mov     byte ptr [object_402D + 1], 0
    mov     byte ptr [objects_24 + 1], 3
    mov     byte ptr [object_41F4 + 1], 3
    mov     byte ptr [objects_17 + 1], 0
    mov     byte ptr [objects_18 + 1], 0
    mov     byte ptr [objects_19 + 1], 0
    mov     byte ptr [objects_20 + 1], 0
    mov     byte ptr [object_418D + 1], 0
    mov     byte ptr [object_41E0 + 1], 0
    mov     byte ptr [object_41FD + 1], 0
    mov     byte ptr [object_4235 + 1], 0
    mov     byte ptr [object_42DB + 1], 0
    mov     word ptr [sequence_origin_x], 108h
    mov     word ptr [sequence_origin_y], 0A6h
    mov     word ptr [motion_track_x], offset track_A4CA
    mov     word ptr [motion_track_y], offset track_A4DF
    mov     word ptr [queued_motion], offset actor_04
    mov     word ptr [state_009E], 115h
    mov     word ptr [state_00A0], offset track_A5F0
    mov     word ptr [state_00A2], offset track_A5F4
    mov     word ptr [state_00A4], offset track_A5FF
    add     word ptr [action_cursor], 5
    jmp     near ptr begin_motion
loc_B1F8:
    mov     ax, 84h
    call    remove_inventory_item
    or      byte ptr [state_35C9], 80h
    mov     word ptr [player_track_x], offset track_A60A
    mov     word ptr [player_track_y], offset track_A626
    add     word ptr [action_cursor], 5
    jmp     near ptr begin_motion
loc_B217:
    cmp     word ptr [current_room], 29h
    je      loc_B221
    jmp     near ptr loc_88A0
loc_B221:
    mov     ax, 7Dh
    call    remove_inventory_item
    mov     byte ptr [object_48B2 + 2], 34h
    add     word ptr [object_48B2 + 3], -6
    add     word ptr [object_48B2 + 5], 7
    mov     word ptr [object_48B2 + 7], offset track_A683
    mov     byte ptr [object_48BB + 1], 1
    mov     ax, 112h
    sub     ax, word ptr [scroll_x]
    mov     word ptr [sequence_origin_x], ax
    mov     word ptr [sequence_origin_y], 8Fh
    mov     word ptr [motion_track_x], offset track_A639
    mov     word ptr [motion_track_y], offset track_A63D
    add     word ptr [action_cursor], 5
    jmp     near ptr begin_motion
loc_B265:
    test    byte ptr [state_35C9], 80h
    jne     loc_B26F
    jmp     near ptr loc_88A0
loc_B26F:
    cmp     byte ptr [actor_02 + 1], 11h
    je      loc_B279
    jmp     near ptr loc_88A0
loc_B279:
    mov     ax, word ptr [actor_02 + 2]
    add     ax, 18h
    mov     word ptr [sequence_origin_x], ax
    mov     word ptr [sequence_origin_y], 0ABh
    mov     ax, word ptr [actor_02 + 4]
    add     ax, word ptr [actor_02 + 8]
    sub     ax, 8
    sub     ax, word ptr [player_y]
    sub     ax, word ptr [player_height]
    jl      loc_B300
    mov     ax, word ptr [player_x]
    add     ax, word ptr [player_width]
    sub     ax, word ptr [actor_02 + 2]
    jl      loc_B2B6
    mov     ax, word ptr [player_x]
    sub     ax, word ptr [actor_02 + 2]
    sub     ax, word ptr [actor_02 + 6]
    jl      loc_B2D0
loc_B2B6:
    mov     ax, word ptr [sequence_origin_x]
    mov     word ptr [state_1A3E], ax
    mov     ax, word ptr [sequence_origin_y]
    mov     word ptr [state_1A40], ax
    mov     word ptr [state_1A36], 1A3Ch
    mov     ax, word ptr [player_x]
    mov     word ptr [sequence_origin_x], ax
    jmp     short loc_B300
loc_B2D0:
    mov     ax, word ptr [sequence_origin_x]
    mov     word ptr [state_1A44], ax
    mov     ax, word ptr [sequence_origin_y]
    mov     word ptr [state_1A40], ax
    mov     word ptr [state_1A46], ax
    mov     word ptr [state_1A36], 1A3Ch
    mov     word ptr [state_1A3C], 1A42h
    mov     ax, word ptr [actor_02 + 2]
    sub     ax, 10h
    mov     word ptr [sequence_origin_x], ax
    mov     word ptr [state_1A3E], ax
    mov     ax, word ptr [player_y]
    add     ax, 2Fh
    mov     word ptr [sequence_origin_y], ax
loc_B300:
    mov     ax, 80h
    call    remove_inventory_item
    mov     byte ptr [objects_41 + 1], 0
    mov     byte ptr [object_48C4 + 1], 1
    mov     word ptr [motion_track_x], offset track_A640
    mov     word ptr [motion_track_y], offset track_A64B
    mov     bx, offset queued_motion
    mov     word ptr [bx], offset actor_02
    mov     word ptr [bx + 2], 205h
    mov     word ptr [bx + 4], offset track_A653
    mov     word ptr [bx + 6], offset track_A669
    mov     word ptr [bx + 8], offset track_A676
    add     bx, 0Ah
    mov     word ptr [bx], offset actor_05
    mov     word ptr [bx + 2], 205h
    mov     word ptr [bx + 4], 1A2Ch
    add     word ptr [action_cursor], 5
    jmp     near ptr begin_motion
