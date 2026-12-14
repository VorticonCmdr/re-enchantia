; Intro  /  CS:28B2h

; Load and replay the planar intro. Save DS. Allocation failure takes the DOS exit
; path. Synchronize page changes on VGA status bit 3.
play_intro:
    push    ds
    mov     byte ptr [last_scancode], 0FFh
    mov     bx, 1001h
    mov     ah, 48h
    int     21h
    jae     loc_28C4
    jmp     near ptr exit_to_dos
loc_28C4:
    mov     word ptr cs:[packed_buffer_seg], ax
    call    intro_frame
    jae     loc_28D0
    jmp     near ptr loc_2F18
loc_28D0:
    mov     ax, 20h
    mov     bx, 100h
    mov     si, offset scene_palette
    call    transfer_palette
    mov     dx, 3D4h
    mov     ax, 2813h
    out     dx, ax
    mov     dx, offset file_cauldrn1_dat
    xor     di, di
    call    read_packed_screen
    mov     dx, offset file_cauldrn2_dat
    mov     di, 4000h
    call    read_packed_screen
    mov     dx, offset file_cauldrn3_dat
    mov     di, 8000h
    call    read_packed_screen
    mov     dx, offset file_cauldrn4_dat
    mov     di, 0C000h
    call    read_packed_screen
    mov     dx, 3DAh
loc_2909:
    in      al, dx
    test    al, 8
    jne     loc_2909
    mov     dx, 3D4h
    mov     ax, 0Ch
    out     dx, ax
    inc     al
    out     dx, ax
    push    ax
    push    dx
    mov     dx, 3DAh
    in      al, dx
    test    al, 8
    je      loc_2927
loc_2922:
    in      al, dx
    test    al, 8
    jne     loc_2922
loc_2927:
    in      al, dx
    test    al, 8
    je      loc_2927
    pop     dx
    pop     ax
    mov     dx, offset file_cauldrn_pal
    mov     ax, 3D00h
    int     21h
    mov     bx, ax
    mov     cx, 300h
    mov     dx, offset scene_palette
    mov     ah, 3Fh
    int     21h
    mov     ah, 3Eh
    int     21h
    mov     si, offset scene_palette
    mov     cx, 100h
    xor     al, al
    call    write_dac
    mov     bx, 400Ch
    mov     cx, 27h
loc_2957:
    call    intro_frame
    jae     loc_295F
    jmp     near ptr loc_2F18
loc_295F:
    mov     dx, 3DAh
loc_2962:
    in      al, dx
    test    al, 8
    jne     loc_2962
    mov     dx, 3D4h
    mov     ax, bx
    out     dx, ax
    add     bh, 40h
    push    ax
    push    dx
    mov     dx, 3DAh
    in      al, dx
    test    al, 8
    je      loc_297F
loc_297A:
    in      al, dx
    test    al, 8
    jne     loc_297A
loc_297F:
    in      al, dx
    test    al, 8
    je      loc_297F
    pop     dx
    pop     ax
    push    ax
    push    dx
    mov     dx, 3DAh
    in      al, dx
    test    al, 8
    je      loc_2995
loc_2990:
    in      al, dx
    test    al, 8
    jne     loc_2990
loc_2995:
    in      al, dx
    test    al, 8
    je      loc_2995
    pop     dx
    pop     ax
    push    ax
    push    dx
    mov     dx, 3DAh
    in      al, dx
    test    al, 8
    je      loc_29AB
loc_29A6:
    in      al, dx
    test    al, 8
    jne     loc_29A6
loc_29AB:
    in      al, dx
    test    al, 8
    je      loc_29AB
    pop     dx
    pop     ax
    push    ax
    push    dx
    mov     dx, 3DAh
    in      al, dx
    test    al, 8
    je      loc_29C1
loc_29BC:
    in      al, dx
    test    al, 8
    jne     loc_29BC
loc_29C1:
    in      al, dx
    test    al, 8
    je      loc_29C1
    pop     dx
    pop     ax
    push    ax
    push    dx
    mov     dx, 3DAh
    in      al, dx
    test    al, 8
    je      loc_29D7
loc_29D2:
    in      al, dx
    test    al, 8
    jne     loc_29D2
loc_29D7:
    in      al, dx
    test    al, 8
    je      loc_29D7
    pop     dx
    pop     ax
    push    ax
    push    dx
    mov     dx, 3DAh
    in      al, dx
    test    al, 8
    je      loc_29ED
