; Movement  /  CS:0BF8h

; SI is the direction mask. Select a near tail from one of two 16-entry tables using
; the current room and player mode.
dispatch_direction:
    cmp     word ptr [current_room], 24h
    je      loc_0C02
    jmp     near ptr loc_0D0D
loc_0C02:
    cmp     byte ptr [state_358C], 0FEh
    je      loc_0C0C
    jmp     near ptr loc_0D0D
loc_0C0C:
    shl     si, 1
    jmp     word ptr cs:[si + alternate_direction_table]
alternate_direction_table label byte
    dw offset alt_dir_00
    dw offset alt_dir_01
    dw offset alt_dir_02
    dw offset alt_dir_00
    dw offset alt_dir_04
    dw offset alt_dir_05
    dw offset alt_dir_06
    dw offset alt_dir_00
    dw offset alt_dir_08
    dw offset alt_dir_09
    dw offset alt_dir_10
    dw offset alt_dir_00
    dw offset alt_dir_00
    dw offset alt_dir_00
    dw offset alt_dir_00
    dw offset alt_dir_00

alt_dir_00:
    mov     word ptr [player_track_x], 0
    mov     word ptr [player_track_y], 0
    mov     word ptr [player_track_frames], 0
    jmp     near ptr loc_0F5E

alt_dir_08:
    mov     word ptr [player_track_frames], 0ACCh
    jmp     short loc_0C6E

alt_dir_10:
    cmp     word ptr [player_track_frames], 0AC9h
    je      loc_0C6E
    mov     word ptr [player_track_frames], 0AC9h
    jmp     short loc_0C6E

alt_dir_09:
    cmp     word ptr [player_track_frames], 0AC6h
    je      loc_0C6E
    mov     word ptr [player_track_frames], 0AC6h
loc_0C6E:
    cmp     word ptr [player_track_y], 0AC4h
    jne     loc_0C79
    jmp     near ptr loc_0F5E
loc_0C79:
    mov     word ptr [player_track_y], 0AC4h
    jmp     short loc_0CEC

alt_dir_04:
    mov     word ptr [player_track_frames], 0ACCh
    jmp     short loc_0CA7

alt_dir_06:
    cmp     word ptr [player_track_frames], 0AC9h
    je      loc_0CA7
    mov     word ptr [player_track_frames], 0AC9h
    jmp     short loc_0CA7

alt_dir_05:
    cmp     word ptr [player_track_frames], 0AC6h
    je      loc_0CA7
    mov     word ptr [player_track_frames], 0AC6h
loc_0CA7:
    cmp     word ptr [player_track_y], 0AC2h
    jne     loc_0CB2
    jmp     near ptr loc_0F5E
loc_0CB2:
    mov     word ptr [player_track_y], 0AC2h
    jmp     short loc_0CEC

alt_dir_01:
    mov     word ptr [player_track_y], 0
    cmp     word ptr [player_track_frames], 0AC6h
    jne     loc_0CCB
    jmp     near ptr loc_0F5E
loc_0CCB:
    mov     word ptr [player_track_frames], 0AC6h
    jmp     short loc_0CEC

alt_dir_02:
    mov     word ptr [player_track_y], 0
    cmp     word ptr [player_track_frames], 0AC9h
    jne     loc_0CE4
    jmp     near ptr loc_0F5E
loc_0CE4:
    mov     word ptr [player_track_frames], 0AC9h
    jmp     short $+2
loc_0CEC:
    mov     byte ptr [state_2C42], 0
    mov     byte ptr [state_2C43], 2
    mov     byte ptr [state_2C44], 2
    mov     byte ptr [state_2C47], 0
    mov     byte ptr [state_2C48], 2
    mov     byte ptr [state_2C49], 2
    jmp     near ptr loc_0F5E
loc_0D0D:
    shl     si, 1
    jmp     word ptr cs:[si + direction_table]
direction_table label byte
    dw offset dir_00
    dw offset dir_01
    dw offset dir_02
    dw offset dir_00
    dw offset dir_04
    dw offset dir_05
    dw offset dir_06
    dw offset dir_00
    dw offset dir_08
    dw offset dir_09
    dw offset dir_10
    dw offset dir_00
    dw offset dir_00
    dw offset dir_00
    dw offset dir_00
    dw offset dir_00

dir_00:
    cmp     word ptr [player_track_x], 0
    jne     loc_0D3E
    jmp     near ptr loc_0F5E
loc_0D3E:
    cmp     byte ptr [player_sprite], 9
    jae     loc_0D4C
    mov     byte ptr [player_sprite], 0
    jmp     short loc_0D6D
loc_0D4C:
    cmp     byte ptr [player_sprite], 12h
    jae     loc_0D5A
    mov     byte ptr [player_sprite], 9
    jmp     short loc_0D6D
loc_0D5A:
    cmp     byte ptr [player_sprite], 80h
    jae     loc_0D68
    mov     byte ptr [player_sprite], 12h
    jmp     short loc_0D6D
