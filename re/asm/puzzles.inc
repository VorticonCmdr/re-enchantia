; Puzzles  /  CS:2FCAh

; Action-bar callback. BX is the selected column. Carry controls the return to the menu
; dispatcher.
select_action_2FCA:
    shl     bx, 1
    mov     ax, word ptr [bx + menu_inventory]
    sub     ax, 1Ah
    cmp     ax, 17h
    jne     loc_300B
    cmp     byte ptr [actor_15], 1
    je      loc_2FE2
    jmp     near ptr loc_88A0
loc_2FE2:
    mov     word ptr [state_359A], 0
    mov     word ptr [state_0DFA], 0
    mov     word ptr [player_track_x], offset track_1AB2
    mov     word ptr [player_track_y], offset track_1AC3
    mov     word ptr [player_track_frames], 0
    call    begin_motion
    mov     byte ptr [state_3596], 1
    jmp     near ptr loc_3141
loc_300B:
    cmp     ax, 4Bh
    je      loc_3013
    jmp     near ptr loc_30D6
loc_3013:
    mov     byte ptr [objects_16 + 1], 0
    mov     byte ptr [object_3FC8 + 1], 0
    call    remove_inventory_item
    mov     ax, word ptr [actor_02 + 2]
    add     ax, 12h
    mov     word ptr [actor_04 + 2], ax
    mov     ax, word ptr [actor_02 + 4]
    add     ax, 4
    mov     word ptr [actor_04 + 4], ax
    and     byte ptr [actor_04], 0FDh
    mov     ax, word ptr [actor_02 + 2]
    add     ax, 4Ah
    mov     word ptr [sequence_origin_x], ax
    mov     ax, word ptr [actor_02 + 4]
    add     ax, 19h
    mov     word ptr [sequence_origin_y], ax
    mov     word ptr [motion_track_x], offset track_1AFE
    mov     word ptr [motion_track_y], offset track_1B13
    mov     word ptr [motion_frames], offset track_1B21
    mov     word ptr [actor_02 + 16], offset track_1DB4
    mov     byte ptr [actor_02 + 18], 0
    mov     byte ptr [actor_02 + 20], 2
    mov     word ptr [actor_02 + 21], offset track_1DB8
    mov     byte ptr [actor_02 + 23], 0
    mov     byte ptr [actor_02 + 25], 2
    mov     word ptr [actor_02 + 26], offset track_1DBC
    mov     byte ptr [actor_02 + 28], 0
    mov     byte ptr [actor_02 + 30], 2
    call    begin_motion
    add     al, 12h
    mov     byte ptr [actor_02 + 19], al
    mov     byte ptr [actor_02 + 24], al
    mov     byte ptr [actor_02 + 29], al
    mov     dl, al
    mov     bx, 1DC0h
    mov     si, word ptr [bx + 7]
    mov     cx, 28h
loc_30A4:
    mov     ax, 1Eh
    call    random_word
    add     ax, 0C8h
    mov     word ptr [bx + 3], ax
    mov     ax, 0Ah
    call    random_word
    add     ax, 0A0h
    mov     word ptr [bx + 5], ax
    mov     ax, 0Ah
    call    random_word
    add     al, dl
    mov     byte ptr [si + 10h], al
    mov     byte ptr [si + 8], al
    call    activate_object
    loop    loc_30A4
    add     word ptr [action_cursor], 5
    jmp     short loc_3141
loc_30D6:
    cmp     ax, 56h
    jne     loc_30DE
    jmp     near ptr loc_A46A
loc_30DE:
    cmp     ax, 68h
    jne     loc_30E6
    jmp     near ptr loc_A982
loc_30E6:
    cmp     ax, 86h
    jne     loc_30EE
    jmp     near ptr loc_B432
loc_30EE:
    cmp     ax, 7Fh
    jne     loc_30F6
    jmp     near ptr loc_B350
loc_30F6:
    cmp     ax, 8Dh
    jne     loc_30FE
    jmp     near ptr loc_BAA6
loc_30FE:
    cmp     ax, 94h
    jne     loc_3106
    jmp     near ptr loc_BA1F
loc_3106:
    cmp     ax, 0A1h
    jne     loc_310E
    jmp     near ptr loc_BDD8
loc_310E:
    cmp     ax, 0A5h
    jne     loc_3116
    jmp     near ptr loc_4502
loc_3116:
    cmp     ax, 0A8h
    jne     loc_311E
    jmp     near ptr loc_4555
loc_311E:
    cmp     ax, 0ADh
    jne     loc_3126
    jmp     near ptr loc_4730
loc_3126:
    cmp     ax, 0A9h
    jne     loc_312E
    jmp     near ptr loc_47D6
loc_312E:
    cmp     ax, 0ABh
    jne     loc_3136
    jmp     near ptr loc_4925
loc_3136:
    cmp     ax, 7Ch
    jne     loc_313E
    jmp     near ptr loc_49DA
loc_313E:
    jmp     near ptr loc_88A0
loc_3141:
    stc
    ret

; Action-bar callback. BX is the selected column. Carry controls the return to the menu
; dispatcher.
select_action_3143:
    shl     bx, 1
    mov     ax, word ptr [bx + menu_inventory]
    sub     ax, 1Ah
    cmp     ax, 18h
    jne     loc_3196
    cmp     byte ptr [actor_17 + 1], 0Ch
    je      loc_315B
    jmp     near ptr loc_88A0
loc_315B:
    mov     byte ptr [actor_17 + 19], 14h
    mov     byte ptr [actor_17 + 24], 14h
    mov     byte ptr [actor_17 + 29], 14h
    mov     ax, word ptr [actor_17 + 2]
    add     ax, 3Dh
    mov     word ptr [sequence_origin_x], ax
    mov     ax, word ptr [actor_17 + 4]
    add     ax, 15h
    mov     word ptr [sequence_origin_y], ax
    mov     word ptr [motion_track_x], offset track_225B
    mov     word ptr [motion_track_y], offset track_226C
    mov     word ptr [motion_frames], offset track_2276
    add     word ptr [action_cursor], 5
    jmp     near ptr begin_motion
loc_3196:
    cmp     ax, 3Bh
    jne     loc_320B
    mov     ax, 39h
    call    has_inventory_item
    jae     loc_31AE
    mov     ax, 46h
    call    has_inventory_item
    jae     loc_31AE
    jmp     near ptr loc_88A0
loc_31AE:
    mov     word ptr [player_track_x], offset track_2280
    mov     word ptr [player_track_y], offset track_228D
    mov     word ptr [player_track_frames], offset track_2293
    mov     byte ptr [objects_11 + 2], 7
    mov     bx, word ptr [objects_11 + 7]
    mov     word ptr [bx], 0FFF4h
    mov     word ptr [actor_02 + 10], 0FFF4h
    mov     word ptr [objects_11 + 3], 85h
    mov     word ptr [objects_11 + 5], 6Eh
    mov     byte ptr [object_3E8C + 2], 0Bh
    and     byte ptr [object_3E8C + 1], 0FDh
    mov     bx, word ptr [object_3E8C + 7]
    mov     word ptr [bx], 0FFFCh
    mov     word ptr [actor_04 + 10], 0FFFCh
    mov     ax, word ptr [actor_04 + 2]
    mov     word ptr [object_3E8C + 3], ax
    mov     ax, word ptr [actor_04 + 4]
    mov     word ptr [object_3E8C + 5], ax
    add     word ptr [action_cursor], 5
    jmp     near ptr begin_motion
loc_320B:
    cmp     ax, 3Ch
    jne     loc_324C
    cmp     byte ptr [state_358C], 0Eh
    jne     loc_321A
    jmp     near ptr loc_88A0
loc_321A:
    mov     word ptr [actor_02 + 10], 0FFECh
    mov     ax, word ptr [actor_02 + 2]
    add     ax, 0FFEEh
    mov     word ptr [sequence_origin_x], ax
    mov     ax, word ptr [actor_02 + 4]
    add     ax, 0B7h
    mov     word ptr [sequence_origin_y], ax
    mov     word ptr [motion_track_x], offset track_2299
    mov     word ptr [motion_track_y], offset track_22AB
    mov     word ptr [motion_frames], offset track_22B1
    add     word ptr [action_cursor], 5
    jmp     near ptr begin_motion
loc_324C:
    cmp     ax, 5Ch
    jne     loc_3280
    cmp     word ptr [actor_05 + 4], 4Ch
    jne     loc_325B
    jmp     near ptr loc_88A0
loc_325B:
    mov     ax, 1D5h
    sub     ax, word ptr [scroll_x]
    mov     word ptr [sequence_origin_x], ax
    mov     word ptr [sequence_origin_y], 70h
    mov     word ptr [motion_track_x], offset track_22B8
    mov     word ptr [motion_track_y], offset track_22D0
    mov     word ptr [motion_frames], offset track_22E3
    jmp     near ptr begin_motion
loc_3280:
    cmp     ax, 60h
    jne     loc_32C1
    mov     ax, 637h
    sub     ax, word ptr [scroll_x]
    sub     ax, word ptr [player_x]
    jge     loc_3294
    neg     ax
loc_3294:
    cmp     ax, 1Eh
    jle     loc_329C
    jmp     near ptr loc_88A0
loc_329C:
    mov     ax, 63Eh
    sub     ax, word ptr [scroll_x]
    mov     word ptr [sequence_origin_x], ax
    mov     word ptr [sequence_origin_y], 71h
    mov     word ptr [motion_track_x], offset track_22F0
    mov     word ptr [motion_track_y], offset track_2356
    mov     word ptr [motion_frames], offset track_23BB
    jmp     near ptr begin_motion
loc_32C1:
    cmp     ax, 87h
    jne     loc_32C9
    jmp     near ptr loc_B579
loc_32C9:
    cmp     ax, 92h
    jne     loc_32D1
    jmp     near ptr loc_BA76
loc_32D1:
    cmp     ax, 0A0h
    jne     loc_32D9
    jmp     near ptr loc_BCDF
loc_32D9:
    jmp     near ptr loc_88A0

; Action-bar callback. BX is the selected column. Carry controls the return to the menu
; dispatcher.
cancel_action:
    stc
    ret

; Action-bar callback. BX is the selected column. Carry controls the return to the menu
; dispatcher.
select_inventory:
    shl     bx, 1
    mov     ax, word ptr [bx + menu_inventory]
    sub     ax, 17h
    cmp     ax, 0
    je      loc_32EF
    jmp     near ptr loc_3550