loc_29E8:
    in      al, dx
    test    al, 8
    jne     loc_29E8
loc_29ED:
    in      al, dx
    test    al, 8
    je      loc_29ED
    pop     dx
    pop     ax
    push    ax
    push    dx
    mov     dx, 3DAh
    in      al, dx
    test    al, 8
    je      loc_2A03
loc_29FE:
    in      al, dx
    test    al, 8
    jne     loc_29FE
loc_2A03:
    in      al, dx
    test    al, 8
    je      loc_2A03
    pop     dx
    pop     ax
    push    ax
    push    dx
    mov     dx, 3DAh
    in      al, dx
    test    al, 8
    je      loc_2A19
loc_2A14:
    in      al, dx
    test    al, 8
    jne     loc_2A14
loc_2A19:
    in      al, dx
    test    al, 8
    je      loc_2A19
    pop     dx
    pop     ax
    loop    loc_2A24
    jmp     short loc_2A27
loc_2A24:
    jmp     near ptr loc_2957
loc_2A27:
    mov     dx, offset file_balcony1_dat
    xor     di, di
    call    read_packed_screen
    mov     dx, offset file_balcony2_dat
    mov     di, 4000h
    call    read_packed_screen
    mov     dx, offset file_balcony3_dat
    mov     di, 8000h
    call    read_packed_screen
    mov     ax, 20h
    mov     bx, 100h
    mov     si, offset scene_palette
    call    transfer_palette
    mov     dx, 3DAh
loc_2A50:
    in      al, dx
    test    al, 8
    jne     loc_2A50
    mov     dx, 3D4h
    mov     ax, 0Ch
    out     dx, ax
    inc     al
    out     dx, ax
    push    ax
    push    dx
    mov     dx, 3DAh
    in      al, dx
    test    al, 8
    je      loc_2A6E
loc_2A69:
    in      al, dx
    test    al, 8
    jne     loc_2A69
loc_2A6E:
    in      al, dx
    test    al, 8
    je      loc_2A6E
    pop     dx
    pop     ax
    mov     dx, offset file_balcony_pal
    mov     ax, 3D00h
    int     21h
    mov     bx, ax
    mov     cx, 300h
    mov     dx, offset scene_palette
    mov     ah, 3Fh
    int     21h
    mov     ah, 3Eh
    int     21h
    mov     si, offset scene_palette
    mov     cx, 100h
    xor     al, al
    call    write_dac
    mov     bx, 400Ch
    mov     cx, 1Dh
loc_2A9E:
    call    intro_frame
    jae     loc_2AA6
    jmp     near ptr loc_2F18
loc_2AA6:
    mov     dx, 3DAh
loc_2AA9:
    in      al, dx
    test    al, 8
    jne     loc_2AA9
    mov     dx, 3D4h
    mov     ax, bx
    out     dx, ax
    add     bh, 40h
    cmp     bh, 0C0h
    jne     loc_2ABE
    xor     bh, bh
loc_2ABE:
    push    ax
    push    dx
    mov     dx, 3DAh
    in      al, dx
    test    al, 8
    je      loc_2ACD
loc_2AC8:
    in      al, dx
    test    al, 8
    jne     loc_2AC8
loc_2ACD:
    in      al, dx
    test    al, 8
    je      loc_2ACD
    pop     dx
    pop     ax
    push    ax
    push    dx
    mov     dx, 3DAh
    in      al, dx
    test    al, 8
    je      loc_2AE3
loc_2ADE:
    in      al, dx
    test    al, 8
    jne     loc_2ADE
loc_2AE3:
    in      al, dx
    test    al, 8
    je      loc_2AE3
    pop     dx
    pop     ax
    push    ax
    push    dx
    mov     dx, 3DAh
    in      al, dx
    test    al, 8
    je      loc_2AF9
loc_2AF4:
    in      al, dx
    test    al, 8
    jne     loc_2AF4
loc_2AF9:
    in      al, dx
    test    al, 8
    je      loc_2AF9
    pop     dx
    pop     ax
    push    ax
    push    dx
    mov     dx, 3DAh
    in      al, dx
    test    al, 8
    je      loc_2B0F
loc_2B0A:
    in      al, dx
    test    al, 8
    jne     loc_2B0A