loc_0D68:
    mov     byte ptr [player_sprite], 80h
loc_0D6D:
    mov     word ptr [player_track_x], 0
    mov     word ptr [player_track_y], 0
    mov     word ptr [player_track_frames], 0
    jmp     near ptr loc_0F5E

dir_08:
    mov     word ptr [player_track_frames], 0
    jmp     short loc_0D98

dir_10:
    mov     word ptr [player_track_frames], 0AB8h
    jmp     short loc_0D98

dir_09:
    mov     word ptr [player_track_frames], 0AB6h
loc_0D98:
    cmp     word ptr [player_track_x], 0A97h
    jne     loc_0DA3
    jmp     near ptr loc_0F5E
loc_0DA3:
    cmp     word ptr [player_track_x], 0A7Eh
    jne     loc_0DAE
    jmp     near ptr loc_0F5E
loc_0DAE:
    mov     word ptr [player_track_y], 0AB4h
    cmp     byte ptr [player_sprite], 0
    jb      loc_0DD0
    cmp     byte ptr [player_sprite], 8
    ja      loc_0DD0
    mov     word ptr [player_track_x], 0A7Eh
    mov     byte ptr [state_2C43], 2
    jmp     near ptr loc_0ED6
loc_0DD0:
    mov     word ptr [player_track_x], 0A97h
    mov     byte ptr [state_2C43], 1
    jmp     near ptr loc_0ED6

dir_04:
    mov     word ptr [player_track_frames], 0
    jmp     short loc_0DF4

dir_06:
    mov     word ptr [player_track_frames], 0AB8h
    jmp     short loc_0DF4

dir_05:
    mov     word ptr [player_track_frames], 0AB6h
loc_0DF4:
    cmp     word ptr [player_track_x], 0A8Eh
    jne     loc_0DFF
    jmp     near ptr loc_0F5E
loc_0DFF:
    cmp     word ptr [player_track_x], 0A82h
    jne     loc_0E0A
    jmp     near ptr loc_0F5E
loc_0E0A:
    mov     word ptr [player_track_y], 0AB2h
    cmp     byte ptr [player_sprite], 80h
    jb      loc_0E31
    cmp     byte ptr [player_sprite], 88h
    ja      loc_0E31
    mov     word ptr [player_track_x], 0A82h
    mov     byte ptr [state_2C43], 2
    mov     byte ptr [state_2C48], 2
    jmp     near ptr loc_0ED6
loc_0E31:
    mov     word ptr [player_track_x], 0A8Eh
    mov     byte ptr [state_2C43], 1
    mov     byte ptr [state_2C48], 1
    jmp     near ptr loc_0ED6

dir_02:
    cmp     word ptr [player_track_x], 0AA9h
    jne     loc_0E4F
    jmp     near ptr loc_0F5E
loc_0E4F:
    cmp     word ptr [player_track_x], 0A86h
    jne     loc_0E5A
    jmp     near ptr loc_0F5E
loc_0E5A:
    mov     word ptr [player_track_y], 0
    mov     word ptr [player_track_frames], 0AB8h
    cmp     byte ptr [player_sprite], 9
    jb      loc_0E81
    cmp     byte ptr [player_sprite], 11h
    ja      loc_0E81
    mov     word ptr [player_track_x], 0A86h
    mov     byte ptr [state_2C48], 2
    jmp     short loc_0ED6
loc_0E81:
    mov     word ptr [player_track_x], 0AA9h
    mov     byte ptr [state_2C48], 1
    jmp     short loc_0ED6

dir_01:
    cmp     word ptr [player_track_x], 0AA0h
    jne     loc_0E99
    jmp     near ptr loc_0F5E
loc_0E99:
    cmp     word ptr [player_track_x], 0A8Ah
    jne     loc_0EA4
    jmp     near ptr loc_0F5E
loc_0EA4:
    mov     word ptr [player_track_y], 0
    mov     word ptr [player_track_frames], 0AB6h
    cmp     byte ptr [player_sprite], 12h
    jb      loc_0ECB
    cmp     byte ptr [player_sprite], 1Ah
    ja      loc_0ECB
    mov     word ptr [player_track_x], 0A8Ah
    mov     byte ptr [state_2C48], 2
    jmp     short loc_0ED6
loc_0ECB:
    mov     word ptr [player_track_x], 0AA0h
    mov     byte ptr [state_2C48], 1
loc_0ED6:
    cmp     byte ptr [state_358C], 14h
    jne     loc_0F3B
    cmp     word ptr [player_track_x], 0A97h
    je      loc_0EED
    cmp     word ptr [player_track_x], 0A7Eh
    jne     loc_0EF5
loc_0EED:
    mov     word ptr [player_track_y], 0ABCh
    jmp     short loc_0F3B
