; Scripts  /  CS:B350h

loc_B350:
    cmp     word ptr [current_room], 2Ah
    je      loc_B35A
    jmp     near ptr loc_88A0
loc_B35A:
    mov     ax, 7Fh
    call    remove_inventory_item
    mov     ax, 226h
    sub     ax, word ptr [scroll_x]
    mov     word ptr [sequence_origin_x], ax
    mov     word ptr [sequence_origin_y], 0A6h
    mov     word ptr [motion_track_x], offset track_A695
    mov     word ptr [motion_track_y], offset track_A6B3
    mov     ax, word ptr [player_x]
    sub     ax, word ptr [actor_05 + 2]
    sub     ax, word ptr [actor_05 + 6]
    jge     loc_B3C5
    mov     ax, word ptr [player_y]
    add     ax, word ptr [player_height]
    sub     ax, word ptr [actor_05 + 4]
    sub     ax, word ptr [actor_05 + 8]
    jge     loc_B3C5
    mov     word ptr [state_1A36], 1A3Ch
    mov     ax, word ptr [sequence_origin_x]
    mov     word ptr [state_1A3E], ax
    mov     ax, word ptr [sequence_origin_y]
    mov     word ptr [state_1A40], ax
    mov     ax, word ptr [player_x]
    add     ax, word ptr [player_width]
    sub     ax, word ptr [actor_05 + 2]
    jge     loc_B3C0
    sub     word ptr [sequence_origin_x], 28h
    jmp     short loc_B3C5
loc_B3C0:
    sub     word ptr [sequence_origin_y], 0Fh
loc_B3C5:
    mov     byte ptr [object_4929 + 1], 0
    mov     byte ptr [object_4932 + 1], 1
    mov     byte ptr [object_493B + 1], 1
    mov     byte ptr [object_493B + 2], 19h
    add     word ptr [object_493B + 3], 8
    add     word ptr [object_493B + 5], -3
    mov     bx, offset queued_motion
    mov     word ptr [bx], offset actor_05
    mov     word ptr [bx + 2], 833h
    mov     word ptr [bx + 4], offset track_A6CB
    mov     word ptr [bx + 6], offset track_A6EE
    mov     word ptr [bx + 8], offset track_A703
    add     bx, 0Ah
    mov     word ptr [bx], offset actor_07
    mov     word ptr [bx + 2], 21Bh
    mov     word ptr [bx + 4], offset track_A718
    mov     word ptr [bx + 6], offset track_A77F
    mov     word ptr [bx + 8], offset track_A783
    add     bx, 0Ah
    mov     word ptr [bx], offset actor_06
    mov     word ptr [bx + 2], 14Bh
    mov     word ptr [bx + 4], 1A2Ch
    add     word ptr [action_cursor], 5
    jmp     near ptr begin_motion
loc_B432:
    cmp     word ptr [current_room], 2Bh
    je      loc_B43C
    jmp     near ptr loc_88A0
loc_B43C:
    call    check_item_83
    mov     ax, 86h
    call    remove_inventory_item
    mov     word ptr [state_358F], 80h
    mov     ax, 245h
    sub     ax, word ptr [scroll_x]
    mov     word ptr [sequence_origin_x], ax
    mov     word ptr [sequence_origin_y], 93h
    mov     ax, word ptr [player_x]
    sub     ax, word ptr [actor_02 + 2]
    jle     loc_B4C3
    mov     ax, word ptr [player_y]
    sub     ax, word ptr [actor_02 + 4]
    jge     loc_B498
    mov     word ptr [state_1A36], 1A3Ch
    mov     ax, word ptr [sequence_origin_x]
    mov     word ptr [state_1A3E], ax
    mov     ax, word ptr [sequence_origin_y]
    mov     word ptr [state_1A40], ax
    mov     ax, word ptr [actor_02 + 2]
    add     ax, word ptr [actor_02 + 6]
    mov     word ptr [sequence_origin_x], ax
    mov     ax, word ptr [actor_02 + 4]
    add     ax, word ptr [actor_02 + 8]
    sub     ax, 0Ah
    mov     word ptr [sequence_origin_y], ax
    jmp     short loc_B4C3