loc_2B0F:
    in      al, dx
    test    al, 8
    je      loc_2B0F
    pop     dx
    pop     ax
    push    ax
    push    dx
    mov     dx, 3DAh
    in      al, dx
    test    al, 8
    je      loc_2B25
loc_2B20:
    in      al, dx
    test    al, 8
    jne     loc_2B20
loc_2B25:
    in      al, dx
    test    al, 8
    je      loc_2B25
    pop     dx
    pop     ax
    push    ax
    push    dx
    mov     dx, 3DAh
    in      al, dx
    test    al, 8
    je      loc_2B3B
loc_2B36:
    in      al, dx
    test    al, 8
    jne     loc_2B36
loc_2B3B:
    in      al, dx
    test    al, 8
    je      loc_2B3B
    pop     dx
    pop     ax
    push    ax
    push    dx
    mov     dx, 3DAh
    in      al, dx
    test    al, 8
    je      loc_2B51
loc_2B4C:
    in      al, dx
    test    al, 8
    jne     loc_2B4C
loc_2B51:
    in      al, dx
    test    al, 8
    je      loc_2B51
    pop     dx
    pop     ax
    push    ax
    push    dx
    mov     dx, 3DAh
    in      al, dx
    test    al, 8
    je      loc_2B67
loc_2B62:
    in      al, dx
    test    al, 8
    jne     loc_2B62
loc_2B67:
    in      al, dx
    test    al, 8
    je      loc_2B67
    pop     dx
    pop     ax
    push    ax
    push    dx
    mov     dx, 3DAh
    in      al, dx
    test    al, 8
    je      loc_2B7D
loc_2B78:
    in      al, dx
    test    al, 8
    jne     loc_2B78
loc_2B7D:
    in      al, dx
    test    al, 8
    je      loc_2B7D
    pop     dx
    pop     ax
    push    ax
    push    dx
    mov     dx, 3DAh
    in      al, dx
    test    al, 8
    je      loc_2B93
loc_2B8E:
    in      al, dx
    test    al, 8
    jne     loc_2B8E
loc_2B93:
    in      al, dx
    test    al, 8
    je      loc_2B93
    pop     dx
    pop     ax
    loop    loc_2B9E
    jmp     short loc_2BA1
loc_2B9E:
    jmp     near ptr loc_2A9E
loc_2BA1:
    mov     dx, offset file_balcony4_dat
    xor     di, di
    call    read_packed_screen
    mov     dx, offset file_balcony5_dat
    mov     di, 4000h
    call    read_packed_screen
    mov     dx, 3DAh
loc_2BB5:
    in      al, dx
    test    al, 8
    jne     loc_2BB5
    mov     dx, 3D4h
    mov     ax, bx
    out     dx, ax
    add     bh, 40h
    push    ax
    push    dx
    mov     dx, 3DAh
    in      al, dx
    test    al, 8
    je      loc_2BD2
loc_2BCD:
    in      al, dx
    test    al, 8
    jne     loc_2BCD
loc_2BD2:
    in      al, dx
    test    al, 8
    je      loc_2BD2
    pop     dx
    pop     ax
    push    ax
    push    dx
    mov     dx, 3DAh
    in      al, dx
    test    al, 8
    je      loc_2BE8
loc_2BE3:
    in      al, dx
    test    al, 8
    jne     loc_2BE3
loc_2BE8:
    in      al, dx
    test    al, 8
    je      loc_2BE8
    pop     dx
    pop     ax
    push    ax
    push    dx
    mov     dx, 3DAh
    in      al, dx
    test    al, 8
    je      loc_2BFE
loc_2BF9:
    in      al, dx
    test    al, 8
    jne     loc_2BF9
loc_2BFE:
    in      al, dx
    test    al, 8
    je      loc_2BFE
    pop     dx
    pop     ax
    push    ax
    push    dx
    mov     dx, 3DAh
    in      al, dx
    test    al, 8
    je      loc_2C14
loc_2C0F:
    in      al, dx
    test    al, 8
    jne     loc_2C0F
loc_2C14:
    in      al, dx
    test    al, 8
    je      loc_2C14
    pop     dx
    pop     ax
    push    ax
    push    dx
    mov     dx, 3DAh
    in      al, dx
    test    al, 8
    je      loc_2C2A
loc_2C25:
    in      al, dx
    test    al, 8
    jne     loc_2C25
loc_2C2A:
    in      al, dx
    test    al, 8
    je      loc_2C2A
    pop     dx
    pop     ax
    push    ax
    push    dx
    mov     dx, 3DAh
    in      al, dx
    test    al, 8
    je      loc_2C40