loc_32EF:
    cmp     word ptr [current_room], 0
    je      loc_32F9
    jmp     near ptr loc_337D
loc_32F9:
    cmp     byte ptr [object_3606 + 1], 0
    jne     loc_3303
    jmp     near ptr loc_3545
loc_3303:
    mov     word ptr [player_track_x], offset track_241A
    mov     word ptr [actor_08 + 16], offset track_2495
    mov     byte ptr [actor_08 + 18], 0
    mov     byte ptr [actor_08 + 19], 1
    mov     word ptr [actor_08 + 21], offset track_24DC
    mov     byte ptr [actor_08 + 23], 0
    mov     byte ptr [actor_08 + 24], 2Ah
    mov     word ptr [actor_08 + 26], offset track_24F7
    mov     byte ptr [actor_08 + 28], 0
    mov     byte ptr [actor_08 + 29], 2Ah
    mov     word ptr [actor_05 + 16], offset track_2512
    mov     byte ptr [actor_05 + 19], 28h
    mov     word ptr [actor_05 + 21], offset track_2521
    mov     byte ptr [actor_05 + 24], 28h
    mov     word ptr [actor_11 + 16], offset track_252C
    mov     byte ptr [actor_11 + 19], 54h
    mov     word ptr [actor_11 + 21], offset track_2537
    mov     byte ptr [actor_11 + 24], 56h
    mov     word ptr [actor_11 + 26], offset track_254B
    mov     byte ptr [actor_11 + 29], 56h
    mov     byte ptr [object_3606 + 1], 0
    mov     byte ptr [object_3621 + 1], 0
    jmp     near ptr begin_motion
loc_337D:
    cmp     word ptr [current_room], 25h
    je      loc_3387
    jmp     near ptr loc_34D9
loc_3387:
    cmp     byte ptr [actor_15], 3
    je      loc_3391
    jmp     near ptr loc_88A0
loc_3391:
    mov     word ptr [sequence_origin_x], 9Fh
    mov     word ptr [sequence_origin_y], 0B0h
    mov     word ptr [player_track_x], 0
    mov     word ptr [motion_track_x], offset track_262E
    mov     word ptr [motion_track_y], offset track_263F
    mov     byte ptr [object_4793 + 1], 1
    mov     byte ptr [objects_37 + 1], 0
    mov     byte ptr [object_4727 + 1], 0
    mov     byte ptr [object_4730 + 1], 0
    mov     byte ptr [object_4739 + 1], 0
    mov     byte ptr [object_4742 + 1], 0
    mov     byte ptr [object_474B + 1], 0
    mov     byte ptr [object_4754 + 1], 0
    mov     byte ptr [object_475D + 1], 0
    mov     byte ptr [object_4766 + 1], 0
    mov     byte ptr [object_476F + 1], 0
    mov     byte ptr [object_4778 + 1], 0
    mov     byte ptr [object_4781 + 1], 0
    mov     byte ptr [object_478A + 1], 0
    mov     word ptr [actor_15 + 16], 1A2Ch
    mov     byte ptr [actor_15 + 18], 0
    mov     byte ptr [actor_15 + 20], 1
    mov     word ptr [actor_02 + 16], offset track_2647
    mov     word ptr [actor_03 + 16], 1A2Eh
    mov     word ptr [actor_04 + 16], offset track_2647
    mov     word ptr [actor_05 + 16], offset track_2647
    mov     word ptr [actor_06 + 16], 1A2Eh
    mov     word ptr [actor_07 + 16], offset track_2647
    mov     word ptr [actor_08 + 16], 1A2Eh
    mov     word ptr [actor_09 + 16], 1A2Eh
    mov     word ptr [actor_10 + 16], offset track_2647
    mov     word ptr [actor_11 + 16], 1A2Eh
    mov     word ptr [actor_12 + 16], 1A2Eh
    mov     word ptr [actor_13 + 16], 1A2Eh
    mov     word ptr [actor_14 + 16], offset track_2647
    mov     word ptr [actor_02 + 26], offset track_2658
    mov     word ptr [actor_03 + 26], offset track_2658
    mov     word ptr [actor_04 + 26], offset track_2658
    mov     word ptr [actor_05 + 26], offset track_2663
    mov     word ptr [actor_06 + 26], offset track_266D
    mov     word ptr [actor_07 + 26], offset track_2663
    mov     word ptr [actor_08 + 26], offset track_266D
    mov     word ptr [actor_09 + 26], offset track_2663
    call    begin_motion
    add     al, 4
    mov     byte ptr [actor_02 + 29], al
    mov     byte ptr [actor_03 + 29], al
    mov     byte ptr [actor_04 + 29], al
    mov     byte ptr [actor_05 + 29], al
    mov     byte ptr [actor_06 + 29], al
    mov     byte ptr [actor_07 + 29], al
    mov     byte ptr [actor_08 + 29], al
    mov     byte ptr [actor_09 + 29], al
    add     al, 5
    mov     byte ptr [actor_15 + 19], al
    mov     byte ptr [actor_10 + 19], al
    mov     byte ptr [actor_11 + 19], al
    mov     byte ptr [actor_12 + 19], al
    mov     byte ptr [actor_13 + 19], al
    mov     byte ptr [actor_14 + 19], al
    inc     al
    mov     byte ptr [actor_05 + 19], al
    mov     byte ptr [actor_07 + 19], al
    mov     byte ptr [actor_09 + 19], al
    inc     al
    inc     al
    mov     byte ptr [actor_06 + 19], al
    mov     byte ptr [actor_08 + 19], al
    inc     al
    mov     byte ptr [actor_03 + 19], al
    inc     al
    mov     byte ptr [actor_02 + 19], al
    mov     byte ptr [actor_04 + 19], al
    jmp     near ptr loc_3848
loc_34D9:
    cmp     word ptr [current_room], 28h
    jne     loc_3545
    cmp     word ptr [player_y], 48h
    jg      loc_3545
    mov     ax, word ptr [player_x]
    add     ax, word ptr [scroll_x]
    cmp     ax, 0F0h
    jg      loc_3545
    mov     word ptr [state_358D], 0
    mov     ax, 65h
    call    remove_inventory_item
    mov     ax, 46h
    call    remove_inventory_item
    mov     ax, 0A5h
    sub     ax, word ptr [scroll_x]
    mov     word ptr [sequence_origin_x], ax
    mov     word ptr [sequence_origin_y], 72h
    mov     word ptr [motion_track_x], offset track_2675
    mov     word ptr [motion_track_y], offset track_268D
    mov     word ptr [motion_frames], offset track_269C
    mov     bx, offset queued_motion
    mov     word ptr [bx], offset actor_05
    mov     word ptr [bx + 2], 80Bh
    mov     word ptr [bx + 4], offset track_26AC
    mov     word ptr [bx + 6], offset track_26D7
    mov     word ptr [bx + 8], offset track_26E5
    jmp     near ptr begin_motion
loc_3545:
    mov     al, 0
    mov     si, offset player_slot
    call    dispatch_sound
    jmp     near ptr loc_3848
loc_3550:
    cmp     ax, 1
    je      loc_3558
    jmp     near ptr loc_3809
loc_3558:
    cmp     word ptr [current_room], 3
    jne     loc_358A
    mov     ax, word ptr [player_x]
    sub     ax, word ptr [actor_07 + 2]
    jge     loc_356A
    neg     ax
loc_356A:
    cmp     ax, 40h
    jl      loc_3572
    jmp     near ptr loc_37FF
loc_3572:
    mov     word ptr [actor_13 + 16], 1A2Fh
    mov     byte ptr [actor_13 + 18], 0
    mov     byte ptr [actor_13 + 19], 1
    mov     byte ptr [actor_13 + 20], 28h
    jmp     near ptr loc_37FF
loc_358A:
    cmp     word ptr [current_room], 16h
    jne     loc_35B3
    cmp     byte ptr [actor_02], 1
    je      loc_359B
    jmp     near ptr loc_37FF
loc_359B:
    mov     word ptr [actor_06 + 16], 1A2Fh
    mov     byte ptr [actor_06 + 18], 0
    mov     byte ptr [actor_06 + 19], 1
    mov     byte ptr [actor_06 + 20], 28h
    jmp     near ptr loc_37FF
loc_35B3:
    cmp     word ptr [current_room], 18h
    jne     loc_35DC
    cmp     byte ptr [actor_02], 1
    je      loc_35C4
    jmp     near ptr loc_37FF
loc_35C4:
    mov     word ptr [actor_05 + 16], 1A2Fh
    mov     byte ptr [actor_05 + 18], 0
    mov     byte ptr [actor_05 + 19], 1
    mov     byte ptr [actor_05 + 20], 28h
    jmp     near ptr loc_37FF
loc_35DC:
    cmp     word ptr [current_room], 1Ah
    jne     loc_35FB
    mov     word ptr [actor_03 + 16], 1A2Fh
    mov     byte ptr [actor_03 + 18], 0
    mov     byte ptr [actor_03 + 19], 1
    mov     byte ptr [actor_03 + 20], 28h
    jmp     near ptr loc_37FF
loc_35FB:
    cmp     word ptr [current_room], 1Dh
    jne     loc_361A
    mov     word ptr [actor_03 + 16], 1A2Fh
    mov     byte ptr [actor_03 + 18], 0
    mov     byte ptr [actor_03 + 19], 1
    mov     byte ptr [actor_03 + 20], 28h
    jmp     near ptr loc_37FF
loc_361A:
    cmp     word ptr [current_room], 1Fh
    je      loc_3624
    jmp     near ptr loc_372A
loc_3624:
    test    byte ptr [state_35C9], 1
    je      loc_3636
    mov     word ptr [motion_track_y], offset track_247A
    mov     bx, offset queued_motion
    jmp     short loc_365F
loc_3636:
    or      byte ptr [state_35C9], 1
    mov     byte ptr [objects_24 + 1], 3
    mov     byte ptr [object_41F4 + 1], 3
    mov     word ptr [motion_track_y], offset track_2442
    mov     bx, offset queued_motion
    mov     word ptr [bx], offset actor_03
    mov     word ptr [bx + 2], offset track_1E0B
    mov     word ptr [bx + 4], offset track_256C
    add     bx, 0Ah