loc_B498:
    mov     word ptr [state_1A36], 1A3Ch
    mov     ax, word ptr [sequence_origin_x]
    mov     word ptr [state_1A3E], ax
    mov     ax, word ptr [sequence_origin_y]
    mov     word ptr [state_1A40], ax
    mov     ax, word ptr [actor_02 + 2]
    add     ax, word ptr [actor_02 + 6]
    mov     word ptr [sequence_origin_x], ax
    mov     ax, word ptr [actor_02 + 4]
    add     ax, word ptr [actor_02 + 8]
    add     ax, 4
    mov     word ptr [sequence_origin_y], ax
    jmp     short $+2
loc_B4C3:
    mov     word ptr [motion_track_x], offset track_A795
    mov     word ptr [motion_track_y], offset track_A7AE
    mov     word ptr [motion_frames], offset track_A7C3
    mov     word ptr [actor_02 + 10], 2
    mov     byte ptr [objects_43 + 2], 20h
    add     word ptr [objects_43 + 3], 0FF29h
    add     word ptr [objects_43 + 5], 2Bh
    mov     ax, 268h
    sub     ax, word ptr [scroll_x]
    mov     word ptr [actor_03 + 2], ax
    mov     word ptr [actor_03 + 4], 6Ch
    mov     byte ptr [actor_03], 3
    mov     word ptr [actor_03 + 10], 0C8h
    mov     ax, 1F5h
    sub     ax, word ptr [scroll_x]
    mov     word ptr [actor_04 + 2], ax
    mov     word ptr [actor_04 + 4], 8Ch
    mov     byte ptr [actor_04], 3
    mov     byte ptr [actor_04 + 1], 0Dh
    mov     bx, offset queued_motion
    mov     word ptr [bx], offset actor_02
    mov     word ptr [bx + 2], 213h
    mov     word ptr [bx + 4], offset track_A7ED
    mov     word ptr [bx + 6], offset track_A81A
    mov     word ptr [bx + 8], offset track_A838
    add     bx, 0Ah
    mov     word ptr [bx], offset actor_03
    mov     word ptr [bx + 2], 10Bh
    mov     word ptr [bx + 4], offset track_A7D8
    mov     word ptr [bx + 6], offset track_A7E1
    mov     word ptr [bx + 8], offset track_A7E7
    add     bx, 0Ah
    mov     word ptr [bx], offset actor_04
    mov     word ptr [bx + 2], 147h
    mov     word ptr [bx + 4], offset track_A856
    mov     word ptr [bx + 6], offset track_A86C
    mov     word ptr [bx + 8], offset track_A880
    add     word ptr [action_cursor], 5
    jmp     near ptr begin_motion
loc_B579:
    mov     ax, 5Bh
    sub     ax, word ptr [scroll_x]
    mov     word ptr [sequence_origin_x], ax
    mov     word ptr [sequence_origin_y], 0B4h
    mov     word ptr [motion_track_x], offset track_A912
    mov     word ptr [motion_track_y], offset track_A943
    mov     word ptr [motion_frames], offset track_A96B
    mov     bx, offset queued_motion
    mov     word ptr [bx], offset actor_02
    mov     word ptr [bx + 2], 20Fh
    mov     word ptr [bx + 4], offset track_A8AB
    mov     word ptr [bx + 6], offset track_A8C6
    mov     word ptr [bx + 8], offset track_A8DD
    add     bx, 0Ah
    mov     word ptr [bx], offset actor_03
    mov     word ptr [bx + 2], 215h
    mov     word ptr [bx + 4], offset track_A8F4
    mov     word ptr [bx + 8], offset track_A906
    add     word ptr [action_cursor], 2
    jmp     near ptr begin_motion
loc_B5D4:
    cmp     word ptr [current_room], 2Ch
    je      loc_B5DE
    jmp     near ptr loc_88A0
