; Actors  /  CS:563Ah

; Action-bar callback. BX is the selected column. Carry controls the return to the menu
; dispatcher.
select_scene_object:
    shl     bx, 1
    mov     ax, word ptr [bx + menu_inventory]
    sub     ax, 1Ah
    cmp     ax, 2Fh
    je      loc_5671
    cmp     ax, 33h
    je      loc_5679
    cmp     ax, 34h
    je      loc_5679
    mov     bx, ax
    shl     bx, 1
    cmp     byte ptr [bx + state_524E], 1Fh
    jne     loc_5663
    inc     word ptr [action_cursor]
    jmp     short loc_5679
loc_5663:
    cmp     byte ptr [bx + state_524E], 22h
    jne     loc_5671
    add     word ptr [action_cursor], 2
    jmp     short loc_5679
loc_5671:
    call    add_inventory_item
    jae     loc_5679
    jmp     near ptr loc_88A0
loc_5679:
    cmp     ax, 1
    jne     loc_56A1
    mov     byte ptr [object_3621 + 1], 0
    mov     word ptr [actor_11 + 16], 1A2Eh
    mov     byte ptr [actor_11 + 18], 0
    mov     byte ptr [actor_11 + 19], 3
    mov     byte ptr [actor_11 + 20], 1
    mov     word ptr [player_track_x], offset track_9723
    jmp     near ptr begin_motion
loc_56A1:
    cmp     ax, 3
    jne     loc_56CB
    mov     byte ptr [object_360F + 1], 0
    mov     byte ptr [actor_09], 0
    mov     word ptr [sequence_origin_x], 0C8h
    mov     word ptr [sequence_origin_y], 9Dh
    mov     word ptr [motion_track_x], offset track_972C
    mov     word ptr [motion_track_y], offset track_9738
    jmp     near ptr begin_motion
loc_56CB:
    cmp     ax, 5
    jne     loc_56DC
    mov     si, offset actor_06
    mov     ax, 5
    mov     bx, 0FFFEh
    jmp     near ptr loc_615C
loc_56DC:
    cmp     ax, 6
    jne     loc_574E
    mov     ax, 7
    call    add_inventory_item
    mov     byte ptr [object_368F + 1], 0
    mov     word ptr [actor_06 + 21], offset track_97A2
    mov     al, byte ptr [actor_06 + 28]
    and     al, 3
    mov     byte ptr [actor_06 + 23], al
    mov     al, byte ptr [actor_06 + 19]
    mov     byte ptr [actor_06 + 24], al
    mov     al, byte ptr [actor_06 + 20]
    mov     byte ptr [actor_06 + 25], al
    mov     byte ptr [objects_01 + 1], 0
    mov     byte ptr [object_3674 + 1], 0
    mov     word ptr [actor_02 + 16], 1A2Eh
    mov     byte ptr [actor_02 + 18], 0
    mov     byte ptr [actor_02 + 19], 6
    mov     word ptr [actor_03 + 16], 1A2Eh
    mov     byte ptr [actor_03 + 18], 0
    mov     byte ptr [actor_03 + 19], 6
    mov     ax, word ptr [actor_02 + 2]
    add     ax, 0Bh
    mov     word ptr [sequence_origin_x], ax
    mov     word ptr [sequence_origin_y], 0ABh
    mov     word ptr [motion_track_x], offset track_96DE
    mov     word ptr [motion_track_y], offset track_96E7
    jmp     near ptr begin_motion
loc_574E:
    cmp     ax, 9
    jne     loc_577B
    mov     byte ptr [object_36A1 + 1], 0
    mov     byte ptr [actor_08], 0
    mov     ax, word ptr [actor_08 + 2]
    mov     word ptr [sequence_origin_x], ax
    mov     ax, word ptr [actor_08 + 4]
    add     ax, 2Ch
    mov     word ptr [sequence_origin_y], ax
    mov     word ptr [motion_track_x], offset track_96DE
    mov     word ptr [motion_track_y], offset track_96E7
    jmp     near ptr begin_motion
loc_577B:
    cmp     ax, 0Ah
    jne     loc_578C
    mov     si, offset actor_09
    mov     ax, 5
    mov     bx, 0FFFEh
    jmp     near ptr loc_615C
loc_578C:
    cmp     ax, 0Bh
    jne     loc_579D
    mov     si, offset actor_10
    mov     ax, 5
    mov     bx, 0FFFEh
    jmp     near ptr loc_615C
loc_579D:
    cmp     ax, 0Ch
    jne     loc_57AE
    mov     si, offset actor_11
    mov     ax, 5
    mov     bx, 0FFF9h
    jmp     near ptr loc_615C
loc_57AE:
    cmp     ax, 0Dh
    jne     loc_57E0
    mov     si, offset actor_12
    call    slot_index
    mov     byte ptr [si], 0
    mov     ax, word ptr [si + 2]
    add     ax, 5
    mov     word ptr [sequence_origin_x], ax
    mov     ax, word ptr [si + 4]
    add     ax, word ptr [si + 8]
    add     ax, 0Ch
    mov     word ptr [sequence_origin_y], ax
    mov     word ptr [motion_track_x], offset track_96CF
    mov     word ptr [motion_track_y], offset track_96D8
    jmp     near ptr begin_motion
