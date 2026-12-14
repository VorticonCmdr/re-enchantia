; DS:806Ch   Room state and music bank names

    dw 0E001h
state_806E label byte
    db 6Eh, 1, 0ECh, 1, 0, 0B8h, 0, 8, 0FFh
file_boxdet_dat label byte
    db 'boxdet.dat', 0
current_room label byte
    dw 0FFFFh
state_8084 label byte
    dw 0
file_curse_rs1 label byte
    db 'curse.rs1', 0
file_curse_rs2 label byte
    db 'curse.rs2', 0
file_curse_rs3 label byte
    db 'curse.rs3', 0
file_curse_rs4 label byte
    db 'curse.rs4', 0
file_curse_rs5 label byte
    db 'curse.rs5', 0
current_music label byte
    db 0FFh
music_banks label byte
    db 8Ch
    dw offset file_curse_rs1
    db 0
    db 87h
    dw offset file_curse_rs2
    db 0
    db 8Ch
    dw offset file_curse_rs3
    db 0
    db 7Dh
    dw offset file_curse_rs4
    db 0
    db 6Eh
    dw offset file_curse_rs5
    db 0
room_music label byte
    db 0, 0, 0, 2, 11 dup (0), 7 dup (3), 8 dup (0), 3, 0, 3, 3, 3, 3, 0, 0, 0, 0
    db 6 dup (3), 18 dup (0), 1, 1, 3, 3, 3, 0, 0, 0, 0, 4, 0, 0, 0, 1
entrance_track_811B label byte
    db 81h, 82h, 83h, 84h, 85h, 86h, 80h, 0FDh, 7Ch
entrance_track_8124 label byte
    db 1, 2, 3, 4, 5, 6, 0, 0FDh, 7Ch
entrance_track_812D label byte
    db 13h, 14h, 15h, 16h, 17h, 18h, 12h, 0FDh, 7Ch
entrance_track_8136 label byte
    db 0Ah, 0Bh, 0Ch, 0Dh, 0Eh, 0Fh, 9, 0FDh, 7Ch
entrance_track_813F label byte
    db 6 dup (0FCh), 7Ch
entrance_track_8146 label byte
    db 6 dup (4), 7Ch
entrance_track_814D label byte
    db 6 dup (0FEh), 7Ch
entrance_track_8154 label byte
    db 6 dup (2), 7Ch
entrance_track_815B label byte
    db 7Ah, 1, 1, 2, 3, 4, 5, 6, 0, 0FDh, 7Ch
entrance_track_8166 label byte
    db 7Ah, 1, 13h, 14h, 15h, 16h, 17h, 18h, 12h, 0FDh, 7Ch
entrance_track_8171 label byte
    db 7Ah, 1, 0Ah, 0Bh, 0Ch, 0Dh, 0Eh, 0Fh, 9, 0FDh, 7Ch
entrance_track_817C label byte
    db 7Ah, 1, 6 dup (2), 7Ch
entrance_track_8185 label byte
    db 7Ah, 1, 6 dup (0FFh), 7Ch
entrance_track_818E label byte
    db 7Ah, 7 dup (1), 7Ch, 0FCh, 7Ch
entrance_track_8199 label byte
    db 7Ah, 1, 32h, 33h, 34h, 35h, 36h, 37h, 9, 0FDh, 7Ch
entrance_track_81A4 label byte
    db 7Ah, 1, 0, 0FEh, 0, 2, 0FFh, 0, 0F7h, 7Ch
entrance_track_81AE label byte
    db 7Ah, 1, 0FFh, 1, 0FFh, 0, 0FFh, 2, 0FEh, 7Ch
entrance_track_81B8 label byte
    db 0Fh, 10h, 11h, 0Ah, 0Bh, 0Ch, 0Dh, 0Eh, 0Fh, 10h, 11h, 0F8h, 4, 0, 7Bh, 2, 1, 1, 2
    db 2, 3, 2, 2, 4, 5, 6, 0FBh, 0, 7, 7, 8, 9, 0Ah, 0Bh, 0Ch, 0Dh, 0Eh, 0Fh, 0FDh, 7Ch
entrance_track_81E0 label byte
    db 11 dup (0FFh), 5, 7Bh, 2, 0F9h, 11 dup (0), 0FFh, 0, 0FFh, 0, 0, 12h, 3, 6, 7Ch
