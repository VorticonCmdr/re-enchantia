; DS:1A36h   Sequence state and motion streams

state_1A36 label byte
    db 0, 0
sequence_origin_x label byte
    db 0, 0
sequence_origin_y label byte
    db 0, 0
state_1A3C label byte
    db 36h, 1Ah
state_1A3E label byte
    db 0, 0
state_1A40 label byte
    db 0, 0
state_1A42 label byte
    db 3Ch, 1Ah
state_1A44 label byte
    db 0, 0
state_1A46 label byte
    db 0, 0, 42h, 1Ah, 0, 0, 0, 0
track_1A4E label byte
    db 9, 24h, 25h, 26h, 25h, 26h, 25h, 26h, 25h, 26h, 24h, 9, 0FDh, 7Ch
track_1A5C label byte
    db 0, 9, 9 dup (0), 0F7h, 7Ch
track_1A69 label byte
    db 12h, 27h, 28h, 27h, 28h, 27h, 28h, 27h, 28h, 27h, 28h, 12h, 0FDh, 7Ch
track_1A77 label byte
    db 0, 8, 9 dup (0), 0F8h, 7Ch
track_1A84 label byte
    db 9, 0F8h, 1, 4, 5, 6, 5, 6, 5, 6, 0FBh, 2, 7, 0F8h, 0FFh, 9, 0FDh, 7Ch
track_1A96 label byte
    db 0, 5, 7 dup (0), 0FBh, 7Ch
track_1AA1 label byte
    db 12h, 0F8h, 1, 3, 7Bh, 18h, 0F8h, 0FFh, 12h, 0FDh, 7Ch
track_1AAC label byte
    db 0, 0Bh, 7Bh, 18h, 0F5h, 7Ch
track_1AB2 label byte
    db 80h, 0F8h, 8, 0, 1, 2, 3, 4, 5, 5, 6, 7, 0F8h, 0FFh, 80h, 0FDh, 7Ch
track_1AC3 label byte
    db 0, 0F7h, 0ECh, 0, 0Ch, 9, 5, 0, 8, 0FAh, 0F6h, 7Ch
track_1ACF label byte
    db 12h, 0F8h, 0Eh, 3, 4, 0FBh, 13h, 5, 4, 5, 4, 5, 3, 0F8h, 0FFh, 12h, 0FDh, 7Ch
track_1AE1 label byte
    db 12h, 0F8h, 0Eh, 6, 7, 0FBh, 13h, 8, 7, 8, 7, 8, 6, 0F8h, 0FFh, 12h, 0FDh, 7Ch
track_1AF3 label byte
    db 0, 8, 7 dup (0), 0F8h, 7Ch
track_1AFE label byte
    db 80h, 0F8h, 11h, 0, 1, 2, 3, 4, 4, 5, 6, 0FBh, 14h, 7, 8, 9, 0F8h, 0FFh, 80h, 0FDh
    db 7Ch
track_1B13 label byte
    db 0, 5, 6, 0FFh, 1, 0FFh, 0, 0FFh, 0E2h, 0FBh, 21h, 0FAh, 0FFh, 7Ch
track_1B21 label byte
    db 0, 2, 1, 0FFh, 0E7h, 18h, 0, 0, 5, 5, 0F6h, 0Ch, 0F3h, 7Ch
track_1B2F label byte
    db 7Ah, 1, 12h, 20h, 0FBh, 19h, 21h, 20h, 21h, 12h, 80h, 81h, 82h, 83h, 84h, 85h, 86h
    db 87h, 88h, 81h, 82h, 83h, 84h, 85h, 86h, 87h, 88h, 81h, 82h, 83h, 12h, 0, 7Ch
track_1B50 label byte
    db 7Ah, 1, 0, 9, 0, 0, 0, 0F7h, 0, 0FAh, 0FBh, 0FCh, 0FCh, 0FCh, 0FBh, 0FCh, 0FCh
    db 0FCh, 0FBh, 0FCh, 0FCh, 0FCh, 0FBh, 0FCh, 0FCh, 0FCh, 0FAh, 0FCh, 0FDh, 1, 7Ch
track_1B6F label byte
    db 7Ah, 1, 23 dup (0), 5 dup (0FFh), 7Ch
track_1B8E label byte
    db 9, 0F8h, 13h, 0, 1, 7Bh, 4, 2, 7Bh, 4, 3, 0FBh, 2, 7Bh, 4, 4, 4, 3, 7Bh, 4, 4, 4
    db 3, 7Bh, 4, 2, 7Bh, 4, 1, 7Bh, 4, 0, 0F8h, 0FFh, 9, 0FDh, 7Ch
track_1BB3 label byte
    db 0, 4, 0, 7Bh, 4, 0, 7Bh, 4, 2, 7Bh, 4, 0, 0, 0, 7Bh, 4, 0, 0, 0, 7Bh, 4, 0FEh, 7Bh
    db 4, 0, 7Bh, 4, 0, 0FCh, 7Ch
track_1BD1 label byte
    db 0FFh, 26h, 27h, 28h, 29h, 2Ah, 2Bh, 2Ch, 2Dh, 2Eh, 2Fh, 30h, 0FEh, 25h, 7Ch
track_1BE0 label byte
    db 0FFh, 1Fh, 20h, 7Bh, 0Eh, 1Fh, 1Eh, 0FEh, 7Ch
track_1BE9 label byte
    db 0, 0F9h, 0F9h, 7Bh, 0Eh, 7, 7, 7Ch
track_1BF1 label byte
    db 0E8h, 0E2h, 0E2h, 7Bh, 0Eh, 1Eh, 1Eh, 18h, 7Ch
track_1BFA label byte
    db 0FFh, 7Eh, 0FEh, 1Bh, 28h, 29h, 2Ah, 2Bh, 7Fh
track_1C03 label byte
    db 0FFh, 4, 4, 8, 6, 6, 5, 0FBh, 4, 5, 8, 4, 7Bh, 0Ah, 7, 0FBh, 18h, 9, 7Bh, 0Ah, 8
    db 4, 7Bh, 0Ah, 0FBh, 0Ah, 5, 4, 0FBh, 0Ah, 5, 4, 0FBh, 0Ah, 5, 4, 0FBh, 0Ah, 5, 4
    db 0FBh, 0Ah, 5, 4, 0FBh, 0Ah, 5, 4, 0FBh, 0Ah, 5, 4, 0FBh, 0Ah, 5, 4, 0FBh, 0Ah, 5
    db 4, 0FBh, 0Ah, 5, 4, 0FBh, 0Ah, 5, 4, 0FBh, 0Ah, 5, 4, 0FBh, 0Ah, 5, 4, 0FBh, 0Ah
    db 5, 4, 0FBh, 0Ah, 5, 4, 0FBh, 0Ah, 5, 4, 0FBh, 0Ah, 5, 4, 0FBh, 0Ah, 5, 4, 0FBh
    db 0Ah, 5, 4, 0FBh, 0Ah, 5, 4, 0FBh, 0Ah, 5, 4, 0FBh, 0Ah, 5, 4, 7Ch