loc_365F:
    mov     word ptr [sequence_origin_x], 7Bh
    mov     word ptr [sequence_origin_y], 0BAh
    mov     word ptr [motion_track_x], offset track_241D
    mov     word ptr [motion_frames], offset track_245D
    mov     word ptr [bx], offset actor_02
    mov     word ptr [bx + 2], 10Bh
    mov     word ptr [bx + 4], offset track_2571
    add     bx, 0Ah
    mov     word ptr [bx], offset actor_04
    mov     word ptr [bx + 2], 247h
    mov     word ptr [bx + 4], offset track_25E0
    mov     word ptr [bx + 6], offset track_25E6
    mov     word ptr [bx + 8], offset track_25EC
    add     bx, 0Ah
    mov     word ptr [bx], offset actor_05
    mov     word ptr [bx + 2], 247h
    mov     word ptr [bx + 4], offset track_25E0
    mov     word ptr [bx + 6], offset track_25F2
    mov     word ptr [bx + 8], offset track_25F8
    add     bx, 0Ah
    mov     word ptr [bx], offset actor_06
    mov     word ptr [bx + 2], 247h
    mov     word ptr [bx + 4], offset track_25E0
    mov     word ptr [bx + 6], offset track_25FE
    mov     word ptr [bx + 8], offset track_2604
    add     bx, 0Ah
    mov     word ptr [bx], offset actor_07
    mov     word ptr [bx + 2], 247h
    mov     word ptr [bx + 4], offset track_25E0
    mov     word ptr [bx + 6], offset track_260A
    mov     word ptr [bx + 8], offset track_2610
    add     bx, 0Ah
    mov     word ptr [bx], offset actor_08
    mov     word ptr [bx + 2], 247h
    mov     word ptr [bx + 4], offset track_25E0
    mov     word ptr [bx + 6], offset track_2616
    mov     word ptr [bx + 8], offset track_261C
    add     bx, 0Ah
    mov     word ptr [bx], offset actor_09
    mov     word ptr [bx + 2], 273h
    mov     word ptr [bx + 4], offset track_25E0
    mov     word ptr [bx + 6], offset track_2622
    mov     word ptr [bx + 8], offset track_2628
    jmp     near ptr begin_motion
loc_372A:
    cmp     word ptr [current_room], 20h
    jne     loc_3766
    cmp     byte ptr [actor_02], 1
    je      loc_373B
    jmp     near ptr loc_37FF
loc_373B:
    mov     ax, word ptr [actor_02 + 2]
    sub     ax, word ptr [player_x]
    jge     loc_3746
    neg     ax
loc_3746:
    cmp     ax, 40h
    jle     loc_374E
    jmp     near ptr loc_37FF
loc_374E:
    mov     word ptr [actor_08 + 16], 1A2Fh
    mov     byte ptr [actor_08 + 18], 0
    mov     byte ptr [actor_08 + 19], 1
    mov     byte ptr [actor_08 + 20], 28h
    jmp     near ptr loc_37FF
loc_3766:
    cmp     word ptr [current_room], 29h
    jne     loc_37A8
    cmp     byte ptr [actor_02], 1
    je      loc_3777
    jmp     near ptr loc_37FF
loc_3777:
    cmp     byte ptr [actor_02 + 1], 11h
    je      loc_3781
    jmp     near ptr loc_37FF - 10000h    ; force E9, same 16-bit IP
loc_3781:
    mov     ax, word ptr [player_x]
    sub     ax, word ptr [actor_02 + 2]
    jge     loc_378C
    neg     ax
loc_378C:
    cmp     ax, 40h
    ja      loc_37FF
    mov     word ptr [actor_06 + 16], 1A2Fh
    mov     byte ptr [actor_06 + 18], 0
    mov     byte ptr [actor_06 + 19], 1
    mov     byte ptr [actor_06 + 20], 28h
    jmp     short loc_37FF
loc_37A8:
    cmp     word ptr [current_room], 2Ah
    jne     loc_37FF
    cmp     byte ptr [objects_42 + 1], 0
    je      loc_37FF
    mov     ax, word ptr [player_x]
    sub     ax, word ptr [actor_02 + 2]
    jge     loc_37C1
    neg     ax
loc_37C1:
    cmp     ax, 40h
    jg      loc_37FF
    mov     byte ptr [objects_42 + 1], 0
    mov     byte ptr [object_4917 + 1], 0
    mov     word ptr [actor_02 + 16], offset track_26F3
    mov     byte ptr [actor_02 + 18], 0
    mov     byte ptr [actor_02 + 19], 7
    mov     byte ptr [actor_02 + 20], 2
    mov     word ptr [actor_02 + 26], offset track_2702
    mov     byte ptr [actor_02 + 28], 0
    mov     byte ptr [actor_02 + 29], 7
    mov     byte ptr [actor_02 + 30], 2
    call    check_item_83
    jmp     short $+2
loc_37FF:
    mov     al, 1
    mov     si, offset player_slot
    call    dispatch_sound
    jmp     short loc_3848
loc_3809:
    cmp     ax, 2
    jne     loc_3848
    mov     word ptr [state_523D], 0FFFFh
    mov     word ptr [actor_24 + 16], 1A2Ch
    mov     byte ptr [actor_24 + 18], 0
    mov     byte ptr [actor_24 + 19], 5
    mov     byte ptr [actor_24 + 20], 1
    mov     word ptr [actor_25 + 16], offset track_2561
    mov     byte ptr [actor_25 + 18], 0
    mov     byte ptr [actor_25 + 19], 1
    mov     byte ptr [actor_25 + 20], 4
    mov     al, 13h
    mov     si, offset player_slot
    call    dispatch_sound
    jmp     short $+2
loc_3848:
    stc
    ret

; Action-bar callback. BX is the selected column. Carry controls the return to the menu
; dispatcher.
select_action_384A:
    shl     bx, 1
    mov     ax, word ptr [bx + menu_inventory]
    sub     ax, 1Ah
    cmp     ax, 8
    jne     loc_389F
    mov     ax, word ptr [actor_04 + 2]
    mov     word ptr [sequence_origin_x], ax
    mov     word ptr [sequence_origin_y], 0A0h
    mov     word ptr [motion_track_x], offset track_1AA1
    mov     word ptr [motion_track_y], offset track_1AAC
    mov     bx, offset queued_motion
    mov     word ptr [bx], offset actor_04
    mov     word ptr [bx + 2], 209h
    mov     word ptr [bx + 4], offset track_1BE0
    mov     word ptr [bx + 6], offset track_1BE9
    mov     word ptr [bx + 8], offset track_1BF1
    add     bx, 0Ah
    mov     word ptr [bx], offset actor_05
    mov     word ptr [bx + 2], 213h
    mov     word ptr [bx + 4], offset track_1BD1
    jmp     near ptr begin_motion
loc_389F:
    cmp     ax, 10h
    jne     loc_38D3
    mov     ax, word ptr [actor_04 + 2]
    add     ax, 4
    mov     word ptr [sequence_origin_x], ax
    mov     ax, word ptr [actor_04 + 4]
    mov     word ptr [sequence_origin_y], ax
    mov     word ptr [motion_track_x], offset track_1A84
    mov     word ptr [motion_track_y], offset track_1A96
    mov     bx, offset queued_motion
    mov     word ptr [bx], offset actor_05
    mov     word ptr [bx + 2], 207h
    mov     word ptr [bx + 4], offset track_1BFA
    jmp     near ptr begin_motion
loc_38D3:
    cmp     ax, 3Eh
    jne     loc_3934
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
    jne     loc_3908
    jmp     near ptr loc_3B51
loc_3908:
    mov     ax, word ptr [player_x]
    mov     word ptr [actor_02 + 2], ax
    mov     ax, word ptr [player_y]
    add     ax, 0FFE2h
    mov     word ptr [actor_02 + 4], ax
    mov     word ptr [actor_02 + 16], offset track_1DB0
    mov     byte ptr [actor_02 + 18], 0
    mov     byte ptr [actor_02 + 19], 1
    mov     byte ptr [actor_02 + 20], 0Ah
    or      byte ptr [actor_04], 4
    jmp     near ptr loc_3B51
loc_3934:
    cmp     ax, 41h
    jne     loc_399A
    mov     ax, word ptr [player_x]
    mov     word ptr [actor_02 + 2], ax
    mov     ax, word ptr [player_y]
    add     ax, 0FFE2h
    mov     word ptr [actor_02 + 4], ax
    mov     word ptr [actor_02 + 16], offset track_1DA8
    mov     byte ptr [actor_02 + 18], 0
    mov     byte ptr [actor_02 + 19], 1
    mov     byte ptr [actor_02 + 20], 0Ah
    mov     ax, word ptr [actor_07 + 2]
    add     ax, 13h
    mov     word ptr [sequence_origin_x], ax
    mov     ax, word ptr [actor_07 + 4]
    add     ax, 2Ah
    mov     word ptr [sequence_origin_y], ax
    mov     word ptr [motion_track_x], offset track_1ACF
    mov     word ptr [motion_track_y], offset track_1AF3
    test    byte ptr [actor_04], 2
    jne     loc_3985
    jmp     near ptr begin_motion
loc_3985:
    mov     word ptr [actor_04 + 16], offset track_1CF6
    mov     word ptr [actor_04 + 21], offset track_1D67
    mov     word ptr [actor_04 + 26], offset track_1CB5
    jmp     near ptr begin_motion
loc_399A:
    cmp     ax, 42h
    jne     loc_3A08
    mov     ax, word ptr [player_x]
    mov     word ptr [actor_02 + 2], ax
    mov     ax, word ptr [player_y]
    add     ax, 0FFE2h
    mov     word ptr [actor_02 + 4], ax
    mov     word ptr [actor_02 + 16], offset track_1DA8
    mov     byte ptr [actor_02 + 18], 0
    mov     byte ptr [actor_02 + 19], 1
    mov     byte ptr [actor_02 + 20], 0Ah
    mov     ax, word ptr [actor_08 + 2]
    add     ax, 13h
    mov     word ptr [sequence_origin_x], ax
    mov     ax, word ptr [actor_08 + 4]
    add     ax, 2Ah
    mov     word ptr [sequence_origin_y], ax
    mov     word ptr [motion_track_x], offset track_A018
    mov     word ptr [motion_track_y], offset track_A02A
    call    begin_motion
    mov     byte ptr [state_3596], 1
    test    byte ptr [actor_03], 2
    jne     loc_39F3
    jmp     near ptr loc_3B51
loc_39F3:
    mov     word ptr [actor_03 + 16], offset track_1C03
    mov     word ptr [actor_03 + 21], offset track_1C74
    mov     word ptr [actor_03 + 26], offset track_1CB5
    jmp     near ptr loc_3B51
