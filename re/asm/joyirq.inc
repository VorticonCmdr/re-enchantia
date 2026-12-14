; Joyirq  /  CS:8C26h

; Replace INT 08h with the joystick sampler. Save DS and retain the far vector in CS.
install_joystick_timer:
    push    ds
    mov     ax, 3508h
    int     21h
    mov     word ptr cs:[saved_timer_vector + 2], es
    mov     word ptr cs:[saved_timer_vector], bx
    mov     ax, 2508h
    mov     dx, cs
    mov     ds, dx
    mov     dx, offset joystick_timer_interrupt
    int     21h
    pop     ds
    ret

; Restore the INT 08h vector saved at installation. Save DS.
restore_joystick_timer:
    push    ds
    mov     ax, 2508h
    lds     dx, dword ptr cs:[saved_timer_vector]
    int     21h
    pop     ds
    ret
include irqinput.asm

; Compare joystick measurements against calibration limits. Return axes in CX, DX and
; newly pressed buttons in BX. Save DS.
update_joystick:
    push    ds
    mov     ax, CURSE_DATA
    mov     ds, ax
    mov     ax, word ptr [joystick_x]
    xor     cx, cx
    cmp     ax, word ptr [joystick_calibration]
    jl      loc_8CB4
    cmp     ax, word ptr [state_99BC]
    jle     loc_8CB7
    mov     cx, 1
    jmp     short loc_8CB7
loc_8CB4:
    mov     cx, 0FFFFh
loc_8CB7:
    mov     ax, word ptr [joystick_y]
    xor     dx, dx
    cmp     ax, word ptr [joystick_calibration_y]
    jl      loc_8CCD
    cmp     ax, word ptr [state_99C0]
    jle     loc_8CD0
    mov     dx, 1
    jmp     short loc_8CD0
loc_8CCD:
    mov     dx, 0FFFFh
loc_8CD0:
    mov     bl, byte ptr [joystick_buttons]
    mov     bh, bl
    xchg    byte ptr [state_99C2], bl
    not     bl
    and     bl, bh
    xor     bh, bh
    pop     ds
    ret