track_1C74 label byte
    db 0, 0, 0, 1, 0, 0, 0FCh, 0, 4, 0, 7Bh, 0Ah, 0FCh, 0FCh, 7Bh, 0Ah, 7, 0, 7Bh, 0Ah, 0
    db 7, 0, 7, 0, 7, 0, 7, 0, 7, 0, 7, 0, 7, 0, 7, 0, 7, 0, 7, 0, 7, 0, 7, 0, 7, 0, 7, 0
    db 7, 0, 7, 0, 7, 0, 7, 0, 7, 0, 7, 0, 7, 0, 7, 7Ch
track_1CB5 label byte
    db 0, 0, 0, 0FDh, 0Fh, 0Dh, 8, 0, 0FDh, 3, 7Bh, 0Ah, 0, 0F4h, 7Bh, 0Ah, 8, 4, 7Bh
    db 0Ah, 1, 2, 1, 2, 1, 2, 1, 2, 1, 2, 1, 2, 1, 2, 1, 2, 1, 2, 1, 2, 1, 2, 1, 2, 1, 2
    db 1, 2, 1, 2, 1, 2, 1, 2, 1, 2, 1, 2, 1, 2, 1, 2, 1, 2, 7Ch
track_1CF6 label byte
    db 0FFh, 4, 4, 8, 6, 6, 5, 0FBh, 4, 5, 8, 4, 7Bh, 0Ah, 7, 0FBh, 18h, 9, 7Bh, 0Ah, 8
    db 4, 7Bh, 0Ah, 0FBh, 0Ah, 0Ah, 0Bh, 0FBh, 0Ah, 0Ah, 0Bh, 0FBh, 0Ah, 0Ah, 0Bh, 0FBh
    db 0Ah, 0Ah, 0Bh, 0FBh, 0Ah, 0Ah, 0Bh, 0FBh, 0Ah, 0Ah, 0Bh, 0FBh, 0Ah, 0Ah, 0Bh, 0FBh
    db 0Ah, 0Ah, 0Bh, 0FBh, 0Ah, 0Ah, 0Bh, 0FBh, 0Ah, 0Ah, 0Bh, 0FBh, 0Ah, 0Ah, 0Bh, 0FBh
    db 0Ah, 0Ah, 0Bh, 0FBh, 0Ah, 0Ah, 0Bh, 0FBh, 0Ah, 0Ah, 0Bh, 0FBh, 0Ah, 0Ah, 0Bh, 0FBh
    db 0Ah, 0Ah, 0Bh, 0FBh, 0Ah, 0Ah, 0Bh, 0FBh, 0Ah, 0Ah, 0Bh, 0FBh, 0Ah, 0Ah, 0Bh, 0FBh
    db 0Ah, 0Ah, 0Bh, 0FBh, 0Ah, 0Ah, 0Bh, 0FBh, 0Ah, 0Ah, 0Bh, 7Ch
track_1D67 label byte
    db 0, 0, 0, 1, 0, 0, 0FCh, 0, 4, 0, 7Bh, 0Ah, 0FCh, 0FCh, 7Bh, 0Ah, 7, 0, 7Bh, 0Ah, 0
    db 0F9h, 0, 0F9h, 0, 0F9h, 0, 0F9h, 0, 0F9h, 0, 0F9h, 0, 0F9h, 0, 0F9h, 0, 0F9h, 0
    db 0F9h, 0, 0F9h, 0, 0F9h, 0, 0F9h, 0, 0F9h, 0, 0F9h, 0, 0F9h, 0, 0F9h, 0, 0F9h, 0
    db 0F9h, 0, 0F9h, 0, 0F9h, 0, 0F9h, 7Ch
track_1DA8 label byte
    db 0Dh, 0FFh, 0FEh, 7Ch
track_1DAC label byte
    db 0Ch, 0FFh, 0FEh, 7Ch
track_1DB0 label byte
    db 0Eh, 0FFh, 0FEh, 7Ch
track_1DB4 label byte
    db 11h, 12h, 13h, 7Dh
track_1DB8 label byte
    db 0, 0, 13h, 7Ch
track_1DBC label byte
    db 0FDh, 0FAh, 0, 7Ch, 0, 3, 1Ch, 0C8h, 0, 64h, 0, 0C9h, 1Dh, 0C8h, 0, 0, 0, 0FFh
    db 0FFh, 0DBh, 1Dh, 1, 1, 0, 0, 1, 1, 0ECh, 1Dh, 1, 1, 0FFh, 0FBh, 0Ah, 1Bh, 1Ah, 1Ch
    db 0FBh, 0Ah, 1Bh, 1Ah, 1Ch, 0FBh, 0Ah, 1Bh, 1Ah, 1Ch, 7Dh, 0, 0FEh, 79h
track_1DEF label byte
    db 12h, 21h, 20h, 21h, 20h, 7Ah, 1, 12h, 80h, 9, 0Ch, 0Dh, 0Eh, 0Fh, 10h, 11h, 0Ah
    db 0Bh, 0Ch, 0Dh, 0Eh, 0Fh, 87h, 88h, 81h, 82h, 83h, 84h
track_1E0B label byte
    db 85h, 86h, 87h, 88h, 81h, 82h, 83h, 84h, 12h, 7Bh, 12h, 0F8h, 0FEh, 14h, 15h, 16h
    db 17h, 18h, 19h, 0FEh, 7Ch
track_1E20 label byte
    db 0, 9, 0, 0, 0, 7Ah, 1, 0F7h, 2, 13 dup (0), 4, 0FCh, 0FDh, 0FBh, 0FCh, 0FCh, 0FCh
    db 0FBh, 0FCh, 0FCh, 0FCh, 0FBh, 0FCh, 0FEh, 0FFh, 7Bh, 12h, 9, 0FBh, 0, 3, 4, 2, 7Ch
track_1E4E label byte
    db 5 dup (0), 7Ah, 1, 0, 0, 0, 2, 1, 0, 1, 2, 1, 1, 2, 1, 1, 1, 2, 0, 12 dup (1), 0
    db 0, 7Bh, 12h, 1, 0FDh, 3, 0Bh, 3, 0FDh, 9Ch, 0ECh, 7Ch