loc_57E0:
    cmp     ax, 0Eh
    jne     loc_57F1
    mov     si, offset actor_13
    mov     ax, 5
    mov     bx, 0FFFEh
    jmp     near ptr loc_615C
loc_57F1:
    cmp     ax, 11h
    jne     loc_5802
    mov     si, offset actor_05
    mov     ax, 5
    mov     bx, 0FFFEh
    jmp     near ptr loc_615C
loc_5802:
    cmp     ax, 12h
    jne     loc_5827
    mov     si, offset actor_06
    mov     ax, word ptr [si + 10h]
    or      ax, word ptr [si + 15h]
    or      ax, word ptr [si + 1Ah]
    je      loc_581E
    mov     ax, 12h
    call    remove_inventory_item
    jmp     near ptr loc_88A0
loc_581E:
    mov     ax, 5
    mov     bx, 0FFFEh
    jmp     near ptr loc_615C
loc_5827:
    cmp     ax, 17h
    jne     loc_5838
    mov     si, offset actor_14
    mov     ax, 5
    mov     bx, 0FFFEh
    jmp     near ptr loc_615C
loc_5838:
    cmp     ax, 1Ah
    jne     loc_5849
    mov     si, offset actor_11
    mov     ax, 5
    mov     bx, 0FFFEh
    jmp     near ptr loc_615C
loc_5849:
    cmp     ax, 1Bh
    jne     loc_585A
    mov     si, offset actor_02
    mov     ax, 5
    mov     bx, 0FFFEh
    jmp     near ptr loc_615C
loc_585A:
    cmp     ax, 1Ch
    jne     loc_586B
    mov     si, offset actor_03
    mov     ax, 5
    mov     bx, 0FFFEh
    jmp     near ptr loc_615C
loc_586B:
    cmp     ax, 1Dh
    jne     loc_587C
    mov     si, offset actor_04
    mov     ax, 5
    mov     bx, 0FFFEh
    jmp     near ptr loc_615C
loc_587C:
    cmp     ax, 1Eh
    jne     loc_588D
    mov     si, offset actor_05
    mov     ax, 5
    mov     bx, 0FFFEh
    jmp     near ptr loc_615C
loc_588D:
    cmp     ax, 1Fh
    jne     loc_589E
    mov     si, offset actor_02
    mov     ax, 5
    mov     bx, 0FFFEh
    jmp     near ptr loc_615C
loc_589E:
    cmp     ax, 20h
    jne     loc_58AF
    mov     si, offset actor_03
    mov     ax, 5
    mov     bx, 0FFFEh
    jmp     near ptr loc_615C
loc_58AF:
    cmp     ax, 21h
    jne     loc_58C0
    mov     si, offset actor_04
    mov     ax, 5
    mov     bx, 0FFFEh
    jmp     near ptr loc_615C
loc_58C0:
    cmp     ax, 22h
    jne     loc_58D1
    mov     si, offset actor_05
    mov     ax, 5
    mov     bx, 0FFFEh
    jmp     near ptr loc_615C
loc_58D1:
    cmp     ax, 23h
    jne     loc_58E2
    mov     si, offset actor_06
    mov     ax, 5
    mov     bx, 0FFFEh
    jmp     near ptr loc_615C
loc_58E2:
    cmp     ax, 25h
    jne     loc_590B
    mov     ax, 40h
    call    has_inventory_item
    jb      loc_58F4
    call    reset_room_nine
    jmp     short loc_58FF
loc_58F4:
    mov     ax, 49h
    call    has_inventory_item
    jb      loc_58FF
    call    reset_room_nine
loc_58FF:
    mov     si, offset actor_12
    mov     ax, 5
    mov     bx, 0FFFEh
    jmp     near ptr loc_615C
loc_590B:
    cmp     ax, 26h
    jne     loc_591C
    mov     si, offset actor_02
    mov     ax, 5
    mov     bx, 0FFFEh
    jmp     near ptr loc_615C
loc_591C:
    cmp     ax, 27h
    jne     loc_592D
    mov     si, offset actor_03
    mov     ax, 5
    mov     bx, 0FFFEh
    jmp     near ptr loc_615C
loc_592D:
    cmp     ax, 28h
    jne     loc_593E
    mov     si, offset actor_04
    mov     ax, 5
    mov     bx, 0FFFEh
    jmp     near ptr loc_615C
loc_593E:
    cmp     ax, 29h
    jne     loc_594F
    mov     si, offset actor_05
    mov     ax, 5
    mov     bx, 0FFFEh
    jmp     near ptr loc_615C
loc_594F:
    cmp     ax, 2Ah
    jne     loc_5960
    mov     si, offset actor_06
    mov     ax, 5
    mov     bx, 0FFFEh
    jmp     near ptr loc_615C
loc_5960:
    cmp     ax, 2Bh
    jne     loc_5971
    mov     si, offset actor_02
    mov     ax, 5
    mov     bx, 0FFFEh
    jmp     near ptr loc_615C
