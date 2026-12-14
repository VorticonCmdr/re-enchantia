; Scores  /  CS:90CFh

; Eight active voices per song. FFFFh disables a channel, FFFEh repeats
; the next pattern, and FFFDh redirects the order cursor.
order_repeat equ 0FFFEh
order_jump   equ 0FFFDh
voice_off    equ 0FFFFh

score_a label byte
    dw offset order_90E3
    dw offset order_90F3
    dw offset order_9107
    dw offset order_911D
    dw offset order_9131
    dw offset order_9147
    dw offset order_9159
    dw offset order_916F
    dw voice_off
    dw 0FFFFh    ; extra separator before the first order list
order_90E3 label byte
    dw order_repeat, 5
    dw offset pattern_917F
    dw offset pattern_925F
    dw offset pattern_9271
    dw offset pattern_9271
    dw order_jump, offset order_90E3
order_90F3 label byte
    dw offset pattern_91A3
    dw order_repeat, 4
    dw offset pattern_91A5
    dw offset pattern_928F
    dw order_repeat, 2
    dw offset pattern_91E2
    dw order_jump, offset order_90F3
order_9107 label byte
    dw offset pattern_91E2
    dw offset pattern_91E2
    dw offset pattern_9204
    dw offset pattern_9204
    dw offset pattern_91C9
    dw offset pattern_91C9
    dw order_repeat, 35
    dw offset pattern_9233
    dw order_jump, offset order_9107
order_911D label byte
    dw offset pattern_91ED
    dw offset pattern_91E2
    dw offset pattern_91DF
    dw offset pattern_91DC
    dw offset pattern_9217
    dw offset pattern_923B
    dw offset pattern_927B
    dw offset pattern_927B
    dw order_jump, offset order_911D
order_9131 label byte
    dw offset pattern_91E8
    dw offset pattern_91EF
    dw offset pattern_91E2
    dw offset pattern_91E2
    dw offset pattern_91DC
    dw offset pattern_9225
    dw offset pattern_924D
    dw offset pattern_9285
    dw offset pattern_9285
    dw order_jump, offset order_9131
order_9147 label byte
    dw order_repeat, 5
    dw offset pattern_91E2
    dw offset pattern_92E2
    dw offset pattern_91E2
    dw offset pattern_91E2
    dw offset pattern_91E5
    dw order_jump, offset order_9147
order_9159 label byte
    dw order_repeat, 5
    dw offset pattern_91E2
    dw order_repeat, 11
    dw offset pattern_936E
    dw order_repeat, 5
    dw offset pattern_9393
    dw order_jump, offset order_9159
order_916F label byte
    dw order_repeat, 5
    dw offset pattern_91E2
    dw offset pattern_9335
    dw offset pattern_91E2
    dw offset pattern_91E2
    dw order_jump, offset order_916F

; 00 releases the note. 01h..7Fh select pitches, 80h..FCh set length.
; FDh transposes, FEh changes instrument, FFh ends a pattern.
pattern_917F label byte
    db 0FEh, 4, 82h, 43h, 0, 4Ah, 0, 4Dh, 0, 4Bh, 0, 43h, 0, 4Ah, 0, 4Dh, 0, 4Bh, 0, 3Fh
    db 0, 4Bh, 0, 4Ah, 0, 46h, 0, 3Ch, 0, 46h, 0, 45h, 0, 41h, 0, 0FFh
pattern_91A3 label byte
    db 82h, 0
pattern_91A5 label byte
    db 0FEh, 4, 82h, 4Fh, 0, 43h, 0, 43h, 0, 4Ah, 0, 4Fh, 0, 43h, 0, 43h, 0, 4Ah, 0, 4Dh
    db 0, 3Fh, 0, 3Fh, 0, 48h, 0, 48h, 0, 3Ch, 0, 3Ch, 0, 43h, 0, 0FFh
pattern_91C9 label byte
    db 0FEh, 1, 8Eh, 1Fh, 82h, 1Fh, 2Bh, 2Bh, 84h, 29h, 27h, 26h, 8Ch, 27h, 82h, 27h, 92h
    db 24h, 0FFh
