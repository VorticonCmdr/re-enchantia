; Rooms  /  CS:183Fh

room_05:
    cmp     byte ptr [actor_07], 0
    jne     loc_1849
    jmp     near ptr loc_1904
loc_1849:
    cmp     word ptr [actor_07 + 16], 0
    je      loc_1853
    jmp     near ptr loc_1904
loc_1853:
    cmp     byte ptr [state_3594], 0
    jne     loc_185D
    jmp     near ptr loc_1904
loc_185D:
    mov     ax, word ptr [actor_08 + 2]
    add     ax, 79h
    mov     word ptr [actor_07 + 2], ax
    mov     ax, word ptr [actor_08 + 4]
    add     ax, 19h
    mov     word ptr [actor_07 + 4], ax
    mov     word ptr [actor_07 + 16], offset track_1211
    mov     byte ptr [actor_07 + 18], 0
    mov     byte ptr [actor_07 + 19], 1
    mov     byte ptr [actor_07 + 20], 2
    mov     word ptr [actor_07 + 21], offset track_124B
    mov     byte ptr [actor_07 + 23], 0
    mov     byte ptr [actor_07 + 24], 1
    mov     byte ptr [actor_07 + 25], 2
    mov     word ptr [actor_07 + 26], offset track_1280
    mov     byte ptr [actor_07 + 28], 0
    mov     byte ptr [actor_07 + 29], 1
    mov     byte ptr [actor_07 + 30], 2
    cmp     byte ptr [actor_10], 1
    jne     loc_1904
    mov     byte ptr [object_3AC6 + 1], 0
    mov     byte ptr [object_3AF3 + 1], 1
    mov     word ptr [actor_07 + 16], offset track_12B5
    mov     word ptr [actor_12 + 16], 1A2Ch
    mov     byte ptr [actor_12 + 18], 0
    mov     byte ptr [actor_12 + 19], 35h
    mov     byte ptr [actor_12 + 20], 2
    mov     word ptr [actor_11 + 16], offset track_12EE
    mov     byte ptr [actor_11 + 18], 0
    mov     byte ptr [actor_11 + 19], 2Fh
    mov     byte ptr [actor_11 + 20], 2
    mov     word ptr [actor_11 + 26], offset track_12F7
    mov     byte ptr [actor_11 + 28], 0
    mov     byte ptr [actor_11 + 29], 2Fh
    mov     byte ptr [actor_11 + 30], 2
loc_1904:
    ret

room_06:
    mov     ax, word ptr [player_x]
    add     ax, word ptr [scroll_x]
    cmp     ax, 340h
    jl      loc_1924
    cmp     ax, 380h
    jg      loc_1924
    cmp     byte ptr [state_0DEF], 0
    jne     loc_1929
    mov     byte ptr [state_0DEF], 1
    jmp     short loc_1929
loc_1924:
    mov     byte ptr [state_0DEF], 0
loc_1929:
    mov     ax, 3
    call    random_word
    or      ax, ax
    je      loc_1962
    mov     bx, 1208h
    mov     ax, 4
    call    random_word
    add     ax, 2
    mov     byte ptr [bx + 2], al
    mov     ax, 2
    call    random_word
    mov     cl, 7
    shl     al, cl
    or      byte ptr [bx + 2], al
    mov     ax, 3Fh
    call    random_word
    add     ax, 340h
    sub     ax, word ptr [scroll_x]
    mov     word ptr [bx + 3], ax
    call    activate_object
loc_1962:
    ret

room_08:
    cmp     byte ptr [state_0DEF], 0
    je      loc_1992
    mov     ax, 2
    call    random_word
    or      ax, ax
    jne     loc_1992
    mov     bx, 12FEh
    mov     ax, 0C8h
    call    random_word
    add     ax, 32h
    mov     word ptr [bx + 3], ax
    mov     ax, 0Ah
    call    random_word
    add     ax, 0FFECh
    mov     word ptr [bx + 5], ax
    call    activate_object
loc_1992:
    ret

room_16:
    cmp     byte ptr [actor_02], 0
    je      loc_19A6
    mov     word ptr [state_18F9], 0E4h
    mov     word ptr [state_18FB], 0C7h
loc_19A6:
    ret

room_17:
    cmp     byte ptr [actor_03], 1
    jne     loc_19C0
    mov     word ptr [state_18F9], 13Fh
    mov     word ptr [state_18F7], 0BEh
    mov     word ptr [state_18FB], 0C7h
loc_19C0:
    ret

room_20:
    mov     word ptr [state_18F9], 3Ch
    mov     word ptr [state_18FB], 0C7h
    cmp     byte ptr [actor_03 + 1], 17h
    je      loc_19DE
    mov     ax, word ptr [actor_03 + 4]
    add     ax, word ptr [actor_03 + 8]
    mov     word ptr [state_18FB], ax
loc_19DE:
    ret

room_24:
    cmp     byte ptr [actor_02], 0
    jne     loc_19E9
    jmp     near ptr loc_1A73