loc_5971:
    cmp     ax, 2Ch
    jne     loc_5982
    mov     si, offset actor_03
    mov     ax, 5
    mov     bx, 0FFFEh
    jmp     near ptr loc_615C
loc_5982:
    cmp     ax, 2Dh
    jne     loc_5993
    mov     si, offset actor_04
    mov     ax, 5
    mov     bx, 0FFFEh
    jmp     near ptr loc_615C
loc_5993:
    cmp     ax, 2Eh
    jne     loc_59A4
    mov     si, offset actor_05
    mov     ax, 5
    mov     bx, 0FFFEh
    jmp     near ptr loc_615C
loc_59A4:
    cmp     ax, 2Fh
    jne     loc_59B5
    mov     si, offset actor_06
    mov     ax, 5
    mov     bx, 0FFFEh
    jmp     near ptr loc_615C
loc_59B5:
    cmp     ax, 31h
    jne     loc_59CC
    mov     word ptr [actor_03 + 14], 30h
    mov     si, offset actor_04
    mov     ax, 5
    mov     bx, 0FFF7h
    jmp     near ptr loc_61A7
loc_59CC:
    cmp     ax, 33h
    jne     loc_5A47
    mov     al, 1
    mov     bx, 9E3Eh
    mov     si, offset track_9EA2
    mov     di, offset actor_04
    mov     cx, 8
    call    position_object
    mov     word ptr [actor_04 + 16], offset track_97A7
    mov     byte ptr [actor_04 + 18], 0
    mov     byte ptr [actor_04 + 19], 1
    mov     byte ptr [actor_04 + 20], 1
    mov     word ptr [actor_04 + 21], offset track_97AE
    mov     byte ptr [actor_04 + 23], 0
    mov     byte ptr [actor_04 + 24], 1
    mov     byte ptr [actor_04 + 25], 1
    mov     word ptr [actor_04 + 26], offset track_97B0
    mov     byte ptr [actor_04 + 28], 0
    mov     byte ptr [actor_04 + 29], 1
    mov     byte ptr [actor_04 + 30], 1
    mov     word ptr [player_track_x], offset track_973D
    mov     word ptr [player_track_y], offset track_974B
    call    begin_motion
    mov     byte ptr [state_2C3E], 9
    mov     byte ptr [state_2C3F], 1
    mov     byte ptr [state_2C43], 9
    mov     byte ptr [state_2C44], 1
    jmp     near ptr loc_615A
loc_5A47:
    cmp     ax, 34h
    jne     loc_5A79
    mov     al, 1
    mov     bx, 9E3Eh
    mov     si, offset track_9EA2
    mov     di, offset actor_05
    mov     cx, 8
    call    position_object
    mov     al, 1
    mov     si, offset track_9E6A
    mov     di, offset player_slot
    mov     cx, 7
    call    position_object
    mov     byte ptr [actor_05], 0
    mov     word ptr [player_track_x], offset track_974E
    jmp     near ptr begin_motion
loc_5A79:
    cmp     ax, 35h
    je      loc_5A81
    jmp     near ptr loc_5B60
loc_5A81:
    cmp     byte ptr [actor_06 + 1], 11h
    je      loc_5A8B
    jmp     near ptr loc_5B4F
loc_5A8B:
    mov     byte ptr [state_3593], 0
    mov     ax, 35h
    call    remove_inventory_item
    mov     al, 1
    mov     bx, 9E3Eh
    mov     si, offset track_9E6A
    mov     di, offset actor_03
    mov     cx, 7
    call    position_object
    mov     byte ptr [actor_03], 0
    cmp     byte ptr [actor_04], 0
    je      loc_5AC9
    mov     byte ptr [actor_04], 0
    mov     al, 1
    mov     bx, 9E3Eh
    mov     si, offset track_9EA2
    mov     di, offset actor_04
    mov     cx, 8
    call    position_object
loc_5AC9:
    cmp     byte ptr [actor_05], 0
    je      loc_5AE6
    mov     byte ptr [actor_05], 0
    mov     al, 1
    mov     bx, 9E3Eh
    mov     si, offset track_9EA2
    mov     di, offset actor_05
    mov     cx, 8
    call    position_object
loc_5AE6:
    mov     al, 1
    mov     bx, 9E3Eh
    mov     si, offset track_9EA2
    mov     di, offset actor_06
    mov     cx, 8
    call    position_object
    mov     word ptr [actor_06 + 16], offset track_97BB
    mov     byte ptr [actor_06 + 18], 0
    mov     byte ptr [actor_06 + 19], 1
    mov     byte ptr [actor_06 + 20], 1
    mov     word ptr [actor_06 + 21], offset track_97C0
    mov     byte ptr [actor_06 + 23], 0
    mov     byte ptr [actor_06 + 24], 1
    mov     byte ptr [actor_06 + 25], 1
    mov     word ptr [actor_06 + 26], offset track_97C2
    mov     byte ptr [actor_06 + 28], 0
    mov     byte ptr [actor_06 + 29], 1
    mov     byte ptr [actor_06 + 30], 1
    mov     byte ptr [object_3D4D + 1], 1
    mov     byte ptr [object_3D4D + 2], 15h
    mov     word ptr [object_3D4D + 3], 0BCh
    mov     word ptr [object_3D4D + 5], 97h
    jmp     near ptr begin_motion
