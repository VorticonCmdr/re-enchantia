.8086
PROBETXT SEGMENT BYTE PUBLIC 'CODE'
ASSUME CS:PROBETXT
    or si, 1
    nosmart
    or si, 1
    smart
    rep movs byte ptr es:[di], byte ptr es:[si]
    xchg ah, al
    test al, dl
    jmp near ptr short_target
short_target:
    jmp near ptr word_target - 10000h
    db 126 dup (0)
word_target:
    ret
PROBETXT ENDS
END