track_1E7E label byte
    db 12h, 21h, 20h, 21h, 20h, 7Ah, 1, 12h, 80h, 9, 0Ch, 0Dh, 0Eh, 0Fh, 10h, 11h, 0Ah
    db 0Bh, 0Ch, 0Dh, 0Eh, 0Fh, 87h, 88h, 81h, 82h, 83h, 84h, 85h, 86h, 87h, 88h, 81h
    db 82h, 83h, 84h, 12h, 7Bh, 0Ah, 0FDh, 7Ch
track_1EA7 label byte
    db 0, 9, 0, 0, 0, 7Ah, 1, 0F7h, 2, 13 dup (0), 4, 0FCh, 0FDh, 0FBh, 0FCh, 0FCh, 0FCh
    db 0FBh, 0FCh, 0FCh, 0FCh, 0FBh, 0FCh, 0FEh, 0FFh, 7Bh, 0Ah, 7Ch
track_1ECF label byte
    db 5 dup (0), 7Ah, 1, 0, 0, 0, 2, 1, 0, 1, 2, 1, 1, 2, 1, 1, 1, 2, 0, 12 dup (1), 0
    db 0, 7Bh, 0Ah, 7Ch
track_1EF7 label byte
    db 12h, 21h, 20h, 21h, 20h, 7Ah, 1, 12h, 80h, 9, 0Ch, 0Dh, 0Eh, 0Fh, 10h, 11h, 0Ah
    db 0Bh, 0Ch, 0Dh, 0Eh, 0Fh, 87h, 88h, 81h, 82h, 83h, 84h, 85h, 86h, 87h, 88h, 81h
    db 82h, 83h, 84h, 12h, 7Bh, 12h, 0F8h, 0FEh, 14h, 15h, 16h, 17h, 18h, 19h, 0F6h, 70h
track_1F28 label byte
    db 0, 9, 0, 0, 0, 7Ah, 1, 0F7h, 2, 13 dup (0), 4, 0FCh, 0FDh, 0FBh, 0FCh, 0FCh, 0FCh
    db 0FBh, 0FCh, 0FCh, 0FCh, 0FBh, 0FCh, 0FEh, 0FFh, 7Bh, 12h, 9, 0FBh, 0, 3, 4, 2, 7Ch
track_1F56 label byte
    db 5 dup (0), 7Ah, 1, 0, 0, 0, 2, 1, 0, 1, 2, 1, 1, 2, 1, 1, 1, 2, 0, 12 dup (1), 0
    db 0, 7Bh, 12h, 1, 0FDh, 3, 0Bh, 3, 0FDh, 7Ch
track_1F84 label byte
    db 0Fh, 7, 0FBh, 1Dh, 7Bh, 0Eh, 0FBh, 0FFh, 8, 9, 0FDh, 7Ch
track_1F90 label byte
    db 0FFh, 1Bh, 1Ch, 1Dh, 1Ch, 1Dh, 1Ch, 1Dh, 1Ch, 1Dh, 1Ch, 1Bh, 1Ah, 7Dh
track_1F9E label byte
    db 0, 0, 0, 0, 4Eh, 0, 0B7h, 1Fh, 1, 2, 0, 0, 1, 2, 0, 0, 1, 2
track_1FB0 label byte
    db 0Ch, 0Dh, 0Eh, 0FBh, 2, 0Fh, 7Ch
    db 7Bh, 5, 0FFh, 6, 7, 8, 9, 0Ah, 0Bh, 7Bh, 5, 0Ch, 0Dh, 0Eh, 0Fh, 7Ch
track_1FC7 label byte
    db 0FFh, 7Bh, 1Ch, 7Dh
track_1FCB label byte
    db 0FFh, 7Bh, 3, 0FBh, 7, 7Ch
track_1FD1 label byte
    db 0, 0, 0, 0, 2, 7Ch
track_1FD7 label byte
    db 0FBh, 14h, 0FFh, 0Ch, 0Dh, 7Ch
track_1FDD label byte
    db 1Bh, 1Ch, 14h, 15h, 17h, 0FBh, 19h, 16h, 17h, 16h, 16h, 0FBh, 19h, 17h, 18h, 7Bh
    db 1Ch, 15h, 19h, 1Ah, 1Bh, 0FDh, 7Ch
track_1FF4 label byte
    db 0, 2, 0F6h, 0FBh, 0F3h, 1, 0FFh, 1, 0, 0FFh, 0, 7Bh, 1Ch, 0Dh, 7, 8, 0FEh, 7Ch
track_2006 label byte
    db 0, 0FFh, 0FAh, 0Eh, 0FCh, 5 dup (0), 0FCh, 7Bh, 1Ch, 7, 0F8h, 1, 1, 7Ch
track_2018 label byte
    db 1Bh, 1Ch, 14h, 15h, 17h, 0FBh, 19h, 16h, 17h, 16h, 16h, 0FBh, 19h, 17h, 18h, 7Bh
    db 1Ch, 17h, 0FBh, 19h, 16h, 17h, 16h, 16h, 0FBh, 19h, 17h, 18h, 7Bh, 1Ch, 15h, 19h
    db 1Ah, 1Bh, 0FDh, 7Ch
track_203C label byte
    db 0, 2, 0F6h, 0FBh, 0F3h, 1, 0FFh, 1, 0, 0FFh, 0, 7Bh, 1Ch, 0, 1, 0FFh, 1, 0, 0FFh
    db 0, 7Bh, 1Ch, 0Dh, 7, 8, 0FEh, 7Ch
track_2057 label byte
    db 0, 0FFh, 0FAh, 0Eh, 0FCh, 5 dup (0), 0FCh, 7Bh, 1Ch, 4, 5 dup (0), 0FCh, 7Bh, 1Ch
    db 7, 0F8h, 1, 1, 7Ch
track_2072 label byte
    db 1Bh, 1Ch, 14h, 15h, 17h, 0FBh, 19h, 16h, 17h, 16h, 16h, 0FBh, 19h, 17h, 18h, 7Bh
    db 1Ch, 17h, 0FBh, 19h, 16h, 17h, 16h, 16h, 0FBh, 19h, 17h, 18h, 7Bh, 1Ch, 17h, 0FBh
    db 19h, 16h, 17h, 16h, 16h, 0FBh, 19h, 17h, 18h, 7Bh, 1Ch, 15h, 19h, 1Ah, 1Bh, 0FDh
    db 7Ch
track_20A3 label byte
    db 0, 2, 0F6h, 0FBh, 0F3h, 1, 0FFh, 1, 0, 0FFh, 0, 7Bh, 1Ch, 0, 1, 0FFh, 1, 0, 0FFh
    db 0, 7Bh, 1Ch, 0, 1, 0FFh, 1, 0, 0FFh, 0, 7Bh, 1Ch, 0Dh, 7, 8, 0FEh, 7Ch