loc_5B4F:
    mov     byte ptr [object_3D4D + 1], 0
    mov     si, offset actor_06
    mov     ax, 5
    mov     bx, 0FFFEh
    jmp     near ptr loc_615C
loc_5B60:
    cmp     ax, 38h
    jne     loc_5BB1
    and     byte ptr [state_52BD], 0FDh
    mov     byte ptr [state_3593], 1
    mov     word ptr [actor_02 + 16], 1A34h
    mov     byte ptr [actor_02 + 18], 0
    mov     byte ptr [actor_02 + 20], 1
    mov     ax, word ptr [actor_02 + 2]
    add     ax, 5
    mov     word ptr [sequence_origin_x], ax
    mov     ax, word ptr [actor_02 + 4]
    add     ax, 2
    mov     word ptr [sequence_origin_y], ax
    mov     word ptr [motion_track_x], offset track_975A
    mov     word ptr [motion_track_y], offset track_9765
    mov     word ptr [motion_frames], offset track_976B
    call    begin_motion
    mov     ax, word ptr [state_359A]
    add     al, 6
    mov     byte ptr [actor_02 + 19], al
    jmp     near ptr loc_615A
loc_5BB1:
    cmp     ax, 39h
    jne     loc_5BDE
    mov     byte ptr [object_3E83 + 1], 0
    mov     si, offset actor_03
    mov     word ptr [si + 10h], 1A2Eh
    mov     byte ptr [si + 13h], 6
    mov     byte ptr [si + 12h], 0
    mov     byte ptr [si + 14h], 1
    mov     word ptr [player_track_x], offset track_96ED
    mov     word ptr [player_track_y], offset track_96C9
    jmp     near ptr begin_motion
loc_5BDE:
    cmp     ax, 40h
    jne     loc_5C2E
    mov     ax, 25h
    call    has_inventory_item
    jb      loc_5BF0
    call    reset_room_nine
    jmp     short loc_5BFB
loc_5BF0:
    mov     ax, 48h
    call    has_inventory_item
    jb      loc_5BFB
    call    reset_room_nine
loc_5BFB:
    mov     byte ptr [object_3F10 + 1], 0
    mov     byte ptr [actor_06], 0
    mov     ax, word ptr [actor_10 + 2]
    add     ax, 4
    mov     word ptr [sequence_origin_x], ax
    mov     ax, word ptr [actor_10 + 4]
    add     ax, 2Ah
    mov     word ptr [sequence_origin_y], ax
    mov     word ptr [motion_track_x], offset track_1AE1
    mov     word ptr [motion_track_y], offset track_1AF3
    call    begin_motion
    mov     byte ptr [state_3596], 1
    jmp     near ptr loc_615A
loc_5C2E:
    cmp     ax, 3Dh
    jne     loc_5C44
    and     byte ptr [state_52C7], 0FDh
    mov     si, offset actor_05
    mov     ax, 5
    mov     bx, 0FFFCh
    jmp     near ptr loc_615C
loc_5C44:
    cmp     ax, 4Bh
    jne     loc_5C8F
    mov     word ptr [actor_02 + 10], 0FFE7h
    mov     word ptr [actor_03 + 10], 0
    mov     word ptr [actor_03 + 16], 1A2Eh
    mov     byte ptr [actor_03 + 18], 0
    mov     byte ptr [actor_03 + 20], 1
    mov     ax, word ptr [actor_03 + 2]
    add     ax, 4
    mov     word ptr [sequence_origin_x], ax
    mov     ax, word ptr [actor_03 + 4]
    add     ax, word ptr [actor_03 + 8]
    mov     word ptr [sequence_origin_y], ax
    mov     word ptr [motion_track_x], offset track_9771
    mov     word ptr [motion_track_y], offset track_977F
    call    begin_motion
    add     al, 6
    mov     byte ptr [actor_03 + 19], al
    jmp     near ptr loc_615A
loc_5C8F:
    cmp     ax, 4Ch
    jne     loc_5CAF
    mov     si, offset actor_04
    cmp     word ptr [current_room], 15h
    jne     loc_5CA1
    mov     si, offset actor_03
loc_5CA1:
    mov     byte ptr [object_4131 + 1], 0
    mov     ax, 5
    mov     bx, 1
    jmp     near ptr loc_61A7
loc_5CAF:
    cmp     ax, 4Fh
    jne     loc_5CF6
    mov     byte ptr [actor_03], 0
    mov     byte ptr [objects_24 + 1], 0
    mov     byte ptr [object_41F4 + 1], 0
    mov     word ptr [actor_02 + 16], offset track_97D7
    mov     byte ptr [actor_02 + 18], 0
    mov     byte ptr [actor_02 + 20], 2
    mov     word ptr [sequence_origin_x], 80h
    mov     word ptr [sequence_origin_y], 97h
    mov     word ptr [motion_track_x], offset track_96DE
    mov     word ptr [motion_track_y], offset track_96E7
    call    begin_motion
    add     al, 6
    mov     byte ptr [actor_02 + 19], al
    jmp     near ptr loc_615A
