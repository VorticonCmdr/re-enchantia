; Cross-object references with independently aligned code and data contributions.
.8086
PROBETXT SEGMENT PARA PUBLIC 'CODE'
PROBETXT ENDS
BASEDATA SEGMENT PARA PUBLIC 'DATA'
db 13 DUP (0A5h)
BASEDATA ENDS
DATAEND SEGMENT PARA PUBLIC 'DATA'
EXTRN datum:WORD
DATAEND ENDS
DGROUP GROUP BASEDATA, DATAEND

PROBETXT SEGMENT PARA PUBLIC 'CODE'
ASSUME CS:PROBETXT, DS:DGROUP
EXTRN near_target:NEAR, far_target:FAR
PUBLIC fixture_start, fixture_end, far_address

    db 4 DUP (90h)
fixture_start:
    call near_target
    mov ax, SEG datum
    mov ds, ax
    mov si, OFFSET DGROUP:datum + 1
    mov di, OFFSET DATAEND:datum + 1
    mov bx, WORD PTR [datum + 2]
    call far_target
    jmp SHORT fixture_end
far_address dd far_target
fixture_end:
    mov ax, 4C00h
    int 21h
PROBETXT ENDS
END fixture_start