loc_3A08:
    cmp     ax, 43h
    jne     loc_3A76
    mov     ax, word ptr [player_x]
    mov     word ptr [actor_02 + 2], ax
    mov     ax, word ptr [player_y]
    add     ax, 0FFE2h
    mov     word ptr [actor_02 + 4], ax
    mov     word ptr [actor_02 + 16], offset track_1DA8
    mov     byte ptr [actor_02 + 18], 0
    mov     byte ptr [actor_02 + 19], 1
    mov     byte ptr [actor_02 + 20], 0Ah
    mov     ax, word ptr [actor_09 + 2]
    add     ax, 13h
    mov     word ptr [sequence_origin_x], ax
    mov     ax, word ptr [actor_09 + 4]
    add     ax, 2Ah
    mov     word ptr [sequence_origin_y], ax
    mov     word ptr [motion_track_x], offset track_A018
    mov     word ptr [motion_track_y], offset track_A02A
    call    begin_motion
    mov     byte ptr [state_3596], 1
    test    byte ptr [actor_05], 2
    jne     loc_3A61
    jmp     near ptr loc_3B51
loc_3A61:
    mov     word ptr [actor_05 + 16], offset track_1CF6
    mov     word ptr [actor_05 + 21], offset track_1D67
    mov     word ptr [actor_05 + 26], offset track_1CB5
    jmp     near ptr loc_3B51
loc_3A76:
    cmp     ax, 44h
    je      loc_3A7E
    jmp     near ptr loc_3AFD
loc_3A7E:
    mov     ax, word ptr [player_x]
    mov     word ptr [actor_02 + 2], ax
    mov     ax, word ptr [player_y]
    add     ax, 0FFE2h
    mov     word ptr [actor_02 + 4], ax
    mov     byte ptr [actor_02 + 18], 0
    mov     byte ptr [actor_02 + 19], 1
    mov     byte ptr [actor_02 + 20], 0Ah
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
    test    byte ptr [actor_03], 2
    jne     loc_3AF5
    test    byte ptr [actor_04], 2
    jne     loc_3AF5
    test    byte ptr [actor_05], 2
    jne     loc_3AF5
    test    byte ptr [actor_06], 1
    je      loc_3AF5
    mov     word ptr [actor_02 + 16], offset track_1DAC
    mov     bx, 40h
    shl     bx, 1
    or      byte ptr [bx + item_icons], 1
    or      byte ptr [actor_06], 4
    jmp     short loc_3B51
loc_3AF5:
    mov     word ptr [actor_02 + 16], offset track_1DA8
    jmp     short loc_3B51
loc_3AFD:
    cmp     ax, 61h
    jne     loc_3B3F
    cmp     byte ptr [actor_24], 1
    je      loc_3B0F
    mov     word ptr [state_523D], 2
loc_3B0F:
    mov     ax, 820h
    sub     ax, word ptr [scroll_x]
    mov     word ptr [sequence_origin_x], ax
    mov     word ptr [sequence_origin_y], 71h
    mov     word ptr [motion_track_x], offset track_270D
    mov     word ptr [actor_17 + 16], 1A2Fh
    mov     byte ptr [actor_17 + 18], 0
    mov     byte ptr [actor_17 + 20], 1Eh
    call    begin_motion
    add     al, 4
    mov     byte ptr [actor_17 + 19], al
    jmp     short loc_3B51
loc_3B3F:
    cmp     ax, 8Fh
    jne     loc_3B47
    jmp     near ptr loc_B93D
loc_3B47:
    cmp     ax, 92h
    jne     loc_3B4F
    jmp     near ptr loc_B9CE
loc_3B4F:
    clc
    ret
loc_3B51:
    stc
    ret

; Action-bar callback. BX is the selected column. Carry controls the return to the menu
; dispatcher.
use_selected_action:
    shl     bx, 1
    mov     ax, word ptr [bx + menu_inventory]
    sub     ax, 1Ah
    mov     bx, word ptr [state_B638]
    cmp     ax, bx
    jne     loc_3B67
    jmp     near ptr loc_E07F
loc_3B67:
    cmp     bx, -1
    je      loc_3B6F
    jmp     near ptr loc_3D10
loc_3B6F:
    cmp     word ptr [state_B634], 3
    jne     loc_3B89
    cmp     ax, 54h
    jne     loc_3B7E
    jmp     near ptr loc_419E
loc_3B7E:
    cmp     ax, 0AAh
    jne     loc_3B86
    jmp     near ptr loc_4680
loc_3B86:
    jmp     near ptr loc_88A0
loc_3B89:
    cmp     word ptr [state_B634], 2
    je      loc_3B93
    jmp     near ptr loc_3C46
loc_3B93:
    cmp     ax, 2
    jne     loc_3B9B
    jmp     near ptr loc_9900
loc_3B9B:
    cmp     ax, 0Fh
    jne     loc_3BA3
    jmp     near ptr loc_9A48
loc_3BA3:
    cmp     ax, 30h
    jne     loc_3BAB
    jmp     near ptr loc_9DE4
loc_3BAB:
    cmp     ax, 5Ch
    jne     loc_3BB3
    jmp     near ptr loc_A406
loc_3BB3:
    cmp     ax, 58h
    jne     loc_3BBB
    jmp     near ptr loc_A4A3
loc_3BBB:
    cmp     ax, 59h
    jne     loc_3BC3
    jmp     near ptr loc_A4AD
loc_3BC3:
    cmp     ax, 5Ah
    jne     loc_3BCB
    jmp     near ptr loc_A4B7
loc_3BCB:
    cmp     ax, 5Bh
    jne     loc_3BD3
    jmp     near ptr loc_A4C1
loc_3BD3:
    cmp     ax, 75h
    jne     loc_3BDB
    jmp     near ptr loc_AC8F
loc_3BDB:
    cmp     ax, 76h
    jne     loc_3BE3
    jmp     near ptr loc_AE29
loc_3BE3:
    cmp     ax, 6Ch
    jne     loc_3BEB
    jmp     near ptr loc_ABD5
loc_3BEB:
    cmp     ax, 77h
    jne     loc_3BF3
    jmp     near ptr loc_B000
loc_3BF3:
    cmp     ax, 7Ah
    jne     loc_3BFB
    jmp     near ptr loc_B065
loc_3BFB:
    cmp     ax, 88h
    jne     loc_3C03
    jmp     near ptr loc_B68D
loc_3C03:
    cmp     ax, 89h
    jne     loc_3C0B
    jmp     near ptr loc_B6A0
loc_3C0B:
    cmp     ax, 8Ah
    jne     loc_3C13
    jmp     near ptr loc_B6C4
loc_3C13:
    cmp     ax, 8Bh
    jne     loc_3C1B
    jmp     near ptr loc_B6E3
loc_3C1B:
    cmp     ax, 0ACh
    jne     loc_3C23
    jmp     near ptr loc_4605
loc_3C23:
    cmp     ax, 0AEh
    jne     loc_3C2B
    jmp     near ptr loc_4838
loc_3C2B:
    cmp     ax, 0B0h
    jne     loc_3C33
    jmp     near ptr loc_48B0
loc_3C33:
    cmp     ax, 0A1h
    jne     loc_3C3B
    jmp     near ptr loc_BDD8
loc_3C3B:
    cmp     ax, 0A4h
    jne     loc_3C43
    jmp     near ptr loc_4953
loc_3C43:
    jmp     near ptr loc_88A0
loc_3C46:
    cmp     word ptr [state_B634], 5
    jne     loc_3CC0
    cmp     ax, 2Fh
    jne     loc_3C55
    jmp     near ptr loc_9E21
loc_3C55:
    cmp     ax, 3Dh
    jne     loc_3C5D
    jmp     near ptr loc_A0DB
loc_3C5D:
    cmp     ax, 46h
    jne     loc_3C65
    jmp     near ptr loc_A3B8
loc_3C65:
    cmp     ax, 5Eh
    jne     loc_3C6D
    jmp     near ptr loc_A599
loc_3C6D:
    cmp     ax, 5Fh
    jne     loc_3C75
    jmp     near ptr loc_A7BC
loc_3C75:
    cmp     ax, 78h
    jne     loc_3C7D
    jmp     near ptr loc_AFBE
loc_3C7D:
    cmp     ax, 79h
    jne     loc_3C85
    jmp     near ptr loc_B0A9
loc_3C85:
    cmp     ax, 73h
    jne     loc_3C8D
    jmp     near ptr loc_B101
loc_3C8D:
    cmp     ax, 7Dh
    jne     loc_3C95
    jmp     near ptr loc_B217
loc_3C95:
    cmp     ax, 83h
    jne     loc_3C9D
    jmp     near ptr loc_B5D4
loc_3C9D:
    cmp     ax, 8Ch
    jne     loc_3CA5
    jmp     near ptr loc_B740
loc_3CA5:
    cmp     ax, 75h
    jne     loc_3CAD
    jmp     near ptr loc_AC8F
loc_3CAD:
    cmp     ax, 76h
    jne     loc_3CB5
    jmp     near ptr loc_AE29
loc_3CB5:
    cmp     ax, 86h
    jne     loc_3CBD
    jmp     near ptr loc_B432
loc_3CBD:
    jmp     near ptr loc_88A0
loc_3CC0:
    cmp     word ptr [state_B634], 4
    jne     loc_3D0A
    cmp     ax, 6
    jne     loc_3CCF
    jmp     near ptr loc_9994
loc_3CCF:
    cmp     ax, 35h
    jne     loc_3CD7
    jmp     near ptr loc_9CBE
loc_3CD7:
    cmp     ax, 4Ah
    jne     loc_3CDF
    jmp     near ptr loc_A2D8
loc_3CDF:
    cmp     ax, 4Fh
    jne     loc_3CE7
    jmp     near ptr loc_430F
loc_3CE7:
    cmp     ax, 56h
    jne     loc_3CEF
    jmp     near ptr loc_A46A
loc_3CEF:
    cmp     ax, 57h
    jne     loc_3CF7
    jmp     near ptr loc_A52B
loc_3CF7:
    cmp     ax, 84h
    jne     loc_3CFF
    jmp     near ptr loc_B1F8
loc_3CFF:
    cmp     ax, 90h
    jne     loc_3D07
    jmp     near ptr loc_BD00
loc_3D07:
    jmp     near ptr loc_88A0
loc_3D0A:
    mov     word ptr [state_B638], ax
    jmp     near ptr loc_E07F