loc_2C3B:
    in      al, dx
    test    al, 8
    jne     loc_2C3B
loc_2C40:
    in      al, dx
    test    al, 8
    je      loc_2C40
    pop     dx
    pop     ax
    push    ax
    push    dx
    mov     dx, 3DAh
    in      al, dx
    test    al, 8
    je      loc_2C56
loc_2C51:
    in      al, dx
    test    al, 8
    jne     loc_2C51
loc_2C56:
    in      al, dx
    test    al, 8
    je      loc_2C56
    pop     dx
    pop     ax
    push    ax
    push    dx
    mov     dx, 3DAh
    in      al, dx
    test    al, 8
    je      loc_2C6C
loc_2C67:
    in      al, dx
    test    al, 8
    jne     loc_2C67
loc_2C6C:
    in      al, dx
    test    al, 8
    je      loc_2C6C
    pop     dx
    pop     ax
    mov     dx, 3DAh
loc_2C76:
    in      al, dx
    test    al, 8
    jne     loc_2C76
    mov     dx, 3D4h
    mov     ax, bx
    out     dx, ax
    add     bh, 40h
    call    intro_frame
    jae     loc_2C8C
    jmp     near ptr loc_2F18
loc_2C8C:
    mov     dx, offset file_basebal1_dat
    mov     di, 8000h
    call    read_packed_screen
    push    bx
    mov     ax, 20h
    mov     bx, 100h
    mov     si, offset scene_palette
    call    transfer_palette
    pop     bx
    mov     dx, 3DAh
loc_2CA6:
    in      al, dx
    test    al, 8
    jne     loc_2CA6
    mov     dx, 3D4h
    mov     ax, bx
    out     dx, ax
    add     bh, 40h
    push    bx
    mov     dx, offset file_baseball_pal
    mov     ax, 3D00h
    int     21h
    mov     bx, ax
    mov     cx, 300h
    mov     dx, offset scene_palette
    mov     ah, 3Fh
    int     21h
    mov     ah, 3Eh
    int     21h
    mov     si, offset scene_palette
    mov     cx, 100h
    xor     al, al
    call    write_dac
    pop     bx
    call    intro_frame
    jae     loc_2CE1
    jmp     near ptr loc_2F18
loc_2CE1:
    mov     dx, offset file_basebal2_dat
    mov     di, 0C000h
    call    read_packed_screen
    mov     dx, offset file_basebal3_dat
    mov     di, 0
    call    read_packed_screen
    mov     dx, offset file_basebal4_dat
    mov     di, 4000h
    call    read_packed_screen
    mov     cx, 46h
loc_2CFF:
    push    ax
    push    dx
    mov     dx, 3DAh
    in      al, dx
    test    al, 8
    je      loc_2D0E
loc_2D09:
    in      al, dx
    test    al, 8
    jne     loc_2D09
loc_2D0E:
    in      al, dx
    test    al, 8
    je      loc_2D0E
    pop     dx
    pop     ax
    loop    loc_2CFF
    mov     dx, 3DAh
loc_2D1A:
    in      al, dx
    test    al, 8
    jne     loc_2D1A
    mov     dx, 3D4h
    mov     ax, bx
    out     dx, ax
    add     bh, 40h
    push    ax
    push    dx
    mov     dx, 3DAh
    in      al, dx
    test    al, 8
    je      loc_2D37
loc_2D32:
    in      al, dx
    test    al, 8
    jne     loc_2D32
loc_2D37:
    in      al, dx
    test    al, 8
    je      loc_2D37
    pop     dx
    pop     ax
    mov     cx, 8
loc_2D41:
    push    ax
    push    dx
    mov     dx, 3DAh
    in      al, dx
    test    al, 8
    je      loc_2D50
loc_2D4B:
    in      al, dx
    test    al, 8
    jne     loc_2D4B
loc_2D50:
    in      al, dx
    test    al, 8
    je      loc_2D50
    pop     dx
    pop     ax
    loop    loc_2D41
    mov     dx, 3DAh
loc_2D5C:
    in      al, dx
    test    al, 8
    jne     loc_2D5C
    mov     dx, 3D4h
    mov     ax, bx
    out     dx, ax
    add     bh, 40h
    push    ax
    push    dx
    mov     dx, 3DAh
    in      al, dx
    test    al, 8
    je      loc_2D79