pattern_91DC label byte
    db 84h, 0, 0FFh
pattern_91DF label byte
    db 0C4h, 0, 0FFh
pattern_91E2 label byte
    db 0C0h, 0, 0FFh
pattern_91E5 label byte
    db 0BCh, 0, 0FFh
pattern_91E8 label byte
    db 84h, 0, 0FEh, 3, 0FFh
pattern_91ED label byte
    db 0FEh, 2
pattern_91EF label byte
    db 0BEh, 0, 81h, 4Ah, 4Bh, 9Eh, 4Dh, 81h, 4Ah, 4Bh, 82h, 4Dh, 4Dh, 84h, 4Bh, 4Ah, 82h
    db 46h, 88h, 48h, 0FFh
pattern_9204 label byte
    db 0FEh, 1, 8Eh, 1Fh, 82h, 1Fh, 1Fh, 1Fh, 8Ah, 0, 82h, 1Fh, 8Eh, 27h, 82h, 27h, 90h
    db 24h, 0FFh
pattern_9217 label byte
    db 0FEh, 5, 0A2h, 37h, 90h, 3Ah, 37h, 0A0h, 37h, 90h, 3Ah, 90h, 37h, 0FFh
pattern_9225 label byte
    db 0FEh, 5, 0A2h, 3Eh, 90h, 3Fh, 3Ch, 0A0h, 3Eh, 90h, 3Fh, 90h, 3Ch, 0FFh
pattern_9233 label byte
    db 0FEh, 1, 84h, 1Fh, 2Bh, 1Fh, 2Bh, 0FFh
pattern_923B label byte
    db 0FEh, 2, 0A0h, 48h, 47h, 48h, 47h, 48h, 47h, 48h, 47h, 48h, 47h, 48h, 47h, 48h
    db 47h, 0FFh
pattern_924D label byte
    db 0FEh, 2, 0A0h, 43h, 42h, 43h, 42h, 43h, 42h, 43h, 42h, 43h, 42h, 43h, 42h, 43h
    db 42h, 0FFh
pattern_925F label byte
    db 0FEh, 2, 0A0h, 40h, 3Eh, 40h, 3Eh, 40h, 3Eh, 40h, 3Eh, 40h, 3Eh, 40h, 3Eh, 40h
    db 3Eh, 0FFh
pattern_9271 label byte
    db 90h, 3Ch, 88h, 3Ch, 84h, 3Ch, 3Ch, 0A0h, 3Eh, 0FFh
pattern_927B label byte
    db 90h, 3Fh, 88h, 3Fh, 84h, 3Fh, 3Fh, 0A0h, 42h, 0FFh
pattern_9285 label byte
    db 90h, 43h, 88h, 45h, 84h, 43h, 45h, 0A0h, 47h, 0FFh
pattern_928F label byte
    db 0BEh, 0, 0C0h, 0, 0FEh, 0Fh, 82h, 4Ah, 48h, 47h, 43h, 96h, 3Eh, 82h, 3Ch, 3Bh, 37h
    db 3Bh, 3Ch, 96h, 3Eh, 82h, 3Eh, 88h, 3Ch, 96h, 40h, 81h, 3Eh, 3Ch, 8Eh, 3Eh, 0FEh
    db 11h, 81h, 37h, 37h, 82h, 3Eh, 43h, 8Ch, 3Eh, 0FEh, 0Fh, 82h, 4Ah, 48h, 47h, 43h
    db 96h, 3Eh, 82h, 3Ch, 3Bh, 37h, 3Bh, 3Ch, 96h, 3Eh, 82h, 3Eh, 88h, 3Ch, 96h, 40h
    db 81h, 3Eh, 3Ch, 8Eh, 3Eh, 0FEh, 11h, 81h, 37h, 37h, 82h, 3Eh, 43h, 8Bh, 3Eh, 81h, 0
    db 0FFh