loc_3D10:
    cmp     word ptr [state_B634], 0
    jne     loc_3D68
    cmp     ax, 0
    jne     loc_3D24
    cmp     bx, 1
    jne     loc_3D31
    jmp     near ptr loc_989E
loc_3D24:
    cmp     ax, 1
    jne     loc_3D31
    cmp     bx, 0
    jne     loc_3D31
    jmp     near ptr loc_989E
loc_3D31:
    cmp     ax, 4
    jne     loc_3D3E
    cmp     bx, 3
    jne     loc_3D4B
    jmp     near ptr loc_9954
loc_3D3E:
    cmp     ax, 3
    jne     loc_3D4B
    cmp     bx, 4
    jne     loc_3D4B
    jmp     near ptr loc_9954
loc_3D4B:
    cmp     ax, 7Bh
    jne     loc_3D58
    cmp     bx, 3
    jne     loc_3D65
    jmp     near ptr loc_B16D
loc_3D58:
    cmp     ax, 3
    jne     loc_3D65
    cmp     bx, 7Bh
    jne     loc_3D65
    jmp     near ptr loc_B16D
loc_3D65:
    jmp     near ptr loc_88A0
loc_3D68:
    cmp     word ptr [state_B634], 1
    je      loc_3D72
    jmp     near ptr loc_3E65
loc_3D72:
    cmp     ax, 19h
    jne     loc_3D7F
    cmp     bx, 17h
    jne     loc_3D8C
    jmp     near ptr loc_9BB8
loc_3D7F:
    cmp     ax, 17h
    jne     loc_3D8C
    cmp     bx, 19h
    jne     loc_3D8C
    jmp     near ptr loc_9BB8
loc_3D8C:
    cmp     ax, 3Eh
    jne     loc_3D99
    cmp     bx, 46h
    jne     loc_3DA6
    jmp     near ptr loc_A3B8
loc_3D99:
    cmp     ax, 46h
    jne     loc_3DA6
    cmp     bx, 3Eh
    jne     loc_3DA6
    jmp     near ptr loc_A3B8
loc_3DA6:
    cmp     ax, 66h
    jne     loc_3DB3
    cmp     bx, 6Eh
    jne     loc_3DC0
    jmp     near ptr loc_A81A
loc_3DB3:
    cmp     ax, 6Eh
    jne     loc_3DC0
    cmp     bx, 66h
    jne     loc_3DC0
    jmp     near ptr loc_A81A
loc_3DC0:
    cmp     ax, 72h
    jne     loc_3DCD
    cmp     bx, 70h
    jne     loc_3DDA
    jmp     near ptr loc_AAA3
loc_3DCD:
    cmp     ax, 70h
    jne     loc_3DDA
    cmp     bx, 72h
    jne     loc_3DDA
    jmp     near ptr loc_AAA3
loc_3DDA:
    cmp     ax, 71h
    jne     loc_3DE7
    cmp     bx, 69h
    jne     loc_3DF4
    jmp     near ptr loc_AB60
loc_3DE7:
    cmp     ax, 69h
    jne     loc_3DF4
    cmp     bx, 71h
    jne     loc_3DF4
    jmp     near ptr loc_AB60
loc_3DF4:
    cmp     ax, 74h
    jne     loc_3E01
    cmp     bx, 63h
    jne     loc_3E0E
    jmp     near ptr loc_AC5E
loc_3E01:
    cmp     ax, 63h
    jne     loc_3E0E
    cmp     bx, 74h
    jne     loc_3E0E
    jmp     near ptr loc_AC5E
loc_3E0E:
    cmp     ax, 8Eh
    jne     loc_3E1C
    cmp     bx, 97h
    jne     loc_3E2A
    jmp     near ptr loc_B968
loc_3E1C:
    cmp     ax, 97h
    jne     loc_3E2A
    cmp     bx, 8Eh
    jne     loc_3E2A
    jmp     near ptr loc_B968
loc_3E2A:
    cmp     ax, 9Fh
    jne     loc_3E38
    cmp     bx, 95h
    jne     loc_3E46
    jmp     near ptr loc_BC71
loc_3E38:
    cmp     ax, 95h
    jne     loc_3E46
    cmp     bx, 9Fh
    jne     loc_3E46
    jmp     near ptr loc_BC71
loc_3E46:
    cmp     ax, 0A3h
    jne     loc_3E54
    cmp     bx, 0A2h
    jne     loc_3E62
    jmp     near ptr loc_BD73
loc_3E54:
    cmp     ax, 0A2h
    jne     loc_3E62
    cmp     bx, 0A3h
    jne     loc_3E62
    jmp     near ptr loc_BD73
loc_3E62:
    jmp     near ptr loc_88A0
loc_3E65:
    cmp     word ptr [state_B634], 6
    je      loc_3E6F
    jmp     near ptr loc_3F87
loc_3E6F:
    cmp     ax, 14h
    jne     loc_3E7C
    cmp     bx, 11h
    jne     loc_3E7C
    jmp     near ptr loc_9AA8
loc_3E7C:
    cmp     ax, 16h
    jne     loc_3E89
    cmp     bx, 12h
    jne     loc_3E89
    jmp     near ptr loc_9B86
loc_3E89:
    cmp     ax, 36h
    jne     loc_3EBE
    cmp     bx, 1Bh
    jne     loc_3E96
    jmp     near ptr loc_9F39
loc_3E96:
    cmp     bx, 22h
    jne     loc_3E9E
    jmp     near ptr loc_9F39
loc_3E9E:
    cmp     bx, 27h
    jne     loc_3EA6
    jmp     near ptr loc_9F39
loc_3EA6:
    cmp     bx, 29h
    jne     loc_3EAE
    jmp     near ptr loc_9F39
loc_3EAE:
    cmp     bx, 2Bh
    jne     loc_3EB6
    jmp     near ptr loc_9F39
loc_3EB6:
    cmp     bx, 2Eh
    jne     loc_3EBE
    jmp     near ptr loc_9F39
loc_3EBE:
    cmp     ax, 36h
    jne     loc_3EF3
    cmp     bx, 1Ch
    jne     loc_3ECB
    jmp     near ptr loc_9F85
loc_3ECB:
    cmp     bx, 1Eh
    jne     loc_3ED3
    jmp     near ptr loc_9F85
loc_3ED3:
    cmp     bx, 20h
    jne     loc_3EDB
    jmp     near ptr loc_9F85
loc_3EDB:
    cmp     bx, 23h
    jne     loc_3EE3
    jmp     near ptr loc_9F85
loc_3EE3:
    cmp     bx, 28h
    jne     loc_3EEB
    jmp     near ptr loc_9F85
loc_3EEB:
    cmp     bx, 2Dh
    jne     loc_3EF3
    jmp     near ptr loc_9F85
loc_3EF3:
    cmp     ax, 36h
    jne     loc_3F28
    cmp     bx, 1Dh
    jne     loc_3F00
    jmp     near ptr loc_9FCD
loc_3F00:
    cmp     bx, 1Fh
    jne     loc_3F08
    jmp     near ptr loc_9FCD
loc_3F08:
    cmp     bx, 21h
    jne     loc_3F10
    jmp     near ptr loc_9FCD
loc_3F10:
    cmp     bx, 26h
    jne     loc_3F18
    jmp     near ptr loc_9FCD
loc_3F18:
    cmp     bx, 2Ah
    jne     loc_3F20
    jmp     near ptr loc_9FCD
loc_3F20:
    cmp     bx, 2Ch
    jne     loc_3F28
    jmp     near ptr loc_9FCD
loc_3F28:
    cmp     ax, 53h
    jne     loc_3F35
    cmp     bx, 4Ch
    jne     loc_3F35
    jmp     near ptr loc_41DA
loc_3F35:
    cmp     ax, 51h
    jne     loc_3F42
    cmp     bx, 4Ch
    jne     loc_3F42
    jmp     near ptr loc_420F
loc_3F42:
    cmp     ax, 4Dh
    jne     loc_3F4F
    cmp     bx, 4Ch
    jne     loc_3F4F
    jmp     near ptr loc_43B4
loc_3F4F:
    cmp     ax, 4Eh
    jne     loc_3F5C
    cmp     bx, 4Ch
    jne     loc_3F5C
    jmp     near ptr loc_44AB
loc_3F5C:
    cmp     ax, 62h
    jne     loc_3F69
    cmp     bx, 69h
    jne     loc_3F69
    jmp     near ptr loc_A8AE
loc_3F69:
    cmp     ax, 62h
    jne     loc_3F76
    cmp     bx, 6Ah
    jne     loc_3F76
    jmp     near ptr loc_A8DF
loc_3F76:
    cmp     ax, 7Eh
    jne     loc_3F84
    cmp     bx, 80h
    jne     loc_3F84
    jmp     near ptr loc_B265
loc_3F84:
    jmp     near ptr loc_88A0
loc_3F87:
    cmp     word ptr [state_B634], 7
    je      loc_3F91
    jmp     near ptr loc_419B
loc_3F91:
    cmp     ax, 24h
    jne     loc_3F9E
    cmp     bx, 3Fh
    jne     loc_3F9E
    jmp     near ptr loc_9C73
loc_3F9E:
    cmp     ax, 3Ah
    jne     loc_3FAB
    cmp     bx, 38h
    jne     loc_3FAB
    jmp     near ptr loc_A07E
loc_3FAB:
    cmp     ax, 39h
    jne     loc_3FB8
    cmp     bx, 37h
    jne     loc_3FC5
    jmp     near ptr loc_A383
loc_3FB8:
    cmp     ax, 37h
    jne     loc_3FC5
    cmp     bx, 39h
    jne     loc_3FC5
    jmp     near ptr loc_A383
loc_3FC5:
    cmp     ax, 6Fh
    jne     loc_3FD2
    cmp     bx, 6Dh
    jne     loc_3FDF
    jmp     near ptr loc_AA6C
loc_3FD2:
    cmp     ax, 6Dh
    jne     loc_3FDF
    cmp     bx, 6Fh
    jne     loc_3FDF
    jmp     near ptr loc_AA6C
loc_3FDF:
    cmp     ax, 64h
    jne     loc_3FEC
    cmp     bx, 6Bh
    jne     loc_3FF9
    jmp     near ptr loc_A952
loc_3FEC:
    cmp     ax, 6Bh
    jne     loc_3FF9
    cmp     bx, 64h
    jne     loc_3FF9
    jmp     near ptr loc_A952