loc_0EF5:
    cmp     word ptr [player_track_x], 0A8Eh
    je      loc_0F05
    cmp     word ptr [player_track_x], 0A82h
    jne     loc_0F0D
loc_0F05:
    mov     word ptr [player_track_y], 0ABAh
    jmp     short loc_0F3B
loc_0F0D:
    cmp     word ptr [player_track_x], 0AA9h
    je      loc_0F1D
    cmp     word ptr [player_track_x], 0A86h
    jne     loc_0F25
loc_0F1D:
    mov     word ptr [player_track_frames], 0AC0h
    jmp     short loc_0F3B
loc_0F25:
    cmp     word ptr [player_track_x], 0AA0h
    je      loc_0F35
    cmp     word ptr [player_track_x], 0A8Ah
    jne     loc_0F3B
loc_0F35:
    mov     word ptr [player_track_frames], 0ABEh
loc_0F3B:
    mov     byte ptr [state_2C3D], 0
    mov     byte ptr [state_2C3E], 1
    mov     byte ptr [state_2C3F], 1
    mov     byte ptr [state_2C42], 0
    mov     byte ptr [state_2C44], 1
    mov     byte ptr [state_2C47], 0
    mov     byte ptr [state_2C49], 1
loc_0F5E:
    ret

; DS:SI points to an actor. Compare its position with the player and return the motion
; result in AX. Save BX, CX and DX.
resolve_motion:
    push    bx
    push    cx
    push    dx
    mov     word ptr [state_359C], 2
    mov     cx, word ptr [si + 2]
    mov     dx, word ptr [si + 4]
    sub     cx, word ptr [player_x]
    sub     dx, word ptr [player_y]
    sub     dx, word ptr [player_height]
    inc     dx
    mov     ax, word ptr [player_width]
    shr     ax, 1
    dec     ax
    sub     cx, ax
    mov     ax, cx
    or      ax, ax
    jge     loc_0F8B
    neg     ax
loc_0F8B:
    mov     bx, dx
    or      bx, bx
    jge     loc_0F93
    neg     bx
loc_0F93:
    cmp     word ptr [current_room], 24h
    jne     loc_0FCE
    cmp     byte ptr [state_358C], 0FEh
    jne     loc_0FCE
    cmp     ax, bx
    jl      loc_0FB5
    or      ax, ax
    jne     loc_0FAC
    jmp     near ptr loc_10E0
loc_0FAC:
    mov     word ptr [state_359A], ax
    or      cx, cx
    jl      loc_1018
    jmp     short loc_1001
loc_0FB5:
    or      bx, bx
    jne     loc_0FBC
    jmp     near ptr loc_10E0
loc_0FBC:
    shl     bx, 1
    mov     word ptr [state_359A], bx
    xchg    cx, dx
    or      cx, cx
    jge     loc_0FCB
    jmp     near ptr loc_109E
loc_0FCB:
    jmp     near ptr loc_1087
loc_0FCE:
    cmp     ax, bx
    jge     loc_0FD5
    jmp     near ptr loc_105D
loc_0FD5:
    cmp     byte ptr [state_358C], 14h
    je      loc_0FDE
    shr     ax, 1
loc_0FDE:
    inc     ax
    shr     ax, 1
    or      ax, ax
    jne     loc_0FE8
    jmp     near ptr loc_10E0
loc_0FE8:
    mov     word ptr [state_359A], ax
    or      cx, cx
    jl      loc_1006
    cmp     byte ptr [player_sprite], 80h
    jb      loc_1001
    cmp     byte ptr [player_sprite], 88h
    ja      loc_1001
    inc     word ptr [state_359A]
loc_1001:
    mov     si, 4
    jmp     short loc_101B
loc_1006:
    cmp     byte ptr [player_sprite], 0
    jb      loc_1018
    cmp     byte ptr [player_sprite], 8
    ja      loc_1018
    inc     word ptr [state_359A]
loc_1018:
    mov     si, 8
loc_101B:
    call    dispatch_direction
    mov     cl, 8
    xor     al, al
    mov     ah, dl
    sar     dx, cl
    idiv    word ptr [state_359A]
    cwd
    mov     dl, ah
    shl     ax, cl
    mov     word ptr [state_35AC], dx
    mov     word ptr [state_35AA], ax
    mov     ax, word ptr [player_y]
    mov     word ptr [state_35A4], ax
    mov     word ptr [state_35A2], 0
    mov     ax, word ptr [player_x]
    mov     word ptr [state_35A0], ax
    mov     word ptr [state_359E], 0
    mov     word ptr [state_35A8], 0
    mov     word ptr [state_35A6], 0
    jmp     near ptr loc_10E0
loc_105D:
    xchg    cx, dx
    cmp     byte ptr [state_358C], 14h
    je      loc_1069
    inc     bx
    shr     bx, 1