pattern_92E2 label byte
    db 0C0h, 0, 0C4h, 0, 0FEh, 10h, 82h, 4Ah, 48h, 47h, 43h, 96h, 3Eh, 82h, 3Ch, 3Bh, 37h
    db 3Bh, 3Ch, 96h, 3Eh, 82h, 3Eh, 88h, 3Ch, 96h, 40h, 81h, 3Eh, 3Ch, 8Eh, 3Eh, 0FEh
    db 12h, 81h, 37h, 37h, 82h, 3Eh, 43h, 8Ch, 3Eh, 0FEh, 10h, 82h, 4Ah, 48h, 47h, 43h
    db 96h, 3Eh, 82h, 3Ch, 3Bh, 37h, 3Bh, 3Ch, 96h, 3Eh, 82h, 3Eh, 88h, 3Ch, 96h, 40h
    db 81h, 3Eh, 3Ch, 8Eh, 3Eh, 0FEh, 12h, 81h, 37h, 37h, 82h, 3Eh, 43h, 8Bh, 3Eh, 81h, 0
    db 0FFh
pattern_9335 label byte
    db 0FEh, 11h, 0C0h, 0, 0C0h, 0, 82h, 4Ah, 48h, 47h, 43h, 96h, 3Eh, 82h, 3Ch, 3Bh, 37h
    db 3Bh, 3Ch, 86h, 3Eh, 82h, 37h, 9Eh, 3Eh, 82h, 40h, 0B0h, 37h, 82h, 4Ah, 48h, 47h
    db 43h, 96h, 3Eh, 82h, 3Ch, 3Bh, 37h, 3Bh, 3Ch, 86h, 3Eh, 82h, 37h, 9Eh, 3Eh, 82h
    db 40h, 90h, 37h, 0C0h, 0, 0A0h, 0, 0FFh
pattern_936E label byte
    db 0FEh, 0Ch, 84h, 4, 0FEh, 9, 82h, 1, 1, 0FEh, 0Ch, 84h, 4, 0FEh, 9, 82h, 1, 1, 0FEh
    db 0Ch, 84h, 4, 0FEh, 9, 82h, 1, 1, 0FEh, 0Ch, 84h, 4, 0FEh, 9, 82h, 1, 1, 0FFh
pattern_9393 label byte
    db 0FEh, 0Ch, 84h, 4, 0FEh, 9, 82h, 1, 1, 0FEh, 0Ah, 84h, 2, 0FEh, 9, 82h, 1, 1, 0FEh
    db 0Ch, 84h, 4, 0FEh, 9, 82h, 1, 1, 0FEh, 0Ah, 84h, 2, 0FEh, 9, 82h, 1, 1, 0FFh, 0FEh
    db 13h, 82h, 46h, 3Eh, 45h, 41h, 46h, 3Eh, 45h, 41h, 46h, 3Eh, 45h, 41h, 46h, 3Eh
    db 45h, 41h, 44h, 3Ch, 43h, 3Fh, 44h, 3Ch, 43h, 3Fh, 44h, 3Ch, 43h, 3Fh, 44h, 3Ch
    db 43h, 3Fh, 0FFh, 0FEh, 14h, 81h, 0, 82h, 46h, 3Eh, 45h, 41h, 46h, 3Eh, 45h, 41h
    db 46h, 3Eh, 45h, 41h, 46h, 3Eh, 45h, 41h, 44h, 3Ch, 43h, 3Fh, 44h, 3Ch, 43h, 3Fh
    db 44h, 3Ch, 43h, 3Fh, 44h, 3Ch, 43h, 81h, 3Fh, 0FFh, 0FEh, 15h, 88h, 43h, 86h, 3Ch
    db 8Ah, 3Eh, 84h, 43h, 42h, 88h, 41h, 86h, 3Ah, 8Ah, 3Ch, 84h, 41h, 42h, 88h, 43h
    db 86h, 3Ch, 8Ah, 3Eh, 84h, 43h, 42h, 88h, 41h, 86h, 3Ah, 8Ah, 3Ch, 84h, 41h, 42h
    db 0FFh, 0FEh, 16h, 84h, 0, 88h, 43h, 86h, 3Ch, 8Ah, 3Eh, 84h, 43h, 42h, 88h, 41h
    db 86h, 3Ah, 8Ah, 3Ch, 84h, 41h, 42h, 88h, 43h, 86h, 3Ch, 8Ah, 3Eh, 84h, 43h, 42h
    db 88h, 41h, 86h, 3Ah, 8Ah, 3Ch, 84h, 41h, 42h, 0FFh, 0FEh, 1, 0A0h, 2Bh, 29h, 2Bh
    db 29h, 0FFh

