; Controls  /  CS:69BEh

include joystick.asm

; Get and replace INT 09h, keeping the previous vector in DS. Save AX, BX, DX, DS and
; ES.
install_keyboard:
    push    ax
    push    bx
    push    dx
    push    ds
    push    es
    mov     ax, CURSE_DATA
    mov     ds, ax
    mov     ax, 3509h
    int     21h
    mov     word ptr [keyboard_vector_seg], es
    mov     word ptr [keyboard_vector], bx
    mov     ax, cs
    mov     ds, ax
    mov     dx, offset keyboard_interrupt
    mov     ax, 2509h
    int     21h
    pop     es
    pop     ds
    pop     dx
    pop     bx
    pop     ax
    ret

; Reinstall the saved keyboard vector via DOS. Save AX, DX and DS.
restore_keyboard:
    push    ax
    push    dx
    push    ds
    mov     ax, CURSE_DATA
    mov     ds, ax
    lds     dx, dword ptr [keyboard_vector]
    mov     ax, 2509h
    int     21h
    pop     ds
    pop     dx
    pop     ax
    ret

; IRQ1, interrupt frame. Preserve AX, BX and DS. Keep the port delays and keyboard
; acknowledgement in sequence. Update make/break state and IRET.
keyboard_interrupt:
    sti
    push    ax
    push    bx
    push    ds
    mov     ax, CURSE_DATA
    mov     ds, ax
    in      al, 60h
    jmp     short $+2
loc_6A99:
    jmp     short $+2
loc_6A9B:
    mov     bl, al
    in      al, 61h
    jmp     short $+2
loc_6AA1:
    jmp     short $+2
loc_6AA3:
    or      al, 80h
    out     61h, al
    jmp     short $+2
loc_6AA9:
    jmp     short $+2
loc_6AAB:
    and     al, 7Fh
    out     61h, al
    jmp     short $+2
loc_6AB1:
    jmp     short $+2
loc_6AB3:
    mov     al, bl
    and     bl, 7Fh
    xor     bh, bh
    or      al, al
    js      loc_6AC9
    mov     byte ptr [last_scancode], bl
    mov     byte ptr [bx + key_down], 0FFh
    jmp     short loc_6AD3
loc_6AC9:
    mov     byte ptr [last_scancode], 0FFh
    mov     byte ptr [bx + key_down], 0
loc_6AD3:
    mov     al, 20h
    out     20h, al
    pop     ds
    pop     bx
    pop     ax
    iret
    db 0

; INT 33h button poll. Return newly pressed bits in BX and retain the current state in
; memory. Save AX and DS.
poll_mouse_buttons:
    push    ax
    push    ds
    mov     ax, CURSE_DATA
    mov     ds, ax
    mov     ax, 5
    xor     bx, bx
    int     33h
    mov     bx, ax
    xchg    word ptr [mouse_buttons], ax
    not     ax
    and     bx, ax
    pop     ds
    pop     ax
    ret

; Read driver deltas, halve them and clip to the configured bounds. Update mouse_x and
; mouse_y and return CX, DX. Save AX and DS.
update_mouse_position:
    push    ax
    push    ds
    mov     ax, 0Bh
    int     33h
    sar     cx, 1
    sar     dx, 1
    add     cx, word ptr [mouse_x]
    cmp     cx, word ptr [mouse_left]
    jge     loc_6B12
    mov     cx, word ptr [mouse_left]
    jmp     short loc_6B1C
loc_6B12:
    cmp     cx, word ptr [mouse_right]
    jle     loc_6B1C
    mov     cx, word ptr [mouse_right]
loc_6B1C:
    mov     word ptr [mouse_x], cx
    add     dx, word ptr [mouse_y]
    cmp     dx, word ptr [mouse_top]
    jge     loc_6B30
    mov     dx, word ptr [mouse_top]
    jmp     short loc_6B3A
loc_6B30:
    cmp     dx, word ptr [mouse_bottom]
    jle     loc_6B3A
    mov     dx, word ptr [mouse_bottom]
loc_6B3A:
    mov     word ptr [mouse_y], dx
    pop     ds
    pop     ax
    ret

; Return new button bits in BX, then tail-call the mouse position update for CX and DX.
poll_mouse:
    call    poll_mouse_buttons
    jmp     short update_mouse_position

; Clamp CX, DX to the current pointer limits and store the result. Save DS.
clamp_mouse:
    push    ds
    mov     ax, CURSE_DATA
    mov     ds, ax
    cmp     cx, word ptr [mouse_left]
    jge     loc_6B58
    mov     cx, word ptr [mouse_left]
    jmp     short loc_6B62
loc_6B58:
    cmp     cx, word ptr [mouse_right]
    jle     loc_6B62
    mov     cx, word ptr [mouse_right]
loc_6B62:
    cmp     dx, word ptr [mouse_top]
    jge     loc_6B6E
    mov     dx, word ptr [mouse_top]
    jmp     short loc_6B78
loc_6B6E:
    cmp     dx, word ptr [mouse_bottom]
    jle     loc_6B78
    mov     dx, word ptr [mouse_bottom]
loc_6B78:
    mov     word ptr [mouse_x], cx
    mov     word ptr [mouse_y], dx
    pop     ds
    ret