loc_19E9:
    mov     ax, word ptr [actor_02 + 2]
    mov     word ptr [state_18F5], ax
    add     ax, word ptr [actor_02 + 6]
    mov     word ptr [state_18F9], ax
    mov     ax, word ptr [actor_02 + 4]
    add     ax, word ptr [actor_02 + 8]
    mov     word ptr [state_18FB], ax
    sub     ax, 5
    mov     word ptr [state_18F7], ax
    test    byte ptr [state_35C9], 4
    je      loc_1A73
    cmp     word ptr [actor_02 + 16], 1383h
    je      loc_1A73
    cmp     word ptr [actor_02 + 16], 0
    jne     loc_1A38
    mov     byte ptr [objects_24 + 1], 0
    mov     word ptr [actor_02 + 16], offset track_1383
    mov     byte ptr [actor_02 + 18], 0
    mov     byte ptr [actor_02 + 19], 5
    mov     byte ptr [actor_02 + 20], 2
    jmp     short loc_1A73
loc_1A38:
    cmp     byte ptr [actor_02], 1
    jne     loc_1A73
    mov     cx, 0Fh
loc_1A42:
    mov     ax, 18h
    call    random_word
    add     ax, 4
    add     ax, word ptr [player_x]
    mov     word ptr [state_138D], ax
    mov     ax, 2Fh
    call    random_word
    inc     ax
    add     ax, word ptr [player_y]
    mov     word ptr [state_138F], ax
    mov     ax, 4
    call    random_word
    add     al, 11h
    mov     byte ptr [state_138C], al
    mov     bx, 138Ah
    call    activate_object
    loop    loc_1A42
loc_1A73:
    ret

room_25:
    cmp     byte ptr [actor_02 + 1], 0Ch
    jne     loc_1ABE
    mov     bx, 13AEh
    mov     si, word ptr [bx + 7]
    mov     byte ptr [si + 8], 1
    call    activate_object
    mov     byte ptr [si + 8], 5
    call    activate_object
    mov     byte ptr [si + 8], 9
    call    activate_object
    mov     bx, 13B7h
    mov     si, word ptr [bx + 7]
    mov     byte ptr [si + 8], 1
    call    activate_object
    mov     byte ptr [si + 8], 4
    call    activate_object
    mov     bx, 13C0h
    mov     si, word ptr [bx + 7]
    mov     byte ptr [si + 8], 1
    call    activate_object
    mov     byte ptr [si + 8], 4
    call    activate_object
loc_1ABE:
    cmp     byte ptr [state_358C], 13h
    je      loc_1AC8
    jmp     near ptr loc_1BA1
loc_1AC8:
    cmp     byte ptr [player_sprite], 0
    jne     loc_1AD8
    mov     byte ptr cs:[cs_1BA2], 0
    jmp     near ptr loc_1BA1
loc_1AD8:
    cmp     byte ptr [player_sprite], 3
    jne     loc_1AE8
    mov     byte ptr cs:[cs_1BA2], 1
    jmp     near ptr loc_1BA1
loc_1AE8:
    cmp     byte ptr [player_sprite], 1
    jne     loc_1AFC
    cmp     byte ptr cs:[cs_1BA2], 0
    je      loc_1AFA
    jmp     near ptr loc_1BA1
loc_1AFA:
    jmp     short loc_1B41
loc_1AFC:
    cmp     byte ptr [player_sprite], 2
    je      loc_1B06
    jmp     near ptr loc_1BA1
loc_1B06:
    cmp     byte ptr cs:[cs_1BA2], 1
    je      loc_1B11
    jmp     near ptr loc_1BA1
loc_1B11:
    mov     cx, 6
loc_1B14:
    mov     bx, 149Dh
    mov     ax, word ptr [actor_04 + 6]
    call    random_word
    add     ax, word ptr [actor_04 + 2]
    mov     word ptr [bx + 3], ax
    mov     ax, word ptr [actor_04 + 8]
    call    random_word
    add     ax, word ptr [actor_04 + 4]
    mov     word ptr [bx + 5], ax
    mov     ax, 3
    call    random_word
    add     al, 0Fh
    mov     byte ptr [bx + 2], al
    call    activate_object
    loop    loc_1B14
loc_1B41:
    mov     cx, 0Ah
loc_1B44:
    mov     bx, 149Dh
    mov     ax, 13h
    call    random_word
    add     ax, word ptr [player_x]
    mov     word ptr [bx + 3], ax
    mov     ax, 2Bh
    call    random_word
    add     ax, word ptr [player_y]
    mov     word ptr [bx + 5], ax
    mov     ax, 3
    call    random_word
    add     al, 0Fh
    mov     byte ptr [bx + 2], al
    call    activate_object
    loop    loc_1B44
    mov     cx, 6