score_b label byte
    dw offset order_946D
    dw offset order_9477
    dw offset order_9485
    dw offset order_9493
    dw offset order_94A1
    dw offset order_94B1
    dw offset order_94BB
    dw offset order_94C9
    dw voice_off
order_946D label byte
    dw order_repeat, 39
    dw offset pattern_94E0
    dw order_jump, offset order_946D
order_9477 label byte
    dw offset pattern_94D7
    dw offset pattern_94EA
order_947B label byte
    dw order_repeat, 38
    dw offset pattern_94E2
    dw order_jump, offset order_947B
order_9485 label byte
    dw offset pattern_94DA
    dw offset pattern_94EA
    dw order_repeat, 38
    dw offset pattern_94E2
    dw order_jump, offset order_947B
order_9493 label byte
    dw offset pattern_94ED
order_9495 label byte
    dw offset pattern_94F3
    dw offset pattern_94F3
    dw offset pattern_951A
    dw offset pattern_951A
    dw order_jump, offset order_9495
order_94A1 label byte
    dw offset pattern_9515
    dw offset pattern_94EF
order_94A5 label byte
    dw offset pattern_94F3
    dw offset pattern_94F3
    dw offset pattern_951A
    dw offset pattern_951A
    dw order_jump, offset order_94A5
order_94B1 label byte
    dw offset pattern_94DD
    dw offset pattern_94DD
order_94B5 label byte
    dw offset pattern_9533
    dw order_jump, offset order_94B5
order_94BB label byte
    dw offset pattern_94DD
    dw offset pattern_94DD
order_94BF label byte
    dw order_repeat, 3
    dw offset pattern_9552
    dw order_jump, offset order_94BF
order_94C9 label byte
    dw offset pattern_94DD
    dw offset pattern_94DD
order_94CD label byte
    dw order_repeat, 31
    dw offset pattern_9582
    dw order_jump, offset order_94CD

; 00 releases the note. 01h..7Fh select pitches, 80h..FCh set length.
; FDh transposes, FEh changes instrument, FFh ends a pattern.
pattern_94D7 label byte
    db 81h, 0, 0FFh
pattern_94DA label byte
    db 82h, 0, 0FFh
pattern_94DD label byte
    db 0B0h, 0, 0FFh
pattern_94E0 label byte
    db 0FEh, 13h
pattern_94E2 label byte
    db 82h, 37h, 3Ch, 3Eh, 43h, 3Eh, 3Ch, 0FFh
pattern_94EA label byte
    db 0FEh, 14h, 0FFh
pattern_94ED label byte
    db 0FEh, 7
pattern_94EF label byte
    db 0B0h, 0, 0, 0FFh
pattern_94F3 label byte
    db 8Ch, 4Dh, 82h, 4Ch, 81h, 4Dh, 4Ch, 82h, 4Ah, 48h, 4Ah, 4Ch, 94h, 4Ah, 82h, 4Ah
    db 4Ch, 8Ch, 4Dh, 82h, 4Ch, 81h, 4Dh, 4Ch, 82h, 4Ah, 48h, 4Ah, 4Ch, 86h, 4Ah, 92h
    db 4Fh, 0FFh
pattern_9515 label byte
    db 0FEh, 8, 82h, 0, 0FFh
pattern_951A label byte
    db 86h, 3Ch, 84h, 3Ch, 82h, 3Eh, 88h, 3Bh, 82h, 37h, 39h, 86h, 3Ah, 84h, 3Ah, 82h
    db 3Ch, 86h, 39h, 35h, 37h, 32h, 0A4h, 2Bh, 0FFh
pattern_9533 label byte
    db 0FEh, 1, 98h, 1Fh, 1Fh, 1Fh, 1Fh, 98h, 1Fh, 1Fh, 1Fh, 1Fh, 8Ch, 24h, 1Fh, 22h, 1Dh
    db 1Fh, 1Fh, 1Fh, 1Fh, 8Ch, 24h, 1Fh, 22h, 1Dh, 1Fh, 1Fh, 1Fh, 1Fh, 0FFh
