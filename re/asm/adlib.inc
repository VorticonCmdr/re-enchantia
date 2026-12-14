; Adlib  /  CS:8CE2h

opl_channels label byte
    ; Nine channel records. Number, tick, duration, current and initial
    ; pattern, patch, order, repeats, transpose and saved pitch byte.
    db 9 * 17 dup (0)
instrument_offsets label byte
    row_offset = 0
    rept 24
        dw row_offset
        row_offset = row_offset + 15
    endm
track_end label byte
    db 0FFh
opl_songs label byte
    dw offset score_a, offset score_b

; AX song index. Initialize nine 17-byte CS channel states from the order directory.
start_adlib_song:
    mov     si, ax
    add     si, si
    mov     si, word ptr cs:[si + opl_songs]
    mov     di, offset opl_channels
    mov     cx, 9
    sub     dl, dl
loc_8DC1:
    mov     ax, word ptr cs:[si]
    mov     byte ptr cs:[di], dl
    mov     word ptr cs:[di + 1], 0
    mov     word ptr cs:[di + 3], 0
    mov     word ptr cs:[di + 5], offset track_end
    mov     word ptr cs:[di + 7], offset track_end
    mov     word ptr cs:[di + 9], 0
    mov     word ptr cs:[di + 0Bh], ax
    mov     word ptr cs:[di + 0Dh], 0
    mov     byte ptr cs:[di + 0Fh], 0
    inc     dl
    inc     si
    inc     si
    add     di, 11h
    loop    loc_8DC1
    ret

; Timer tick. Set DS to CS and advance voices on divisor expiry. Restore all general
; and segment registers.
advance_adlib_song:
    push    ax
    push    bx
    push    cx
    push    dx
    push    si
    push    di
    push    ds
    push    es
    push    bp
    cld
    mov     ax, cs
    mov     ds, ax
    dec     word ptr cs:[opl_ticks]
    jne     loc_8E51
    mov     ax, word ptr cs:[opl_divisor]
    mov     word ptr cs:[opl_ticks], ax
    mov     di, offset opl_channels
    call    advance_opl_channel
    mov     di, offset opl_channels + 17 * 1
    call    advance_opl_channel
    mov     di, offset opl_channels + 17 * 2
    call    advance_opl_channel
    mov     di, offset opl_channels + 17 * 3
    call    advance_opl_channel
    mov     di, offset opl_channels + 17 * 4
    call    advance_opl_channel
    mov     di, offset opl_channels + 17 * 5
    call    advance_opl_channel
    mov     di, offset opl_channels + 17 * 6
    call    advance_opl_channel
    mov     di, offset opl_channels + 17 * 7
    call    advance_opl_channel
    mov     di, offset opl_channels + 17 * 8
    call    advance_opl_channel
loc_8E51:
    pop     bp
    pop     es
    pop     ds
    pop     di
    pop     si
    pop     dx
    pop     cx
    pop     bx
    pop     ax
    ret
opl_ticks label byte
    dw 1
opl_divisor label byte
    dw 7

; DS = CS, DI channel state. Interpret its pattern and order cursor. FFFFh disables
; playback.
advance_opl_channel:
    cmp     word ptr cs:[di + 0Bh], -1
    jne     loc_8E67
    ret
loc_8E67:
    mov     ax, word ptr cs:[di + 1]
    inc     ax
    cmp     ax, word ptr cs:[di + 3]
    jae     loc_8E77
    mov     word ptr cs:[di + 1], ax
    ret
loc_8E77:
    mov     word ptr cs:[di + 1], 0
loc_8E7D:
    mov     si, word ptr cs:[di + 5]
loc_8E81:
    mov     bl, byte ptr cs:[si]
    or      bl, bl
    js      loc_8EBA
    inc     si
    mov     word ptr cs:[di + 5], si
    push    bx
    mov     bl, byte ptr cs:[di]
    mov     ah, byte ptr cs:[di + 10h]
    call    opl_key_off
    pop     bx
    or      bl, bl
    jne     loc_8E9E
    ret