loc_1B74:
    mov     bx, 149Dh
    mov     ax, word ptr [actor_03 + 6]
    call    random_word
    add     ax, word ptr [actor_03 + 2]
    mov     word ptr [bx + 3], ax
    mov     ax, word ptr [actor_03 + 8]
    call    random_word
    add     ax, word ptr [actor_03 + 4]
    mov     word ptr [bx + 5], ax
    mov     ax, 3
    call    random_word
    add     al, 0Fh
    mov     byte ptr [bx + 2], al
    call    activate_object
    loop    loc_1B74
loc_1BA1:
    ret
cs_1BA2 label byte
    db 0

room_65:
    mov     ax, 14h
    call    random_word
    or      ax, ax
    jne     loc_1C00
    mov     ax, 96h
    call    random_word
    sub     ax, 5
    mov     word ptr [state_15A2], ax
    mov     ax, 2
    call    random_word
    or      ax, ax
    jne     loc_1BD9
    mov     word ptr [state_15A0], 0FFF8h
    mov     byte ptr [state_159F], 65h
    mov     word ptr [state_15AC], offset track_15BD
    mov     bx, 15C2h
    jmp     short loc_1BED
loc_1BD9:
    mov     word ptr [state_15A0], 148h
    mov     byte ptr [state_159F], 0E5h
    mov     word ptr [state_15AC], offset track_15CA
    mov     bx, 15CFh
loc_1BED:
    mov     ax, 4
    call    random_word
    shl     ax, 1
    add     ax, bx
    mov     word ptr [state_15B0], ax
    mov     bx, 159Dh
    call    activate_object
loc_1C00:
    cmp     word ptr [current_room], 41h
    jne     loc_1C2B
    cmp     byte ptr [actor_08], 0
    je      loc_1C19
    mov     si, offset actor_08
    mov     ax, 176h
    mov     bx, 69h
    jmp     short loc_1C4D
loc_1C19:
    cmp     byte ptr [actor_09], 0
    je      loc_1C82
    mov     si, offset actor_09
    mov     ax, 1F4h
    mov     bx, 47h
    jmp     short loc_1C4D
loc_1C2B:
    cmp     byte ptr [actor_07], 0
    je      loc_1C3D
    mov     si, offset actor_07
    mov     ax, 1Ah
    mov     bx, 8Ch
    jmp     short loc_1C4D
loc_1C3D:
    cmp     byte ptr [actor_08], 0
    je      loc_1C82
    mov     si, offset actor_08
    mov     ax, 1F0h
    mov     bx, 61h
loc_1C4D:
    sub     ax, word ptr [scroll_x]
    mov     word ptr [state_15DA], ax
    sub     ax, word ptr [player_x]
    jge     loc_1C5C
    neg     ax
loc_1C5C:
    cmp     ax, 4
    ja      loc_1C82
    mov     byte ptr [si], 0
    mov     word ptr [state_15DC], bx
    mov     cx, 6
    mov     bx, 15D7h
loc_1C6E:
    mov     ax, 1Eh
    call    random_word
    mov     byte ptr [state_15E8], al
    mov     byte ptr [state_15EC], al
    mov     byte ptr [state_15F0], al
    call    activate_object
    loop    loc_1C6E
loc_1C82:
    mov     al, byte ptr [state_35CA]
    shr     al, 1
    shr     al, 1
    shr     al, 1
    and     al, 7
    or      al, al
    je      loc_1C94
    jmp     near ptr loc_1E13
loc_1C94:
    mov     word ptr [state_18F5], 10Eh
    mov     word ptr [state_18F9], 190h
    mov     word ptr [state_18FB], 0C7h
    cmp     byte ptr [actor_02], 1
    je      loc_1CB0
    jmp     near ptr loc_20CC
loc_1CB0:
    cmp     word ptr [actor_02 + 16], 14C4h
    jne     loc_1CBB
    jmp     near ptr loc_20CC
loc_1CBB:
    cmp     word ptr [actor_02 + 16], 14E9h
    jne     loc_1D25
    mov     ax, word ptr [actor_02 + 2]
    sub     ax, word ptr [player_x]
    sub     ax, word ptr [player_width]
    jle     loc_1CD3
    jmp     near ptr loc_20CC
loc_1CD3:
    cmp     byte ptr [state_3594], 0
    jne     loc_1CDD
    jmp     near ptr loc_20CC
loc_1CDD:
    mov     word ptr [actor_02 + 16], offset track_14F7
    mov     byte ptr [actor_02 + 18], 0
    mov     byte ptr [actor_02 + 19], 1
    mov     word ptr [actor_02 + 21], offset track_14FC
    mov     byte ptr [actor_02 + 23], 0
    mov     byte ptr [actor_02 + 24], 1
    mov     word ptr [actor_02 + 26], offset track_1501
    mov     byte ptr [actor_02 + 28], 0
    mov     byte ptr [actor_02 + 29], 1
    call    reset_motion
    mov     word ptr [player_track_x], offset track_14B8
    mov     word ptr [player_track_y], offset track_14C1
    mov     word ptr [player_track_frames], 0
    jmp     near ptr loc_20CC