track_20C7 label byte
    db 0, 0FFh, 0FAh, 0Eh, 0FCh, 5 dup (0), 0FCh, 7Bh, 1Ch, 4, 5 dup (0), 0FCh, 7Bh, 1Ch
    db 4, 5 dup (0), 0FCh, 7Bh, 1Ch, 7, 0F8h, 1, 1, 7Ch
track_20EB label byte
    db 1Bh, 1Ch, 14h, 15h, 17h, 0FBh, 19h, 16h, 17h, 16h, 16h, 0FBh, 19h, 17h, 18h, 7Bh
    db 1Ch, 17h, 0FBh, 19h, 16h, 17h, 16h, 16h, 0FBh, 19h, 17h, 18h, 7Bh, 1Ch, 17h, 0FBh
    db 19h, 16h, 17h, 16h, 16h, 0FBh, 19h, 17h, 18h, 7Bh, 1Ch, 17h, 0FBh, 19h, 16h, 17h
    db 16h, 16h, 0FBh, 19h, 17h, 18h, 7Bh, 1Ch, 15h, 19h, 1Ah, 1Bh, 0FDh, 7Ch
track_2129 label byte
    db 0, 2, 0F6h, 0FBh, 0F3h, 1, 0FFh, 1, 0, 0FFh, 0, 7Bh, 1Ch, 0, 1, 0FFh, 1, 0, 0FFh
    db 0, 7Bh, 1Ch, 0, 1, 0FFh, 1, 0, 0FFh, 0, 7Bh, 1Ch, 0, 1, 0FFh, 1, 0, 0FFh, 0, 7Bh
    db 1Ch, 0Dh, 7, 8, 0FEh, 7Ch
track_2156 label byte
    db 0, 0FFh, 0FAh, 0Eh, 0FCh, 5 dup (0), 0FCh, 7Bh, 1Ch, 4, 5 dup (0), 0FCh, 7Bh, 1Ch
    db 4, 5 dup (0), 0FCh, 7Bh, 1Ch, 4, 5 dup (0), 0FCh, 7Bh, 1Ch, 7, 0F8h, 1, 1, 7Ch
track_2183 label byte
    db 0FFh, 0Fh, 10h, 0FBh, 2, 12h, 7Bh, 14h, 10h, 0Fh, 0Eh, 0FEh, 7Bh, 7, 7Eh, 0B0h
    db 21h
track_2194 label byte
    db 0, 0FDh, 0FAh, 0F8h, 7Bh, 14h, 8, 6, 3, 7Bh, 8, 7Eh, 0C1h, 21h
track_21A2 label byte
    db 0, 0FAh, 0EEh, 0F1h, 7Bh, 14h, 0Fh, 12h, 6, 7Bh, 8, 7Eh, 0CFh, 21h
track_21B0 label byte
    db 0FFh, 0Fh, 10h, 0FBh, 2, 11h, 7Bh, 14h, 10h, 0Fh, 0Eh, 0FEh, 7Bh, 7, 7Eh, 0DDh
    db 21h
track_21C1 label byte
    db 0, 0FDh, 0FAh, 0F8h, 7Bh, 14h, 8, 6, 3, 7Bh, 8, 7Eh, 0EEh, 21h
track_21CF label byte
    db 0, 0FAh, 0EEh, 0F1h, 7Bh, 14h, 0Fh, 12h, 6, 7Bh, 8, 7Eh, 0FCh, 21h
track_21DD label byte
    db 0FFh, 0Fh, 10h, 0FBh, 2, 13h, 7Bh, 14h, 10h, 0Fh, 0Eh, 0FEh, 7Bh, 7, 7Eh, 0Ah, 22h
track_21EE label byte
    db 0, 0FDh, 0FAh, 0F8h, 7Bh, 14h, 8, 6, 3, 7Bh, 8, 7Eh, 11h, 22h
track_21FC label byte
    db 0, 0FAh, 0EEh, 0F1h, 7Bh, 14h, 0Fh, 12h, 6, 7Bh, 8, 7Eh, 18h, 22h
track_220A label byte
    db 0FFh, 0Fh, 10h, 7Bh, 5, 0FEh, 7Ch
track_2211 label byte
    db 0, 0FDh, 0FAh, 7Bh, 5, 9, 7Ch
track_2218 label byte
    db 0, 0FAh, 0EEh, 7Bh, 5, 18h, 7Ch
track_221F label byte
    db 0FFh, 0Fh, 10h, 0FBh, 2, 11h, 7Bh, 14h, 10h, 0Fh, 0Eh, 0FEh, 7Bh, 7, 7Eh, 0Ah, 22h
track_2230 label byte
    db 0, 0FDh, 0FAh, 0F8h, 7Bh, 14h, 8, 6, 3, 7Bh, 8, 7Eh, 11h, 22h
track_223E label byte
    db 0, 0FAh, 0EEh, 0F1h, 7Bh, 14h, 0Fh, 12h, 6, 7Bh, 8, 7Eh, 18h, 22h
track_224C label byte
    db 1, 2, 2, 3, 3, 0FBh, 7, 4, 5, 6, 6, 7, 8, 0, 7Ch
track_225B label byte
    db 80h, 0F8h, 9, 0, 1, 2, 3, 4, 5, 0FBh, 4, 6, 0F8h, 0FFh, 80h, 0FDh, 7Ch
track_226C label byte
    db 0, 0F5h, 0F5h, 0F1h, 0F2h, 0F4h, 0F8h, 0FEh, 0F6h, 7Ch
track_2276 label byte
    db 0, 0Ah, 0F8h, 0F8h, 0FEh, 8, 10h, 0F8h, 0F8h, 7Ch
track_2280 label byte
    db 0F8h, 5, 14h, 13h, 13h, 0FBh, 4, 14h, 0F8h, 0FFh, 9, 0FDh, 7Ch
track_228D label byte
    db 0Bh, 6, 4, 2, 0F5h, 7Ch
track_2293 label byte
    db 8, 0Ah, 17h, 1Dh, 0F8h, 7Ch
track_2299 label byte
    db 0, 0F8h, 0Eh, 9, 0Ah, 0Bh, 0FBh, 4, 0Ch, 0Dh, 7Bh, 8, 0Eh, 7Bh, 0Ah, 0Dh, 0FCh
    db 7Ch
track_22AB label byte
    db 0, 0Bh, 0FFh, 14h, 0Ah, 7Ch
track_22B1 label byte
    db 0, 4, 3, 0F7h, 0Bh, 0FBh, 7Ch