loc_2D74:
    in      al, dx
    test    al, 8
    jne     loc_2D74
loc_2D79:
    in      al, dx
    test    al, 8
    je      loc_2D79
    pop     dx
    pop     ax
    call    intro_frame
    jae     loc_2D88
    jmp     near ptr loc_2F18
loc_2D88:
    mov     cx, 8
loc_2D8B:
    push    ax
    push    dx
    mov     dx, 3DAh
    in      al, dx
    test    al, 8
    je      loc_2D9A
loc_2D95:
    in      al, dx
    test    al, 8
    jne     loc_2D95
loc_2D9A:
    in      al, dx
    test    al, 8
    je      loc_2D9A
    pop     dx
    pop     ax
    loop    loc_2D8B
    mov     dx, 3DAh
loc_2DA6:
    in      al, dx
    test    al, 8
    jne     loc_2DA6
    mov     dx, 3D4h
    mov     ax, bx
    out     dx, ax
    add     bh, 40h
    push    ax
    push    dx
    mov     dx, 3DAh
    in      al, dx
    test    al, 8
    je      loc_2DC3
loc_2DBE:
    in      al, dx
    test    al, 8
    jne     loc_2DBE
loc_2DC3:
    in      al, dx
    test    al, 8
    je      loc_2DC3
    pop     dx
    pop     ax
    mov     cx, 8
loc_2DCD:
    push    ax
    push    dx
    mov     dx, 3DAh
    in      al, dx
    test    al, 8
    je      loc_2DDC
loc_2DD7:
    in      al, dx
    test    al, 8
    jne     loc_2DD7
loc_2DDC:
    in      al, dx
    test    al, 8
    je      loc_2DDC
    pop     dx
    pop     ax
    loop    loc_2DCD
    call    intro_frame
    jae     loc_2DED
    jmp     near ptr loc_2F18
loc_2DED:
    mov     dx, offset file_basebal5_dat
    mov     di, 8000h
    call    read_packed_screen
    mov     dx, offset file_basebal6_dat
    mov     di, 0C000h
    call    read_packed_screen
    mov     dx, offset file_basebat_dat
    mov     di, 0
    call    read_packed_screen
    call    intro_frame
    jae     loc_2E10
    jmp     near ptr loc_2F18
loc_2E10:
    mov     dx, 3DAh
loc_2E13:
    in      al, dx
    test    al, 8
    jne     loc_2E13
    mov     dx, 3D4h
    mov     ax, bx
    out     dx, ax
    sub     bh, 40h
    push    ax
    push    dx
    mov     dx, 3DAh
    in      al, dx
    test    al, 8
    je      loc_2E30
loc_2E2B:
    in      al, dx
    test    al, 8
    jne     loc_2E2B
loc_2E30:
    in      al, dx
    test    al, 8
    je      loc_2E30
    pop     dx
    pop     ax
    mov     cx, 8
loc_2E3A:
    push    ax
    push    dx
    mov     dx, 3DAh
    in      al, dx
    test    al, 8
    je      loc_2E49
loc_2E44:
    in      al, dx
    test    al, 8
    jne     loc_2E44
loc_2E49:
    in      al, dx
    test    al, 8
    je      loc_2E49
    pop     dx
    pop     ax
    loop    loc_2E3A
    mov     dx, 3DAh
loc_2E55:
    in      al, dx
    test    al, 8
    jne     loc_2E55
    mov     dx, 3D4h
    mov     ax, bx
    out     dx, ax
    add     bh, 80h
    push    ax
    push    dx
    mov     dx, 3DAh
    in      al, dx
    test    al, 8
    je      loc_2E72
loc_2E6D:
    in      al, dx
    test    al, 8
    jne     loc_2E6D
loc_2E72:
    in      al, dx
    test    al, 8
    je      loc_2E72
    pop     dx
    pop     ax
    mov     cx, 8
loc_2E7C:
    push    ax
    push    dx
    mov     dx, 3DAh
    in      al, dx
    test    al, 8
    je      loc_2E8B
loc_2E86:
    in      al, dx
    test    al, 8
    jne     loc_2E86
loc_2E8B:
    in      al, dx
    test    al, 8
    je      loc_2E8B
    pop     dx
    pop     ax
    loop    loc_2E7C
    mov     dx, 3DAh