entrance_track_8203 label byte
    db 11 dup (2), 5, 7Bh, 2, 1, 11 dup (0), 0FFh, 0FFh, 0FDh, 0FFh, 0, 2Ah, 0Bh, 1Dh
    db 7Ch
entrance_track_8226 label byte
    db 7Bh, 0Ah, 0FBh, 17h, 0, 0, 0, 1, 1, 2, 2, 3, 4, 5, 6, 7, 5 dup (8), 9, 9, 0Ah
    db 0FCh, 7Ch
entrance_track_8240 label byte
    db 7Bh, 0Ah, 13 dup (0), 7Ch
entrance_track_8250 label byte
    db 7Bh, 0Ah, 7Ah, 1, 23h, 1Eh, 19h, 14h, 0Fh, 0Ah, 0Ah, 0Ah, 0Ah, 6, 4, 2, 1, 7Ch
entrance_track_8262 label byte
    db 7Bh, 0Ah, 0FBh, 12h, 0FFh, 1, 2, 3, 4, 5, 6, 7, 8, 9, 0Ah, 0Bh, 0Ch, 0Dh, 0Eh, 0Fh
    db 10h, 11h, 12h, 13h, 14h, 15h, 16h, 17h, 18h, 19h, 1Ah, 1Bh, 1Ch, 1Dh, 1Eh, 1Fh
    db 0F8h, 0FFh, 12h, 0FDh, 7Ch
entrance_track_828B label byte
    db 7Bh, 2Ah, 0F8h, 7Ch
entrance_track_828F label byte
    db 7Bh, 0Bh, 0FAh, 0F7h, 0FCh, 2, 1, 0, 0F9h, 24 dup (0FEh), 0FDh, 7Ch
entrance_track_82B2 label byte
    db 80h, 81h, 82h, 83h, 84h, 15h, 16h, 17h, 18h, 19h, 1Ah, 80h, 9, 0FDh, 7Ch
entrance_track_82C1 label byte
    db 8 dup (0FCh), 0FDh, 0FEh, 0FFh, 7Ch
entrance_track_82CD label byte
    db 0FEh, 0FEh, 0FEh, 0FDh, 0FEh, 0FDh, 0FDh, 0FCh, 0FCh, 0FCh, 0FCh, 7Ch
entrance_track_82D9 label byte
    db 7Bh, 1Ah, 0FEh, 0F8h, 0Ah, 4, 7Bh, 0Fh, 0FFh, 0F8h, 5, 14h, 0F8h, 0FFh, 22h, 22h
    db 0F8h, 5, 14h, 0F8h, 0FFh, 9, 7Ch
entrance_track_82F0 label byte
    db 7Bh, 7, 13 dup (0), 7Bh, 17h, 32h, 0F8h, 0FFh, 0, 1, 0F5h, 7Ch
entrance_track_8308 label byte
    db 7Bh, 7, 13 dup (0FEh), 7Bh, 17h, 0E7h, 5, 0F8h, 0, 8, 0F8h, 7Ch
entrance_track_8320 label byte
    db 81h, 82h, 83h, 84h, 85h, 86h, 87h, 88h, 81h, 82h, 83h, 84h, 85h, 86h, 87h, 88h
    db 81h, 82h, 83h, 84h, 85h, 86h, 87h, 88h, 80h, 0FDh, 7Ch
entrance_track_833B label byte
    db 24 dup (0FCh), 7Ch
entrance_track_8354 label byte
    db 0FEh, 0FEh, 0FEh, 0FFh, 0FEh, 0FEh, 0FEh, 0FFh, 0FEh, 0FEh, 0FEh, 0FFh, 0FEh, 0FFh
    db 0FFh, 0, 0FFh, 0FFh, 0, 0FFh, 0, 0FFh, 7Ch
entrance_track_836B label byte
    db 7Bh, 0Eh, 0FFh, 7Bh, 0Ah, 0FDh, 7Ch
entrance_track_8372 label byte
    db 7Bh, 4, 0FFh, 1, 2, 0F8h, 0FFh, 7, 8, 0, 0FDh, 7Ch
entrance_track_837E label byte
    db 7Bh, 5, 0F3h, 1, 0FFh, 4, 3, 7Ch
entrance_track_8386 label byte
    db 7Bh, 5, 0F8h, 7Ch
entrance_track_838A label byte
    db 7Bh, 4, 0FFh, 0FDh, 7Ch