track_22B8 label byte
    db 0, 45h, 46h, 47h, 48h, 49h, 0FBh, 4, 4Ah, 46h, 47h, 48h, 49h, 0FBh, 4, 4Ah, 4Bh, 1
    db 2, 3, 4, 0, 0FDh, 7Ch
track_22D0 label byte
    db 0, 8, 5, 0Ch, 5, 5, 0Ah, 2, 10h, 0Eh, 0Ah, 0Bh, 0, 0FDh, 3, 2, 2, 0FFh, 7Ch
track_22E3 label byte
    db 0, 0, 0, 0F9h, 0FDh, 0FEh, 0FFh, 0, 0FDh, 2, 9, 4, 7Ch
track_22F0 label byte
    db 0, 4Ah, 5Ch, 5Dh, 5Eh, 5Fh, 5Fh, 60h, 61h, 62h, 63h, 64h, 64h, 65h, 5Ch, 5Dh, 5Eh
    db 5Fh, 5Fh, 60h, 61h, 62h, 63h, 64h, 64h, 65h, 5Ch, 5Dh, 5Eh, 5Fh, 5Fh, 60h, 61h
    db 62h, 63h, 64h, 64h, 65h, 5Ch, 5Dh, 5Eh, 5Fh, 5Fh, 60h, 61h, 62h, 63h, 64h, 64h
    db 65h, 5Ch, 5Dh, 5Eh, 5Fh, 5Fh, 60h, 61h, 62h, 63h, 64h, 64h, 65h, 5Ch, 5Dh, 5Eh
    db 5Fh, 5Fh, 60h, 61h, 62h, 63h, 64h, 64h, 65h, 5Ch, 5Dh, 5Eh, 5Fh, 5Fh, 60h, 61h
    db 62h, 63h, 64h, 64h, 65h, 5Ch, 5Dh, 5Eh, 5Fh, 5Fh, 60h, 49h, 4Ah, 4Bh, 1, 2, 3, 4
    db 0, 0FDh, 7Ch
track_2356 label byte
    db 0, 6, 4, 3, 0, 0, 0, 2, 4, 3, 0, 0, 0, 2, 4, 3, 0, 0, 0, 2, 4, 3, 0, 0, 0, 2, 4, 3
    db 0, 0, 0, 2, 4, 3, 0, 0, 0, 2, 4, 3, 0, 0, 0, 2, 4, 3, 0, 0, 0, 2, 4, 3, 0, 0, 0, 2
    db 4, 3, 0, 0, 0, 2, 4, 3, 0, 0, 0, 2, 4, 3, 0, 0, 0, 2, 4, 3, 0, 0, 0, 2, 4, 3, 0, 0
    db 0, 2, 4, 3, 0, 0, 0, 2, 0Ah, 0Ah, 0, 0FDh, 3, 2, 2, 0FFh, 7Ch
track_23BB label byte
    db 0, 0, 0FFh, 5 dup (0), 1, 82 dup (0), 0FFh, 2, 0FFh, 7Ch
track_241A label byte
    db 0FBh, 0, 7Ch
track_241D label byte
    db 12h, 0FBh, 1, 0F8h, 15h, 0, 7Bh, 21h, 1, 2, 3, 4, 7Bh, 5, 5, 5, 4, 4, 5, 5, 4, 4
    db 4, 4, 6, 7Bh, 2, 0FBh, 15h, 7, 7, 0FEh, 0F8h, 0FFh, 9, 0FDh, 7Ch
track_2442 label byte
    db 0, 9, 7Bh, 21h, 0F7h, 4, 0FEh, 0FDh, 7Bh, 5, 11 dup (0), 7Bh, 2, 0Eh, 0, 0, 7Ch
track_245D label byte
    db 0, 0, 7Bh, 21h, 9, 1, 10h, 0Dh, 7Bh, 5, 10 dup (0), 1, 7Bh, 2, 80h, 0E0h, 80h
    db 0CEh, 3Ch, 7Ch
track_247A label byte
    db 0, 9, 7Bh, 21h, 0F7h, 4, 0FEh, 0FDh, 7Bh, 5, 11 dup (0), 7Bh, 2, 0Eh, 0, 64h, 7Ch
track_2495 label byte
    db 36h, 0FBh, 13h, 0FFh, 37h, 38h, 39h, 7Bh, 3, 3Ah, 3Bh, 3Ch, 3Dh, 7Bh, 7, 3Ch, 3Bh
    db 3Eh, 3Fh, 7Bh, 9, 0FBh, 13h, 40h, 41h, 37h, 36h, 0FEh, 7Bh, 3, 42h, 7Ah, 2, 0FFh
    db 43h, 0FBh, 4, 44h, 45h, 0FBh, 5, 46h, 47h, 0FBh, 4, 48h, 0FBh, 12h, 49h, 4Ah, 4Bh
    db 4Ch, 4Dh, 4Eh, 0FBh, 5, 4Fh, 47h, 7Bh, 3, 50h, 51h, 52h, 53h, 0FBh, 14h, 54h, 55h
    db 56h, 57h, 7Dh
track_24DC label byte
    db 0F9h, 0FEh, 5, 0F4h, 6, 6, 2, 1, 2, 0, 0F8h, 13h, 0Eh, 4, 0, 0, 0, 0, 0FAh, 3, 3
    db 1, 0E9h, 0FBh, 0F4h, 0FFh, 7Ch
track_24F7 label byte
    db 11h, 0F1h, 0FFh, 7, 0FDh, 0, 0Dh, 3, 0EEh, 0, 0FEh, 2, 18h, 0F1h, 0FEh, 0, 0, 0, 5
    db 0FDh, 1, 0FCh, 0FCh, 0, 0Dh, 0, 7Ch
track_2512 label byte
    db 0FBh, 10h, 0Dh, 0Eh, 0Fh, 10h, 7Bh, 15h, 0FBh, 10h, 0Fh, 0Eh, 0Dh, 0Ch, 7Ch
track_2521 label byte
    db 8, 8, 0, 1, 7Bh, 15h, 0FFh, 0, 0F8h, 0F8h, 7Ch
track_252C label byte
    db 0FFh, 7Bh, 10h, 0FBh, 0Fh, 7Bh, 5, 0FBh, 0Fh, 0FCh, 7Ch
track_2537 label byte
    db 5, 5, 4, 10 dup (3), 2, 3, 2, 2, 2, 1, 7Ch
track_254B label byte
    db 0F9h, 0FCh, 0FEh, 0FFh, 0, 1, 1, 2, 3, 4, 5, 6, 7, 8, 0Ah, 0Ch, 0FDh, 0FEh, 0, 1
    db 2, 7Ch
track_2561 label byte
    db 0FBh, 6, 0FFh, 3Eh, 3Fh, 40h, 41h, 42h, 43h, 44h, 7Ch