loc_5CF6:
    cmp     ax, 56h
    jne     loc_5D07
    mov     si, offset actor_03
    mov     ax, 4
    mov     bx, 1
    jmp     near ptr loc_61A7
loc_5D07:
    cmp     ax, 57h
    jne     loc_5D1E
    mov     word ptr [actor_04 + 14], 0FFFFh
    mov     si, offset actor_04
    mov     ax, 5
    mov     bx, 2
    jmp     near ptr loc_61A7
loc_5D1E:
    cmp     ax, 5Fh
    jne     loc_5D2F
    mov     si, offset actor_16
    mov     ax, 5
    mov     bx, 0FFFEh
    jmp     near ptr loc_615C
loc_5D2F:
    cmp     ax, 64h
    jne     loc_5D40
    mov     si, offset actor_11
    mov     ax, 0Fh
    mov     bx, 0FFFCh
    jmp     near ptr loc_615C
loc_5D40:
    cmp     ax, 65h
    jne     loc_5D51
    mov     si, offset actor_10
    mov     ax, 23h
    mov     bx, 0FFFCh
    jmp     near ptr loc_615C
loc_5D51:
    cmp     ax, 6Dh
    jne     loc_5D62
    mov     si, offset actor_09
    mov     ax, 2Dh
    mov     bx, 0FFFCh
    jmp     near ptr loc_615C
loc_5D62:
    cmp     ax, 63h
    jne     loc_5D78
    mov     byte ptr [state_5314], 90h
    mov     si, offset actor_07
    mov     ax, 5
    mov     bx, 1
    jmp     near ptr loc_61A7
loc_5D78:
    cmp     ax, 69h
    jne     loc_5D89
    mov     si, offset actor_07
    mov     ax, 3
    mov     bx, 1
    jmp     near ptr loc_61A7
loc_5D89:
    cmp     ax, 6Ch
    jne     loc_5DA4
    cmp     byte ptr [actor_02], 0
    je      loc_5D98
    jmp     near ptr loc_6154
loc_5D98:
    mov     si, offset actor_03
    mov     ax, 2Dh
    mov     bx, 0FFEAh
    jmp     near ptr loc_615C
loc_5DA4:
    cmp     ax, 6Fh
    je      loc_5DAE
    cmp     ax, 70h
    jne     loc_5DBA
loc_5DAE:
    mov     si, offset actor_02
    mov     ax, 7
    mov     bx, 1
    jmp     near ptr loc_61A7
loc_5DBA:
    cmp     ax, 6Eh
    jne     loc_5DCB
    mov     si, offset actor_09
    mov     ax, 2Dh
    mov     bx, 0FFF4h
    jmp     near ptr loc_615C
loc_5DCB:
    cmp     ax, 73h
    jne     loc_5DDC
    mov     si, offset actor_04
    mov     ax, 5
    mov     bx, 0FFFEh
    jmp     near ptr loc_615C
loc_5DDC:
    cmp     ax, 75h
    jne     loc_5DF4
    mov     ax, 76h
    call    has_inventory_item
    mov     ax, 75h
    jb      loc_5DEF
    jmp     near ptr loc_6154
loc_5DEF:
    mov     si, offset actor_02
    jmp     short loc_5E0A
loc_5DF4:
    cmp     ax, 76h
    jne     loc_5E46
    mov     ax, 75h
    call    has_inventory_item
    mov     ax, 76h
    jb      loc_5E07
    jmp     near ptr loc_6154
loc_5E07:
    mov     si, offset actor_03
loc_5E0A:
    mov     ax, word ptr [si + 2]
    add     ax, 23h
    mov     word ptr [sequence_origin_x], ax
    mov     ax, word ptr [si + 4]
    add     ax, 2
    mov     word ptr [sequence_origin_y], ax
    mov     word ptr [motion_track_x], offset track_97EE
    mov     word ptr [motion_track_y], offset track_97FA
    mov     word ptr [motion_frames], offset track_9801
    mov     word ptr [si + 10h], 1A34h
    mov     byte ptr [si + 12h], 0
    mov     byte ptr [si + 14h], 2
    call    begin_motion
    add     al, 8
    mov     byte ptr [si + 13h], al
    jmp     near ptr loc_615A
loc_5E46:
    cmp     ax, 77h
    jne     loc_5E57
    mov     si, offset actor_04
    mov     ax, 5
    mov     bx, 0FFFEh
    jmp     near ptr loc_615C
loc_5E57:
    cmp     ax, 78h
    jne     loc_5E68
    mov     si, offset actor_15
    mov     ax, 5
    mov     bx, 1
    jmp     near ptr loc_61A7
loc_5E68:
    cmp     ax, 79h
    jne     loc_5E9A
    mov     si, offset actor_02
    call    slot_index
    mov     word ptr [si + 10h], 1A2Eh
    mov     byte ptr [si + 12h], 0
    mov     byte ptr [si + 14h], 1
    mov     word ptr [player_track_x], offset track_9808
    mov     word ptr [player_track_y], offset track_9814
    call    begin_motion
    mov     ax, word ptr [state_359A]
    add     al, 6
    mov     byte ptr [si + 13h], al
    jmp     near ptr loc_615A