loc_3FF9:
    cmp     ax, 25h
    jne     loc_4019
    cmp     bx, 40h
    jne     loc_4006
    jmp     near ptr loc_A1D4
loc_4006:
    cmp     bx, 31h
    jne     loc_400E
    jmp     near ptr loc_A1FA
loc_400E:
    cmp     bx, 49h
    jne     loc_4016
    jmp     near ptr loc_A28F
loc_4016:
    jmp     near ptr loc_88A0
loc_4019:
    cmp     ax, 40h
    jne     loc_4039
    cmp     bx, 25h
    jne     loc_4026
    jmp     near ptr loc_A1D4
loc_4026:
    cmp     bx, 31h
    jne     loc_402E
    jmp     near ptr loc_A220
loc_402E:
    cmp     bx, 48h
    jne     loc_4036
    jmp     near ptr loc_A26A
loc_4036:
    jmp     near ptr loc_88A0
loc_4039:
    cmp     ax, 31h
    jne     loc_4059
    cmp     bx, 25h
    jne     loc_4046
    jmp     near ptr loc_A1FA
loc_4046:
    cmp     bx, 40h
    jne     loc_404E
    jmp     near ptr loc_A220
loc_404E:
    cmp     bx, 47h
    jne     loc_4056
    jmp     near ptr loc_A245
loc_4056:
    jmp     near ptr loc_88A0
loc_4059:
    cmp     ax, 49h
    jne     loc_4066
    cmp     bx, 25h
    jne     loc_4066
    jmp     near ptr loc_A28F
loc_4066:
    cmp     ax, 48h
    jne     loc_4073
    cmp     bx, 40h
    jne     loc_4073
    jmp     near ptr loc_A26A
loc_4073:
    cmp     ax, 47h
    jne     loc_4080
    cmp     bx, 31h
    jne     loc_4080
    jmp     near ptr loc_A245
loc_4080:
    cmp     ax, 93h
    jne     loc_408E
    cmp     bx, 98h
    jne     loc_408E
    jmp     near ptr loc_B9F4
loc_408E:
    cmp     ax, 98h
    jne     loc_409C
    cmp     bx, 93h
    jne     loc_409C
    jmp     near ptr loc_B9F4
loc_409C:
    cmp     ax, 9Bh
    jne     loc_40AA
    cmp     bx, 96h
    jne     loc_40AA
    jmp     near ptr loc_BB8D
loc_40AA:
    cmp     ax, 9Ch
    jne     loc_40B8
    cmp     bx, 96h
    jne     loc_40B8
    jmp     near ptr loc_BB98
loc_40B8:
    cmp     ax, 9Dh
    jne     loc_40C6
    cmp     bx, 96h
    jne     loc_40C6
    jmp     near ptr loc_BBA3
loc_40C6:
    cmp     ax, 9Eh
    jne     loc_40D4
    cmp     bx, 96h
    jne     loc_40D4
    jmp     near ptr loc_BBAE
loc_40D4:
    cmp     ax, 9Bh
    jne     loc_40E2
    cmp     bx, 99h
    jne     loc_40E2
    jmp     near ptr loc_BBB8
loc_40E2:
    cmp     ax, 9Ch
    jne     loc_40F0
    cmp     bx, 99h
    jne     loc_40F0
    jmp     near ptr loc_BBC2
loc_40F0:
    cmp     ax, 9Dh
    jne     loc_40FE
    cmp     bx, 99h
    jne     loc_40FE
    jmp     near ptr loc_BBCC
loc_40FE:
    cmp     ax, 9Eh
    jne     loc_410C
    cmp     bx, 99h
    jne     loc_410C
    jmp     near ptr loc_BBD6
loc_410C:
    cmp     ax, 9Bh
    jne     loc_411A
    cmp     bx, 9Ah
    jne     loc_411A
    jmp     near ptr loc_BBE0
loc_411A:
    cmp     ax, 9Ch
    jne     loc_4128
    cmp     bx, 9Ah
    jne     loc_4128
    jmp     near ptr loc_BBEA
loc_4128:
    cmp     ax, 9Dh
    jne     loc_4136
    cmp     bx, 9Ah
    jne     loc_4136
    jmp     near ptr loc_BBF4
loc_4136:
    cmp     ax, 9Eh
    jne     loc_4144
    cmp     bx, 9Ah
    jne     loc_4144
    jmp     near ptr loc_BBFE
loc_4144:
    cmp     ax, 9Bh
    jne     loc_4152
    cmp     bx, 91h
    jne     loc_4152
    jmp     near ptr loc_BC08
loc_4152:
    cmp     ax, 9Ch
    jne     loc_4160
    cmp     bx, 91h
    jne     loc_4160
    jmp     near ptr loc_BC12
loc_4160:
    cmp     ax, 9Dh
    jne     loc_416E
    cmp     bx, 91h
    jne     loc_416E
    jmp     near ptr loc_BC1C
loc_416E:
    cmp     ax, 9Eh
    jne     loc_417C
    cmp     bx, 91h
    jne     loc_417C
    jmp     near ptr loc_BC26
loc_417C:
    cmp     ax, 0A3h
    jne     loc_418A
    cmp     bx, 0A2h
    jne     loc_418A
    jmp     near ptr loc_BD73
loc_418A:
    cmp     ax, 0B1h
    jne     loc_4198
    cmp     bx, 0AFh
    jne     loc_4198
    jmp     near ptr loc_4A1D
loc_4198:
    jmp     near ptr loc_88A0
loc_419B:
    jmp     near ptr loc_88A0
loc_419E:
    cmp     byte ptr [state_358C], 0FFh
    je      loc_41A8
    jmp     near ptr loc_88A0
loc_41A8:
    mov     ax, 54h
    call    remove_inventory_item
    cmp     byte ptr [player_sprite], 12h
    jb      loc_41CB
    cmp     byte ptr [player_sprite], 1Ah
    ja      loc_41CB
    mov     word ptr [player_track_x], offset track_1A69
    mov     word ptr [player_track_y], offset track_1A77
    jmp     near ptr begin_motion
loc_41CB:
    mov     word ptr [player_track_x], offset track_1A4E
    mov     word ptr [player_track_y], offset track_1A5C
    jmp     near ptr begin_motion
loc_41DA:
    mov     ax, 54h
    call    remove_inventory_item
    call    add_inventory_item
    mov     word ptr [sequence_origin_x], 96h
    mov     word ptr [sequence_origin_y], 78h
    mov     word ptr [motion_track_x], offset track_96DE
    mov     word ptr [motion_track_y], offset track_96E7
    mov     bx, offset queued_motion
    mov     word ptr [bx], offset actor_02
    mov     word ptr [bx + 2], 209h
    mov     word ptr [bx + 4], offset track_224C
    jmp     near ptr begin_motion
loc_420F:
    mov     word ptr [sequence_origin_x], 0C7h
    mov     word ptr [sequence_origin_y], 9Fh
    mov     word ptr [motion_track_x], offset track_1B2F
    mov     word ptr [motion_track_y], offset track_1B50
    mov     word ptr [motion_frames], offset track_1B6F
    mov     bx, offset queued_motion
    mov     word ptr [bx], offset actor_02
    mov     word ptr [bx + 2], 219h
    mov     si, offset state_00A6
    mov     word ptr [si], offset actor_04
    mov     word ptr [si + 2], 22Fh
    test    byte ptr [state_35C9], 1
    je      loc_426A
    test    byte ptr [state_35C9], 6
    je      loc_428B
    mov     al, byte ptr [state_35C9]
    shr     al, 1
    and     al, 3
    cmp     al, 3
    jne     loc_4261
    jmp     near ptr loc_42EE
loc_4261:
    test    byte ptr [state_35C9], 2
    je      loc_42CD
    jmp     short loc_42AC
loc_426A:
    mov     word ptr [bx + 4], offset track_20EB
    mov     word ptr [bx + 6], offset track_2129
    mov     word ptr [bx + 8], offset track_2156
    mov     word ptr [si + 4], offset track_2183
    mov     word ptr [si + 6], offset track_2194
    mov     word ptr [si + 8], offset track_21A2
    jmp     near ptr begin_motion
loc_428B:
    mov     word ptr [bx + 4], offset track_2072
    mov     word ptr [bx + 6], offset track_20A3
    mov     word ptr [bx + 8], offset track_20C7
    mov     word ptr [si + 4], offset track_21B0
    mov     word ptr [si + 6], offset track_21C1
    mov     word ptr [si + 8], offset track_21CF
    jmp     near ptr begin_motion
loc_42AC:
    mov     word ptr [bx + 4], offset track_2018
    mov     word ptr [bx + 6], offset track_203C
    mov     word ptr [bx + 8], offset track_2057
    mov     word ptr [si + 4], offset track_21DD
    mov     word ptr [si + 6], offset track_21EE
    mov     word ptr [si + 8], offset track_21FC
    jmp     near ptr begin_motion
loc_42CD:
    mov     word ptr [bx + 4], offset track_2018
    mov     word ptr [bx + 6], offset track_203C
    mov     word ptr [bx + 8], offset track_2057
    mov     word ptr [si + 4], offset track_221F
    mov     word ptr [si + 6], offset track_2230
    mov     word ptr [si + 8], offset track_223E
    jmp     near ptr begin_motion
loc_42EE:
    mov     word ptr [bx + 4], offset track_1FDD
    mov     word ptr [bx + 6], offset track_1FF4
    mov     word ptr [bx + 8], offset track_2006
    mov     word ptr [si + 4], offset track_220A
    mov     word ptr [si + 6], offset track_2211
    mov     word ptr [si + 8], offset track_2218
    jmp     near ptr begin_motion
loc_430F:
    cmp     word ptr [current_room], 19h
    je      loc_4319
    jmp     near ptr loc_88A0