track_256C label byte
    db 0FFh, 0Fh, 0FBh, 2, 7Dh
track_2571 label byte
    db 0F7h, 3, 0, 0FFh, 0FBh, 14h, 0F7h, 4, 0, 0F7h, 4, 0, 0F7h, 4, 0, 0F7h, 4, 0, 0F7h
    db 4, 0, 0F7h, 4, 0, 0F7h, 4, 0, 0F7h, 4, 0, 0F7h, 4, 0, 0F7h, 4, 0, 0F7h, 4, 0, 0F7h
    db 4, 0, 0F7h, 4, 0, 0F7h, 4, 0, 0FBh, 14h, 0F7h, 3, 0, 0FEh, 7Bh, 0Ah, 0F7h, 3, 0
    db 0FFh, 0FBh, 14h, 0F7h, 4, 0, 0F7h, 4, 0, 0F7h, 4, 0, 0F7h, 4, 0, 0F7h, 4, 0, 0F7h
    db 4, 0, 0F7h, 4, 0, 0F7h, 4, 0, 0F7h, 4, 0, 0F7h, 4, 0, 0F7h, 4, 0, 0F7h, 4, 0, 0F7h
    db 4, 0, 0F7h, 4, 0, 0FBh, 14h, 0F7h, 3, 0, 0FEh, 7Ch
track_25E0 label byte
    db 0FFh, 11h, 12h, 13h, 14h, 7Dh
track_25E6 label byte
    db 0, 1, 1, 1, 0, 7Ch
track_25EC label byte
    db 0, 0FFh, 0FDh, 0, 0, 7Ch
track_25F2 label byte
    db 0, 3, 2, 1, 0, 7Ch
track_25F8 label byte
    db 0, 0, 0FFh, 0FFh, 0FFh, 7Ch
track_25FE label byte
    db 0, 0FEh, 0FFh, 0, 0, 7Ch
track_2604 label byte
    db 0, 0FEh, 0FEh, 0FFh, 0, 7Ch
track_260A label byte
    db 0, 0FEh, 0FFh, 0FFh, 0, 7Ch
track_2610 label byte
    db 0, 0FFh, 0FFh, 0FFh, 0FFh, 7Ch
track_2616 label byte
    db 0, 3, 3, 1, 2, 7Ch
track_261C label byte
    db 0, 0, 0FEh, 0FFh, 0FFh, 7Ch
track_2622 label byte
    db 0, 1, 0, 0, 0, 7Ch
track_2628 label byte
    db 0, 3, 0FEh, 0FEh, 0FFh, 7Ch
track_262E label byte
    db 9, 0F8h, 0Ch, 7, 8, 0Ah, 0FBh, 0, 7Bh, 6, 8, 7, 0F8h, 0FFh, 9, 0FDh, 7Ch
track_263F label byte
    db 0, 0, 0, 0Ah, 7Bh, 6, 0F6h, 7Ch
track_2647 label byte
    db 0FBh, 8, 0Ah, 0Bh, 7Dh, 1, 3, 6, 0Ah, 0Fh, 17h, 0FEh, 0FFh, 0, 1, 2, 7Ch
track_2658 label byte
    db 1, 3, 6, 0Fh, 17h, 0FCh, 0FFh, 0, 2, 4, 7Ch
track_2663 label byte
    db 1, 3, 9, 0Fh, 0FEh, 0FFh, 0, 1, 2, 7Ch
track_266D label byte
    db 1, 3, 9, 0Fh, 0FFh, 0, 1, 7Ch
track_2675 label byte
    db 80h, 0FBh, 0, 7Bh, 3Ch, 0F8h, 18h, 9Ah, 9Bh, 1Ch, 7Bh, 3, 1Dh, 1Eh, 1Fh, 20h, 21h
    db 22h, 0FEh, 7Bh, 5, 0FDh, 0F6h, 51h
track_268D label byte
    db 0, 7Bh, 3Ch, 0, 0F9h, 4, 7Bh, 3, 0F5h, 0FEh, 2, 1, 0, 2, 7Ch
track_269C label byte
    db 0, 7Bh, 3Ch, 3, 13h, 0FBh, 7Bh, 3, 5, 0FFh, 1, 0, 0, 0, 0CEh, 7Ch
track_26AC label byte
    db 0FFh, 0FBh, 8, 3Fh, 0FBh, 8, 40h, 0FBh, 8, 41h, 0FBh, 8, 42h, 0FBh, 8, 43h, 0FBh
    db 8, 44h, 0FBh, 8, 45h, 7Ah, 2, 46h, 0FBh, 4, 47h, 48h, 7Bh, 3, 49h, 4Ah, 4Bh, 4Dh
    db 4Ch, 4Dh, 4Ch, 4Dh, 4Ch, 4Eh, 4Fh, 7Ch
track_26D7 label byte
    db 0, 0FAh, 6, 5 dup (0), 7Ah, 2, 0FEh, 0FCh, 0FEh, 7Ch
track_26E5 label byte
    db 7 dup (0), 0FAh, 7Ah, 2, 6, 0, 0, 7Ch
track_26F3 label byte
    db 33h, 34h, 35h, 0FBh, 11h, 36h, 37h, 0FBh, 11h, 36h, 37h, 34h, 33h, 32h, 7Ch
track_2702 label byte
    db 0FBh, 0FAh, 6 dup (0), 6, 5, 7Ch
track_270D label byte
    db 12h, 7Bh, 4, 0FBh, 2, 0FDh, 7Ch
track_2714 label byte
    db 7, 8, 7, 8, 7, 8, 7, 8, 7, 8, 7, 8, 7, 8, 7, 8, 7, 8, 7, 8, 7, 8, 7, 8, 7, 8, 7, 8
    db 7, 8, 7, 8, 7, 8, 7, 8, 7, 8, 7, 8, 7, 8, 7, 8, 0FDh, 7Ch
track_2742 label byte
    db 0FBh, 8, 0FFh, 0FBh, 8, 2, 0FBh, 8, 3, 0FBh, 8, 4, 0FBh, 8, 5, 7Ch
track_2752 label byte
    db 0, 2, 0, 0FDh, 0FBh, 7Ch
track_2758 label byte
    db 0, 0FFh, 0, 0FDh, 0FFh, 7Ch
    db 1, 3, 2Ch
state_2761 label byte
    db 0, 0
state_2763 label byte
    db 0, 0, 67h, 27h, 0E7h, 3, 0, 0, 0FFh, 0FFh, 0, 0, 1, 1, 0, 0, 1, 1, 0, 0, 1, 1
track_2779 label byte
    db 0FFh, 2Bh, 2Ah, 7Dh