loc_5E9A:
    cmp     ax, 7Ch
    jne     loc_5EAB
    mov     si, offset actor_09
    mov     ax, 5
    mov     bx, 1
    jmp     near ptr loc_61A7
loc_5EAB:
    cmp     ax, 7Dh
    jne     loc_5F06
    mov     byte ptr [object_4856 + 1], 0
    mov     ax, 215h
    sub     ax, word ptr [scroll_x]
    mov     word ptr [sequence_origin_x], ax
    mov     word ptr [sequence_origin_y], 92h
    mov     word ptr [motion_track_x], offset track_9789
    mov     word ptr [motion_track_y], offset track_9796
    mov     word ptr [motion_frames], offset track_979C
    mov     bx, offset queued_motion
    mov     word ptr [bx], offset actor_03
    mov     word ptr [bx + 2], 207h
    mov     word ptr [bx + 4], 1A2Eh
    add     bx, 0Ah
    mov     word ptr [bx], offset actor_04
    mov     word ptr [bx + 2], 209h
    mov     word ptr [bx + 4], offset track_97E2
    mov     word ptr [bx + 6], offset track_97E6
    mov     word ptr [bx + 8], offset track_97EA
    jmp     near ptr begin_motion
loc_5F06:
    cmp     ax, 80h
    jne     loc_5F20
    mov     si, offset actor_03
    cmp     word ptr [si + 10h], 0
    je      loc_5F17
    jmp     near ptr loc_6154
loc_5F17:
    mov     ax, 5
    mov     bx, 0FFFEh
    jmp     near ptr loc_615C
loc_5F20:
    cmp     ax, 7Fh
    jne     loc_5F31
    mov     si, offset actor_05
    mov     ax, 0Fh
    mov     bx, 0FFF9h
    jmp     near ptr loc_615C
loc_5F31:
    cmp     ax, 84h
    jne     loc_5F42
    mov     si, offset actor_04
    mov     ax, 5
    mov     bx, 0FFFEh
    jmp     near ptr loc_615C
loc_5F42:
    cmp     ax, 83h
    jne     loc_5F56
    call    check_item_83
    mov     si, offset actor_07
    mov     ax, 5
    mov     bx, 0FFFEh
    jmp     near ptr loc_615C
loc_5F56:
    cmp     ax, 86h
    jne     loc_5F67
    mov     si, offset actor_03
    mov     ax, 5
    mov     bx, 0FFFEh
    jmp     near ptr loc_615C
loc_5F67:
    cmp     ax, 8Ch
    jne     loc_5F8E
    mov     bx, offset queued_motion
    mov     word ptr [bx], offset actor_08
    mov     word ptr [bx + 2], 109h
    mov     word ptr [bx + 4], offset track_9819
    mov     word ptr [bx + 8], offset track_981C
    mov     si, offset actor_02
    mov     ax, 5
    mov     bx, 19h
    jmp     near ptr loc_61F2
loc_5F8E:
    cmp     ax, 8Dh
    jne     loc_5F9F
    mov     si, offset actor_07
    mov     ax, 9
    mov     bx, 3
    jmp     near ptr loc_61A7
loc_5F9F:
    cmp     ax, 90h
    jne     loc_5FB3
    call    check_items_98_9a
    mov     si, offset actor_05
    mov     ax, 5
    mov     bx, 21h
    jmp     near ptr loc_61F2
loc_5FB3:
    cmp     ax, 93h
    jne     loc_5FC4
    mov     si, offset actor_04
    mov     ax, 5
    mov     bx, 0FFFCh
    jmp     near ptr loc_615C
loc_5FC4:
    cmp     ax, 95h
    jne     loc_5FD8
    call    check_items_98_9a
    mov     si, offset actor_02
    mov     ax, 5
    mov     bx, 0FFF0h
    jmp     near ptr loc_615C
loc_5FD8:
    cmp     ax, 97h
    jne     loc_5FE9
    mov     si, offset actor_02
    mov     ax, 5
    mov     bx, 0FFFCh
    jmp     near ptr loc_615C
loc_5FE9:
    cmp     ax, 98h
    jne     loc_5FFD
    call    check_items_98_9a
    mov     si, offset actor_02
    mov     ax, 5
    mov     bx, 0FFFCh
    jmp     near ptr loc_615C
loc_5FFD:
    cmp     word ptr [current_room], 38h
    jne     loc_6062
    cmp     ax, word ptr [actor_06 + 14]
    jne     loc_600F
    mov     si, offset actor_06
    jmp     short loc_6028
loc_600F:
    cmp     ax, word ptr [actor_07 + 14]
    jne     loc_601A
    mov     si, offset actor_07
    jmp     short loc_6028
loc_601A:
    cmp     ax, word ptr [actor_09 + 14]
    jne     loc_6025
    mov     si, offset actor_09
    jmp     short loc_6028