loc_1D25:
    cmp     word ptr [actor_02 + 16], 0
    je      loc_1D2F
    jmp     near ptr loc_1DD4
loc_1D2F:
    mov     ax, word ptr [player_x]
    add     ax, word ptr [scroll_x]
    cmp     ax, 0C8h
    jg      loc_1DA1
    mov     ax, word ptr [actor_02 + 4]
    add     ax, word ptr [actor_02 + 8]
    sub     ax, 0A9h
    jge     loc_1D49
    neg     ax
loc_1D49:
    cmp     ax, 4
    ja      loc_1DA1
    or      byte ptr [state_35CA], 8
    mov     word ptr [objects_65 + 7], 54E1h
    mov     word ptr [actor_02 + 16], offset track_14C4
    mov     byte ptr [actor_02 + 18], 0
    mov     byte ptr [actor_02 + 19], 1
    mov     word ptr [actor_02 + 21], offset track_14D5
    mov     byte ptr [actor_02 + 23], 0
    mov     byte ptr [actor_02 + 24], 1
    mov     word ptr [actor_02 + 26], offset track_14DF
    mov     byte ptr [actor_02 + 28], 0
    mov     byte ptr [actor_02 + 29], 1
    mov     word ptr [actor_03 + 16], 1A2Fh
    mov     byte ptr [actor_03 + 18], 0
    mov     byte ptr [actor_03 + 19], 7
    mov     byte ptr [actor_03 + 20], 2
    jmp     near ptr loc_20CC
loc_1DA1:
    mov     word ptr [actor_02 + 16], offset track_14E9
    mov     byte ptr [actor_02 + 18], 0
    mov     byte ptr [actor_02 + 19], 1
    mov     word ptr [actor_02 + 21], offset track_14EF
    mov     byte ptr [actor_02 + 23], 0
    mov     byte ptr [actor_02 + 24], 1
    mov     word ptr [actor_02 + 26], offset track_14F3
    mov     byte ptr [actor_02 + 28], 0
    mov     byte ptr [actor_02 + 29], 1
    jmp     near ptr loc_20CC
loc_1DD4:
    cmp     byte ptr [actor_02 + 1], 27h
    jge     loc_1DDE
    jmp     near ptr loc_20CC
loc_1DDE:
    cmp     byte ptr [actor_02 + 1], 29h
    jle     loc_1DE8
    jmp     near ptr loc_20CC
loc_1DE8:
    cmp     byte ptr [actor_02 + 19], 1
    jne     loc_1DF2
    jmp     near ptr loc_20CC
loc_1DF2:
    mov     ax, word ptr [actor_02 + 4]
    add     ax, word ptr [actor_02 + 8]
    sub     ax, word ptr [player_y]
    sub     ax, word ptr [player_height]
    jge     loc_1E0B
    add     word ptr [actor_02 + 4], 2
    jmp     near ptr loc_20CC
loc_1E0B:
    sub     word ptr [actor_02 + 4], 2
    jmp     near ptr loc_20CC
loc_1E13:
    cmp     al, 1
    jne     loc_1E91
    cmp     byte ptr [actor_02], 1
    je      loc_1E78
    mov     ax, word ptr [player_x]
    add     ax, word ptr [scroll_x]
    cmp     ax, 10Eh
    jge     loc_1E2D
    jmp     near ptr loc_20CC
loc_1E2D:
    mov     ax, 142h
    sub     ax, word ptr [scroll_x]
    mov     word ptr [actor_02 + 2], ax
    mov     word ptr [actor_02 + 4], 7Fh
    mov     byte ptr [actor_02 + 1], 20h
    mov     word ptr [actor_02 + 10], 0C8h
    mov     word ptr [actor_02 + 16], offset track_1506
    mov     byte ptr [actor_02 + 18], 0
    mov     byte ptr [actor_02 + 19], 1
    mov     word ptr [actor_02 + 21], offset track_150C
    mov     byte ptr [actor_02 + 23], 0
    mov     byte ptr [actor_02 + 24], 1
    mov     word ptr [actor_02 + 26], offset track_150F
    mov     byte ptr [actor_02 + 28], 0
    mov     byte ptr [actor_02 + 29], 1
loc_1E78:
    mov     ax, word ptr [actor_02 + 2]
    add     ax, word ptr [scroll_x]
    mov     word ptr [state_18F5], ax
    mov     word ptr [state_18F9], 140h
    mov     word ptr [state_18FB], 0C7h
    jmp     near ptr loc_20CC
loc_1E91:
    cmp     al, 2
    jne     loc_1EF4
    cmp     word ptr [current_room], 41h
    je      loc_1E9F
    jmp     near ptr loc_20CC
loc_1E9F:
    cmp     byte ptr [actor_02], 1
    jne     loc_1EA9
    jmp     near ptr loc_20CC