pattern_9552 label byte
    db 0FEh, 0Bh, 8Ah, 3, 82h, 3, 0FEh, 0Ah, 8Ah, 2, 82h, 2, 0FEh, 0Bh, 8Ah, 3, 82h, 3
    db 0FEh, 0Ah, 8Ah, 2, 82h, 2, 0FEh, 0Bh, 8Ah, 3, 82h, 3, 0FEh, 0Ah, 8Ah, 2, 82h, 2
    db 0FEh, 0Bh, 8Ah, 3, 82h, 3, 0FEh, 0Ah, 86h, 2, 2, 0FFh
pattern_9582 label byte
    db 0FEh, 9, 82h, 0, 81h, 1, 1, 82h, 1, 1, 1, 1, 0FFh

; The 24-entry directory uses a stride of 15 bytes. Each patch has two
; words followed by the two five-register operator sets and feedback.
opl_patches label byte
    dw 0A00h, 0    ; patch 0
    db 0CFh, 0, 84h, 0A5h, 0
    db 1Dh, 15h, 0E4h, 85h, 0
    db 4
    dw 7B0h, 0    ; patch 1
    db 20h, 11h, 0C3h, 51h, 0
    db 20h, 0Fh, 0D0h, 2Bh, 0
    db 4
    dw 17A3h, 0    ; patch 2
    db 0C1h, 1Fh, 72h, 22h, 0
    db 0C0h, 0Fh, 74h, 22h, 0
    db 0Ch
    dw 17A3h, 0    ; patch 3
    db 0C1h, 1Fh, 72h, 22h, 0
    db 0C0h, 19h, 74h, 22h, 0
    db 0Ch
    dw 1710h, 0    ; patch 4
    db 1, 20h, 99h, 40h, 0
    db 0A0h, 0Fh, 0D5h, 54h, 0
    db 2
    dw 11E6h, 0    ; patch 5
    db 0E2h, 21h, 31h, 20h, 0
    db 0E0h, 12h, 33h, 33h, 0
    db 0
    dw 0BB3h, 0    ; patch 6
    db 80h, 0, 0E7h, 0F7h, 0
    db 80h, 3Fh, 0FFh, 5, 0
    db 0Fh
    dw 1122h, 0    ; patch 7
    db 0C2h, 19h, 63h, 50h, 0
    db 0C0h, 0Fh, 0B2h, 0F2h, 0
    db 0
    dw 1122h, 0    ; patch 8
    db 0C2h, 19h, 63h, 50h, 0
    db 0C0h, 18h, 0B2h, 0F2h, 0
    db 0
    dw 900h, 0    ; patch 9
    db 0E9h, 0, 0F0h, 0, 0
    db 0, 8, 0E9h, 0F9h, 3
    db 0Eh
    dw 19Fh, 0    ; patch 10
    db 0C0h, 0, 0F0h, 1, 2
    db 90h, 0, 0F6h, 6, 0
    db 0Ch
    dw 1200h, 0    ; patch 11
    db 0C0h, 0, 0CAh, 4Ah, 2
    db 0, 0, 0F8h, 88h, 0
    db 0Eh
    dw 207h, 0    ; patch 12
    db 0C0h, 0, 0E5h, 0C2h, 1
    db 1, 4Fh, 0F7h, 57h, 0
    db 4
    dw 5C1h, 0    ; patch 13
    db 0, 0Ch, 0B8h, 88h, 0
    db 0, 0, 0D8h, 0FBh, 0
    db 0
    dw 0D7Bh, 0    ; patch 14
    db 2Ch, 1, 0F0h, 1, 2
    db 29h, 0, 99h, 0F9h, 1
    db 0Ch
    dw 0A43h, 0    ; patch 15
    db 1, 6, 0F0h, 0, 1
    db 1, 7, 0E7h, 33h, 2
    db 6
    dw 0A43h, 0    ; patch 16
    db 1, 6, 0F0h, 0, 1
    db 1, 13h, 0E7h, 33h, 2
    db 6
    dw 10E9h, 0    ; patch 17
    db 0E0h, 1Ch, 83h, 34h, 0
    db 20h, 0Bh, 84h, 25h, 0
    db 0Eh
    dw 10E9h, 0    ; patch 18
    db 0E0h, 1Ch, 83h, 34h, 0
    db 20h, 13h, 84h, 25h, 0
    db 0Eh
    dw 118Fh, 0    ; patch 19
    db 2, 30h, 0B8h, 88h, 0
    db 2, 7, 95h, 35h, 0
    db 0
    dw 118Fh, 0    ; patch 20
    db 2, 30h, 0B8h, 88h, 0
    db 2, 11h, 95h, 35h, 0
    db 0
    dw 1549h, 0    ; patch 21
    db 0C2h, 3Fh, 88h, 88h, 0
    db 0C2h, 7, 73h, 5Bh, 0
    db 1
    dw 1404h, 0    ; patch 22
    db 0, 3Fh, 88h, 88h, 0
    db 0C2h, 11h, 73h, 5Bh, 0
    db 1
    dw 800h, 0    ; patch 23
    db 0, 0, 88h, 88h, 0
    db 0, 0, 88h, 88h, 0
    db 0