loc_2E97:
    in      al, dx
    test    al, 8
    jne     loc_2E97
    mov     dx, 3D4h
    mov     ax, bx
    out     dx, ax
    add     bh, 40h
    push    ax
    push    dx
    mov     dx, 3DAh
    in      al, dx
    test    al, 8
    je      loc_2EB4
loc_2EAF:
    in      al, dx
    test    al, 8
    jne     loc_2EAF
loc_2EB4:
    in      al, dx
    test    al, 8
    je      loc_2EB4
    pop     dx
    pop     ax
    mov     cx, 8
loc_2EBE:
    push    ax
    push    dx
    mov     dx, 3DAh
    in      al, dx
    test    al, 8
    je      loc_2ECD
loc_2EC8:
    in      al, dx
    test    al, 8
    jne     loc_2EC8
loc_2ECD:
    in      al, dx
    test    al, 8
    je      loc_2ECD
    pop     dx
    pop     ax
    loop    loc_2EBE
    mov     dx, 3DAh
loc_2ED9:
    in      al, dx
    test    al, 8
    jne     loc_2ED9
    mov     dx, 3D4h
    mov     ax, bx
    out     dx, ax
    add     bh, 40h
    push    ax
    push    dx
    mov     dx, 3DAh
    in      al, dx
    test    al, 8
    je      loc_2EF6
loc_2EF1:
    in      al, dx
    test    al, 8
    jne     loc_2EF1
loc_2EF6:
    in      al, dx
    test    al, 8
    je      loc_2EF6
    pop     dx
    pop     ax
    mov     cx, 8Ch
loc_2F00:
    push    ax
    push    dx
    mov     dx, 3DAh
    in      al, dx
    test    al, 8
    je      loc_2F0F
loc_2F0A:
    in      al, dx
    test    al, 8
    jne     loc_2F0A
loc_2F0F:
    in      al, dx
    test    al, 8
    je      loc_2F0F
    pop     dx
    pop     ax
    loop    loc_2F00
loc_2F18:
    mov     ds, word ptr cs:[saved_data_segment]
    mov     ax, 20h
    mov     bx, 100h
    mov     si, offset scene_palette
    call    transfer_palette
    mov     dx, 3C4h
    mov     ax, 0F02h
    out     dx, ax
    mov     ax, 0A000h
    mov     es, ax
    xor     di, di
    xor     ax, ax
    mov     cx, 8000h
    rep stosw
    mov     es, word ptr cs:[packed_buffer_seg]
    mov     ah, 49h
    int     21h
    mov     dx, 3D4h
    mov     ax, 3813h
    out     dx, ax
    pop     ds
    ret

; DS:DX is a DAT name, DI the destination page offset. Read, unpack method 2 in place,
; then display 320 by 200 pixels. Save BX and DS.
read_packed_screen:
    push    bx
    push    ds
    mov     ax, 3D00h
    int     21h
    mov     bx, ax
    mov     cx, 0FFFFh
    mov     ds, word ptr cs:[packed_buffer_seg]
    xor     dx, dx
    mov     ah, 3Fh
    int     21h
    mov     ah, 3Eh
    int     21h
    push    di
    mov     es, word ptr cs:[packed_buffer_seg]
    call    unpack_rnc2
    pop     di
    mov     ds, word ptr cs:[packed_buffer_seg]
    mov     ax, 0A000h
    mov     es, ax
    mov     ax, 140h
    mov     bx, 0C8h
    mov     cx, 140h
    call    copy_to_vga
    pop     ds
    pop     bx
    ret

; Poll the selected input device for intro cancellation. CF set skips the rest of the
; intro. Save BX, CX and DS.
intro_frame:
    push    bx
    push    cx
    push    ds
    mov     ds, word ptr cs:[saved_data_segment]
    cmp     byte ptr [last_scancode], 0FFh
    jne     loc_2FC2
    cmp     byte ptr [input_device], 1
    jne     loc_2FAD
    call    poll_mouse_buttons
    or      bl, bl
    jne     loc_2FC2
    jmp     short loc_2FBD
loc_2FAD:
    cmp     byte ptr [input_device], 2
    jne     loc_2FBD
    call    update_joystick
    or      bl, bl
    jne     loc_2FC2
    jmp     short $+2
loc_2FBD:
    clc
loc_2FBE:
    pop     ds
    pop     cx
    pop     bx
    ret
loc_2FC2:
    mov     byte ptr [last_scancode], 0FFh
    stc
    jmp     short loc_2FBE