loc_B5DE:
    mov     ax, 83h
    call    remove_inventory_item
    mov     word ptr [state_358D], 0
    mov     word ptr [state_358F], 1F4h
    mov     ax, 66h
    sub     ax, word ptr [scroll_x]
    mov     word ptr [sequence_origin_x], ax
    mov     word ptr [sequence_origin_y], 0B1h
    mov     word ptr [motion_track_x], offset track_A993
    mov     word ptr [motion_track_y], offset track_A9B5
    mov     word ptr [motion_frames], offset track_A9D7
    mov     bx, offset queued_motion
    mov     word ptr [bx], offset actor_04
    mov     word ptr [bx + 2], 22Bh
    mov     word ptr [bx + 4], offset track_A9F7
    mov     word ptr [bx + 6], offset track_AA29
    mov     word ptr [bx + 8], offset track_AA41
    add     bx, 0Ah
    mov     word ptr [bx], offset actor_05
    mov     word ptr [bx + 2], 215h
    mov     word ptr [bx + 4], offset track_A8F4
    mov     word ptr [bx + 8], offset track_A906
    add     bx, 0Ah
    mov     word ptr [bx], offset actor_06
    mov     word ptr [bx + 2], 231h
    mov     word ptr [bx + 4], offset track_AA59
    mov     word ptr [bx + 6], offset track_AA6C
    mov     word ptr [bx + 8], offset track_AA83
    add     bx, 0Ah
    mov     word ptr [bx], offset actor_07
    mov     word ptr [bx + 2], 21Bh
    mov     word ptr [bx + 4], offset track_A8F4
    mov     word ptr [bx + 8], offset track_A906
    add     bx, 0Ah
    mov     word ptr [bx], offset actor_08
    mov     word ptr [bx + 2], 2E33h
    mov     word ptr [bx + 4], 1A32h
    add     word ptr [action_cursor], 5
    jmp     near ptr begin_motion
loc_B68D:
    mov     si, offset actor_05
    mov     di, offset track_AAFA
    and     byte ptr [state_35CA], 0F9h
    or      byte ptr [state_35CA], 2
    jmp     near ptr loc_B724
loc_B6A0:
    mov     si, offset actor_06
    mov     di, offset track_AB03
    mov     al, byte ptr [state_35CA]
    shr     al, 1
    and     al, 3
    cmp     al, 1
    jne     loc_B6BD
    and     byte ptr [state_35CA], 0F9h
    or      byte ptr [state_35CA], 4
    jmp     short loc_B724
loc_B6BD:
    and     byte ptr [state_35CA], 0F9h
    jmp     short loc_B724
loc_B6C4:
    mov     si, offset actor_07
    mov     di, offset track_AB0C
    mov     al, byte ptr [state_35CA]
    shr     al, 1
    and     al, 3
    cmp     al, 2
    jne     loc_B6DC
    or      byte ptr [state_35CA], 6
    jmp     short loc_B724
loc_B6DC:
    and     byte ptr [state_35CA], 0F9h
    jmp     short loc_B724
loc_B6E3:
    mov     si, offset actor_08
    mov     di, offset track_AB15
    mov     al, byte ptr [state_35CA]
    shr     al, 1
    and     al, 3
    cmp     al, 3
    jne     loc_B71D
    mov     bx, offset queued_motion
    mov     word ptr [bx], offset actor_02
    mov     word ptr [bx + 2], 109h
    mov     word ptr [bx + 4], offset track_AA98
    mov     word ptr [bx + 8], offset track_AA9C
    add     bx, 0Ah
    mov     word ptr [bx], offset actor_03
    mov     word ptr [bx + 2], 109h
    mov     word ptr [bx + 8], offset track_AACB
    jmp     short loc_B724
loc_B71D:
    and     byte ptr [state_35CA], 0F9h
    jmp     short $+2
loc_B724:
    mov     ax, word ptr [si + 2]
    add     ax, 7
    mov     word ptr [sequence_origin_x], ax
    mov     word ptr [sequence_origin_y], 91h
    mov     word ptr [motion_track_x], di
    mov     word ptr [motion_track_y], offset track_96E7
    jmp     near ptr begin_motion
loc_B740:
    mov     ax, 8Ch
    call    remove_inventory_item
    mov     byte ptr [object_4B4F + 1], 0
    mov     byte ptr [object_4B3D + 1], 0
    mov     byte ptr [object_4B2B + 1], 0
    mov     byte ptr [object_4B58 + 1], 0
    mov     byte ptr [object_4B46 + 1], 0
    mov     byte ptr [object_4B34 + 1], 0
    mov     byte ptr [object_4B87 + 1], 0
    mov     byte ptr [object_4B75 + 1], 0
    mov     byte ptr [object_4B90 + 1], 0
    mov     byte ptr [object_4B7E + 1], 0
    mov     byte ptr [object_4B6C + 1], 0
    mov     byte ptr [object_4BD1 + 1], 0
    mov     byte ptr [object_4BDA + 1], 0
    mov     byte ptr [object_4BC8 + 1], 0
    mov     ax, 6
    call    random_word
    mov     dl, al
    add     al, 1
    mov     byte ptr [actor_04 + 1], al
    mov     ax, 64h
    call    random_word
    cmp     ax, 32h
    jge     loc_B7A8
    mov     al, dl
    jmp     short loc_B7AE