track_277D label byte
    db 25h, 24h, 25h, 24h, 25h, 24h, 0FBh, 7, 0BBh, 0B8h, 0B9h, 0BAh, 0C3h, 7Ah, 14h
    db 0C4h, 7Ah, 4, 0C5h, 0FDh, 0FEh
track_2792 label byte
    db 7Bh, 6, 3, 0FEh, 8, 0Ah, 0F9h, 4, 7Ch
track_279B label byte
    db 7Bh, 6, 0Ch, 6, 5, 0Ah, 0Dh, 0Eh, 7Ch
track_27A4 label byte
    db 0FFh, 5Ch, 5Dh, 5Eh, 7Bh, 2, 7Dh
track_27AB label byte
    db 0, 0Fh, 13h, 10h, 6, 5, 7Ch
track_27B2 label byte
    db 0, 0, 0, 0Fh, 21h, 22h, 7Ch
track_27B9 label byte
    db 0, 0F8h, 1Ah, 0A2h, 0A3h, 0A4h, 0A5h, 0A6h, 0A7h, 0A8h, 0A9h, 0AAh, 0F8h, 0FFh
    db 88h, 12h, 0, 7Ch
track_27CB label byte
    db 0, 2, 0E9h, 0, 0, 14h, 1, 0F5h, 4, 0FEh, 0FDh, 2, 7Ch
track_27D8 label byte
    db 0, 2, 1, 0, 0, 0F5h, 4, 5, 0, 0Ch, 0F3h, 0, 7Ch
track_27E5 label byte
    db 75h, 1, 0ADh, 0, 5, 28h, 8, 28h, 63h, 1, 0AAh, 0, 0Bh, 28h, 0Eh, 28h, 50h, 1, 0B0h
    db 0, 11h, 28h, 14h, 28h, 57h, 1, 0BDh, 0, 17h, 28h, 1Ah, 28h
track_2805 label byte
    db 4, 3, 7Ch, 0, 0FFh, 7Ch
    db 1, 1, 7Ch, 0FEh, 0FFh, 7Ch
    db 0FEh, 0FEh, 7Ch, 0, 0, 7Ch
    db 0FCh, 0FDh, 7Ch, 2, 1, 7Ch
track_281D label byte
    db 0FBh, 13h, 23h, 24h, 25h, 24h, 25h, 0FBh, 10h, 37h, 49h, 4Ah, 4Ah, 37h, 3Eh, 0FBh
    db 4, 36h, 34h, 35h, 0FBh, 4, 36h, 34h, 35h, 0FBh, 4, 36h, 34h, 35h, 0FBh, 4, 36h
    db 34h, 35h, 0FBh, 4, 36h, 34h, 35h, 7Dh
track_2846 label byte
    db 0FFh, 0FBh, 0, 0, 0, 0FAh, 0Bh, 5, 1, 0EFh, 6, 5, 6, 0Eh, 0Ah, 7, 0Fh, 9, 9, 0Fh
    db 8, 8, 0Fh, 0Ah, 8, 0Eh, 7Ch
track_2861 label byte
    db 2, 0F6h, 0, 0, 0, 18h, 0EFh, 0FDh, 0FFh, 17h, 0FBh, 0FFh, 7, 0, 0FEh, 0Ah, 0, 0FFh
    db 6, 0, 0FEh, 7, 0, 0FEh, 6, 0, 7Ch
track_287C label byte
    db 19h, 1Ah, 7Ch
track_287F label byte
    db 5, 0Bh, 7Ch
track_2882 label byte
    db 0FBh, 13h, 23h, 24h, 25h, 24h, 25h, 24h, 25h, 24h, 25h, 24h, 25h, 24h, 25h, 24h
    db 25h, 24h, 25h, 24h, 25h, 24h, 25h, 24h, 3Bh, 3Ch, 3Dh, 3Eh, 3Fh, 40h, 41h, 42h
    db 43h, 0FBh, 4, 44h, 7Bh, 8, 45h, 7Bh, 1, 0FEh, 0FDh, 7Ch
track_28AE label byte
    db 0FFh, 0FBh, 20 dup (0), 3, 0FBh, 0, 2, 0FBh, 0F5h, 8, 6, 0FAh, 0FCh, 7Ch
track_28CF label byte
    db 2, 0F6h, 20 dup (0), 0Ch, 0FDh, 7, 3, 0F6h, 0FDh, 2, 0FFh, 16h, 0Eh, 7Ch
track_28F0 label byte
    db 0FBh, 2, 0FFh, 54h, 55h, 56h, 57h, 58h, 59h, 5Ah, 7Dh
track_28FB label byte
    db 0, 0FFh, 0FFh, 0FEh, 0FEh, 0FDh, 0FFh, 1, 7Ch
track_2904 label byte
    db 9, 24h, 25h, 26h, 25h, 26h, 25h, 26h, 25h, 26h, 24h, 9, 9, 0, 0F8h, 1Ah, 1Eh, 1Eh
    db 1Fh, 20h, 7Bh, 3, 21h, 0F8h, 0FFh, 8, 0, 7Ch
track_2920 label byte
    db 0, 9, 9 dup (0), 0F7h, 0, 1, 0Ch, 0, 0FDh, 0FCh, 7Bh, 3, 3, 0FAh, 0FEh, 7Ch
track_2938 label byte
    db 16 dup (0), 0Bh, 0, 7Bh, 3, 2, 0F3h, 0, 7Ch
track_2950 label byte
    db 90h, 0, 9Eh, 0, 78h, 29h, 7Bh, 29h, 56h, 0, 0B1h, 0, 7Eh, 29h, 81h, 29h, 5Ch, 0
    db 9Dh, 0, 84h, 29h, 87h, 29h, 77h, 0, 97h, 0, 8Ah, 29h, 8Dh, 29h, 86h, 0, 0B2h, 0
    db 90h, 29h, 93h, 29h, 6, 5, 7Ch
    db 0FFh, 0FFh, 7Ch, 0FDh, 0FEh, 7Ch
    db 3, 2, 7Ch, 0FEh, 0FEh, 7Ch
    db 0FFh, 0FFh, 7Ch, 0, 0, 7Ch
    db 0FDh, 0FEh, 7Ch, 4, 3, 7Ch
    db 4, 4, 7Ch
track_2996 label byte
    db 0FBh, 10h, 4Ah, 7Bh, 4, 4Bh, 7Bh, 1, 0FEh
track_299F label byte
    db 2, 7Ch