entrance_track_838F label byte
    db 4, 5, 6, 0FBh, 4, 7, 6, 9, 0FBh, 4, 0Ah, 0Bh, 8Ah, 0Ch, 0FBh, 4, 0Dh, 0Eh, 0Fh
    db 10h, 11h, 12h, 7Bh, 4, 13h, 13h, 0FBh, 4, 14h, 1Ch, 1Ah, 7Bh, 5, 15h, 16h, 16h
    db 16h, 17h, 18h, 19h, 7Bh, 6, 1Ah, 0FBh, 2, 1Bh, 0F8h, 0FFh, 9, 0FDh, 7Ch
entrance_track_83C2 label byte
    db 4, 0Eh, 0FEh, 0FFh, 0Bh, 0F7h, 16h, 0Ah, 0FEh, 0F8h, 0ECh, 0, 10h, 0FCh, 3, 4, 7Bh
    db 4, 0F7h, 1, 0FFh, 8, 0, 7Bh, 5, 5 dup (0), 0F8h, 0, 7Bh, 6, 8, 0, 0F7h, 7Ch
entrance_track_83E8 label byte
    db 3, 0FDh, 0FDh, 0, 6, 0Ch, 0ECh, 2, 8, 20h, 6 dup (0), 7Bh, 4, 0Bh, 1Eh, 28h, 0F1h
    db 3, 7Bh, 5, 0, 0, 0, 0, 1, 0Eh, 2, 7Bh, 6, 0EFh, 0FFh, 0, 7Ch
entrance_track_840E label byte
    db 13h, 13h, 14h, 0FBh, 4, 1Ch, 0F8h, 0FFh, 9, 0FDh, 7Ch
entrance_track_8419 label byte
    db 0, 0, 0FFh, 7, 0F7h, 7Ch
entrance_track_841F label byte
    db 12h, 28h, 2Eh, 0F0h, 2, 7Ch
entrance_track_8425 label byte
    db 0, 0, 1, 0FBh, 4, 2, 0F8h, 0FFh, 9, 0FDh, 7Ch
entrance_track_8430 label byte
    db 0, 0, 1, 0FFh, 0F8h, 7Ch
entrance_track_8436 label byte
    db 12h, 1Ah, 18h, 0F8h, 0F8h, 7Ch
entrance_track_843C label byte
    db 0FBh, 15h, 0, 0, 0, 1, 0FBh, 4, 2, 0F8h, 0FFh, 9, 0FDh, 7Ch
entrance_track_844A label byte
    db 0, 0, 0, 0, 0FFh, 0F8h, 7Ch
entrance_track_8451 label byte
    db 12h, 1Ah, 29h, 17h, 0F8h, 0F8h, 7Ch
entrance_track_8458 label byte
    db 0FBh, 15h, 0, 0, 1, 0FBh, 4, 2, 0F8h, 0FFh, 9, 0FDh, 7Ch
entrance_track_8465 label byte
    db 0, 0, 0FFh, 0FFh, 0F8h, 7Ch
entrance_track_846B label byte
    db 10h, 18h, 21h, 0F5h, 0F9h, 7Ch
entrance_track_8471 label byte
    db 0, 0, 0FBh, 9, 1, 0F8h, 0FFh, 9, 0FDh, 7Ch
entrance_track_847B label byte
    db 0, 0, 0, 0F7h, 7Ch
entrance_track_8480 label byte
    db 7Ah, 1, 28h, 28h, 28h, 28h, 16h, 0, 0F0h, 7Ch
entrance_track_848A label byte
    db 7Bh, 14h, 1, 7Bh, 8, 2, 3, 7Bh, 4, 2, 1, 0FCh, 7Ch
entrance_track_8497 label byte
    db 7Bh, 14h, 3, 7Ch
entrance_track_849B label byte
    db 7Bh, 14h, 0FDh, 7Ch
entrance_track_849F label byte
    db 7Bh, 5, 0FFh, 1, 2, 3, 4, 5, 6, 7, 8, 9, 0Ah, 0Bh, 0Ch, 0Dh, 0Eh, 0Fh, 10h, 11h
    db 0F8h, 0FFh, 4, 0, 0FDh, 7Ch
entrance_track_84B9 label byte
    db 7Bh, 5, 0, 0FEh, 1, 0, 0, 0F6h, 0, 0, 0, 0, 3, 0FFh, 0FFh, 0, 1, 0, 0, 15h, 9
    db 0FEh, 7Ch