loc_B7A8:
    mov     ax, 6
    call    random_word
loc_B7AE:
    mov     dh, al
    add     al, 1
    mov     byte ptr [actor_05 + 1], al
    mov     ax, 64h
    call    random_word
    cmp     ax, 32h
    jge     loc_B7C4
    mov     al, dl
    jmp     short loc_B7CA
loc_B7C4:
    mov     ax, 6
    call    random_word
loc_B7CA:
    add     al, 1
    mov     byte ptr [actor_06 + 1], al
    sub     al, 1
    cmp     al, dl
    je      loc_B7E8
    cmp     al, dh
    je      loc_B7E4
    cmp     dl, dh
    je      loc_B7E0
    jmp     near ptr loc_B8A3
loc_B7E0:
    mov     bl, dl
    jmp     short loc_B7EE
loc_B7E4:
    mov     bl, al
    jmp     short loc_B7EE
loc_B7E8:
    cmp     al, dh
    je      loc_B857
    mov     bl, al
loc_B7EE:
    xor     bh, bh
    shl     bx, 1
    jmp     word ptr cs:[bx + choice_table]
choice_table label byte
    dw offset choice_00
    dw offset choice_01
    dw offset choice_02
    dw offset choice_03
    dw offset choice_04
    dw offset choice_05

choice_00:
    mov     byte ptr [object_4B4F + 1], 1
    mov     byte ptr [object_4B87 + 1], 1
    mov     byte ptr [object_4BD1 + 1], 1
    jmp     near ptr loc_B8A3

choice_01:
    mov     byte ptr [object_4B3D + 1], 1
    mov     byte ptr [object_4B75 + 1], 1
    jmp     near ptr loc_B8A3

choice_02:
    mov     byte ptr [object_4B2B + 1], 1
    jmp     short loc_B8A3

choice_03:
    mov     byte ptr [object_4B58 + 1], 1
    mov     byte ptr [object_4B90 + 1], 1
    mov     byte ptr [object_4BDA + 1], 1
    jmp     short loc_B8A3

choice_04:
    mov     byte ptr [object_4B46 + 1], 1
    mov     byte ptr [object_4B7E + 1], 1
    mov     byte ptr [object_4BC8 + 1], 1
    jmp     short loc_B8A3

choice_05:
    mov     byte ptr [object_4B34 + 1], 1
    mov     byte ptr [object_4B6C + 1], 1
    jmp     short loc_B8A3
loc_B857:
    test    al, 1
    jne     loc_B880
    mov     byte ptr [object_4B4F + 1], 1
    mov     byte ptr [object_4B87 + 1], 1
    mov     byte ptr [object_4BD1 + 1], 1
    mov     byte ptr [object_4B2B + 1], 1
    mov     byte ptr [object_4B46 + 1], 1
    mov     byte ptr [object_4B7E + 1], 1
    mov     byte ptr [object_4BC8 + 1], 1
    jmp     short loc_B8A3
loc_B880:
    mov     byte ptr [object_4B3D + 1], 1
    mov     byte ptr [object_4B75 + 1], 1
    mov     byte ptr [object_4B58 + 1], 1
    mov     byte ptr [object_4B90 + 1], 1
    mov     byte ptr [object_4BDA + 1], 1
    mov     byte ptr [object_4B34 + 1], 1
    mov     byte ptr [object_4B6C + 1], 1