loc_4319:
    mov     ax, 4Fh
    call    remove_inventory_item
    mov     byte ptr [object_422C + 1], 1
    add     word ptr [object_422C + 5], 2
    mov     byte ptr [objects_25 + 1], 1
    mov     byte ptr [objects_25 + 2], 0Dh
    mov     word ptr [sequence_origin_x], 0B0h
    mov     word ptr [sequence_origin_y], 9Dh
    mov     word ptr [motion_track_x], offset track_1B8E
    mov     word ptr [motion_track_y], offset track_1BB3
    mov     word ptr [actor_03 + 16], offset track_1FC7
    mov     byte ptr [actor_03 + 18], 0
    mov     byte ptr [actor_03 + 20], 2
    mov     word ptr [actor_04 + 16], offset track_1FCB
    mov     byte ptr [actor_04 + 18], 0
    mov     byte ptr [actor_04 + 20], 2
    mov     word ptr [actor_04 + 26], offset track_1FD1
    mov     byte ptr [actor_04 + 28], 0
    mov     byte ptr [actor_04 + 30], 2
    mov     word ptr [actor_02 + 16], offset track_1FD7
    mov     byte ptr [actor_02 + 18], 0
    mov     byte ptr [actor_02 + 20], 2
    mov     word ptr [actor_03 + 2], 88h
    mov     word ptr [actor_03 + 4], 89h
    call    begin_motion
    add     al, 0Eh
    mov     byte ptr [actor_03 + 19], al
    add     al, 3Ah
    mov     byte ptr [actor_04 + 19], al
    mov     byte ptr [actor_04 + 29], al
    add     al, 0Ah
    mov     byte ptr [actor_02 + 19], al
    add     word ptr [action_cursor], 5
    jmp     near ptr loc_4500
loc_43B4:
    mov     ax, 54h
    call    remove_inventory_item
    test    byte ptr [state_35C9], 1
    jne     loc_43D6
    mov     word ptr [motion_track_x], offset track_1DEF
    mov     word ptr [motion_track_y], offset track_1E20
    mov     word ptr [motion_frames], offset track_1E4E
    jmp     near ptr loc_4464
loc_43D6:
    test    byte ptr [state_35C9], 2
    jne     loc_4448
    cmp     byte ptr [object_402D + 1], 1
    jne     loc_43E7
    jmp     near ptr loc_88A0
loc_43E7:
    mov     byte ptr [object_402D + 1], 1
    mov     byte ptr [objects_24 + 1], 0
    mov     byte ptr [object_41F4 + 1], 0
    mov     byte ptr [objects_17 + 1], 1
    mov     byte ptr [objects_18 + 1], 1
    mov     byte ptr [objects_19 + 1], 1
    mov     byte ptr [objects_20 + 1], 1
    mov     byte ptr [object_418D + 1], 1
    mov     byte ptr [object_41E0 + 1], 1
    mov     byte ptr [object_41FD + 1], 1
    mov     byte ptr [object_4235 + 1], 1
    mov     byte ptr [object_42DB + 1], 1
    mov     word ptr [motion_track_x], offset track_1E7E
    mov     word ptr [motion_track_y], offset track_1EA7
    mov     word ptr [motion_frames], offset track_1ECF
    mov     bx, offset state_00BA
    mov     word ptr [bx], offset actor_05
    mov     word ptr [bx + 2], 23Dh
    mov     word ptr [bx + 4], 1A2Ch
    jmp     short loc_4464
loc_4448:
    test    byte ptr [state_35C9], 4
    jne     loc_4452
    jmp     near ptr loc_88A0
loc_4452:
    mov     word ptr [motion_track_x], offset track_1EF7
    mov     word ptr [motion_track_y], offset track_1F28
    mov     word ptr [motion_frames], offset track_1F56
loc_4464:
    mov     word ptr [sequence_origin_x], 8Eh
    mov     word ptr [sequence_origin_y], 8Fh
    mov     bx, offset queued_motion
    mov     word ptr [bx], offset actor_02
    mov     word ptr [bx + 2], 22Fh
    mov     word ptr [bx + 4], offset track_1F84
    add     bx, 0Ah
    mov     word ptr [bx], offset actor_03
    mov     word ptr [bx + 2], 233h
    mov     word ptr [bx + 4], offset track_1F90
    add     bx, 0Ah
    mov     word ptr [bx], offset actor_04
    mov     word ptr [bx + 2], 234h
    mov     word ptr [bx + 4], offset track_1F90
    add     word ptr [action_cursor], 5
    jmp     near ptr begin_motion
loc_44AB:
    cmp     byte ptr [actor_03], 3
    je      loc_44B5
    jmp     near ptr loc_88A0
loc_44B5:
    or      byte ptr [actor_03], 4
    or      byte ptr [object_41F4 + 1], 4
    mov     word ptr [objects_24 + 7], offset track_1F9E
    mov     ax, word ptr [actor_02 + 2]
    add     ax, 10h
    mov     word ptr [sequence_origin_x], ax
    mov     ax, word ptr [actor_02 + 4]
    add     ax, word ptr [actor_02 + 8]
    add     ax, 5
    mov     word ptr [sequence_origin_y], ax
    mov     word ptr [motion_track_x], offset track_96DE
    mov     word ptr [motion_track_y], offset track_96E7
    mov     bx, offset queued_motion
    mov     word ptr [bx], offset actor_02
    mov     word ptr [bx + 2], 207h
    mov     word ptr [bx + 4], offset track_1FB0
    add     word ptr [action_cursor], 5
    jmp     near ptr begin_motion
loc_4500:
    stc
    ret
loc_4502:
    mov     ax, 0A5h
    call    remove_inventory_item
    mov     word ptr [player_track_x], offset track_2714
    mov     word ptr [actor_02 + 16], offset track_2742
    mov     byte ptr [actor_02 + 18], 0
    mov     byte ptr [actor_02 + 19], 9
    mov     byte ptr [actor_02 + 20], 8
    mov     word ptr [actor_02 + 21], offset track_2752
    mov     byte ptr [actor_02 + 23], 0
    mov     byte ptr [actor_02 + 24], 9
    mov     byte ptr [actor_02 + 25], 8
    mov     word ptr [actor_02 + 26], offset track_2758
    mov     byte ptr [actor_02 + 28], 0
    mov     byte ptr [actor_02 + 29], 9
    mov     byte ptr [actor_02 + 30], 8
    add     word ptr [action_cursor], 5
    jmp     near ptr begin_motion
loc_4555:
    mov     al, byte ptr [state_35CA]
    shr     al, 1
    shr     al, 1
    shr     al, 1
    and     al, 7
    cmp     al, 1
    je      loc_4567
    jmp     near ptr loc_88A0
loc_4567:
    xor     byte ptr [state_35CA], 18h
    mov     ax, 0A8h
    call    remove_inventory_item
    mov     ax, 138h
    sub     ax, word ptr [scroll_x]
    mov     word ptr [sequence_origin_x], ax
    mov     word ptr [sequence_origin_y], 0B2h
    mov     word ptr [motion_track_x], offset track_27B9
    mov     word ptr [motion_track_y], offset track_27CB
    mov     word ptr [motion_frames], offset track_27D8
    mov     bx, offset queued_motion
    mov     word ptr [bx], offset actor_02
    mov     word ptr [bx + 2], 201h
    mov     word ptr [bx + 4], offset track_277D
    mov     word ptr [bx + 6], offset track_2792
    mov     word ptr [bx + 8], offset track_279B
    add     bx, 0Ah
    mov     word ptr [bx], offset actor_06
    mov     word ptr [bx + 2], 20Dh
    mov     word ptr [bx + 4], offset track_27A4
    mov     word ptr [bx + 6], offset track_27AB
    mov     word ptr [bx + 8], offset track_27B2
    mov     si, offset track_27E5
    mov     cx, 4
loc_45D0:
    lodsw
    sub     ax, word ptr [scroll_x]
    mov     word ptr [state_2761], ax
    lodsw
    mov     word ptr [state_2763], ax
    push    bx
    mov     bx, 275Eh
    call    activate_object
    pop     bx
    add     bx, 0Ah
    mov     word ptr [bx], di
    mov     word ptr [bx + 2], 12Fh
    mov     word ptr [bx + 4], offset track_2779
    lodsw
    mov     word ptr [bx + 6], ax
    lodsw
    mov     word ptr [bx + 8], ax
    loop    loc_45D0
    add     word ptr [action_cursor], 5
    jmp     near ptr begin_motion
loc_4605:
    mov     al, byte ptr [state_35CA]
    shr     al, 1
    shr     al, 1
    shr     al, 1
    and     al, 7
    cmp     al, 2
    je      loc_4617
    jmp     near ptr loc_88A0
loc_4617:
    xor     byte ptr [state_35CA], 8
    mov     byte ptr [objects_77 + 1], 1
    mov     ax, 1B8h
    sub     ax, word ptr [scroll_x]
    mov     word ptr [sequence_origin_x], ax
    mov     word ptr [sequence_origin_y], 9Fh
    mov     word ptr [motion_track_x], offset track_96DE
    mov     word ptr [motion_track_y], offset track_96E7
    mov     byte ptr [object_4E9D + 2], 1Ah
    add     word ptr [object_4E9D + 5], 10h
    mov     bx, offset queued_motion
    mov     word ptr [bx], offset actor_02
    mov     word ptr [bx + 2], 201h
    mov     word ptr [bx + 4], offset track_281D
    mov     word ptr [bx + 6], offset track_2846
    mov     word ptr [bx + 8], offset track_2861
    add     bx, 0Ah
    mov     word ptr [bx], offset actor_07
    mov     word ptr [bx + 2], 207h
    mov     word ptr [bx + 4], offset track_287C
    mov     word ptr [bx + 8], offset track_287F
    add     word ptr [action_cursor], 5
    jmp     near ptr begin_motion
loc_4680:
    mov     al, byte ptr [state_35CA]
    shr     al, 1
    shr     al, 1
    shr     al, 1
    and     al, 7
    cmp     al, 3
    je      loc_4692
    jmp     near ptr loc_88A0
loc_4692:
    xor     byte ptr [state_35CA], 38h
    mov     ax, 0AAh
    call    remove_inventory_item
    mov     byte ptr [objects_77 + 1], 3
    mov     ax, 4Eh
    sub     ax, word ptr [scroll_x]
    mov     word ptr [sequence_origin_x], ax
    mov     word ptr [sequence_origin_y], 0B1h
    mov     word ptr [motion_track_x], offset track_2904
    mov     word ptr [motion_track_y], offset track_2920
    mov     word ptr [motion_frames], offset track_2938
    mov     bx, offset queued_motion
    mov     word ptr [bx], offset actor_02
    mov     word ptr [bx + 2], 201h
    mov     word ptr [bx + 4], offset track_2882
    mov     word ptr [bx + 6], offset track_28AE
    mov     word ptr [bx + 8], offset track_28CF
    add     bx, 0Ah
    mov     word ptr [bx], offset actor_04
    mov     word ptr [bx + 2], 221h
    mov     word ptr [bx + 4], offset track_28F0
    mov     word ptr [bx + 8], offset track_28FB
    mov     si, offset track_2950
    mov     cx, 5