loc_8E9E:
    add     bl, byte ptr cs:[di + 0Fh]
    sub     bh, bh
    add     bx, bx
    mov     cx, word ptr cs:[bx + opl_frequencies]
    mov     si, word ptr cs:[di + 9]
    mov     bl, byte ptr cs:[di]
    mov     byte ptr cs:[di + 10h], ch
    call    set_opl_voice
    ret
loc_8EBA:
    cmp     bl, 0FFh
    jne     loc_8F16
    dec     byte ptr cs:[di + 0Dh]
    js      loc_8ECF
    mov     si, word ptr cs:[di + 7]
    mov     word ptr cs:[di + 5], si
    jmp     short loc_8E7D
loc_8ECF:
    mov     byte ptr cs:[di + 0Dh], 0
    mov     si, word ptr cs:[di + 0Bh]
loc_8ED8:
    mov     ax, word ptr cs:[si]
    cmp     ax, 0FFFEh
    jne     loc_8EED
    mov     ax, word ptr cs:[si + 2]
    mov     word ptr cs:[di + 0Dh], ax
    add     si, 4
    jmp     short loc_8ED8
loc_8EED:
    cmp     ax, 0FFFFh
    jne     loc_8EF9
    mov     word ptr cs:[di + 0Bh], 0FFFFh
    ret
loc_8EF9:
    cmp     ax, 0FFFDh
    jne     loc_8F04
    mov     si, word ptr cs:[si + 2]
    jmp     short loc_8ED8
loc_8F04:
    add     si, 2
    mov     word ptr cs:[di + 0Bh], si
    mov     word ptr cs:[di + 7], ax
    mov     word ptr cs:[di + 5], ax
    jmp     near ptr loc_8E77
loc_8F16:
    cmp     bl, 0FEh
    jne     loc_8F33
    inc     si
    mov     bl, byte ptr cs:[si]
    sub     bh, bh
    add     bx, bx
    mov     ax, word ptr cs:[bx + instrument_offsets]
    add     ax, offset opl_patches
    mov     word ptr cs:[di + 9], ax
    inc     si
    jmp     near ptr loc_8E81
loc_8F33:
    cmp     bl, 0FDh
    jne     loc_8F44
    inc     si
    mov     al, byte ptr cs:[si]
    mov     byte ptr cs:[di + 0Fh], al
    inc     si
    jmp     near ptr loc_8E81
loc_8F44:
    and     bl, 7Fh
    mov     byte ptr cs:[di + 3], bl
    inc     si
    jmp     near ptr loc_8E81

; Silence channels, calibrate the OPL delays with the PIT and send initialization
; pairs. Save DS.
reset_opl:
    push    ds
    mov     bx, offset opl_channels
    mov     cx, 7
loc_8F56:
    mov     word ptr cs:[bx + 0Bh], 0FFFFh
    add     bx, 11h
    loop    loc_8F56
    in      al, 61h
    mov     byte ptr cs:[cs_8FF5], al
    or      al, 1
    and     al, 0FDh
    out     61h, al
    mov     al, 0B6h
    out     43h, al
    jmp     short $+2
loc_8F73:
    xor     al, al
    out     42h, al
    jmp     short $+2
loc_8F79:
    out     42h, al
    jmp     short $+2
loc_8F7D:
    mov     word ptr cs:[cs_8FF6], 0
    mov     cx, 10h
loc_8F87:
    call    measure_timer
    add     word ptr cs:[cs_8FF6], bx
    loop    loc_8F87
    mov     bx, word ptr cs:[cs_8FF6]
    shr     bx, 1
    shr     bx, 1
    shr     bx, 1
    shr     bx, 1
    cmp     bx, 0A28h
    jle     loc_8FA7
    mov     bx, 0A28h
loc_8FA7:
    mov     dx, 0
    mov     ax, 5140h
    div     bx
    inc     ax
    mov     ah, 0
    mov     word ptr cs:[opl_data_delay], ax
    shr     ax, 1
    shr     ax, 1
    shr     ax, 1
    inc     ax
    mov     ah, 0
    mov     word ptr cs:[opl_index_delay], ax
    mov     al, byte ptr cs:[cs_8FF5]
    out     61h, al
    mov     si, offset opl_init_pairs
    call    send_opl_pairs
    pop     ds
    ret