loc_6025:
    mov     si, offset actor_08
loc_6028:
    cmp     ax, 96h
    jne     loc_6036
    mov     ax, 5
    mov     bx, 1
    jmp     near ptr loc_61A7
loc_6036:
    cmp     ax, 99h
    jne     loc_6044
    mov     ax, 5
    mov     bx, 1
    jmp     near ptr loc_61A7
loc_6044:
    cmp     ax, 91h
    jne     loc_6052
    mov     ax, 5
    mov     bx, 1
    jmp     near ptr loc_61A7
loc_6052:
    cmp     ax, 9Ah
    jne     loc_6060
    mov     ax, 5
    mov     bx, 1
    jmp     near ptr loc_61A7
loc_6060:
    jmp     short loc_60B2
loc_6062:
    cmp     ax, 96h
    jne     loc_6076
    call    check_items_98_9a
    mov     si, offset actor_02
    mov     ax, 5
    mov     bx, 0FFFCh
    jmp     near ptr loc_615C
loc_6076:
    cmp     ax, 99h
    jne     loc_608A
    call    check_items_98_9a
    mov     si, offset actor_02
    mov     ax, 5
    mov     bx, 0FFFBh
    jmp     near ptr loc_615C
loc_608A:
    cmp     ax, 91h
    jne     loc_609E
    call    check_items_98_9a
    mov     si, offset actor_04
    mov     ax, 5
    mov     bx, 21h
    jmp     near ptr loc_61F2
loc_609E:
    cmp     ax, 9Ah
    jne     loc_60B2
    call    check_items_98_9a
    mov     si, offset actor_02
    mov     ax, 5
    mov     bx, 0FFFEh
    jmp     near ptr loc_615C
loc_60B2:
    cmp     ax, 0A1h
    jne     loc_60C6
    call    grant_item_a2
    mov     si, offset actor_02
    mov     ax, 5
    mov     bx, 0FFFEh
    jmp     near ptr loc_615C
loc_60C6:
    cmp     ax, 0A4h
    jne     loc_60CE
    jmp     near ptr loc_62CF
loc_60CE:
    cmp     ax, 0A5h
    jne     loc_60E1
    mov     byte ptr [actor_03], 0
    mov     word ptr [player_track_x], offset track_9858
    jmp     near ptr begin_motion
loc_60E1:
    cmp     ax, 0AAh
    jne     loc_60F1
    mov     si, offset actor_11
    mov     ax, 5
    mov     bx, 0FFFEh
    jmp     short loc_615C
loc_60F1:
    cmp     ax, 0A7h
    jne     loc_6101
    mov     si, offset actor_12
    mov     ax, 5
    mov     bx, 0FFFEh
    jmp     short loc_615C
loc_6101:
    cmp     ax, 0A8h
    jne     loc_6111
    mov     si, offset actor_13
    mov     ax, 5
    mov     bx, 0FFFEh
    jmp     short loc_615C
loc_6111:
    cmp     ax, 0A9h
    jne     loc_6121
    mov     si, offset actor_14
    mov     ax, 5
    mov     bx, 0FFFEh
    jmp     short loc_615C
loc_6121:
    cmp     ax, 0ADh
    jne     loc_6131
    mov     si, offset actor_10
    mov     ax, 5
    mov     bx, 0FFFEh
    jmp     short loc_615C
loc_6131:
    cmp     ax, 0ABh
    jne     loc_6141
    mov     si, offset actor_09
    mov     ax, 5
    mov     bx, 0FFFEh
    jmp     short loc_615C
loc_6141:
    cmp     ax, 0AFh
    jne     loc_6154
    call    mark_item_flag
    mov     si, offset actor_02
    mov     ax, 5
    mov     bx, 1
    jmp     short loc_61A7
loc_6154:
    call    remove_inventory_item
    jmp     near ptr loc_88A0
loc_615A:
    stc
    ret
loc_615C:
    add     ax, word ptr [si + 2]
    mov     word ptr [sequence_origin_x], ax
    add     bx, word ptr [si + 4]
    add     bx, word ptr [si + 8]
    mov     word ptr [sequence_origin_y], bx
    call    slot_index
    mov     word ptr [si + 10h], 1A2Eh
    mov     byte ptr [si + 12h], 0
    mov     byte ptr [si + 14h], 1
    cmp     byte ptr [state_358C], 14h
    je      loc_6191
    mov     word ptr [motion_track_x], offset track_96C0
    mov     word ptr [motion_track_y], offset track_96C9
    jmp     short loc_619D
loc_6191:
    mov     word ptr [motion_track_x], offset track_96F6
    mov     word ptr [motion_track_y], offset track_96FF
loc_619D:
    call    begin_motion
    add     al, 6
    mov     byte ptr [si + 13h], al
    stc
    ret
loc_61A7:
    add     ax, word ptr [si + 2]
    mov     word ptr [sequence_origin_x], ax
    add     bx, word ptr [si + 4]
    add     bx, word ptr [si + 8]
    mov     word ptr [sequence_origin_y], bx
    call    slot_index
    mov     word ptr [si + 10h], 1A2Eh
    mov     byte ptr [si + 12h], 0
    mov     byte ptr [si + 14h], 1
    cmp     byte ptr [state_358C], 14h
    je      loc_61DC
    mov     word ptr [motion_track_x], offset track_96CF
    mov     word ptr [motion_track_y], offset track_96D8
    jmp     short loc_61E8
