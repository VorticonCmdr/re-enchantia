PUBLIC startup

; DOS enters with ES at the PSP and SS:SP at the stack from the MZ header.
; Shrink the program's memory block, set DS and load curse.cfg if it exists.
startup:
    mov bx, ss
    add bx, 40h
    mov ax, es
    sub bx, ax
    mov ah, 4Ah
    int 21h

    mov word ptr cs:[saved_data_segment], SEG curse_config_filename
    mov word ptr cs:[saved_code_segment], cs
    mov ax, SEG curse_config_filename
    mov ds, ax
    mov word ptr [psp_segment], es

    mov dx, OFFSET curse_config_filename
    mov ax, 3D00h
    int 21h
    jc startup_clear_screen
    mov bx, ax

    mov cx, 8
    mov dx, OFFSET joystick_calibration
    mov ah, 3Fh
    int 21h
    mov cx, 1
    mov dx, OFFSET config_option_ad3
    mov ah, 3Fh
    int 21h
    mov cx, 1
    mov dx, OFFSET config_option_ad4
    mov ah, 3Fh
    int 21h
    mov cx, 1
    mov dx, OFFSET input_device
    mov ah, 3Fh
    int 21h
    mov cx, 1
    mov dx, OFFSET config_option_ad6
    mov ah, 3Fh
    int 21h
    mov ah, 3Eh
    int 21h

startup_clear_screen:
    call clear_text_screen