loc_B8A3:
    mov     byte ptr [objects_46 + 1], 1
    mov     byte ptr [actor_02], 3
    mov     word ptr [sequence_origin_x], 0E8h
    mov     word ptr [sequence_origin_y], 9Fh
    mov     word ptr [motion_track_x], offset track_AB1E
    mov     word ptr [motion_track_y], offset track_AB33
    mov     bx, offset queued_motion
    mov     word ptr [bx], offset actor_02
    mov     word ptr [bx + 2], 211h
    mov     word ptr [bx + 4], offset track_AB41
    mov     word ptr [bx + 6], offset track_AB4E
    mov     word ptr [bx + 8], offset track_AB57
    add     bx, 0Ah
    mov     word ptr [bx], offset actor_03
    mov     word ptr [bx + 2], 321Fh
    mov     word ptr [bx + 4], 1A2Fh
    add     bx, 0Ah
    mov     word ptr [bx], offset actor_04
    mov     word ptr [bx + 2], 321Fh
    mov     word ptr [bx + 4], 1A2Fh
    add     bx, 0Ah
    mov     word ptr [bx], offset actor_05
    mov     word ptr [bx + 2], 321Fh
    mov     word ptr [bx + 4], 1A2Fh
    add     bx, 0Ah
    mov     word ptr [bx], offset actor_06
    mov     word ptr [bx + 2], 321Fh
    mov     word ptr [bx + 4], 1A2Fh
    add     bx, 0Ah
    mov     word ptr [bx], offset actor_08
    mov     word ptr [bx + 2], 111h
    mov     word ptr [bx + 4], offset track_AB60
    mov     word ptr [bx + 8], offset track_AB63
    jmp     near ptr begin_motion
loc_B93D:
    cmp     byte ptr [actor_02 + 1], 9
    je      loc_B947
    jmp     near ptr loc_88A0
loc_B947:
    mov     word ptr [sequence_origin_x], 0E7h
    mov     word ptr [sequence_origin_y], 0B6h
    mov     word ptr [motion_track_x], offset track_AB9F
    mov     word ptr [motion_track_y], offset track_ABAA
    mov     word ptr [motion_frames], offset track_ABB0
    jmp     near ptr begin_motion
loc_B968:
    mov     ax, 97h
    call    remove_inventory_item
    mov     byte ptr [objects_47 + 2], 0Ch
    add     word ptr [object_4B07 + 5], 18h
    mov     byte ptr [object_4B10 + 1], 7
    mov     byte ptr [object_4B19 + 1], 7
    mov     byte ptr [actor_04], 7
    mov     byte ptr [actor_05], 7
    mov     word ptr [sequence_origin_x], 59h
    mov     word ptr [sequence_origin_y], 0B4h
    mov     word ptr [motion_track_x], offset track_96DE
    mov     word ptr [motion_track_y], offset track_96E7
    mov     bx, offset queued_motion
    mov     word ptr [bx], offset actor_02
    mov     word ptr [bx + 2], 209h
    mov     word ptr [bx + 4], offset track_ABB6
    add     bx, 0Ah
    mov     word ptr [bx], offset actor_03
    mov     word ptr [bx + 2], 209h
    mov     word ptr [bx + 8], offset track_ABC0
    add     word ptr [action_cursor], 5
    jmp     near ptr begin_motion
loc_B9CE:
    mov     word ptr [sequence_origin_x], 9Fh
    mov     word ptr [sequence_origin_y], 0A4h
    mov     word ptr [motion_track_x], offset track_ABC4
    mov     bx, offset queued_motion
    mov     word ptr [bx], offset actor_03
    mov     word ptr [bx + 2], 203h
    mov     word ptr [bx + 4], offset track_ABCA
    jmp     near ptr begin_motion
loc_B9F4:
    mov     ax, 93h
    call    remove_inventory_item
    jae     loc_B9FF
    jmp     near ptr loc_88A0
loc_B9FF:
    mov     ax, 98h
    call    remove_inventory_item
    mov     ax, 94h
    call    add_inventory_item
    mov     word ptr [player_track_x], offset track_96DE
    mov     word ptr [player_track_y], offset track_96E7
    add     word ptr [action_cursor], 5
    jmp     near ptr begin_motion
loc_BA1F:
    cmp     byte ptr [actor_02], 1
    je      loc_BA29
    jmp     near ptr loc_88A0
loc_BA29:
    mov     ax, 94h
    call    remove_inventory_item
    mov     byte ptr [objects_49 + 1], 0
    mov     word ptr [sequence_origin_x], 8Eh
    mov     word ptr [sequence_origin_y], 0A5h
    mov     word ptr [motion_track_x], offset track_ABD6
    mov     word ptr [motion_track_y], offset track_ABE1
    mov     bx, offset queued_motion
    mov     word ptr [bx], offset actor_05
    mov     word ptr [bx + 2], offset track_2805
    mov     word ptr [bx + 4], 1A32h
    add     bx, 0Ah
    mov     word ptr [bx], offset actor_02
    mov     word ptr [bx + 2], 211h
    mov     word ptr [bx + 4], offset track_ABE9
    add     word ptr [action_cursor], 5
    jmp     near ptr begin_motion