; Latch the PIT before and after the timing loop. BX holds the elapsed count. Save CX.
; Return with interrupts enabled.
measure_timer:
    push    cx
    cli
    mov     al, 0
    out     43h, al
    in      al, 40h
    mov     bl, al
    in      al, 40h
    mov     bh, al
    mov     cx, 100h
loc_8FE2:
    loop    loc_8FE2
    mov     al, 0
    out     43h, al
    in      al, 40h
    mov     dl, al
    in      al, 40h
    mov     dh, al
    sti
    sub     bx, dx
    pop     cx
    ret
cs_8FF5 label byte
    db 0
cs_8FF6 label byte
    dw 0
opl_data_delay label byte
    dw 0
opl_index_delay label byte
    dw 0

; CS:SI points to register/value words. FFFFh ends the stream. DS takes CS and SI
; advances.
send_opl_pairs:
    mov     ax, cs
    mov     ds, ax
    lodsw
    cmp     ax, 0FFFFh
    jne     loc_9007
    ret
loc_9007:
    call    write_opl
    jmp     short send_opl_pairs

; AL OPL register, AH value. Preserve calibrated delay loops between port writes. Save
; AX, CX and DX.
write_opl:
    push    ax
    push    cx
    push    dx
    mov     dx, 388h
    mov     dx, 388h
    out     dx, al
    mov     cx, word ptr cs:[opl_index_delay]
loc_901B:
    loop    loc_901B
    inc     dx
    mov     al, ah
    out     dx, al
    mov     cx, word ptr cs:[opl_data_delay]
loc_9026:
    loop    loc_9026
    pop     dx
    pop     cx
    pop     ax
    ret

; Load CX from DS:SI before entering the shared instrument setup.
load_opl_pitch:
    mov     cx, word ptr [si]

; BL channel, CX pitch, DS:SI patch. Program both operators then key on the channel.
set_opl_voice:
    sub     bh, bh
    mov     bh, byte ptr cs:[bx + operator_indices]
    xchg    bl, bh
    mov     ah, byte ptr [si + 4]
    mov     al, 20h
    add     al, bl
    call    write_opl
    mov     ah, byte ptr [si + 9]
    mov     al, 23h
    add     al, bl
    call    write_opl
    mov     ah, byte ptr [si + 5]
    mov     al, 40h
    add     al, bl
    call    write_opl
    mov     ah, byte ptr [si + 0Ah]
    mov     al, 43h
    add     al, bl
    call    write_opl
    mov     ah, byte ptr [si + 6]
    mov     al, 60h
    add     al, bl
    call    write_opl
    mov     ah, byte ptr [si + 7]
    mov     al, 80h
    add     al, bl
    call    write_opl
    mov     ah, byte ptr [si + 0Bh]
    mov     al, 63h
    add     al, bl
    call    write_opl
    mov     ah, byte ptr [si + 0Ch]
    mov     al, 83h
    add     al, bl
    call    write_opl
    mov     ah, byte ptr [si + 8]
    mov     al, 0E0h
    add     al, bl
    call    write_opl
    mov     ah, byte ptr [si + 0Dh]
    mov     al, 0E3h
    add     al, bl
    call    write_opl
    mov     ah, byte ptr [si + 0Eh]
    mov     al, 0C0h
    add     al, bh
    call    write_opl
    mov     ah, cl
    mov     al, 0A0h
    add     al, bh
    call    write_opl
    mov     ah, ch
    or      ah, 20h
    mov     al, 0B0h
    add     al, bh
    call    write_opl
    ret
operator_indices label byte
    db 0, 1, 2, 8, 9, 0Ah, 10h, 11h, 12h

; BL channel and AH pitch high byte. Clear the key-on bit before updating the OPL
; register.
opl_key_off:
    mov     al, 0B0h
    and     ah, 0DFh
    add     al, bl
    call    write_opl
    ret