entrance_track_84D0 label byte
    db 7Bh, 5, 0, 0F6h, 2, 1, 0, 2, 0FEh, 3, 0F8h, 7, 0FDh, 1, 4, 0, 0F5h, 6, 0, 0ECh
    db 0F8h, 0, 7Ch
entrance_track_84E7 label byte
    db 7Bh, 3Ch, 13h, 14h, 15h, 16h, 17h, 18h, 19h, 1Ah, 13h, 14h, 15h, 16h, 17h, 18h
    db 19h, 1Ah, 29h, 2Ah, 2Bh, 2Ch, 2Dh, 2Eh, 2Fh, 30h, 0F6h, 77h
entrance_track_8503 label byte
    db 7Bh, 3Ch, 16 dup (0), 8, 0, 1, 1, 0FFh, 2, 0, 0, 7Ch
entrance_track_851E label byte
    db 7Bh, 3Ch, 16 dup (0FEh), 0, 2, 1, 0FEh, 0FFh, 3, 1, 0, 7Ch
entrance_track_8539 label byte
    db 1, 2, 3, 4, 5, 6, 7, 8, 1, 2, 3, 4, 5, 6, 7, 8, 1, 2, 3, 4, 5, 6, 7, 8, 1, 2, 3, 4
    db 5, 6, 7, 8, 0, 0FCh, 7Ch
entrance_track_855C label byte
    db 32 dup (4), 7Ch
entrance_track_857D label byte
    db 1, 1, 1, 2, 1, 1, 1, 2, 1, 1, 1, 2, 1, 1, 1, 2, 1, 1, 1, 2, 1, 1, 1, 2, 1, 1, 1, 2
    db 1, 1, 1, 2, 7Ch, 1, 0, 7Dh, 0, 62h, 0, 97h, 81h, 6 dup (0)