loc_BA76:
    cmp     byte ptr [actor_02], 0
    je      loc_BA80
    jmp     near ptr loc_88A0
loc_BA80:
    mov     word ptr [sequence_origin_x], 0ABh
    mov     word ptr [sequence_origin_y], 0A5h
    mov     word ptr [motion_track_x], offset track_ABFC
    mov     word ptr [motion_track_y], offset track_AC0A
    mov     word ptr [motion_frames], offset track_AC13
    add     word ptr [action_cursor], 5
    jmp     near ptr begin_motion
loc_BAA6:
    cmp     word ptr [current_room], 34h
    jne     loc_BB18
    cmp     byte ptr [actor_02], 1
    je      loc_BAB7
    jmp     near ptr loc_88A0
loc_BAB7:
    cmp     word ptr [actor_02 + 4], 59h
    je      loc_BAC1
    jmp     near ptr loc_88A0
loc_BAC1:
    add     word ptr [objects_52 + 5], 3Eh
    mov     word ptr [sequence_origin_x], 8Dh
    mov     word ptr [sequence_origin_y], 97h
    mov     word ptr [motion_track_x], offset track_AC1C
    mov     word ptr [motion_track_y], offset track_AC2A
    mov     word ptr [motion_frames], offset track_AC31
    mov     bx, offset queued_motion
    mov     word ptr [bx], offset actor_03
    mov     word ptr [bx + 2], 203h
    mov     word ptr [bx + 4], offset track_AC38
    mov     word ptr [bx + 8], offset track_AC3C
    add     bx, 0Ah
    mov     word ptr [bx], offset actor_02
    mov     word ptr [bx + 2], 109h
    mov     word ptr [bx + 4], offset track_AC49
    mov     word ptr [bx + 8], offset track_AC50
    add     word ptr [action_cursor], 5
    jmp     near ptr begin_motion
loc_BB18:
    cmp     word ptr [current_room], 37h
    je      loc_BB22
    jmp     near ptr loc_88A0
loc_BB22:
    cmp     byte ptr [actor_02], 1
    je      loc_BB2C
    jmp     near ptr loc_88A0
loc_BB2C:
    cmp     word ptr [actor_02 + 4], 59h
    je      loc_BB36
    jmp     near ptr loc_88A0
loc_BB36:
    add     word ptr [objects_55 + 5], 3Eh
    mov     word ptr [sequence_origin_x], 9Dh
    mov     word ptr [sequence_origin_y], 9Fh
    mov     word ptr [motion_track_x], offset track_AC1C
    mov     word ptr [motion_track_y], offset track_AC2A
    mov     word ptr [motion_frames], offset track_AC31
    mov     bx, offset queued_motion
    mov     word ptr [bx], offset actor_03
    mov     word ptr [bx + 2], 203h
    mov     word ptr [bx + 4], offset track_AC38
    mov     word ptr [bx + 8], offset track_AC3C
    add     bx, 0Ah
    mov     word ptr [bx], offset actor_02
    mov     word ptr [bx + 2], 109h
    mov     word ptr [bx + 4], offset track_AC41
    mov     word ptr [bx + 8], offset track_AC50
    add     word ptr [action_cursor], 5
    jmp     near ptr begin_motion
loc_BB8D:
    mov     ax, 96h
    mov     bl, 1Eh
    mov     si, offset actor_06
    jmp     near ptr loc_BC30
loc_BB98:
    mov     ax, 96h
    mov     bl, 1Eh
    mov     si, offset actor_07
    jmp     near ptr loc_BC30
loc_BBA3:
    mov     ax, 96h
    mov     bl, 1Eh
    mov     si, offset actor_08
    jmp     near ptr loc_BC30
loc_BBAE:
    mov     ax, 96h
    mov     bl, 1Eh
    mov     si, offset actor_09
    jmp     short loc_BC30
loc_BBB8:
    mov     ax, 99h
    mov     bl, 1Bh
    mov     si, offset actor_06
    jmp     short loc_BC30
loc_BBC2:
    mov     ax, 99h
    mov     bl, 1Bh
    mov     si, offset actor_07
    jmp     short loc_BC30