loc_1EA9:
    mov     ax, 1BFh
    sub     ax, word ptr [scroll_x]
    mov     word ptr [actor_02 + 2], ax
    mov     word ptr [actor_02 + 4], 65h
    mov     byte ptr [actor_02 + 1], 1Fh
    mov     word ptr [actor_02 + 10], 0
    mov     word ptr [actor_02 + 16], offset track_1515
    mov     byte ptr [actor_02 + 18], 0
    mov     byte ptr [actor_02 + 19], 1
    mov     word ptr [actor_02 + 21], offset track_151A
    mov     byte ptr [actor_02 + 23], 0
    mov     byte ptr [actor_02 + 24], 1
    mov     word ptr [actor_02 + 26], offset track_151F
    mov     byte ptr [actor_02 + 28], 0
    mov     byte ptr [actor_02 + 29], 1
loc_1EF4:
    cmp     al, 3
    jne     loc_1F25
    cmp     word ptr [current_room], 4Dh
    je      loc_1F02
    jmp     near ptr loc_20CC
loc_1F02:
    cmp     byte ptr [actor_02], 1
    je      loc_1F0C
    jmp     near ptr loc_20CC
loc_1F0C:
    mov     ax, word ptr [actor_02 + 2]
    add     ax, word ptr [scroll_x]
    mov     word ptr [state_18F5], ax
    mov     word ptr [state_18F9], 140h
    mov     word ptr [state_18FB], 0C7h
    jmp     near ptr loc_20CC
loc_1F25:
    cmp     al, 4
    je      loc_1F2C
    jmp     near ptr loc_1FAA - 10000h    ; force E9, same 16-bit IP
loc_1F2C:
    cmp     word ptr [current_room], 4Dh
    je      loc_1F36
    jmp     near ptr loc_20CC
loc_1F36:
    cmp     byte ptr [actor_02], 1
    je      loc_1F91
    mov     ax, word ptr [player_x]
    add     ax, word ptr [scroll_x]
    cmp     ax, 78h
    jge     loc_1F4C
    jmp     near ptr loc_20CC
loc_1F4C:
    mov     ax, 0CBh
    sub     ax, word ptr [scroll_x]
    mov     word ptr [actor_02 + 2], ax
    mov     word ptr [actor_02 + 4], 6Dh
    mov     byte ptr [actor_02 + 1], 1Fh
    mov     word ptr [actor_02 + 16], offset track_1515
    mov     byte ptr [actor_02 + 18], 0
    mov     byte ptr [actor_02 + 19], 1
    mov     word ptr [actor_02 + 21], offset track_151A
    mov     byte ptr [actor_02 + 23], 0
    mov     byte ptr [actor_02 + 24], 1
    mov     word ptr [actor_02 + 26], offset track_151F
    mov     byte ptr [actor_02 + 28], 0
    mov     byte ptr [actor_02 + 29], 1
loc_1F91:
    mov     ax, word ptr [actor_02 + 2]
    add     ax, word ptr [scroll_x]
    mov     word ptr [state_18F5], ax
    mov     word ptr [state_18F9], 140h
    mov     word ptr [state_18FB], 0C7h
    jmp     near ptr loc_20CC
loc_1FAA:
    cmp     al, 5
    je      loc_1FB1
    jmp     near ptr loc_2033
loc_1FB1:
    cmp     word ptr [current_room], 4Dh
    je      loc_1FBB
    jmp     near ptr loc_20CC
loc_1FBB:
    cmp     byte ptr [actor_02], 1
    je      loc_2016
    mov     ax, word ptr [player_x]
    add     ax, word ptr [scroll_x]
    cmp     ax, 15Eh
    jge     loc_1FD1
    jmp     near ptr loc_20CC
loc_1FD1:
    mov     ax, 111h
    sub     ax, word ptr [scroll_x]
    mov     word ptr [actor_02 + 2], ax
    mov     word ptr [actor_02 + 4], 5Dh
    mov     byte ptr [actor_02 + 1], 1Fh
    mov     word ptr [actor_02 + 16], offset track_1524
    mov     byte ptr [actor_02 + 18], 0
    mov     byte ptr [actor_02 + 19], 1
    mov     word ptr [actor_02 + 21], offset track_152C
    mov     byte ptr [actor_02 + 23], 0
    mov     byte ptr [actor_02 + 24], 1
    mov     word ptr [actor_02 + 26], offset track_1532
    mov     byte ptr [actor_02 + 28], 0
    mov     byte ptr [actor_02 + 29], 1
loc_2016:
    mov     word ptr [state_18F5], 0
    mov     ax, word ptr [actor_02 + 2]
    add     ax, word ptr [actor_02 + 6]
    add     ax, word ptr [scroll_x]
    mov     word ptr [state_18F9], ax
    mov     word ptr [state_18FB], 0C7h
    jmp     near ptr loc_20CC
loc_2033:
    cmp     al, 6
    je      loc_203A
    jmp     near ptr loc_20CC
