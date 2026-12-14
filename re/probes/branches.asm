.8086
PROBETXT SEGMENT PARA PUBLIC 'CODE'
ASSUME CS:PROBETXT
PUBLIC delays, short_limit, forward_limit, backward_limit

delays PROC NEAR
    jmp SHORT delay_one
 delay_one:
    jmp SHORT delay_two
 delay_two:
    jmp guessed_width
 guessed_width:
    ret
 delays ENDP

short_limit:
    jz forward_127
    db 127 DUP (90h)
forward_127:
backward_128:
    db 126 DUP (90h)
    jz backward_128

JUMPS
forward_limit:
    jz forward_128
    db 128 DUP (90h)
forward_128:
backward_129:
    db 127 DUP (90h)
backward_limit:
    jz backward_129
    ret
PROBETXT ENDS
END