loc_BBCC:
    mov     ax, 99h
    mov     bl, 1Bh
    mov     si, offset actor_08
    jmp     short loc_BC30
loc_BBD6:
    mov     ax, 99h
    mov     bl, 1Bh
    mov     si, offset actor_09
    jmp     short loc_BC30
loc_BBE0:
    mov     ax, 9Ah
    mov     bl, 22h
    mov     si, offset actor_06
    jmp     short loc_BC30
loc_BBEA:
    mov     ax, 9Ah
    mov     bl, 22h
    mov     si, offset actor_07
    jmp     short loc_BC30
loc_BBF4:
    mov     ax, 9Ah
    mov     bl, 22h
    mov     si, offset actor_08
    jmp     short loc_BC30
loc_BBFE:
    mov     ax, 9Ah
    mov     bl, 22h
    mov     si, offset actor_09
    jmp     short loc_BC30
loc_BC08:
    mov     ax, 91h
    mov     bl, 0Eh
    mov     si, offset actor_06
    jmp     short loc_BC30
loc_BC12:
    mov     ax, 91h
    mov     bl, 0Eh
    mov     si, offset actor_07
    jmp     short loc_BC30
loc_BC1C:
    mov     ax, 91h
    mov     bl, 0Eh
    mov     si, offset actor_08
    jmp     short loc_BC30
loc_BC26:
    mov     ax, 91h
    mov     bl, 0Eh
    mov     si, offset actor_09
    jmp     short $+2
loc_BC30:
    cmp     byte ptr [si], 1
    jne     loc_BC38
    jmp     near ptr loc_88A0
loc_BC38:
    call    remove_inventory_item
    mov     word ptr [si + 0Eh], ax
    mov     byte ptr [si + 1], bl
    mov     byte ptr [si], 3
    mov     ax, word ptr [si + 2]
    mov     word ptr [sequence_origin_x], ax
    mov     ax, word ptr [si + 4]
    add     ax, 7
    mov     word ptr [sequence_origin_y], ax
    mov     word ptr [motion_track_x], offset track_96CF
    mov     word ptr [motion_track_y], offset track_96D8
    mov     bx, offset queued_motion
    mov     word ptr [bx], si
    mov     word ptr [bx + 2], 107h
    mov     word ptr [bx + 4], offset track_ACBE
    jmp     near ptr begin_motion
loc_BC71:
    cmp     byte ptr [actor_12], 0
    je      loc_BC7B
    jmp     near ptr loc_88A0
loc_BC7B:
    mov     ax, 95h
    call    remove_inventory_item
    mov     word ptr [sequence_origin_x], 0FBh
    mov     word ptr [sequence_origin_y], 0A3h
    mov     word ptr [motion_track_x], offset track_AC5A
    mov     word ptr [motion_track_y], offset track_AC76
    mov     word ptr [motion_frames], offset track_AC8B
    mov     bx, offset queued_motion
    mov     word ptr [bx], offset actor_17
    mov     word ptr [bx + 2], 80Fh
    mov     word ptr [bx + 8], offset track_ACA0
    add     bx, 0Ah
    mov     word ptr [bx], offset actor_18
    mov     word ptr [bx + 2], 403h
    mov     word ptr [bx + 4], offset track_ACA3
    mov     word ptr [bx + 6], offset track_ACB0
    add     bx, 0Ah
    mov     word ptr [bx], offset actor_19
    mov     word ptr [bx + 2], 403h
    mov     word ptr [bx + 4], offset track_ACB7
    add     word ptr [action_cursor], 5
    jmp     near ptr begin_motion
loc_BCDF:
    mov     word ptr [state_359A], 0
    mov     word ptr [state_0DFA], 0
    mov     word ptr [player_track_x], offset track_ACC2
    mov     word ptr [player_track_y], offset track_ACD8
    mov     word ptr [player_track_frames], offset track_ACE7
    jmp     near ptr begin_motion
loc_BD00:
    cmp     byte ptr [state_358C], 17h
    je      loc_BD0A
    jmp     near ptr loc_88A0
loc_BD0A:
    cmp     byte ptr [player_sprite], 1Dh
    je      loc_BD14
    jmp     near ptr loc_88A0
