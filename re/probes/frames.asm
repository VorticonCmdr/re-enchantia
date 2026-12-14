.8086
.MODEL SMALL, C
.CODE
PUBLIC explicit_frame, managed_frame
explicit_frame PROC NEAR
    push bp
    mov bp, sp
    sub sp, 2
    push bx
    push si
    mov ax, [bp+4]
    mov [bp-2], ax
    or ax, ax
    jz SHORT explicit_exit
    inc ax
explicit_exit:
    pop si
    pop bx
    mov sp, bp
    pop bp
    ret
explicit_frame ENDP

managed_frame PROC NEAR
    ARG argument:WORD
    LOCAL scratch:WORD
    USES bx, si
    mov ax, argument
    mov scratch, ax
    or ax, ax
    jz SHORT managed_exit
    inc ax
managed_exit:
    ret
managed_frame ENDP
END