loc_1069:
    or      bx, bx
    je      loc_10E0
    mov     word ptr [state_359A], bx
    or      cx, cx
    jl      loc_108C
    cmp     byte ptr [player_sprite], 12h
    jb      loc_1087
    cmp     byte ptr [player_sprite], 1Ah
    ja      loc_1087
    inc     word ptr [state_359A]
loc_1087:
    mov     si, 1
    jmp     short loc_10A1
loc_108C:
    cmp     byte ptr [player_sprite], 9
    jb      loc_109E
    cmp     byte ptr [player_sprite], 11h
    ja      loc_109E
    inc     word ptr [state_359A]
loc_109E:
    mov     si, 2
loc_10A1:
    call    dispatch_direction
    mov     cl, 8
    xor     al, al
    mov     ah, dl
    sar     dx, cl
    idiv    word ptr [state_359A]
    cwd
    mov     dl, ah
    shl     ax, cl
    mov     word ptr [state_35A8], dx
    mov     word ptr [state_35A6], ax
    mov     ax, word ptr [player_x]
    mov     word ptr [state_35A0], ax
    mov     word ptr [state_359E], 0
    mov     ax, word ptr [player_y]
    mov     word ptr [state_35A4], ax
    mov     word ptr [state_35A2], 0
    mov     word ptr [state_35AC], 0
    mov     word ptr [state_35AA], 0
loc_10E0:
    mov     ax, word ptr [state_359A]
    or      ax, ax
    jne     loc_10E8
    inc     ax
loc_10E8:
    pop     dx
    pop     cx
    pop     bx
    ret

; Dispatch room logic using current_room. ES mirrors DS while updating state, then
; returns to its caller value. A null dispatch ends the update.
update_room:
    push    es
    mov     ax, ds
    mov     es, ax
    mov     byte ptr [state_18F3], 0
    mov     byte ptr [state_18F4], 0
    mov     word ptr [state_18F5], 0
    mov     word ptr [state_18F7], 0
    mov     word ptr [state_18F9], 0
    mov     word ptr [state_18FB], 0
    mov     si, offset actor_02
    mov     cx, 44h
loc_1119:
    cmp     byte ptr [si], 1
    je      loc_1121
    jmp     near ptr loc_1786
loc_1121:
    mov     ax, word ptr [si + 0Eh]
    cmp     ax, 400h
    jge     loc_112C
    jmp     near ptr loc_1786
loc_112C:
    cmp     ax, 400h
    jne     loc_115E
    mov     dx, 15h
    mov     ax, word ptr [si - 1Bh]
    shr     ax, 1
    add     ax, word ptr [si - 1Fh]
    mov     bx, ax
    sub     bx, word ptr [player_x]
    jge     loc_1146
    neg     bx
loc_1146:
    cmp     bx, 32h
    jle     loc_1155
    cmp     ax, word ptr [player_x]
    jge     loc_1154
    inc     dx
    jmp     short loc_1155
loc_1154:
    dec     dx
loc_1155:
    add     dx, word ptr [si - 1Fh]
    mov     word ptr [si + 2], dx
    jmp     near ptr loc_1786
loc_115E:
    cmp     ax, 401h
    jne     loc_11C0
    mov     ax, word ptr [si + 10h]
    or      ax, word ptr [si + 15h]
    or      ax, word ptr [si + 1Ah]
    je      loc_1171
    jmp     near ptr loc_1786
loc_1171:
    mov     al, byte ptr [player_sprite]
    mov     bl, byte ptr [state_358C]
    inc     bl
    xor     bh, bh
    shl     bx, 1
    shl     bx, 1
    mov     di, word ptr [bx + state_0E56]
    or      di, di
    jne     loc_118B
    jmp     near ptr loc_1786
loc_118B:
    mov     bx, word ptr [bx + state_0E58]
    cmp     byte ptr [state_358C], 0FFh
    jne     loc_119E
    test    al, 80h
    je      loc_119E
    sub     al, 5Eh
    jmp     short loc_11A7
loc_119E:
    cmp     byte ptr [state_358C], 2
    jne     loc_11A7
    and     al, 7Fh
loc_11A7:
    push    ax
    xlat
    cbw
    add     ax, word ptr [player_y]
    mov     word ptr [si + 4], ax
    pop     ax
    mov     bx, di
    xlat
    cbw
    add     ax, word ptr [player_x]
    mov     word ptr [si + 2], ax
    jmp     near ptr loc_1786
loc_11C0:
    cmp     ax, 406h
    jne     loc_121F
    cmp     word ptr [si + 4], 0C8h
    jl      loc_11D2
    mov     byte ptr [si], 0
    jmp     near ptr loc_1786
loc_11D2:
    cmp     word ptr [current_room], 8
    jne     loc_121C
    cmp     word ptr [si + 4], 91h
    jge     loc_11E3
    jmp     near ptr loc_1786
loc_11E3:
    mov     ax, 4
    call    random_word
    or      al, al
    je      loc_11F0
    jmp     near ptr loc_1786