loc_BD14:
    mov     ax, 90h
    call    remove_inventory_item
    mov     word ptr [player_track_x], offset track_ACF6
    mov     word ptr [player_track_y], offset track_AD0E
    mov     word ptr [player_track_frames], offset track_AD21
    mov     word ptr [actor_02 + 16], offset track_AD34
    mov     byte ptr [actor_02 + 18], 0
    mov     byte ptr [actor_02 + 19], 1Dh
    mov     byte ptr [actor_02 + 20], 1
    mov     word ptr [actor_02 + 21], offset track_AD3A
    mov     byte ptr [actor_02 + 23], 0
    mov     byte ptr [actor_02 + 24], 1Dh
    mov     byte ptr [actor_02 + 25], 1
    mov     word ptr [actor_02 + 26], offset track_AD45
    mov     byte ptr [actor_02 + 28], 0
    mov     byte ptr [actor_02 + 29], 1Dh
    mov     byte ptr [actor_02 + 30], 1
    add     word ptr [action_cursor], 5
    jmp     near ptr begin_motion
loc_BD73:
    cmp     word ptr [state_35CE], 0
    jg      loc_BD7D
    jmp     near ptr loc_88A0
loc_BD7D:
    mov     word ptr [sequence_origin_x], 0F2h
    mov     word ptr [sequence_origin_y], 0A3h
    mov     word ptr [motion_track_x], offset track_AD53
    mov     word ptr [motion_track_y], offset track_AD61
    mov     word ptr [motion_frames], offset track_AD6C
    call    begin_motion
    add     al, 6
    cmp     ax, word ptr [state_35CE]
    jl      loc_BDBA
    mov     word ptr [motion_track_x], offset track_AD50
    mov     word ptr [motion_track_y], 0
    mov     word ptr [motion_frames], 0
    jmp     short loc_BDD6
loc_BDBA:
    mov     ax, 0A2h
    call    remove_inventory_item
    mov     bx, offset queued_motion
    mov     word ptr [bx], offset actor_04
    mov     word ptr [bx + 2], 107h
    mov     word ptr [bx + 4], 1A2Ch
    add     word ptr [action_cursor], 5
loc_BDD6:
    stc
    ret
loc_BDD8:
    cmp     word ptr [state_35CE], 0
    jg      loc_BDE2
    jmp     near ptr loc_88A0
loc_BDE2:
    mov     word ptr [sequence_origin_x], 0F2h
    mov     word ptr [sequence_origin_y], 0A3h
    mov     word ptr [motion_track_x], offset track_AD53
    mov     word ptr [motion_track_y], offset track_AD61
    mov     word ptr [motion_frames], offset track_AD6C
    call    begin_motion
    add     al, 6
    cmp     ax, word ptr [state_35CE]
    jl      loc_BE20
    mov     word ptr [motion_track_x], offset track_AD50
    mov     word ptr [motion_track_y], 0
    mov     word ptr [motion_frames], 0
    jmp     near ptr loc_BEA5
loc_BE20:
    mov     ax, 0A1h
    call    remove_inventory_item
    mov     bx, offset queued_motion
    mov     word ptr [bx], offset actor_04
    mov     word ptr [bx + 2], 107h
    mov     word ptr [bx + 4], offset track_AD77
    add     bx, 0Ah
    mov     word ptr [bx], offset actor_06
    mov     word ptr [bx + 2], 12Dh
    mov     word ptr [bx + 4], 1A2Ch
    add     bx, 0Ah
    mov     word ptr [bx], offset actor_03
    mov     word ptr [bx + 2], 211h
    mov     word ptr [bx + 4], offset track_AD9E
    add     bx, 0Ah
    mov     word ptr [bx], offset actor_02
    mov     word ptr [bx + 2], 213h
    mov     word ptr [bx + 4], offset track_ADA8
    mov     word ptr [bx + 6], offset track_ADB8
    mov     word ptr [bx + 8], offset track_ADBC
    add     bx, 0Ah
    mov     word ptr [bx], offset actor_08
    mov     word ptr [bx + 2], 22Dh
    mov     word ptr [bx + 4], offset track_ADCA
    add     bx, 0Ah
    mov     word ptr [bx], offset actor_07
    mov     word ptr [bx + 2], 22Bh
    mov     word ptr [bx + 4], offset track_ADC0
    mov     word ptr [bx + 6], offset track_ADC4
    mov     word ptr [bx + 8], offset track_ADC7
    add     word ptr [action_cursor], 5
loc_BEA5:
    stc
    ret
    db 0