loc_203A:
    cmp     word ptr [current_room], 4Dh
    je      loc_2044
    jmp     near ptr loc_20CC
loc_2044:
    cmp     byte ptr [actor_02], 1
    jne     loc_204E
    jmp     near ptr loc_20CC - 10000h    ; force E9, same 16-bit IP
loc_204E:
    cmp     byte ptr [left_strip], 8
    jl      loc_20CC
    mov     ax, 0ABh
    call    has_inventory_item
    jb      loc_20CC
    mov     ax, 1CAh
    sub     ax, word ptr [scroll_x]
    mov     word ptr [actor_02 + 2], ax
    mov     word ptr [actor_02 + 4], 5Ch
    mov     byte ptr [actor_02 + 1], 1Fh
    mov     word ptr [actor_02 + 16], offset track_154D
    mov     byte ptr [actor_02 + 18], 0
    mov     byte ptr [actor_02 + 19], 1
    mov     word ptr [actor_02 + 21], offset track_156B
    mov     byte ptr [actor_02 + 23], 0
    mov     byte ptr [actor_02 + 24], 1
    mov     word ptr [actor_02 + 26], offset track_1581
    mov     byte ptr [actor_02 + 28], 0
    mov     byte ptr [actor_02 + 29], 1
    mov     word ptr [actor_06 + 16], offset track_1597
    mov     byte ptr [actor_06 + 18], 0
    mov     byte ptr [actor_06 + 19], 5
    mov     byte ptr [actor_06 + 20], 2
    mov     word ptr [actor_06 + 26], offset track_159B
    mov     byte ptr [actor_06 + 28], 0
    mov     byte ptr [actor_06 + 29], 5
    mov     byte ptr [actor_06 + 30], 2
loc_20CC:
    ret

room_72:
    test    byte ptr [state_35CA], 0C0h
    jne     loc_20E7
    cmp     byte ptr [state_3595], 1
    jne     loc_20E7
    mov     word ptr [state_358D], 0
    mov     word ptr [state_358F], 60h
loc_20E7:
    mov     al, byte ptr [state_35CA]
    rol     al, 1
    rol     al, 1
    and     al, 3
    or      al, al
    je      loc_20F7
    jmp     near ptr loc_225A
loc_20F7:
    cmp     word ptr [player_track_x], 0
    je      loc_2101
    jmp     near ptr loc_2549
loc_2101:
    cmp     word ptr [actor_02 + 16], 0
    je      loc_210B
    jmp     near ptr loc_2549
loc_210B:
    cmp     word ptr [actor_08 + 16], 0
    je      loc_2115
    jmp     near ptr loc_21C0
loc_2115:
    mov     word ptr [actor_02 + 16], offset track_1667
    mov     byte ptr [actor_02 + 18], 0
    mov     byte ptr [actor_02 + 19], 1
    mov     byte ptr [actor_02 + 20], 2
    mov     word ptr [actor_02 + 21], offset track_1671
    mov     byte ptr [actor_02 + 23], 0
    mov     byte ptr [actor_02 + 24], 1
    mov     byte ptr [actor_02 + 25], 2
    mov     word ptr [actor_02 + 26], offset track_1679
    mov     byte ptr [actor_02 + 28], 0
    mov     byte ptr [actor_02 + 29], 1
    mov     byte ptr [actor_02 + 30], 2
    mov     word ptr [actor_04 + 16], offset track_1681
    mov     byte ptr [actor_04 + 18], 0
    mov     byte ptr [actor_04 + 19], 5
    mov     byte ptr [actor_04 + 20], 2
    mov     word ptr [actor_05 + 16], offset track_1681
    mov     byte ptr [actor_05 + 18], 0
    mov     byte ptr [actor_05 + 19], 5
    mov     byte ptr [actor_05 + 20], 2
    mov     word ptr [actor_08 + 16], offset track_16A2
    mov     byte ptr [actor_08 + 18], 0
    mov     byte ptr [actor_08 + 19], 15h
    mov     byte ptr [actor_08 + 20], 2
    mov     word ptr [actor_08 + 21], offset track_16AD
    mov     byte ptr [actor_08 + 23], 0
    mov     byte ptr [actor_08 + 24], 15h
    mov     byte ptr [actor_08 + 25], 2
    mov     word ptr [actor_08 + 26], offset track_16C0
    mov     byte ptr [actor_08 + 28], 0
    mov     byte ptr [actor_08 + 29], 15h
    mov     byte ptr [actor_08 + 30], 2
    jmp     near ptr loc_2549
loc_21C0:
    cmp     byte ptr [state_358C], 1Bh
    jne     loc_2238
    cmp     word ptr [actor_08 + 2], 78h
    jle     loc_21D1
    jmp     near ptr loc_2549