loc_11F0:
    mov     word ptr [si + 0Eh], 0FFFFh
    mov     word ptr [si + 10h], offset track_131B
    mov     byte ptr [si + 12h], 0
    mov     byte ptr [si + 13h], 1
    mov     byte ptr [si + 14h], 2
    mov     word ptr [si + 15h], offset track_1322
    mov     byte ptr [si + 17h], 0
    mov     byte ptr [si + 18h], 1
    mov     byte ptr [si + 19h], 2
    mov     word ptr [si + 1Ah], 0
loc_121C:
    jmp     near ptr loc_1786
loc_121F:
    cmp     ax, 407h
    je      loc_1227
    jmp     near ptr loc_12C8
loc_1227:
    cmp     byte ptr [state_3594], 0
    jne     loc_1231
    jmp     near ptr loc_1786
loc_1231:
    cmp     word ptr [si + 10h], 0
    jne     loc_1286
    mov     ax, word ptr [player_x]
    sub     ax, word ptr [si + 2]
    cmp     ax, 0FFE8h
    jg      loc_1245
    jmp     near ptr loc_1786
loc_1245:
    cmp     ax, 18h
    jl      loc_124D
    jmp     near ptr loc_1786
loc_124D:
    mov     word ptr [si + 10h], offset track_1008
    mov     byte ptr [si + 12h], 0
    mov     byte ptr [si + 13h], 6
    mov     word ptr [si + 15h], offset track_101F
    mov     byte ptr [si + 17h], 0
    mov     byte ptr [si + 18h], 6
    mov     word ptr [si + 1Ah], offset track_1032
    mov     byte ptr [si + 1Ch], 0
    mov     byte ptr [si + 1Dh], 6
    mov     bx, 0FEDh
    mov     ax, word ptr [si + 2]
    sub     ax, 1Ch
    mov     word ptr [bx + 3], ax
    call    activate_object
    jmp     near ptr loc_1786
loc_1286:
    cmp     byte ptr [si + 12h], 5
    je      loc_128F
    jmp     near ptr loc_1786
loc_128F:
    mov     ax, word ptr [player_x]
    sub     ax, word ptr [si + 2]
    cmp     ax, 0FFF0h
    jg      loc_129D
    jmp     near ptr loc_1786
loc_129D:
    cmp     ax, 10h
    jl      loc_12A5
    jmp     near ptr loc_1786
loc_12A5:
    mov     word ptr [si + 0Eh], 0FFFFh
    call    reset_motion
    mov     word ptr [player_y], 8Ah
    mov     word ptr [player_track_x], offset track_0F94
    mov     word ptr [player_track_y], offset track_0FAA
    mov     word ptr [player_track_frames], offset track_0FB9
    jmp     near ptr loc_1786
loc_12C8:
    cmp     ax, 408h
    jne     loc_12F6
    mov     ax, word ptr [scroll_x]
    add     ax, word ptr [si + 2]
    mov     word ptr [state_18F5], ax
    add     ax, word ptr [si + 6]
    mov     word ptr [state_18F9], ax
    mov     word ptr [state_18FB], 0C7h
    mov     ax, word ptr [si + 2]
    add     ax, word ptr [si + 6]
    add     ax, 40h
    jle     loc_12F0
    jmp     near ptr loc_1786
loc_12F0:
    mov     byte ptr [si], 0
    jmp     near ptr loc_1786
loc_12F6:
    cmp     ax, 409h
    jne     loc_135D
    mov     ax, word ptr [scroll_x]
    add     ax, word ptr [si + 2]
    mov     word ptr [state_18F5], ax
    add     ax, word ptr [si + 6]
    mov     word ptr [state_18F9], ax
    mov     word ptr [state_18FB], 0C7h
    cmp     byte ptr [state_3594], 0
    jne     loc_131A
    jmp     near ptr loc_1786
loc_131A:
    mov     ax, word ptr [si + 2]
    sub     ax, word ptr [player_x]
    cmp     ax, 1Ch
    jl      loc_133F
    cmp     byte ptr [si + 12h], 0
    jne     loc_132F
    jmp     near ptr loc_1786
loc_132F:
    cmp     byte ptr [si + 12h], 3
    jne     loc_1338
    jmp     near ptr loc_1786
loc_1338:
    sub     word ptr [si + 2], 2
    jmp     near ptr loc_1786
loc_133F:
    call    reset_motion
    mov     word ptr [player_y], 8Ah
    mov     word ptr [player_track_x], offset track_0FC8
    mov     word ptr [player_track_y], offset track_0FD9
    mov     word ptr [player_track_frames], offset track_0FE3
    jmp     near ptr loc_1786
loc_135D:
    cmp     ax, 40Ah
    je      loc_1365
    jmp     near ptr loc_13E6
loc_1365:
    cmp     word ptr [player_track_x], 11F0h
    jne     loc_1370
    jmp     near ptr loc_1786