loc_61DC:
    mov     word ptr [motion_track_x], offset track_9705
    mov     word ptr [motion_track_y], offset track_970E
loc_61E8:
    call    begin_motion
    add     al, 6
    mov     byte ptr [si + 13h], al
    stc
    ret
loc_61F2:
    add     ax, word ptr [si + 2]
    mov     word ptr [sequence_origin_x], ax
    add     bx, word ptr [si + 4]
    add     bx, word ptr [si + 8]
    mov     word ptr [sequence_origin_y], bx
    call    slot_index
    mov     word ptr [si + 10h], 1A2Eh
    mov     byte ptr [si + 12h], 0
    mov     byte ptr [si + 14h], 1
    cmp     byte ptr [state_358C], 14h
    je      loc_6227
    mov     word ptr [motion_track_x], offset track_96DE
    mov     word ptr [motion_track_y], offset track_96E7
    jmp     short loc_6233
loc_6227:
    mov     word ptr [motion_track_x], offset track_96DE
    mov     word ptr [motion_track_y], offset track_96E7
loc_6233:
    call    begin_motion
    add     al, 6
    mov     byte ptr [si + 13h], al
    stc
    ret

; SI points at a 33-byte slot. Translate to the corresponding nine-byte object relative
; to the current room and clear its active byte.
slot_index:
    mov     ax, si
    sub     ax, 2C0Ah
    cwd
    mov     cx, 21h
    div     cx
    dec     ax
    dec     ax
    mov     dx, 9
    mul     dx
    mov     bx, word ptr [current_room]
    shl     bx, 1
    add     ax, word ptr [bx + room_objects]
    mov     bx, ax
    mov     byte ptr [bx + 1], 0
    ret

; Rewrite active states for the first objects of room index 9. BX walks the records.
reset_room_nine:
    mov     bx, word ptr [state_53C7]
    mov     byte ptr [bx + 1], 0
    add     bx, 9
    mov     byte ptr [bx + 1], 3
    add     bx, 9
    mov     byte ptr [bx + 1], 3
    add     bx, 9
    mov     byte ptr [bx + 1], 3
    add     bx, 9
    mov     byte ptr [bx + 1], 3
    ret

; Query inventory IDs 98h through 9Ah. Missing items skip subsequent changes. Updates
; inventory and puzzle flags.
check_items_98_9a:
    mov     ax, 99h
    call    has_inventory_item
    jb      loc_62C8
    mov     ax, 9Ah
    call    has_inventory_item
    jb      loc_62C8
    mov     ax, 98h
    call    has_inventory_item
    jb      loc_62C8
    mov     ax, 95h
    call    has_inventory_item
    jb      loc_62C8
    mov     ax, 96h
    call    has_inventory_item
    jb      loc_62C8
    mov     ax, 90h
    call    has_inventory_item
    jb      loc_62C8
    mov     ax, 91h
    call    has_inventory_item
    jb      loc_62C8
    mov     ax, 8Dh
    call    remove_inventory_item
    mov     byte ptr [object_4BAD + 1], 1
loc_62C8:
    ret

; Supply AX = A2h to add_inventory_item. Tail call preserves its carry result.
grant_item_a2:
    mov     ax, 0A2h
    jmp     near ptr add_inventory_item
loc_62CF:
    or      byte ptr [state_35C9], 4
    mov     byte ptr [objects_24 + 1], 3
    mov     ax, word ptr [actor_05 + 2]
    add     ax, 2
    mov     word ptr [sequence_origin_x], ax
    mov     ax, word ptr [actor_05 + 4]
    add     ax, word ptr [actor_05 + 8]
    mov     word ptr [sequence_origin_y], ax
    mov     word ptr [motion_track_x], offset track_985F
    mov     word ptr [motion_track_y], offset track_9872
    mov     word ptr [motion_frames], offset track_9878
    mov     bx, offset queued_motion
    mov     word ptr [bx], offset actor_05
    mov     word ptr [bx + 2], 107h
    mov     word ptr [bx + 4], 1A2Eh
    add     bx, 0Ah
    mov     word ptr [bx], offset actor_09
    mov     word ptr [bx + 2], 211h
    mov     word ptr [bx + 4], offset track_987C
    jmp     near ptr begin_motion

; Query item 83h and two object states. Conditionally activate the dependent object.
check_item_83:
    mov     ax, 83h
    call    has_inventory_item
    jb      loc_633E
    cmp     byte ptr [objects_42 + 1], 0
    jne     loc_633E
    cmp     byte ptr [objects_43 + 2], 13h
    je      loc_633E
    mov     byte ptr [objects_40 + 1], 1
loc_633E:
    ret

; Set bit zero of the item attribute at 53ADh. No register result.
mark_item_flag:
    or      byte ptr [state_53AD], 1
    ret
