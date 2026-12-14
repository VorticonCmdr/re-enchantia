PUBLIC read_joystick_buttons, read_joystick_axes

GAME_PORT EQU 0201h
PIT_COUNTER_0 EQU 40h
PIT_CONTROL EQU 43h
FIRST_TWO_AXES EQU 03h
FIRST_TWO_BUTTONS EQU 30h
X_TICKS EQU -2
Y_TICKS EQU -4

; Return the two active-high buttons in AL bits 4 and 5. Preserve DX.
read_joystick_buttons PROC NEAR
    push dx
    mov dx, GAME_PORT
    in al, dx
    jmp short buttons_delay_1
buttons_delay_1:
    jmp short buttons_delay_2
buttons_delay_2:
    not al
    and al, FIRST_TWO_BUTTONS
    pop dx
    ret
read_joystick_buttons ENDP

; Return the measured PIT ticks in CX (X) and DX (Y), with carry clear.
; Carry set indicates that the timer difference became nonnegative.
; Preserve AX, BX, SI and BP. Interrupts are enabled on return.
read_joystick_axes PROC NEAR
    push bp
    mov bp, sp
    sub sp, 4
    push ax
    push bx
    push si
    mov dx, GAME_PORT
    mov bl, FIRST_TWO_AXES

    ; Latch PIT channel 0, save the initial count and trigger the axes.
    xor al, al
    cli
    out PIT_CONTROL, al
    jmp short start_latch_delay_1
start_latch_delay_1:
    jmp short start_latch_delay_2
start_latch_delay_2:
    in al, PIT_COUNTER_0
    jmp short start_low_delay_1
start_low_delay_1:
    jmp short start_low_delay_2
start_low_delay_2:
    mov ah, al
    in al, PIT_COUNTER_0
    jmp short start_high_delay_1
start_high_delay_1:
    jmp short start_high_delay_2
start_high_delay_2:
    sti
    xchg ah, al
    mov si, ax
    out dx, al

poll_axes:
    xor al, al
    cli
    out PIT_CONTROL, al
    jmp short poll_latch_delay_1
poll_latch_delay_1:
    jmp short poll_latch_delay_2
poll_latch_delay_2:
    in al, PIT_COUNTER_0
    jmp short poll_low_delay_1
poll_low_delay_1:
    jmp short poll_low_delay_2
poll_low_delay_2:
    mov cl, al
    in al, PIT_COUNTER_0
    jmp short poll_high_delay_1
poll_high_delay_1:
    jmp short poll_high_delay_2
poll_high_delay_2:
    sti
    mov ch, al
    sub cx, si
    jge invalid_timer_difference
    neg cx
    in al, dx
    jmp short axes_delay_1
axes_delay_1:
    jmp short axes_delay_2
axes_delay_2:
    and al, FIRST_TWO_AXES
    cmp al, bl
    je poll_axes

    ; BH selects the inputs that expired since the last change.
    mov bh, bl
    sub bh, al
    and bl, al
    test bh, 1
    jz test_y_axis
    mov [bp + X_TICKS], cx
test_y_axis:
    test bh, 2
    jz check_unexpired_axes
    mov [bp + Y_TICKS], cx
check_unexpired_axes:
    or bl, bl
    jnz poll_axes
    mov cx, [bp + X_TICKS]
    mov dx, [bp + Y_TICKS]
    clc
restore_axes_registers:
    pop si
    pop bx
    pop ax
    mov sp, bp
    pop bp
    ret

invalid_timer_difference:
    stc
    jmp short restore_axes_registers
read_joystick_axes ENDP