loc_1370:
    cmp     word ptr [player_track_x], 104Ah
    jne     loc_137B
    jmp     near ptr loc_1786
loc_137B:
    mov     ax, word ptr [si + 2]
    sub     ax, word ptr [player_x]
    jge     loc_13B6
    add     ax, word ptr [si + 6]
    sub     ax, 0Ah
    jg      loc_138F
    jmp     near ptr loc_1786
loc_138F:
    call    reset_motion
    mov     word ptr [player_track_x], offset track_11F0
    mov     byte ptr [state_2C3F], 1
    mov     word ptr [player_track_y], offset track_0E26
    mov     byte ptr [state_2C44], 1
    mov     word ptr [player_track_frames], offset track_0E46
    mov     byte ptr [state_2C49], 1
    jmp     near ptr loc_1786
loc_13B6:
    sub     ax, word ptr [player_width]
    jl      loc_13BF
    jmp     near ptr loc_1786
loc_13BF:
    call    reset_motion
    mov     word ptr [player_track_x], offset track_11F0
    mov     byte ptr [state_2C3F], 1
    mov     word ptr [player_track_y], offset track_0E36
    mov     byte ptr [state_2C44], 1
    mov     word ptr [player_track_frames], offset track_0E46
    mov     byte ptr [state_2C49], 1
    jmp     near ptr loc_1786
loc_13E6:
    cmp     ax, 40Bh
    je      loc_13EE
    jmp     near ptr loc_14C2
loc_13EE:
    cmp     word ptr [si + 10h], 1111h
    jne     loc_13F8
    jmp     near ptr loc_1786
loc_13F8:
    mov     ax, word ptr [si + 4]
    sub     ax, word ptr [player_y]
    cmp     ax, 1Ah
    jge     loc_1407
    jmp     near ptr loc_1485 - 10000h    ; force E9, same 16-bit IP
loc_1407:
    mov     ax, word ptr [player_y]
    add     ax, 1Ah
    mov     word ptr [si + 4], ax
    mov     word ptr [si + 10h], offset track_1111
    mov     byte ptr [si + 12h], 0
    mov     byte ptr [si + 13h], 13h
    mov     byte ptr [si + 14h], 2
    mov     word ptr [si + 15h], offset track_1143
    mov     byte ptr [si + 17h], 0
    mov     byte ptr [si + 18h], 13h
    mov     byte ptr [si + 19h], 1
    mov     word ptr [si + 1Ah], offset track_1186
    mov     byte ptr [si + 1Ch], 0
    mov     byte ptr [si + 1Dh], 13h
    mov     byte ptr [si + 1Eh], 1
    mov     word ptr [player_track_x], offset track_104A
    mov     byte ptr [state_2C3D], 0
    mov     byte ptr [state_2C3E], 1
    mov     byte ptr [state_2C3F], 1
    mov     word ptr [player_track_y], offset track_106A
    mov     byte ptr [state_2C42], 0
    mov     byte ptr [state_2C43], 1
    mov     byte ptr [state_2C44], 1
    mov     word ptr [player_track_frames], offset track_10B1
    mov     byte ptr [state_2C47], 0
    mov     byte ptr [state_2C48], 1
    mov     byte ptr [state_2C49], 1
    jmp     near ptr loc_1786
loc_1485:
    cmp     word ptr [si + 1Ah], 110Fh
    jne     loc_148F
    jmp     near ptr loc_1786
loc_148F:
    cmp     byte ptr [si + 12h], 0Dh
    je      loc_1498
    jmp     near ptr loc_1786
loc_1498:
    mov     word ptr [si + 10h], offset track_110D
    mov     byte ptr [si + 12h], 0
    mov     byte ptr [si + 13h], 1
    mov     byte ptr [si + 14h], 1
    mov     word ptr [si + 15h], 0
    mov     word ptr [si + 1Ah], offset track_110F
    mov     byte ptr [si + 1Ch], 0
    mov     byte ptr [si + 1Dh], 1
    mov     byte ptr [si + 1Eh], 1
    jmp     near ptr loc_1786
loc_14C2:
    cmp     ax, 40Ch
    je      loc_14CA
    jmp     near ptr loc_15BD
loc_14CA:
    cmp     word ptr [si + 2], 140h
    jl      loc_14D7
    mov     byte ptr [si], 3
    jmp     near ptr loc_1786
loc_14D7:
    mov     ax, word ptr [si + 2]
    add     word ptr [si + 2], 8
    cmp     ax, 140h
    jl      loc_14E9
    mov     byte ptr [si], 3
    jmp     near ptr loc_1786
loc_14E9:
    add     ax, 60h
    cmp     ax, word ptr [player_x]
    jl      loc_14FC
    dec     word ptr [si + 4]
    add     word ptr [si + 2], 8
    jmp     near ptr loc_1786
loc_14FC:
    mov     ax, word ptr [si + 4]
    sub     ax, word ptr [player_y]
    cmp     ax, 0FFECh
    je      loc_1512
    jg      loc_150F
    inc     word ptr [si + 4]
    jmp     short loc_1512