; Five repeats of the last patch and a partial sixth beyond the index.
    rept 5
    db 0, 8, 0, 0, 0, 0, 88h, 88h, 0, 0, 0, 88h, 88h, 0, 0
    endm
    db 0, 8, 0, 0, 0, 0, 88h

opl_init_pairs label byte
; Low byte selects the OPL register, high byte is the value.
    db 1, 20h
    db 40h, 3Fh
    db 41h, 3Fh
    db 42h, 3Fh
    db 43h, 3Fh
    db 44h, 3Fh
    db 45h, 3Fh
    db 48h, 3Fh
    db 49h, 3Fh
    db 4Ah, 3Fh
    db 4Bh, 3Fh
    db 4Ch, 3Fh
    db 4Dh, 3Fh
    db 50h, 3Fh
    db 51h, 3Fh
    db 52h, 3Fh
    db 53h, 3Fh
    db 54h, 3Fh
    db 55h, 3Fh
    db 60h, 88h
    db 61h, 88h
    db 62h, 88h
    db 63h, 88h
    db 64h, 88h
    db 65h, 88h
    db 68h, 88h
    db 69h, 88h
    db 6Ah, 88h
    db 6Bh, 88h
    db 6Ch, 88h
    db 6Dh, 88h
    db 80h, 88h
    db 81h, 88h
    db 82h, 88h
    db 83h, 88h
    db 84h, 88h
    db 85h, 88h
    db 88h, 88h
    db 89h, 88h
    db 8Ah, 88h
    db 8Bh, 88h
    db 8Ch, 88h
    db 8Dh, 88h
    db 0B0h, 0
    db 0B1h, 0
    db 0B2h, 0
    db 0B3h, 0
    db 0B4h, 0
    db 0B5h, 0
    db 0B6h, 0
    db 0B7h, 0
    db 0B8h, 0
    db 0C0h, 0
    db 0C1h, 0
    db 0C2h, 0
    db 0C3h, 0
    db 0C4h, 0
    db 0C5h, 0
    db 0C6h, 0
    db 0C7h, 0
    db 0C8h, 0
    db 0BDh, 0
    dw 0FFFFh
adlib_filename label byte
    db 'ADLIB.SFX', 0
opl_frequencies label byte
    dw 900h, 19Fh, 1200h, 207h, 5C1h, 0D7Bh
; Twelve semitones, repeated across the eight OPL blocks.
    octave_bits = 0
    rept 8
        dw octave_bits + 16Bh, octave_bits + 181h, octave_bits + 198h
        dw octave_bits + 1B0h, octave_bits + 1CAh, octave_bits + 1E5h
        dw octave_bits + 202h, octave_bits + 220h, octave_bits + 241h
        dw octave_bits + 263h, octave_bits + 287h, octave_bits + 2AEh
        octave_bits = octave_bits + 400h
    endm
    db 0    ; align the next code contribution on an even IP