loc_21D1:
    xor     byte ptr [state_35CA], 40h
    mov     word ptr [player_track_x], offset track_16D3
    mov     byte ptr [state_2C3D], 0
    mov     byte ptr [state_2C3E], 0Dh
    mov     word ptr [player_track_y], offset track_16D8
    mov     byte ptr [state_2C42], 0
    mov     byte ptr [state_2C43], 0Dh
    mov     word ptr [actor_08 + 16], offset track_16DA
    mov     byte ptr [actor_08 + 18], 0
    mov     byte ptr [actor_08 + 19], 1
    mov     byte ptr [actor_08 + 20], 2
    mov     word ptr [actor_08 + 21], offset track_16E2
    mov     byte ptr [actor_08 + 23], 0
    mov     byte ptr [actor_08 + 24], 1
    mov     byte ptr [actor_08 + 25], 2
    mov     word ptr [actor_08 + 26], offset track_16E8
    mov     byte ptr [actor_08 + 28], 0
    mov     byte ptr [actor_08 + 29], 1
    mov     byte ptr [actor_08 + 30], 2
    jmp     near ptr loc_2549
loc_2238:
    cmp     word ptr [actor_08 + 2], 55h
    je      loc_2242
    jmp     near ptr loc_2549
loc_2242:
    call    reset_motion
    mov     word ptr [player_track_x], offset track_162D
    mov     word ptr [player_track_y], offset track_1647
    mov     word ptr [player_track_frames], offset track_1657
    jmp     near ptr loc_2549
loc_225A:
    cmp     al, 1
    je      loc_2261
    jmp     near ptr loc_2325
loc_2261:
    cmp     word ptr [player_track_x], 0
    jne     loc_22D8
    cmp     word ptr [actor_02 + 16], 0
    jne     loc_22D8
    mov     word ptr [actor_02 + 16], offset track_16EE
    mov     byte ptr [actor_02 + 18], 0
    mov     byte ptr [actor_02 + 19], 1
    mov     byte ptr [actor_02 + 20], 2
    mov     word ptr [actor_02 + 21], offset track_16F8
    mov     byte ptr [actor_02 + 23], 0
    mov     byte ptr [actor_02 + 24], 1
    mov     byte ptr [actor_02 + 25], 2
    mov     word ptr [actor_02 + 26], offset track_1700
    mov     byte ptr [actor_02 + 28], 0
    mov     byte ptr [actor_02 + 29], 1
    mov     byte ptr [actor_02 + 30], 2
    mov     word ptr [actor_04 + 16], offset track_1708
    mov     byte ptr [actor_04 + 18], 0
    mov     byte ptr [actor_04 + 19], 5
    mov     byte ptr [actor_04 + 20], 2
    mov     word ptr [actor_05 + 16], offset track_1708
    mov     byte ptr [actor_05 + 18], 0
    mov     byte ptr [actor_05 + 19], 5
    mov     byte ptr [actor_05 + 20], 2
loc_22D8:
    cmp     byte ptr [actor_04], 1
    jne     loc_2303
    mov     cx, 1
    mov     bx, 1765h
loc_22E5:
    mov     ax, 0Bh
    call    random_word
    xor     ah, ah
    shl     ax, 1
    shl     ax, 1
    add     ax, offset lookup_17A8
    mov     si, ax
    lodsw
    mov     word ptr [state_1768], ax
    lodsw
    mov     word ptr [state_176A], ax
    call    activate_object
    loop    loc_22E5
loc_2303:
    cmp     byte ptr [actor_02 + 19], 3
    je      loc_230D
    jmp     near ptr loc_2549
loc_230D:
    call    reset_motion
    mov     word ptr [player_track_x], offset track_162D
    mov     word ptr [player_track_y], offset track_1647
    mov     word ptr [player_track_frames], offset track_1657
    jmp     near ptr loc_2549
loc_2325:
    cmp     al, 2
    je      loc_232C
    jmp     near ptr loc_24F6
loc_232C:
    cmp     word ptr [player_track_x], 0
    je      loc_2336
    jmp     near ptr loc_2549
loc_2336:
    cmp     word ptr [actor_02 + 16], 0
    je      loc_2340
    jmp     near ptr loc_2407
loc_2340:
    cmp     word ptr [actor_06 + 16], 0
    je      loc_234A
    jmp     near ptr loc_2407
