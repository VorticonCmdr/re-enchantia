PUBLIC joystick_timer_interrupt, saved_timer_vector

; IRQ0 / INT 08h hook. Update the joystick state when configured, then
; restore the interrupted registers and chain to the original handler.
joystick_timer_interrupt PROC FAR
    sti
    push ax
    push cx
    push dx
    push ds
    mov dx, SEG input_device
    mov ds, dx
    cmp byte ptr [input_device], 2
    jne chain_timer_interrupt
    call read_joystick_buttons
    shr al, 1
    shr al, 1
    shr al, 1
    shr al, 1
    mov [joystick_buttons], al
    call read_joystick_axes
    jc use_calibration_values
    mov [joystick_x], cx
    mov [joystick_y], dx

chain_timer_interrupt:
    pop ds
    pop dx
    pop cx
    pop ax
    jmp dword ptr cs:[saved_timer_vector]

use_calibration_values:
    mov ax, [joystick_calibration]
    mov [joystick_x], ax
    mov ax, [joystick_calibration_y]
    mov [joystick_y], ax
    jmp short chain_timer_interrupt
joystick_timer_interrupt ENDP

saved_timer_vector DD 0