loc_150F:
    dec     word ptr [si + 4]
loc_1512:
    cmp     word ptr [si + 10h], 11C6h
    jne     loc_151C
    jmp     near ptr loc_1786
loc_151C:
    mov     ax, word ptr [player_x]
    sub     ax, word ptr [si + 2]
    cmp     ax, 90h
    jle     loc_152A
    jmp     near ptr loc_1786
loc_152A:
    cmp     ax, 7Ch
    jl      loc_156E
    cmp     byte ptr [state_358C], 8
    jne     loc_156E
    cmp     byte ptr [player_sprite], 1
    jl      loc_156E
    cmp     byte ptr [player_sprite], 2
    jg      loc_156E
    mov     word ptr [si + 10h], offset track_11C6
    mov     byte ptr [si + 12h], 0
    mov     byte ptr [si + 13h], 1
    mov     byte ptr [si + 14h], 1
    mov     word ptr [si + 1Ah], offset track_11DC
    mov     byte ptr [si + 1Ch], 0
    mov     byte ptr [si + 1Dh], 1
    mov     byte ptr [si + 1Eh], 1
    mov     byte ptr [object_389D + 1], 0
    jmp     near ptr loc_1786
loc_156E:
    cmp     byte ptr [state_358C], 8
    je      loc_157F
    cmp     byte ptr [state_3594], 0
    jne     loc_157F
    jmp     near ptr loc_1786
loc_157F:
    cmp     word ptr [player_track_x], 10F8h
    jne     loc_158A
    jmp     near ptr loc_1786
loc_158A:
    call    reset_motion
    mov     word ptr [player_track_x], offset track_10F8
    mov     byte ptr [state_2C3F], 1
    mov     word ptr [player_track_y], offset track_1104
    mov     byte ptr [state_2C44], 1
    mov     word ptr [player_track_frames], 0
    mov     word ptr [si + 15h], offset track_1104
    mov     byte ptr [si + 17h], 0
    mov     byte ptr [si + 18h], 1
    mov     byte ptr [si + 19h], 1
    jmp     near ptr loc_1786
loc_15BD:
    cmp     ax, 40Dh
    jne     loc_15FE
    cmp     word ptr [si + 10h], 0
    jne     loc_15CB
    jmp     near ptr loc_1786
loc_15CB:
    push    cx
    mov     cx, 5
    mov     bx, 132Eh
loc_15D2:
    mov     ax, 4
    call    random_word
    add     al, 1Ah
    mov     byte ptr [bx + 2], al
    mov     ax, word ptr [si + 6]
    call    random_word
    add     ax, word ptr [si + 2]
    mov     word ptr [bx + 3], ax
    mov     ax, word ptr [si + 8]
    call    random_word
    add     ax, word ptr [si + 4]
    mov     word ptr [bx + 5], ax
    call    activate_object
    loop    loc_15D2
    pop     cx
    jmp     near ptr loc_1786
loc_15FE:
    cmp     ax, 40Fh
    jne     loc_1673
    mov     ax, word ptr [si + 2]
    add     ax, word ptr [si + 6]
    test    byte ptr [actor_02], 2
    jne     loc_1667
    add     ax, 10h
    cmp     ax, word ptr [player_x]
    jge     loc_161C
    jmp     near ptr loc_1786
loc_161C:
    cmp     word ptr [si + 10h], 0
    je      loc_1625
    jmp     near ptr loc_1786
loc_1625:
    mov     word ptr [si + 10h], offset track_1324
    mov     byte ptr [si + 12h], 0
    mov     byte ptr [si + 13h], 1
    mov     byte ptr [si + 14h], 2
    mov     word ptr [si + 15h], offset track_132A
    mov     byte ptr [si + 17h], 0
    mov     byte ptr [si + 18h], 1
    mov     byte ptr [si + 19h], 2
    mov     word ptr [sequence_origin_x], 0Fh
    mov     ax, word ptr [player_y]
    add     ax, word ptr [player_height]
    dec     ax
    mov     word ptr [sequence_origin_y], ax
    push    si
    mov     si, offset state_1A36
    mov     word ptr [state_0DFA], si
    call    resolve_motion
    pop     si
    jmp     near ptr loc_1786
loc_1667:
    mov     word ptr [state_18F9], ax
    mov     word ptr [state_18FB], 0C7h
    jmp     near ptr loc_1786
loc_1673:
    cmp     ax, 411h
    jne     loc_16A3
    cmp     word ptr [player_y], 45h
    jg      loc_1682
    jmp     near ptr loc_1786
loc_1682:
    mov     ax, word ptr [player_x]
    add     ax, word ptr [player_width]
    sub     ax, word ptr [si + 2]
    jg      loc_1691
    jmp     near ptr loc_1786