loc_234A:
    mov     word ptr [actor_02 + 16], offset track_17D4
    mov     byte ptr [actor_02 + 18], 0
    mov     byte ptr [actor_02 + 19], 1
    mov     byte ptr [actor_02 + 20], 2
    mov     word ptr [actor_02 + 21], offset track_17E1
    mov     byte ptr [actor_02 + 23], 0
    mov     byte ptr [actor_02 + 24], 1
    mov     byte ptr [actor_02 + 25], 2
    mov     word ptr [actor_02 + 26], offset track_17EC
    mov     byte ptr [actor_02 + 28], 0
    mov     byte ptr [actor_02 + 29], 1
    mov     byte ptr [actor_02 + 30], 2
    mov     word ptr [actor_06 + 16], offset track_17F7
    mov     byte ptr [actor_06 + 18], 0
    mov     byte ptr [actor_06 + 19], 0Bh
    mov     byte ptr [actor_06 + 20], 2
    mov     word ptr [actor_06 + 21], offset track_1801
    mov     byte ptr [actor_06 + 23], 0
    mov     byte ptr [actor_06 + 24], 0Bh
    mov     byte ptr [actor_06 + 25], 2
    mov     word ptr [actor_06 + 26], offset track_1808
    mov     byte ptr [actor_06 + 28], 0
    mov     byte ptr [actor_06 + 29], 0Bh
    mov     byte ptr [actor_06 + 30], 2
    mov     word ptr [actor_07 + 16], offset track_17F7
    mov     byte ptr [actor_07 + 18], 0
    mov     byte ptr [actor_07 + 19], 0Bh
    mov     byte ptr [actor_07 + 20], 2
    mov     word ptr [actor_07 + 21], offset track_1801
    mov     byte ptr [actor_07 + 23], 0
    mov     byte ptr [actor_07 + 24], 0Bh
    mov     byte ptr [actor_07 + 25], 2
    mov     word ptr [actor_07 + 26], offset track_1808
    mov     byte ptr [actor_07 + 28], 0
    mov     byte ptr [actor_07 + 29], 0Bh
    mov     byte ptr [actor_07 + 30], 2
loc_2407:
    cmp     byte ptr [actor_07 + 18], 4
    je      loc_2411
    jmp     near ptr loc_2549
loc_2411:
    cmp     byte ptr [actor_09], 1
    je      loc_241B
    jmp     near ptr loc_24DF
loc_241B:
    xor     byte ptr [state_35CA], 40h
    mov     word ptr [actor_02 + 16], offset track_1829
    mov     byte ptr [actor_02 + 18], 0
    mov     byte ptr [actor_02 + 19], 2
    mov     byte ptr [actor_02 + 20], 2
    mov     word ptr [actor_02 + 21], offset track_183F
    mov     byte ptr [actor_02 + 23], 0
    mov     byte ptr [actor_02 + 24], 2
    mov     byte ptr [actor_02 + 25], 2
    mov     word ptr [actor_02 + 26], offset track_1853
    mov     byte ptr [actor_02 + 28], 0
    mov     byte ptr [actor_02 + 29], 2
    mov     byte ptr [actor_02 + 30], 2
    mov     word ptr [actor_06 + 16], offset track_180F
    mov     byte ptr [actor_06 + 18], 0
    mov     byte ptr [actor_06 + 19], 2
    mov     byte ptr [actor_06 + 20], 2
    mov     word ptr [actor_06 + 21], offset track_1819
    mov     byte ptr [actor_06 + 23], 0
    mov     byte ptr [actor_06 + 24], 2
    mov     byte ptr [actor_06 + 25], 2
    mov     word ptr [actor_06 + 26], offset track_1821
    mov     byte ptr [actor_06 + 28], 0
    mov     byte ptr [actor_06 + 29], 2
    mov     byte ptr [actor_06 + 30], 2
    mov     word ptr [actor_07 + 16], offset track_180F
    mov     byte ptr [actor_07 + 18], 0
    mov     byte ptr [actor_07 + 19], 2
    mov     byte ptr [actor_07 + 20], 2
    mov     word ptr [actor_07 + 21], offset track_1819
    mov     byte ptr [actor_07 + 23], 0
    mov     byte ptr [actor_07 + 24], 2
    mov     byte ptr [actor_07 + 25], 2
    mov     word ptr [actor_07 + 26], offset track_1821
    mov     byte ptr [actor_07 + 28], 0
    mov     byte ptr [actor_07 + 29], 2
    mov     byte ptr [actor_07 + 30], 2
    jmp     short loc_2549
loc_24DF:
    call    reset_motion
    mov     word ptr [player_track_x], offset track_162D
    mov     word ptr [player_track_y], offset track_1647
    mov     word ptr [player_track_frames], offset track_1657
    jmp     short loc_2549
loc_24F6:
    cmp     byte ptr [actor_03], 0
    je      loc_2549
    cmp     word ptr [actor_02 + 16], 0
    jne     loc_2549
    mov     word ptr [state_358F], 3E7h
    call    reset_motion
    mov     word ptr [player_track_x], offset track_1867
    mov     word ptr [player_track_y], offset track_1897
    mov     word ptr [player_track_frames], offset track_18C3
    mov     word ptr [actor_09 + 16], 1A2Eh
    mov     byte ptr [actor_09 + 18], 0
    mov     byte ptr [actor_09 + 19], 1
    mov     byte ptr [actor_09 + 20], 2
    mov     word ptr [actor_03 + 16], 1A2Eh
    mov     byte ptr [actor_03 + 18], 0
    mov     byte ptr [actor_03 + 19], 1
    mov     byte ptr [actor_03 + 20], 2
loc_2549:
    ret