loc_46FB:
    lodsw
    sub     ax, word ptr [scroll_x]
    mov     word ptr [state_2761], ax
    lodsw
    mov     word ptr [state_2763], ax
    push    bx
    mov     bx, 275Eh
    call    activate_object
    pop     bx
    add     bx, 0Ah
    mov     word ptr [bx], di
    mov     word ptr [bx + 2], 155h
    mov     word ptr [bx + 4], offset track_2779
    lodsw
    mov     word ptr [bx + 6], ax
    lodsw
    mov     word ptr [bx + 8], ax
    loop    loc_46FB
    add     word ptr [action_cursor], 5
    jmp     near ptr begin_motion
loc_4730:
    mov     al, byte ptr [state_35CA]
    shr     al, 1
    shr     al, 1
    shr     al, 1
    and     al, 7
    cmp     al, 4
    je      loc_4742
    jmp     near ptr loc_88A0
loc_4742:
    xor     byte ptr [state_35CA], 8
    mov     ax, 0ADh
    call    remove_inventory_item
    mov     ax, 0A7h
    sub     ax, word ptr [scroll_x]
    mov     word ptr [sequence_origin_x], ax
    mov     word ptr [sequence_origin_y], 0A5h
    mov     word ptr [motion_track_x], offset track_29CD
    mov     word ptr [motion_track_y], offset track_29D8
    mov     word ptr [motion_frames], offset track_29DE
    mov     bx, offset queued_motion
    mov     word ptr [bx], offset actor_02
    mov     word ptr [bx + 2], 205h
    mov     word ptr [bx + 4], offset track_2996
    mov     word ptr [bx + 6], offset track_299F
    mov     word ptr [bx + 8], offset track_29A1
    add     bx, 0Ah
    mov     word ptr [bx], offset actor_05
    mov     word ptr [bx + 2], offset track_1203
    mov     word ptr [bx + 4], 1A32h
    mov     si, offset track_29E4
    mov     cx, 7
loc_47A1:
    lodsw
    sub     ax, word ptr [scroll_x]
    mov     word ptr [state_2761], ax
    lodsw
    mov     word ptr [state_2763], ax
    push    bx
    mov     bx, 275Eh
    call    activate_object
    pop     bx
    add     bx, 0Ah
    mov     word ptr [bx], di
    mov     word ptr [bx + 2], 113h
    mov     word ptr [bx + 4], offset track_2779
    lodsw
    mov     word ptr [bx + 6], ax
    lodsw
    mov     word ptr [bx + 8], ax
    loop    loc_47A1
    add     word ptr [action_cursor], 5
    jmp     near ptr begin_motion
loc_47D6:
    mov     al, byte ptr [state_35CA]
    shr     al, 1
    shr     al, 1
    shr     al, 1
    and     al, 7
    cmp     al, 5
    je      loc_47E8
    jmp     near ptr loc_88A0
loc_47E8:
    xor     byte ptr [state_35CA], 18h
    mov     ax, 0A9h
    call    remove_inventory_item
    mov     ax, 138h
    sub     ax, word ptr [scroll_x]
    mov     word ptr [sequence_origin_x], ax
    mov     word ptr [sequence_origin_y], 8Fh
    mov     word ptr [motion_track_x], offset track_2A1C
    mov     word ptr [motion_track_y], offset track_2A2B
    mov     word ptr [motion_frames], offset track_2A34
    mov     bx, offset queued_motion
    mov     word ptr [bx], offset actor_02
    mov     word ptr [bx + 2], 209h
    mov     word ptr [bx + 4], offset track_2A3D
    mov     word ptr [bx + 6], offset track_2A4D
    mov     word ptr [bx + 8], offset track_2A59
    add     word ptr [action_cursor], 5
    jmp     near ptr begin_motion
loc_4838:
    mov     ax, 0B4h
    sub     ax, word ptr [scroll_x]
    mov     word ptr [sequence_origin_x], ax
    mov     word ptr [sequence_origin_y], 0ABh
    mov     word ptr [motion_track_x], offset track_2A65
    mov     word ptr [motion_track_y], offset track_2A9B
    mov     word ptr [motion_frames], offset track_2ACB
    mov     bx, offset queued_motion
    mov     word ptr [bx], offset actor_02
    mov     word ptr [bx + 2], 207h
    mov     word ptr [bx + 4], offset track_2AFB
    mov     word ptr [bx + 8], offset track_2B01
    add     bx, 0Ah
    mov     word ptr [bx], offset actor_03
    mov     word ptr [bx + 2], 253h
    mov     word ptr [bx + 8], offset track_2B1A
    add     bx, 0Ah
    mov     word ptr [bx], offset actor_04
    mov     word ptr [bx + 2], 243h
    mov     word ptr [bx + 4], offset track_2B05
    mov     word ptr [bx + 8], offset track_2B10
    add     bx, 0Ah
    mov     word ptr [bx], offset actor_05
    mov     word ptr [bx + 2], 24Bh
    mov     word ptr [bx + 8], offset track_2B1A
    add     word ptr [action_cursor], 5
    jmp     near ptr begin_motion
loc_48B0:
    mov     ax, word ptr [actor_03 + 2]
    add     ax, word ptr [scroll_x]
    cmp     ax, 0BBh
    je      loc_48BF
    jmp     near ptr loc_88A0
loc_48BF:
    mov     ax, 8Eh
    sub     ax, word ptr [scroll_x]
    mov     word ptr [sequence_origin_x], ax
    mov     word ptr [sequence_origin_y], 9Fh
    cmp     word ptr [player_y], 84h
    jl      loc_48EF
    mov     ax, word ptr [sequence_origin_x]
    mov     word ptr [state_1A3E], ax
    mov     ax, word ptr [sequence_origin_y]
    mov     word ptr [state_1A40], ax
    mov     word ptr [sequence_origin_y], 0B3h
    mov     word ptr [state_1A36], 1A3Ch
loc_48EF:
    mov     word ptr [motion_track_x], offset track_2B24
    mov     word ptr [motion_track_y], offset track_2B34
    mov     bx, offset queued_motion
    mov     word ptr [bx], offset actor_02
    mov     word ptr [bx + 2], 10Bh
    mov     word ptr [bx + 4], 1A2Ch
    add     bx, 0Ah
    mov     word ptr [bx], offset actor_03
    mov     word ptr [bx + 2], 20Fh
    mov     word ptr [bx + 4], offset track_2B3D
    mov     word ptr [bx + 6], offset track_2B40
    jmp     near ptr begin_motion
loc_4925:
    cmp     word ptr [current_room], 48h
    je      loc_492F
    jmp     near ptr loc_88A0
loc_492F:
    mov     al, byte ptr [state_35CA]
    rol     al, 1
    rol     al, 1
    and     al, 3
    or      al, al
    je      loc_493F
    jmp     near ptr loc_88A0
loc_493F:
    mov     word ptr [player_track_x], offset track_2B61
    mov     word ptr [player_track_y], offset track_2B65
    add     word ptr [action_cursor], 5
    jmp     near ptr begin_motion
loc_4953:
    cmp     word ptr [current_room], 48h
    je      loc_495D
    jmp     near ptr loc_88A0
loc_495D:
    mov     al, byte ptr [state_35CA]
    rol     al, 1
    rol     al, 1
    and     al, 3
    cmp     al, 1
    je      loc_496D
    jmp     near ptr loc_88A0
loc_496D:
    xor     byte ptr [state_35CA], 0C0h
    mov     word ptr [player_track_x], offset track_2B79
    mov     word ptr [player_track_y], offset track_2B85
    mov     word ptr [actor_10 + 16], 1A2Fh
    mov     byte ptr [actor_10 + 18], 0
    mov     byte ptr [actor_10 + 19], 3
    mov     byte ptr [actor_10 + 20], 16h
    mov     word ptr [actor_11 + 16], offset track_2B8C
    mov     byte ptr [actor_11 + 18], 0
    mov     byte ptr [actor_11 + 19], 9
    mov     byte ptr [actor_11 + 20], 2
    mov     word ptr [actor_11 + 21], offset track_2B98
    mov     byte ptr [actor_11 + 23], 0
    mov     byte ptr [actor_11 + 24], 9
    mov     byte ptr [actor_11 + 25], 2
    mov     word ptr [actor_11 + 26], offset track_2BA0
    mov     byte ptr [actor_11 + 28], 0
    mov     byte ptr [actor_11 + 29], 9
    mov     byte ptr [actor_11 + 30], 2
    add     word ptr [action_cursor], 5
    jmp     near ptr begin_motion
loc_49DA:
    cmp     word ptr [current_room], 48h
    je      loc_49E4
    jmp     near ptr loc_88A0
loc_49E4:
    mov     al, byte ptr [state_35CA]
    rol     al, 1
    rol     al, 1
    and     al, 3
    cmp     al, 2
    je      loc_49F4
    jmp     near ptr loc_88A0
loc_49F4:
    mov     word ptr [player_track_x], offset track_2B67
    mov     word ptr [player_track_y], offset track_2B6C
    mov     word ptr [actor_09 + 16], offset track_2B6F
    mov     byte ptr [actor_09 + 18], 0
    mov     byte ptr [actor_09 + 19], 3
    mov     byte ptr [actor_09 + 20], 1
    add     word ptr [action_cursor], 5
    jmp     near ptr begin_motion
loc_4A1D:
    mov     word ptr [player_track_x], offset track_2BA8
    mov     word ptr [player_track_y], offset track_2BC0
    mov     word ptr [player_track_frames], offset track_2BD2
    mov     word ptr [actor_02 + 16], offset track_2BE7
    mov     byte ptr [actor_02 + 18], 0
    mov     byte ptr [actor_02 + 19], 11h
    mov     byte ptr [actor_02 + 20], 2
    mov     word ptr [actor_02 + 21], offset track_2BF4
    mov     byte ptr [actor_02 + 23], 0
    mov     byte ptr [actor_02 + 24], 11h
    mov     byte ptr [actor_02 + 25], 2
    mov     word ptr [actor_02 + 26], offset track_2BFF
    mov     byte ptr [actor_02 + 28], 0
    mov     byte ptr [actor_02 + 29], 11h
    mov     byte ptr [actor_02 + 30], 2
    add     word ptr [action_cursor], 5
    jmp     near ptr begin_motion

; Empty near hook called during initialization. Leaves registers and flags unchanged.
empty_hook:
    ret