loc_1691:
    sub     ax, word ptr [player_width]
    sub     ax, word ptr [si + 6]
    jl      loc_169D
    jmp     near ptr loc_1786
loc_169D:
    call    update_world_action
    jmp     near ptr loc_1786
loc_16A3:
    cmp     ax, 410h
    jne     loc_16EE
    mov     bx, word ptr [player_x]
    add     bx, 8
    mov     dx, word ptr [player_y]
    add     dx, -7
    mov     al, byte ptr [player_sprite]
    cmp     al, 9
    jae     loc_16C8
    mov     byte ptr [si + 1], 0
    add     bx, 3
    dec     dx
    dec     dx
    jmp     short loc_16E5
loc_16C8:
    cmp     al, 12h
    jae     loc_16D2
    mov     byte ptr [si + 1], 3
    jmp     short loc_16E5
loc_16D2:
    cmp     al, 80h
    jae     loc_16DC
    mov     byte ptr [si + 1], 1
    jmp     short loc_16E5
loc_16DC:
    mov     byte ptr [si + 1], 2
    sub     bx, 5
    dec     dx
    dec     dx
loc_16E5:
    mov     word ptr [si + 2], bx
    mov     word ptr [si + 4], dx
    jmp     near ptr loc_1786
loc_16EE:
    cmp     ax, 412h
    je      loc_16F6
    jmp     near ptr loc_1786
loc_16F6:
    cmp     byte ptr [si + 1], 3Ch
    je      loc_16FF
    jmp     near ptr loc_1786
loc_16FF:
    mov     ax, word ptr [si + 2]
    sub     ax, word ptr [player_x]
    jge     loc_170A
    neg     ax
loc_170A:
    cmp     ax, 14h
    jg      loc_1786
    mov     ax, word ptr [si + 4]
    add     ax, word ptr [si + 8]
    sub     ax, word ptr [player_y]
    sub     ax, word ptr [player_height]
    jge     loc_1721
    neg     ax
loc_1721:
    cmp     ax, 0Ah
    jg      loc_1786
    cmp     byte ptr [state_3594], 0
    je      loc_1786
    call    reset_motion
    mov     bx, 135Eh
    mov     ax, word ptr [player_x]
    add     ax, 4
    mov     word ptr [bx + 3], ax
    mov     ax, word ptr [player_y]
    add     ax, 5
    mov     word ptr [bx + 5], ax
    call    activate_object
    mov     ax, word ptr [player_x]
    add     ax, 0Ch
    mov     word ptr [bx + 3], ax
    mov     ax, word ptr [player_y]
    add     ax, 0Ah
    mov     word ptr [bx + 5], ax
    call    activate_object
    mov     ax, word ptr [player_x]
    add     ax, 8
    mov     word ptr [bx + 3], ax
    mov     ax, word ptr [player_y]
    add     ax, 0Fh
    mov     word ptr [bx + 5], ax
    call    activate_object
    mov     word ptr [player_track_x], offset track_1349
    mov     word ptr [player_track_y], offset track_1354
    mov     word ptr [player_track_frames], offset track_1359
    jmp     short $+2
loc_1786:
    add     si, 21h
    loop    loc_178D
    jmp     short loc_1790
loc_178D:
    jmp     near ptr loc_1119
loc_1790:
    pop     es
    mov     bx, word ptr [current_room]
    shl     bx, 1
    mov     bx, word ptr cs:[bx + room_dispatch]
    or      bx, bx
    je      loc_17A2
    jmp     bx
loc_17A2:
    ret
room_dispatch label byte
    dw 0
    dw offset room_01
    dw 0
    dw offset room_03
    dw 0
    dw offset room_05
    dw offset room_06
    dw 0
    dw offset room_08
    dw 0
    dw 0
    dw 0
    dw 0
    dw 0
    dw 0
    dw 0
    dw offset room_16
    dw offset room_17
    dw 0
    dw 0
    dw offset room_20
    dw 0
    dw 0
    dw 0
    dw offset room_24
    dw offset room_25
    dw 0
    dw 0
    dw 0
    dw 0
    dw offset room_30
    dw 0
    dw offset room_32
    dw offset room_33
    dw offset room_34
    dw offset room_35
    dw offset room_36
    dw 0
    dw offset room_38
    dw offset room_39
    dw offset room_40
    dw offset room_41
    dw offset room_42
    dw offset room_43
    dw offset room_44
    dw offset room_45
    dw offset room_46
    dw 0
    dw 0
    dw 0
    dw 0
    dw 0
    dw 0
    dw 0
    dw 0
    dw 0
    dw offset room_56
    dw offset room_57
    dw offset room_58
    dw 0
    dw 0
    dw 0
    dw 0
    dw offset room_63
    dw 0
    dw offset room_65
    dw 0
    dw 0
    dw 0
    dw 0
    dw 0
    dw 0
    dw offset room_72
    dw 0
    dw 0
    dw 0
    dw 0
    dw offset room_65