track_29A1 label byte
    db 0FCh, 7Ch, 2, 2, 7Ch, 0FDh, 0FEh, 7Ch
    db 5, 4, 7Ch, 2, 1, 7Ch
    db 0FEh, 0FEh, 7Ch, 0, 0, 7Ch
    db 0FEh, 0FEh, 7Ch, 2, 2, 7Ch
    db 5, 4, 7Ch, 0FFh, 0FFh, 7Ch
    db 0FDh, 0FEh, 7Ch, 0, 0FFh, 7Ch
    db 3, 2, 7Ch, 1, 1, 7Ch
track_29CD label byte
    db 0, 0F8h, 1Ah, 0A2h, 7Bh, 8, 0F8h, 0FFh, 0, 0FDh, 7Ch
track_29D8 label byte
    db 0, 7, 7Bh, 8, 0F9h, 7Ch
track_29DE label byte
    db 0, 2, 7Bh, 8, 0FEh, 7Ch
track_29E4 label byte
    db 0DBh, 0, 60h, 0, 0A3h, 29h, 0A6h, 29h, 0E5h, 0, 86h, 0, 0A9h, 29h, 0ACh, 29h, 0C4h
    db 0, 7Dh, 0, 0AFh, 29h, 0B2h, 29h, 0C3h, 0, 92h, 0, 0B5h, 29h, 0B8h, 29h, 0E6h, 0
    db 71h, 0, 0BBh, 29h, 0BEh, 29h, 0C8h, 0, 6Bh, 0, 0C1h, 29h, 0C4h, 29h, 0E4h, 0, 96h
    db 0, 0C7h, 29h, 0CAh, 29h
track_2A1C label byte
    db 9, 0F8h, 1Ah, 12h, 13h, 14h, 15h, 0FBh, 6, 16h, 12h, 0F8h, 0FFh, 9, 7Ch
track_2A2B label byte
    db 0, 0FFh, 0FEh, 0, 0Ch, 0FDh, 0F9h, 1, 7Ch
track_2A34 label byte
    db 0, 1, 0FFh, 0FEh, 0FBh, 0, 8, 0FFh, 7Ch
track_2A3D label byte
    db 0FBh, 10h, 2Dh, 2Eh, 2Fh, 30h, 31h, 32h, 33h, 22h, 21h, 20h, 1Fh, 0FEh, 0FDh, 7Ch
track_2A4D label byte
    db 6, 0, 0, 0FCh, 4, 0, 0FEh, 2, 0, 0, 1, 7Ch
track_2A59 label byte
    db 0F6h, 2, 8 dup (0), 2, 7Ch
track_2A65 label byte
    db 12h, 0F8h, 17h, 88h, 87h, 0F8h, 0FFh, 12h, 0, 7Bh, 2, 1, 2, 3, 4, 5, 6, 7, 8, 1, 2
    db 3, 4, 5, 6, 7, 8, 1, 2, 3, 4, 5, 6, 7, 8, 1, 2, 3, 4, 5, 6, 7, 8, 1, 2, 3, 4, 5, 6
    db 7, 8, 0, 0FDh, 7Ch
track_2A9B label byte
    db 0, 5, 0FBh, 0, 0, 7Bh, 2, 40 dup (4), 7Ch
track_2ACB label byte
    db 5 dup (0), 7Bh, 2, 16 dup (0FFh), 16 dup (0), 8 dup (0FFh), 7Ch
track_2AFB label byte
    db 0FBh, 7, 3, 4, 5, 7Ch
track_2B01 label byte
    db 0FFh, 0FFh, 0FFh, 7Ch
track_2B05 label byte
    db 0FAh, 0FBh, 14h, 7Bh, 0Ah, 0FBh, 14h, 7Bh, 8, 0F9h, 7Dh
track_2B10 label byte
    db 1, 2, 4, 8, 5 dup (10h), 7Ch
track_2B1A label byte
    db 1, 2, 4, 8, 5 dup (10h), 7Dh
track_2B24 label byte
    db 12h, 0F8h, 0Ch, 0, 1, 3, 3, 0FBh, 7, 2, 4, 0F8h, 0FFh, 12h, 0FDh, 7Ch
track_2B34 label byte
    db 0, 9, 5 dup (0), 0F7h, 7Ch
track_2B3D label byte
    db 0FBh, 8, 7Ch
track_2B40 label byte
    db 32 dup (0FFh), 7Ch
track_2B61 label byte
    db 0F8h, 1Bh, 16h, 7Ch
track_2B65 label byte
    db 0Ah, 7Ch
track_2B67 label byte
    db 0F8h, 1Bh, 14h, 15h, 7Ch
track_2B6C label byte
    db 0Ah, 0F8h, 7Ch
track_2B6F label byte
    db 0FBh, 7, 0FFh, 7Eh, 75h, 2Bh, 38h, 39h, 37h, 7Fh
track_2B79 label byte
    db 0F8h, 1Bh, 14h, 15h, 7Bh, 0Ah, 14h, 0F8h, 0FFh, 0, 0FCh, 7Ch
track_2B85 label byte
    db 0Ah, 0F8h, 7Bh, 0Ah, 8, 0F6h, 7Ch
track_2B8C label byte
    db 0FBh, 7, 0FFh, 0FBh, 8, 3Ch, 3Dh, 3Eh, 3Fh, 40h, 41h, 7Dh
track_2B98 label byte
    db 0, 0, 0, 41h, 1Bh, 1Ah, 0Eh, 7Ch
track_2BA0 label byte
    db 0, 0EAh, 0FAh, 1, 0, 0, 0, 7Ch
track_2BA8 label byte
    db 12h, 1Eh, 1Fh, 7Bh, 6, 1Eh, 12h, 7Bh, 14h, 80h, 9, 0F8h, 1Bh, 17h, 18h, 19h, 1Ah
    db 1Bh, 1Ch, 1Dh, 1Dh, 1Dh, 0F6h, 7Dh
track_2BC0 label byte
    db 0, 9, 0, 7Bh, 6, 0, 0F7h, 7Bh, 14h, 0, 0, 9, 0, 0FDh, 0FEh, 4, 1, 7Ch
track_2BD2 label byte
    db 0, 0, 0, 7Bh, 6, 0, 0, 7Bh, 14h, 0, 0, 1, 0, 0FEh, 0FEh, 0F6h, 8Dh, 4, 0DAh, 0DDh
    db 7Ch
track_2BE7 label byte
    db 0FBh, 12h, 43h, 44h, 45h, 46h, 47h, 48h, 49h, 4Ah, 4Bh, 4Ch, 7Ch
track_2BF4 label byte
    db 0, 0, 6, 5, 0F5h, 0FBh, 0F5h, 0F5h, 0FFh, 18h, 7Ch
track_2BFF label byte
    db 0, 0FFh, 0EAh, 0FFh, 0FAh, 0FAh, 0FDh, 0FEh, 0, 31h, 7Ch