room_entrances label byte
    ; Load-room entry presets. Actor mode, sprite, position, three
    ; tracks and two control bytes, including the first visible strip.
    db 1, 128    ; entrance 000
    dw 280, 138, offset entrance_track_811B, offset entrance_track_813F, 0
    db 28, 0FFh
    db 1, 14    ; entrance 001
    dw 156, 33, offset entrance_track_81B8, offset entrance_track_81E0, offset entrance_track_8203
    db 0, 0FFh
    db 1, 0    ; entrance 002
    dw 50, 110, offset entrance_track_8124, offset entrance_track_8146, 0
    db 0, 0FFh
    db 1, 0    ; entrance 003
    dw 140, -48, offset entrance_track_8226, offset entrance_track_8240, offset entrance_track_8250
    db 40, 5
    db 3, 0    ; entrance 004
    dw 143, 176, offset entrance_track_8262, offset entrance_track_828B, offset entrance_track_828F
    db 0, 0Bh
    db 1, 9    ; entrance 005
    dw 134, 80, offset entrance_track_8136, 0, offset entrance_track_8154
    db 14, 0FFh
    db 1, 18    ; entrance 006
    dw 150, 150, offset entrance_track_812D, 0, offset entrance_track_814D
    db 0, 0FFh
    db 1, 18    ; entrance 007
    dw 144, 150, offset entrance_track_812D, 0, offset entrance_track_814D
    db 0, 0FFh
    db 1, 18    ; entrance 008
    dw 144, 150, offset entrance_track_812D, 0, offset entrance_track_814D
    db 0, 0FFh
    db 1, 18    ; entrance 009
    dw 140, 150, offset entrance_track_812D, 0, offset entrance_track_814D
    db 0, 0FFh
    db 1, 9    ; entrance 010
    dw 132, 80, offset entrance_track_8136, 0, offset entrance_track_8154
    db 0, 0FFh
    db 1, 9    ; entrance 011
    dw 172, 80, offset entrance_track_8136, 0, offset entrance_track_8154
    db 5, 0FFh
    db 1, 18    ; entrance 012
    dw 140, 150, offset entrance_track_812D, 0, offset entrance_track_814D
    db 0, 0FFh
    db 1, 18    ; entrance 013
    dw 140, 150, offset entrance_track_812D, 0, offset entrance_track_814D
    db 0, 0FFh
    db 1, 18    ; entrance 014
    dw 144, 150, offset entrance_track_812D, 0, offset entrance_track_814D
    db 16, 0FFh
    db 1, 18    ; entrance 015
    dw 140, 150, offset entrance_track_812D, 0, offset entrance_track_814D
    db 0, 0FFh
    db 1, 18    ; entrance 016
    dw 140, 150, offset entrance_track_812D, 0, offset entrance_track_814D
    db 0, 0FFh
    db 1, 128    ; entrance 017
    dw 278, 144, offset entrance_track_82B2, offset entrance_track_82C1, offset entrance_track_82CD
    db 10, 0FFh
    db 1, 9    ; entrance 018
    dw 172, 80, offset entrance_track_8136, 0, offset entrance_track_8154
    db 5, 0FFh
    db 1, 9    ; entrance 019
    dw 200, 80, offset entrance_track_8136, 0, offset entrance_track_8154
    db 26, 0FFh
    db 1, 9    ; entrance 020
    dw 132, 80, offset entrance_track_8136, 0, offset entrance_track_8154
    db 0, 0FFh
    db 1, 9    ; entrance 021
    dw 200, 80, offset entrance_track_8136, 0, offset entrance_track_8154
    db 26, 0FFh
    db 1, 18    ; entrance 022
    dw 144, 150, offset entrance_track_812D, 0, offset entrance_track_814D
    db 0, 0FFh
    db 1, 9    ; entrance 023
    dw 212, 80, offset entrance_track_8136, 0, offset entrance_track_8154
    db 10, 0FFh
    db 1, 20    ; entrance 024
    dw 48, 171, offset entrance_track_82D9, offset entrance_track_82F0, offset entrance_track_8308
    db 0, 0Eh
    db 1, 128    ; entrance 025
    dw 280, 130, offset entrance_track_811B, offset entrance_track_813F, 0
    db 0, 0FFh
    db 1, 18    ; entrance 026
    dw 315, 168, offset entrance_track_8320, offset entrance_track_833B, offset entrance_track_8354
    db 5, 0FFh
    db 1, 9    ; entrance 027
    dw 65, 88, offset entrance_track_8136, 0, offset entrance_track_8154
    db 0, 0FFh
    db 1, 18    ; entrance 028
    dw 150, 150, offset entrance_track_812D, 0, offset entrance_track_814D
    db 0, 0FFh
    db 1, 18    ; entrance 029
    dw 150, 150, offset entrance_track_812D, 0, offset entrance_track_814D
    db 0, 0FFh
    db 1, 128    ; entrance 030
    dw 280, 130, offset entrance_track_811B, offset entrance_track_813F, 0
    db 5, 0FFh
    db 1, 49    ; entrance 031
    dw 100, 109, offset entrance_track_8199, offset entrance_track_81A4, offset entrance_track_81AE
    db 0, 0FFh
    db 1, 18    ; entrance 032
    dw 150, 150, offset entrance_track_812D, 0, offset entrance_track_814D
    db 0, 0FFh
    db 1, 0    ; entrance 033
    dw 106, 110, offset entrance_track_8124, offset entrance_track_8146, 0
    db 0, 0FFh
    db 1, 9    ; entrance 034
    dw 150, 0, offset entrance_track_8136, 0, offset entrance_track_8154
    db 0, 0FFh
    db 1, 128    ; entrance 035
    dw 200, 105, offset entrance_track_811B, offset entrance_track_813F, 0
    db 0, 0FFh
    db 1, 128    ; entrance 036
    dw 185, 110, offset entrance_track_811B, offset entrance_track_813F, 0
    db 0, 0FFh
    db 1, 128    ; entrance 037
    dw 280, 40, offset entrance_track_811B, offset entrance_track_813F, 0
    db 0, 0FFh
    db 3, 0    ; entrance 038
    dw 88, 116, offset entrance_track_8372, offset entrance_track_837E, offset entrance_track_8386
    db 0, 12h
    db 1, 18    ; entrance 039
    dw 150, 120, offset entrance_track_812D, 0, offset entrance_track_814D
    db 0, 0FFh
    db 1, 0    ; entrance 040
    dw 0, 40, offset entrance_track_8124, offset entrance_track_8146, 0
    db 0, 0FFh
    db 1, 0    ; entrance 041
    dw 0, 140, offset entrance_track_8124, offset entrance_track_8146, 0
    db 0, 0FFh
    db 1, 18    ; entrance 042
    dw 144, 130, offset entrance_track_812D, 0, offset entrance_track_814D
    db 0, 0FFh
    db 1, 18    ; entrance 043
    dw 144, 150, offset entrance_track_812D, 0, offset entrance_track_814D
    db 0, 0FFh
    db 1, 9    ; entrance 044
    dw 96, 90, offset entrance_track_8136, 0, offset entrance_track_8154
    db 0, 0FFh
    db 1, 9    ; entrance 045
    dw 260, 100, offset entrance_track_8136, 0, offset entrance_track_8154
    db 0, 0FFh
    db 1, 9    ; entrance 046
    dw 200, 70, offset entrance_track_8136, 0, offset entrance_track_8154
    db 5, 0FFh
    db 3, 9    ; entrance 047
    dw 85, 64, offset entrance_track_838A, 0, 0
    db 0, 14h
    db 1, 9    ; entrance 048
    dw 90, 80, offset entrance_track_8136, 0, offset entrance_track_8154
    db 0, 0FFh
    db 1, 9    ; entrance 049
    dw 159, 75, offset entrance_track_8136, 0, offset entrance_track_8154
    db 3, 0FFh
    db 1, 9    ; entrance 050
    dw 143, 105, offset entrance_track_8136, 0, offset entrance_track_8154
    db 1, 0FFh
    db 1, 9    ; entrance 051
    dw 167, 110, offset entrance_track_8136, 0, offset entrance_track_8154
    db 2, 0FFh
    db 1, 9    ; entrance 052
    dw 137, 50, offset entrance_track_8136, 0, offset entrance_track_8154
    db 17, 0FFh
    db 1, 9    ; entrance 053
    dw 135, 115, offset entrance_track_8171, 0, offset entrance_track_818E
    db 1, 14h
    db 1, 128    ; entrance 054
    dw 290, 60, offset entrance_track_811B, offset entrance_track_813F, 0
    db 10, 0FFh
    db 1, 49    ; entrance 055
    dw 168, 82, offset entrance_track_8199, offset entrance_track_81A4, offset entrance_track_81AE
    db 0, 0FFh
    db 1, 18    ; entrance 056
    dw 160, 175, offset entrance_track_8166, 0, offset entrance_track_8185
    db 5, 14h
    db 1, 18    ; entrance 057
    dw 170, 150, offset entrance_track_812D, 0, offset entrance_track_814D
    db 0, 0FFh
    db 1, 18    ; entrance 058
    dw 160, 150, offset entrance_track_812D, 0, offset entrance_track_814D
    db 20, 0FFh
    db 1, 3    ; entrance 059
    dw 35, 5, offset entrance_track_838F, offset entrance_track_83C2, offset entrance_track_83E8
    db 0, 16h
    db 1, 19    ; entrance 060
    dw 261, 4, offset entrance_track_840E, offset entrance_track_8419, offset entrance_track_841F
    db 0, 16h
    db 1, 0    ; entrance 061
    dw 157, 4, offset entrance_track_8425, offset entrance_track_8430, offset entrance_track_8436
    db 10, 17h
    db 1, 18    ; entrance 062
    dw 250, 150, offset entrance_track_812D, 0, offset entrance_track_814D
    db 0, 0FFh
    db 1, 9    ; entrance 063
    dw 172, 125, offset entrance_track_8171, 0, offset entrance_track_818E
    db 5, 14h
    db 1, 18    ; entrance 064
    dw 150, 150, offset entrance_track_812D, 0, offset entrance_track_814D
    db 0, 0FFh
    db 1, 9    ; entrance 065
    dw 115, 100, offset entrance_track_8136, 0, offset entrance_track_8154
    db 0, 0FFh
    db 1, 0    ; entrance 066
    dw 156, 3, offset entrance_track_8458, offset entrance_track_8465, offset entrance_track_846B
    db 0, 17h
    db 1, 0    ; entrance 067
    dw 211, 4, offset entrance_track_843C, offset entrance_track_844A, offset entrance_track_8451
    db 20, 17h
    db 1, 0    ; entrance 068
    dw 0, 140, offset entrance_track_8124, offset entrance_track_8146, 0
    db 0, 0FFh
    db 1, 0    ; entrance 069
    dw 40, 120, offset entrance_track_8124, offset entrance_track_8146, 0
    db 0, 0FFh
    db 1, 18    ; entrance 070
    dw 150, 150, offset entrance_track_812D, 0, offset entrance_track_814D
    db 10, 0FFh
    db 1, 18    ; entrance 071
    dw 200, 175, offset entrance_track_8166, 0, offset entrance_track_8185
    db 10, 14h
    db 1, 18    ; entrance 072
    dw 140, 155, offset entrance_track_812D, 0, offset entrance_track_814D
    db 0, 0FFh
    db 1, 9    ; entrance 073
    dw 140, 110, offset entrance_track_838A, 0, 0
    db 0, 0FFh
    db 1, 18    ; entrance 074
    dw 140, 155, offset entrance_track_812D, 0, offset entrance_track_814D
    db 15, 0FFh
    db 1, 49    ; entrance 075
    dw 140, 78, offset entrance_track_8199, offset entrance_track_81A4, offset entrance_track_81AE
    db 15, 0FFh
    db 1, 18    ; entrance 076
    dw 140, 155, offset entrance_track_812D, 0, offset entrance_track_814D
    db 15, 0FFh
    db 1, 49    ; entrance 077
    dw 140, 78, offset entrance_track_8199, offset entrance_track_81A4, offset entrance_track_81AE
    db 15, 0FFh
    db 1, 18    ; entrance 078
    dw 140, 155, offset entrance_track_812D, 0, offset entrance_track_814D
    db 15, 0FFh
    db 1, 49    ; entrance 079
    dw 140, 78, offset entrance_track_8199, offset entrance_track_81A4, offset entrance_track_81AE
    db 15, 0FFh
    db 1, 18    ; entrance 080
    dw 140, 155, offset entrance_track_812D, 0, offset entrance_track_814D
    db 15, 0FFh
    db 1, 0    ; entrance 081
    dw 8, 155, offset entrance_track_815B, offset entrance_track_817C, 0
    db 0, 14h
    db 1, 0    ; entrance 082
    dw 0, 115, offset entrance_track_8124, offset entrance_track_8146, 0
    db 0, 0FFh
    db 1, 18    ; entrance 083
    dw 144, 155, offset entrance_track_812D, 0, offset entrance_track_814D
    db 0, 0FFh
    db 1, 18    ; entrance 084
    dw 144, 155, offset entrance_track_812D, 0, offset entrance_track_814D
    db 0, 0FFh
    db 1, 9    ; entrance 085
    dw 144, 95, offset entrance_track_8136, 0, offset entrance_track_8154
    db 0, 0FFh
    db 1, 18    ; entrance 086
    dw 144, 155, offset entrance_track_812D, 0, offset entrance_track_814D
    db 0, 0FFh
    db 1, 49    ; entrance 087
    dw 152, 128, offset entrance_track_8199, offset entrance_track_81A4, offset entrance_track_81AE
    db 0, 0FFh
    db 1, 18    ; entrance 088
    dw 144, 155, offset entrance_track_812D, 0, offset entrance_track_814D
    db 0, 0FFh
    db 1, 49    ; entrance 089
    dw 152, 128, offset entrance_track_8199, offset entrance_track_81A4, offset entrance_track_81AE
    db 0, 0FFh
    db 1, 18    ; entrance 090
    dw 144, 155, offset entrance_track_812D, 0, offset entrance_track_814D
    db 0, 0FFh
    db 1, 128    ; entrance 091
    dw 260, 115, offset entrance_track_811B, offset entrance_track_813F, 0
    db 0, 0FFh
    db 1, 0    ; entrance 092
    dw 30, 135, offset entrance_track_8124, offset entrance_track_8146, 0
    db 0, 0FFh
    db 1, 0    ; entrance 093
    dw 30, 115, offset entrance_track_8124, offset entrance_track_8146, 0
    db 0, 0FFh
    db 1, 128    ; entrance 094
    dw 220, 125, offset entrance_track_811B, offset entrance_track_813F, 0
    db 0, 0FFh
    db 1, 128    ; entrance 095
    dw 260, 115, offset entrance_track_811B, offset entrance_track_813F, 0
    db 0, 0FFh
    db 1, 0    ; entrance 096
    dw 30, 135, offset entrance_track_8124, offset entrance_track_8146, 0
    db 0, 0FFh
    db 1, 0    ; entrance 097
    dw 30, 115, offset entrance_track_8124, offset entrance_track_8146, 0
    db 0, 0FFh
    db 1, 128    ; entrance 098
    dw 220, 125, offset entrance_track_811B, offset entrance_track_813F, 0
    db 0, 0FFh
    db 1, 128    ; entrance 099
    dw 260, 115, offset entrance_track_811B, offset entrance_track_813F, 0
    db 0, 0FFh
    db 1, 0    ; entrance 100
    dw 30, 135, offset entrance_track_8124, offset entrance_track_8146, 0
    db 0, 0FFh
    db 1, 0    ; entrance 101
    dw 30, 115, offset entrance_track_8124, offset entrance_track_8146, 0
    db 0, 0FFh
    db 1, 128    ; entrance 102
    dw 220, 125, offset entrance_track_811B, offset entrance_track_813F, 0
    db 0, 0FFh
    db 1, 0    ; entrance 103
    dw 30, 135, offset entrance_track_8124, offset entrance_track_8146, 0
    db 0, 0FFh
    db 1, 0    ; entrance 104
    dw 153, -30, offset entrance_track_8471, offset entrance_track_847B, offset entrance_track_8480
    db 0, 17h
    db 1, 18    ; entrance 105
    dw 144, 155, offset entrance_track_812D, 0, offset entrance_track_814D
    db 0, 0FFh
    db 1, 18    ; entrance 106
    dw 144, 155, offset entrance_track_812D, 0, offset entrance_track_814D
    db 0, 0FFh
    db 1, 18    ; entrance 107
    dw 144, 155, offset entrance_track_812D, 0, offset entrance_track_814D
    db 0, 0FFh
    db 1, 18    ; entrance 108
    dw 144, 155, offset entrance_track_812D, 0, offset entrance_track_814D
    db 0, 0FFh
    db 1, 18    ; entrance 109
    dw 144, 155, offset entrance_track_812D, 0, offset entrance_track_814D
    db 0, 0FFh
    db 1, 18    ; entrance 110
    dw 144, 155, offset entrance_track_812D, 0, offset entrance_track_814D
    db 0, 0FFh
    db 3, 9    ; entrance 111
    dw 110, 104, offset entrance_track_836B, 0, 0
    db 0, 0FFh
    db 1, 0    ; entrance 112
    dw 113, 98, offset entrance_track_848A, offset entrance_track_8497, offset entrance_track_849B
    db 0, 19h
    db 3, 0    ; entrance 113
    dw 92, 171, offset entrance_track_849F, offset entrance_track_84B9, offset entrance_track_84D0
    db 4, 1Ah
    db 1, 0    ; entrance 114
    dw 0, 140, offset entrance_track_8124, offset entrance_track_8146, 0
    db 0, 0FFh
    db 1, 128    ; entrance 115
    dw 288, 140, offset entrance_track_811B, offset entrance_track_813F, 0
    db 9, 0FFh
    db 1, 18    ; entrance 116
    dw 80, 155, offset entrance_track_812D, 0, offset entrance_track_814D
    db 0, 0FFh
    db 1, 0    ; entrance 117
    dw 0, 140, offset entrance_track_8124, offset entrance_track_8146, 0
    db 0, 0FFh
    db 1, 18    ; entrance 118
    dw 151, 180, offset entrance_track_84E7, offset entrance_track_8503, offset entrance_track_851E
    db 0, 0FFh
    db 1, 18    ; entrance 119
    dw 144, 155, offset entrance_track_812D, 0, offset entrance_track_814D
    db 0, 0FFh
    db 1, 128    ; entrance 120
    dw 288, 140, offset entrance_track_811B, offset entrance_track_813F, 0
    db 0, 0FFh
    db 1, 0    ; entrance 121
    dw 18, 82, offset entrance_track_8124, offset entrance_track_8146, offset entrance_track_8154
    db 0, 0FFh
    db 1, 0    ; entrance 122
    dw 0, 120, offset entrance_track_8124, offset entrance_track_8146, 0
    db 0, 0FFh
    db 1, 128    ; entrance 123
    dw 285, 114, offset entrance_track_811B, offset entrance_track_813F, 0
    db 0, 0FFh
    db 1, 0    ; entrance 124
    dw 65, 47, offset entrance_track_8539, offset entrance_track_855C, offset entrance_track_857D
    db 0, 0FFh
    db 0, 0    ; entrance 125
    dw 0, 0, 0, 0, 0
    db 0, 0FFh
midi_cues label byte
    db 3, 0D7h, 0B9h, 7Bh, 0, 0FFh
