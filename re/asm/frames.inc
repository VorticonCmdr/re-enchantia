; DS:99C8h   Frame and motion streams. Some in-band command meanings are unresolved

track_99C8 label byte
    db 9, 80h, 7Ch
track_99CB label byte
    db 1, 2, 3, 4, 5, 6, 5, 6, 5, 6, 0FBh, 7, 7, 8, 9, 0Ah, 0Bh, 0FBh, 4, 0Ch, 0Dh, 0Eh
    db 0Fh, 10h, 0F8h, 0FFh, 80h, 0FDh, 7Ch
track_99E8 label byte
    db 0, 0, 0, 0FDh, 3, 5 dup (0), 0FDh, 3, 0FFh, 0FFh, 0, 0FCh, 0F3h, 10h, 0FCh, 0
    db 0F9h, 7Ch
track_99FE label byte
    db 12 dup (0), 3, 0Dh, 16h, 0F5h, 0FFh, 0, 0F9h, 0FBh, 0FDh, 7Ch
track_9A14 label byte
    db 12h, 0FBh, 2, 0F8h, 1, 0, 1, 2, 1, 2, 1, 2, 3, 0F8h, 0FFh, 12h, 0FDh, 7Ch
track_9A26 label byte
    db 0, 9, 7Bh, 7, 0F7h, 7Ch
track_9A2C label byte
    db 80h, 0F8h, 2, 0, 1, 2, 1, 2, 0FBh, 7, 1, 2, 3, 4, 5, 6, 0F8h, 0FFh, 88h, 87h, 86h
    db 85h, 84h, 80h, 0FDh, 7Ch
track_9A46 label byte
    db 8 dup (0), 6, 4, 0, 9, 0F9h, 5 dup (4), 7Ch
track_9A59 label byte
    db 0FBh, 8, 4, 5, 6, 7, 8, 9, 0Ah, 0FDh, 7Ch
track_9A64 label byte
    db 0, 0, 0, 2, 5, 0Eh, 6, 7Ch
track_9A6C label byte
    db 0FBh, 10h, 0Dh, 0Eh, 0Fh, 10h, 7Ch
track_9A73 label byte
    db 8, 8, 0, 1, 7Ch
track_9A78 label byte
    db 0Bh, 0Ch, 0Dh, 0Ch, 0Eh, 0Fh, 10h, 0Eh, 0FBh, 2, 0F8h, 0FFh, 9, 0FDh, 7Ch
track_9A87 label byte
    db 1, 0, 0, 0, 0FEh, 3, 0FFh, 0FEh, 0F9h, 7Ch
track_9A91 label byte
    db 0FFh, 7Bh, 4, 7Ch
track_9A95 label byte
    db 0Dh, 0F2h, 1, 0, 0, 7Ch
track_9A9B label byte
    db 6, 1, 0EAh, 3, 6, 7Ch
track_9AA1 label byte
    db 0, 0F8h, 2, 80h, 81h, 82h, 81h, 82h, 0FBh, 13h, 81h, 80h, 0F8h, 0FFh, 0, 0FDh, 7Ch
track_9AB2 label byte
    db 0, 7, 6 dup (0), 0F9h, 7Ch
track_9ABC label byte
    db 12h, 20h, 21h, 20h, 0FBh, 13h, 12h, 0, 1, 2, 3, 4, 5, 6, 7, 12h, 20h, 21h, 0FBh
    db 0Fh, 20h, 21h, 20h, 12h, 0FDh, 7Ch
track_9AD6 label byte
    db 0, 9, 0, 0, 0F7h, 0, 7 dup (4), 0, 9, 0, 0, 0, 0, 0F7h, 7Ch
track_9AEB label byte
    db 80h, 0F8h, 0Ah, 0, 0, 0FBh, 7, 1, 1, 0, 0, 0FBh, 7, 1, 2, 3, 3, 4, 5, 6, 7Bh, 0Ah
    db 0FDh, 7Ch
track_9B03 label byte
    db 0, 2, 0, 0FDh, 0, 3, 0, 0FDh, 0Bh, 0, 0, 0F1h, 0F1h, 0FCh, 7Ch
track_9B12 label byte
    db 0, 0Ch, 0, 0FBh, 0, 5, 0, 0FBh, 0F9h, 0, 0, 8, 0Eh, 0Eh, 7Ch
track_9B21 label byte
    db 8, 9, 0Ah, 9, 7Fh
track_9B26 label byte
    db 0FDh, 0FBh, 0FDh, 0FBh, 7Fh
track_9B2B label byte
    db 0FDh, 0FDh, 0FCh, 0FDh, 0FCh, 0FDh, 0FCh, 0FDh, 0FDh, 7Fh
track_9B35 label byte
    db 41h, 42h, 43h, 44h, 41h, 42h, 43h, 44h, 41h, 42h, 43h, 44h, 45h, 0C1h, 0C2h, 0C3h
    db 0C4h, 0C1h, 0C2h, 0C3h, 0C4h, 0C1h, 0C2h, 0C3h, 0C4h, 46h, 7Fh
track_9B50 label byte
    db 24 dup (4), 2, 1, 24 dup (0FCh), 0FEh, 0FFh, 7Fh
track_9B85 label byte
    db 0, 0, 0, 1, 1, 2, 2, 1, 2, 79h
track_9B8F label byte
    db 0FDh, 0FDh, 0FEh, 0FFh, 1, 0, 0, 0, 0FEh, 79h
track_9B99 label byte
    db 1, 0, 7Bh, 4, 1, 2, 7Ch
track_9BA0 label byte
    db 0F6h, 0F3h, 7Bh, 4, 0Dh, 0Ah, 7Ch
track_9BA7 label byte
    db 47h, 0FFh, 47h, 47h, 47h, 48h, 49h, 49h, 49h, 48h, 7Ch
track_9BB2 label byte
    db 0, 0, 0, 0, 5, 0, 8, 2, 2, 0F9h, 7Ch
track_9BBD label byte
    db 0, 0, 0, 0, 0FBh, 5, 2, 3, 3, 0Fh, 7Ch
track_9BC8 label byte
    db 0FFh, 36h, 35h, 7Fh
track_9BCC label byte
    db 0FEh, 7Fh
track_9BCE label byte
    db 0FEh, 0FEh, 0FEh, 0FFh, 0FFh, 0FEh, 0FFh, 7Fh
track_9BD6 label byte
    db 12h, 0F8h, 1, 0, 1, 2, 1, 2, 1, 2, 3, 0F8h, 0FFh, 12h, 0, 9, 0Ah, 0Bh, 0Ch, 0Dh
    db 0Eh, 0Fh, 10h, 11h, 0Ah, 0Bh, 0Ch, 0Dh, 0Eh, 0Fh, 10h, 11h, 0Ah, 0Bh, 0Ch, 0Dh, 9
    db 0, 12h, 0F8h, 1, 0, 1, 2, 1, 2, 1, 2, 3, 0F8h, 0FFh, 12h, 0FDh, 7Ch
track_9C0C label byte
    db 0, 9, 7Bh, 7, 0F7h, 0, 0, 20 dup (3), 0, 0, 0, 9, 7Bh, 7, 0F7h, 7Ch
track_9C2F label byte
    db 0, 0, 7Bh, 7, 0, 0, 0, 20 dup (2), 7Ch
track_9C4B label byte
    db 9, 0FBh, 4, 0F8h, 5, 0Bh, 0Ch, 0Dh, 0Ch, 0Eh, 0Fh, 10h, 0F8h, 0FFh, 9, 0, 1, 2, 3
    db 4, 5, 6, 7, 8, 1, 2, 3, 4, 5, 6, 7, 8, 1, 2, 3, 4, 5, 6, 7, 8, 1, 2, 3, 4, 5, 6, 7
    db 8, 0FBh, 7, 0F8h, 0Fh, 0, 1, 7Bh, 14h, 2, 3, 4, 5, 6, 0F8h, 0FFh, 9, 0FDh, 7Ch
track_9C8D label byte
    db 0, 9, 0, 0, 0, 0FEh, 3, 0FFh, 0F7h, 0, 32 dup (4), 0FBh, 5, 7Bh, 14h, 0F3h, 0, 4
    db 10h, 0, 0F8h, 7Ch
track_9CC2 label byte
    db 42 dup (0), 13h, 0Ah, 7Bh, 14h, 0F1h, 0FCh, 0F9h, 0FBh, 0, 0FDh, 7Ch
track_9CF7 label byte
    db 0FFh, 23h, 24h, 24h, 7Ah, 1, 24h, 25h, 7Bh, 20h, 7Dh
track_9D02 label byte
    db 0, 0F4h, 0, 0, 7Ah, 1, 0, 0, 32 dup (4), 7Ch
track_9D2B label byte
    db 0, 1, 0EAh, 2, 7Ah, 1, 1, 0FEh, 1, 0, 0FFh, 0, 1, 0, 0FFh, 0, 1, 0, 0FFh, 0, 1, 0
    db 0FFh, 0, 1, 0, 0FFh, 0, 1, 0, 0FFh, 0, 1, 0, 0FFh, 0, 1, 0, 0FFh, 0, 7Ch
track_9D54 label byte
    db 12 dup (0), 5, 8, 5, 1, 0, 1, 7Ch
track_9D67 label byte
    db 0Ch, 0Dh, 0Dh, 0Dh, 0Ch, 0Dh, 0Dh, 0Dh, 0Ch, 0, 12h, 0, 3, 7, 0Bh, 0Fh, 0FDh, 1, 2
    db 7Ch
track_9D7B label byte
    db 0, 0FDh, 0FFh, 1, 2, 4, 7, 7Ch
track_9D83 label byte
    db 0, 0FEh, 0FDh, 0FEh, 0FFh, 0FFh, 7Ch
track_9D8A label byte
    db 0, 2, 3, 2, 1, 1, 7Ch
track_9D91 label byte
    db 12h, 0F8h, 0Ch, 0, 1, 2, 2, 3, 3, 0FBh, 7, 4, 5, 5, 5, 0F8h, 0FFh, 80h, 9, 0F8h
    db 0Ch, 6, 7, 8, 9, 7Bh, 14h, 8, 0F8h, 0FFh, 9, 0FDh, 7Ch
track_9DB2 label byte
    db 0, 9, 7Bh, 9, 0F7h, 0, 9, 0F7h, 0, 0Ah, 7Bh, 14h, 0F6h, 7Ch
track_9DC0 label byte
    db 0FBh, 10h, 0FAh, 7, 8, 9, 0Ah, 0Bh, 0Ch, 0Dh, 0FBh, 0FFh, 0F9h, 7Dh
track_9DCE label byte
    db 12h, 0F8h, 0Dh, 0, 1, 2, 0FBh, 7, 3, 4, 2, 1, 0, 7Bh, 4, 5, 6, 7, 8, 0F8h, 0FFh, 0
    db 7Ch
track_9DE5 label byte
    db 0, 9, 7 dup (0), 7Bh, 4, 0, 0, 0FAh, 0FCh, 0F6h, 7Ch
track_9DF6 label byte
    db 0FFh, 1, 2, 3, 0, 1, 2, 3, 0, 1, 2, 3, 0, 1, 2, 3, 0, 7Ah, 6, 0Bh, 0Bh, 0FBh, 17h
    db 0Bh, 0Ch, 0Dh, 0Dh, 0Dh, 0Dh, 0Eh, 0FBh, 17h, 0FCh, 7Ch
track_9E18 label byte
    db 0, 0, 0, 10 dup (1), 0, 0, 0, 0, 0Ch, 7Ch
track_9E2B label byte
    db 0, 0FCh, 0FDh, 0FEh, 0FFh, 0, 0FFh, 0, 1, 0, 1, 2, 3, 4, 5, 6, 0, 0EAh, 7Ch
    db 1, 3, 7, 0, 0, 0, 0, 47h, 9Eh, 0C8h, 0, 0, 0, 0FFh, 0FFh, 59h, 9Eh, 1, 1, 0, 0, 1
    db 1, 0, 0, 1, 1, 0FBh, 11h, 0FFh, 8, 9, 0Ah, 7Dh, 0, 0FDh, 0FDh, 0FDh, 7Ch
    db 0, 3, 3, 3, 7Ch
track_9E6A label byte
    db 1Ah, 0, 0EDh, 0FFh, 0, 0, 60h, 9Eh, 10h, 0, 0F7h, 0FFh, 60h, 9Eh, 60h, 9Eh, 23h, 0
    db 0F7h, 0FFh, 65h, 9Eh, 60h, 9Eh, 10h, 0, 0, 0, 60h, 9Eh, 0, 0, 23h, 0, 0, 0, 65h
    db 9Eh, 0, 0, 10h, 0, 9, 0, 60h, 9Eh, 65h, 9Eh, 23h, 0, 9, 0, 65h, 9Eh, 65h, 9Eh
track_9EA2 label byte
    db 0F4h, 0FFh, 10h, 0, 60h, 9Eh, 0, 0, 0FCh, 0FFh, 0, 0, 60h, 9Eh, 60h, 9Eh, 11h, 0
    db 0F6h, 0FFh, 0, 0, 60h, 9Eh, 26h, 0, 0, 0, 65h, 9Eh, 60h, 9Eh, 2Eh, 0, 10h, 0, 65h
    db 9Eh, 0, 0, 26h, 0, 20h, 0, 65h, 9Eh, 65h, 9Eh, 11h, 0, 2Bh, 0, 0, 0, 65h, 9Eh
    db 0FCh, 0FFh, 20h, 0, 60h, 9Eh, 65h, 9Eh
track_9EE2 label byte
    db 12h, 0F8h, 1, 3, 0FBh, 4, 7Bh, 3, 0F8h, 0FFh, 12h, 0FDh, 7Ch
track_9EEF label byte
    db 0, 9, 7Bh, 3, 0F7h, 7Ch
track_9EF5 label byte
    db 7, 0Fh, 7Bh, 3, 7, 7Eh, 37h, 5Eh
track_9EFD label byte
    db 12h, 0F8h, 1, 3, 0FBh, 3, 7Bh, 9, 0F8h, 0FFh, 12h, 0FDh, 7Ch
track_9F0A label byte
    db 0, 9, 7Bh, 9, 0F7h, 7Ch
track_9F10 label byte
    db 7, 0Fh, 7Bh, 3, 7, 7, 0Fh, 7Bh, 3, 7, 7Eh, 37h, 5Eh
track_9F1D label byte
    db 7Bh, 1Ch, 4, 0F8h, 0FFh, 9, 0FDh, 7Ch
track_9F25 label byte
    db 24 dup (2), 7Bh, 4, 0, 0F6h, 7Ch
track_9F42 label byte
    db 0FFh, 1, 0FFh, 1, 0FFh, 1, 0FFh, 1, 0FFh, 1, 0FFh, 1, 0FFh, 1, 0FFh, 1, 0FFh, 1
    db 0FFh, 1, 0FFh, 1, 0FFh, 1, 7Bh, 4, 0Ah, 1Eh, 7Ch
track_9F5F label byte
    db 0FBh, 4, 6, 0FFh, 7Ch
track_9F64 label byte
    db 9, 0F8h, 5, 0Bh, 0Ch, 0Dh, 0Ch, 0Eh, 0Fh, 10h, 11h, 0Eh, 8, 0Eh, 11h, 12h, 0FBh
    db 0Bh, 13h, 14h, 0F8h, 0FFh, 9, 0FCh, 7Ch
track_9F7D label byte
    db 0, 9, 0, 0, 0, 0FEh, 3, 0FFh, 1, 0FDh, 1, 0FFh, 3, 0, 0, 0, 0F5h, 7Ch
track_9F8F label byte
    db 8 dup (0), 0FCh, 4, 0, 0, 0FCh, 0E0h, 0E5h, 0, 0F8h, 7Ch
track_9FA1 label byte
    db 0FFh, 7Bh, 8, 9, 0Ah, 0Bh, 7Ch
track_9FA8 label byte
    db 0, 0, 0F4h, 0, 1, 0, 0, 0, 0, 9 dup (4), 0Bh, 7Ch
track_9FBC label byte
    db 0, 0, 1, 0, 0EAh, 0, 3, 0, 0, 0F4h, 0F4h, 0F8h, 0FCh, 0, 4, 8, 0Ch, 10h, 31h, 7Ch
track_9FD0 label byte
    db 7, 7Ch
track_9FD2 label byte
    db 9, 7Ch
track_9FD4 label byte
    db 0F5h, 7Ch
track_9FD6 label byte
    db 12h, 20h, 0FBh, 12h, 21h, 20h, 21h, 20h, 21h, 20h, 12h, 0FDh, 7Ch
track_9FE3 label byte
    db 0, 9, 6 dup (0), 0F7h, 7Ch
track_9FED label byte
    db 0FBh, 12h, 15h, 16h, 15h, 16h, 15h, 16h, 0Dh, 0FCh, 7Ch
track_9FF8 label byte
    db 0Fh, 10h, 11h, 12h, 11h, 0FBh, 12h, 12h, 11h, 0FBh, 12h, 12h, 13h, 14h, 7Bh, 3Ch
    db 0FDh, 7Ch
track_A00A label byte
    db 0, 4, 2, 5 dup (0), 0FAh, 0, 0FEh, 79h
track_A016 label byte
    db 0FEh, 79h
track_A018 label byte
    db 12h, 0F8h, 0Eh, 0, 1, 0FBh, 13h, 2, 1, 2, 1, 2, 0, 0F8h, 0FFh, 12h, 0FDh, 7Ch
track_A02A label byte
    db 0, 0F8h, 10h, 5 dup (0), 0F0h, 8, 7Ch
track_A035 label byte
    db 0, 2Dh, 0FBh, 8, 2Eh, 2Fh, 30h, 31h, 32h, 33h, 0FBh, 8, 34h, 2Dh, 2Eh, 2Fh, 30h
    db 31h, 32h, 33h, 34h, 2Dh, 0, 7Ch
track_A04D label byte
    db 0, 1, 16 dup (2), 0FFh, 7Ch
track_A061 label byte
    db 9, 4Fh, 50h, 51h, 52h, 53h, 54h, 55h, 56h, 57h, 58h, 59h, 5Ah, 5Bh, 0, 0FDh, 7Ch
track_A072 label byte
    db 0, 2, 7 dup (0), 3, 0, 0, 0, 2, 0, 7Ch
track_A082 label byte
    db 12h, 4Ch, 0FBh, 7, 4Dh, 4Dh, 4Ch, 12h, 0FDh, 7Ch
track_A08C label byte
    db 0, 2, 0, 0, 0, 0FEh, 7Ch
    db 6 dup (0), 7Ch
track_A09A label byte
    db 9, 4Eh, 4Eh, 9, 7Ch
track_A09F label byte
    db 0, 2, 0, 0FEh, 7Ch
track_A0A4 label byte
    db 0, 37h, 38h, 3Ah, 3Ah, 2, 3, 4, 0, 0FDh, 7Ch
track_A0AF label byte
    db 0, 6, 0, 0, 0, 0FFh, 2, 2, 0FFh, 7Ch
track_A0B9 label byte
    db 0, 37h, 38h, 39h, 0FBh, 11h, 3Ah, 3Ah, 2, 3, 4, 0, 0FDh, 7Ch
track_A0C7 label byte
    db 0, 6, 0, 0, 0, 0, 0FFh, 2, 2, 0FFh, 7Ch
track_A0D2 label byte
    db 7Bh, 13h, 0FBh, 0Bh, 0FAh, 7Bh, 2, 0F9h, 0FDh, 7Ch
track_A0DC label byte
    db 16 dup (2), 7Ch
track_A0ED label byte
    db 17 dup (0), 7Ah, 1, 1, 3, 6, 9, 7Ch
track_A105 label byte
    db 15h, 7Ch
track_A107 label byte
    db 14h, 7Ch, 0FBh, 12h, 7, 8, 9, 0Ah, 0Bh, 0Ch, 0Dh, 0Eh, 0Eh, 0Eh, 7Dh, 0, 0, 0, 0
    db 6, 8, 5, 5, 6, 5, 7Ch
    db 5 dup (0), 6, 0FEh, 14h, 21h, 2Bh, 7Ch
track_A12C label byte
    db 0FBh, 8, 0FFh, 2Ah, 2Bh, 2Ch, 2Dh, 2Eh, 2Fh, 7Ch
track_A136 label byte
    db 37h, 0FFh, 37h, 37h, 0FBh, 7, 37h, 38h, 33h, 35h, 30h, 32h, 31h, 7Bh, 5, 7Dh
track_A146 label byte
    db 0, 0, 0Fh, 11h, 0, 0FFh, 0FCh, 1, 0F5h, 4, 0FCh, 7Ch
track_A152 label byte
    db 0, 0, 0FBh, 0FCh, 0FFh, 0FEh, 0FEh, 0FFh, 0FDh, 1, 3, 1, 3, 0Ah, 27h, 3Ah, 7Ch
track_A163 label byte
    db 1, 0FEh, 1, 0, 1, 7Ch
track_A169 label byte
    db 0, 0, 1, 0FFh, 1, 7 dup (0), 3, 19h, 15h, 7Ch
track_A179 label byte
    db 11h, 7Ch, 1, 3, 26h, 0, 0, 0, 0, 84h, 0A1h, 0C8h, 0, 0, 0, 0FFh, 0FFh, 96h, 0A1h
    db 1, 2, 9Ah, 0A1h, 1, 2, 9Eh, 0A1h, 1, 2
track_A196 label byte
    db 0FFh, 27h, 28h, 7Dh
track_A19A label byte
    db 0, 3, 2, 7Ch
track_A19E label byte
    db 0, 2, 3, 7Ch
track_A1A2 label byte
    db 0, 1, 0, 7Ch
track_A1A6 label byte
    db 0, 0, 0, 7Ch
track_A1AA label byte
    db 0, 7, 2, 7Ch
track_A1AE label byte
    db 0FBh, 6, 0FFh, 3Ah, 3Bh, 7Bh, 0Ah, 7Dh
track_A1B6 label byte
    db 0, 0FBh, 0FDh, 7Ch
track_A1BA label byte
    db 0, 0FBh, 0FDh, 7Ch
track_A1BE label byte
    db 12h, 0F8h, 0Ch, 0, 1, 2, 3, 3, 3, 4, 0F8h, 0FFh, 12h, 7Ch
track_A1CC label byte
    db 0, 9, 6 dup (0), 0F7h, 7Ch
track_A1D6 label byte
    db 15h, 0FBh, 12h, 15h, 15h, 14h, 14h, 14h, 15h, 0FBh, 12h, 16h, 15h, 14h, 15h, 0FBh
    db 12h, 16h, 7Bh, 5, 0FBh, 13h, 18h, 17h, 0FEh, 19h, 7Bh, 5, 0FFh, 19h, 1Ah, 0FBh, 4
    db 1Bh, 1Ch, 1Dh, 0FDh, 7Ch
track_A1FC label byte
    db 2, 0, 0, 0FEh, 0, 0, 2, 1, 0FFh, 0FEh, 2, 1, 7Bh, 5, 0FCh, 0, 39h, 7Bh, 7, 1, 0FEh
    db 2, 0FFh, 0FFh, 7Ch
track_A215 label byte
    db 0FFh, 0, 0, 1, 0, 0, 0FFh, 0FEh, 2, 1, 0FFh, 0FEh, 7Bh, 5, 9Bh, 0F4h, 30h, 7Bh, 7
    db 13h, 9, 0FFh, 0, 2, 7Ch
track_A22E label byte
    db 5, 6, 7, 8, 9, 0Ah, 0FBh, 7, 7Bh, 2, 7Eh, 45h, 0A2h
track_A23B label byte
    db 7Bh, 8, 7Eh, 65h, 0A2h
track_A240 label byte
    db 7Bh, 8, 7Eh, 7Fh, 0A2h
track_A245 label byte
    db 12h, 0FBh, 11h, 0Bh, 0Ch, 0Dh, 0Eh, 0Fh, 10h, 11h, 12h, 0FBh, 11h, 0Bh, 0Ch, 0Dh
    db 0Eh, 0Fh, 10h, 11h, 12h, 0FBh, 11h, 0Bh, 0Ch, 0Dh, 0Eh, 0Fh, 10h, 11h, 12h, 7Dh
track_A265 label byte
    db 0FBh, 0FDh, 0F3h, 0FAh, 0FEh, 0FCh, 0F3h, 0FBh, 0FDh, 0FDh, 0F3h, 0FAh, 0FEh, 0FCh
    db 0F3h, 0FBh, 0FDh, 0FDh, 0F3h, 0FAh, 0FEh, 0FCh, 0F3h, 0FBh, 0FDh, 7Ch
track_A27F label byte
    db 0FDh, 3, 1, 6 dup (2), 3, 1, 6 dup (2), 3, 1, 6 dup (2), 7Ch
track_A299 label byte
    db 80h, 3Bh, 3Ch, 3Fh, 3Fh, 40h, 41h, 0FBh, 12h, 42h, 43h, 44h, 80h, 0FDh, 7Ch
track_A2A8 label byte
    db 0, 2, 3, 0, 0, 0FFh, 0F5h, 1, 8, 0FDh, 0, 7Ch
track_A2B4 label byte
    db 0, 2, 0, 0FFh, 0, 0, 0FFh, 3, 0FEh, 6, 0F9h, 7Ch
track_A2C0 label byte
    db 0FBh, 3, 12h, 1Eh, 1Fh, 1Fh, 1Eh, 12h, 1Eh, 1Fh, 1Fh, 1Eh, 12h, 0FDh, 7Ch
track_A2CF label byte
    db 0, 5, 0, 0, 0, 0FBh, 5, 0, 0, 0, 0FBh, 7Ch
track_A2DB label byte
    db 0Fh, 10h, 11h, 12h, 0Eh, 7Bh, 0Fh, 0FBh, 6, 13h, 7Ch
track_A2E6 label byte
    db 0F8h, 0FBh, 0Dh, 0, 0, 7Bh, 0Fh, 0FEh, 7Ch
track_A2EF label byte
    db 0Ah, 4, 0EDh, 7, 0FEh, 7Bh, 0Fh, 15h, 7Ch
track_A2F8 label byte
    db 0FFh, 7Bh, 5, 0FBh, 4, 7Ch
track_A2FE label byte
    db 0, 0, 1, 5, 8, 0Bh, 0FFh, 7Ch
track_A306 label byte
    db 0FFh, 16h, 7Dh
track_A309 label byte
    db 0, 5, 7Ch
track_A30C label byte
    db 0FFh, 16h, 7Dh
track_A30F label byte
    db 0, 5, 7Ch
track_A312 label byte
    db 0FFh, 7Dh
track_A314 label byte
    db 0, 0, 0, 0, 0FFh, 0FFh, 0, 0, 1, 1, 0, 0, 1, 1, 0, 0, 1, 1
track_A326 label byte
    db 12h, 0F8h, 17h, 4, 5, 7Bh, 3, 0FBh, 4, 3, 0F8h, 0FFh, 12h, 0FDh, 7Ch
track_A335 label byte
    db 0, 8, 0F8h, 7Bh, 3, 9, 0F7h, 7Ch
track_A33D label byte
    db 0, 0, 0, 0, 70h, 0, 0, 0, 1, 1, 0, 0, 1, 1, 0, 0, 1, 1
track_A34F label byte
    db 0FFh, 46h, 47h, 0FBh, 7, 7Ch
track_A355 label byte
    db 0, 5, 2, 7Ch
track_A359 label byte
    db 0FBh, 7, 46h, 45h, 0FEh, 7Ch
track_A35F label byte
    db 0FEh, 0FBh, 7Ch
track_A362 label byte
    db 12h, 0F8h, 17h, 3, 4, 5, 6, 7, 8, 0F8h, 0FFh, 12h, 0FDh, 7Ch
track_A370 label byte
    db 0, 9, 0FFh, 0F8h, 0, 0FFh, 3, 0FEh, 7Ch
track_A379 label byte
    db 12h, 20h, 21h, 20h, 21h, 12h, 0F8h, 17h, 0Ah, 7Bh, 14h, 9, 8, 7, 6, 5, 4, 3, 0F8h
    db 0FFh, 12h, 0FDh, 7Ch
track_A390 label byte
    db 0, 9, 0, 0, 0, 0F7h, 9, 0, 7Bh, 14h, 0F9h, 0FDh, 1, 0, 8, 1, 0F7h, 7Ch
track_A3A2 label byte
    db 12h, 0F8h, 0Ch, 0, 1, 2, 3, 3, 0FBh, 14h, 3, 0F8h, 0FFh, 0, 0, 4, 5, 6, 7, 8, 0FDh
    db 7Ch
track_A3B8 label byte
    db 0, 9, 5 dup (0), 0F9h, 0, 2, 4, 5, 4, 4, 7Ch
track_A3C7 label byte
    db 5, 0F8h, 0FFh, 0, 0FDh, 7Ch
track_A3CD label byte
    db 0FFh, 0F6h, 7Ch
track_A3D0 label byte
    db 1, 16h, 7Ch
track_A3D3 label byte
    db 5, 0F8h, 0FFh, 12h, 0FDh, 7Ch
track_A3D9 label byte
    db 0FFh, 0F6h, 7Ch
track_A3DC label byte
    db 1, 16h, 7Ch
track_A3DF label byte
    db 6, 0FFh, 9, 0FBh, 9, 7Ch
track_A3E5 label byte
    db 0, 0, 1, 7Ch
track_A3E9 label byte
    db 0, 0, 2Bh, 7Ch
track_A3ED label byte
    db 7, 0FFh, 8, 0Ah, 0FBh, 9, 7Ch
track_A3F4 label byte
    db 0, 0, 0FFh, 0, 7Ch
track_A3F9 label byte
    db 0, 0, 0Fh, 19h, 7Ch
track_A3FE label byte
    db 70h, 0FEh, 0, 0, 75h, 0, 0, 0, 1, 1, 0, 0, 1, 1, 0, 0, 1, 1, 70h, 0FEh, 0, 0, 76h
    db 0, 0, 0, 1, 1, 0, 0, 1, 1, 0, 0, 1, 1
track_A422 label byte
    db 3, 0F8h, 0FFh, 0A3h, 0A2h, 9, 0FDh, 7Ch
track_A42A label byte
    db 0EAh, 6, 0, 7, 7Ch
track_A42F label byte
    db 1Dh, 0FAh, 0, 0, 7Ch
track_A434 label byte
    db 0FFh, 0FBh, 9, 7Ch
track_A438 label byte
    db 12h, 20h, 21h, 0FBh, 13h, 20h, 12h, 0FDh, 7Ch
track_A441 label byte
    db 0, 9, 0, 0, 0F7h, 7Ch
track_A447 label byte
    db 12h, 20h, 21h, 0FBh, 8, 20h, 12h, 0FDh, 7Ch
track_A450 label byte
    db 0, 9, 0, 0, 0F7h, 7Ch
track_A456 label byte
    db 12h, 0F8h, 0Ch, 0, 1, 2, 2, 3, 0FBh, 7, 3, 4, 0F8h, 0FFh, 12h, 0FDh, 7Ch
track_A467 label byte
    db 0, 9, 7Bh, 6, 0F7h, 7Ch
track_A46D label byte
    db 0, 0F8h, 17h, 18h, 19h, 1Ah, 1Bh, 1Ch, 0F8h, 0FFh, 0, 0FDh, 7Ch
track_A47A label byte
    db 0, 9, 0, 0, 0, 0, 0F7h, 7Ch
track_A482 label byte
    db 0, 0F8h, 17h, 0Ch, 0Dh, 0Eh, 0Fh, 10h, 11h, 12h, 13h, 7Bh, 6, 14h, 15h, 16h, 17h
    db 0F8h, 0FFh, 0, 0FDh, 7Ch
track_A498 label byte
    db 0, 8, 7, 5, 0, 0FCh, 0, 7Ah, 1, 2, 5, 6 dup (7), 6, 6, 5, 4, 3, 2, 1, 1, 7Ah, 2, 7
    db 0Ch, 0Bh, 2, 0F4h, 7Ch
track_A4B9 label byte
    db 0, 3, 13h, 0FBh, 1, 1, 2, 0FDh, 0FFh, 7Bh, 6, 0FFh, 0F9h, 0FBh, 0FEh, 0FFh, 7Ch
track_A4CA label byte
    db 12h, 0F8h, 0Ch, 0, 1, 3, 2, 3, 0FBh, 7, 2, 3, 2, 3, 0FBh, 8, 4, 0F8h, 0FFh, 12h
    db 7Ch
track_A4DF label byte
    db 0, 9, 9 dup (0), 0F7h, 7Ch
track_A4EC label byte
    db 0FBh, 0Ah, 4, 5, 6, 3, 0FBh, 0Ah, 4, 5, 6, 3, 0FBh, 0Ah, 4, 5, 6, 3, 0FBh, 0Ah, 4
    db 5, 6, 3, 0FBh, 0Ah, 4, 5, 6, 3, 0FBh, 0Ah, 4, 5, 6, 3, 0FBh, 0Ah, 4, 5, 6, 3, 0FBh
    db 0Ah, 4, 5, 6, 3, 0FBh, 0Ah, 4, 5, 6, 3, 0FBh, 0Ah, 4, 5, 6, 3, 0FBh, 0Ah, 4, 5, 6
    db 3, 0FBh, 0Ah, 4, 5, 6, 3, 0FBh, 0Ah, 4, 5, 6, 3, 0FBh, 0Ah, 4, 5, 6, 3, 0FBh, 0Ah
    db 4, 5, 6, 3, 0FBh, 0Ah, 4, 5, 6, 3, 0FBh, 0Ah, 4, 5, 6, 3, 0FBh, 0Ah, 4, 5, 6, 3
    db 0FBh, 0Ah, 4, 5, 6, 3, 0FBh, 0Ah, 4, 5, 6, 3, 7Ch
track_A565 label byte
    db 80 dup (0FFh), 7Ch
track_A5B6 label byte
    db 0FFh, 15h, 16h, 17h, 18h, 19h, 0FBh, 8, 1Ah, 1Bh, 7Ch
track_A5C1 label byte
    db 0, 4, 8, 0FFh, 0FFh, 0FFh, 0F8h, 0FEh, 7Ch
track_A5CA label byte
    db 0, 2, 5, 1Ah, 6, 0, 0, 1, 7Ch
track_A5D3 label byte
    db 0FBh, 8, 7Ch
track_A5D6 label byte
    db 1, 2, 10 dup (3), 2, 1, 7Ch
track_A5E5 label byte
    db 0FBh, 9, 0FFh, 0FEh, 7Bh, 0Bh, 0FFh, 7Ch
track_A5ED label byte
    db 0, 4Ah, 7Ch
track_A5F0 label byte
    db 7Bh, 0Ah, 0F6h, 45h
track_A5F4 label byte
    db 10 dup (2), 7Ch
track_A5FF label byte
    db 10 dup (1), 7Ch
track_A60A label byte
    db 9, 0F8h, 18h, 8, 8, 0FBh, 0Fh, 9, 0Ah, 0Bh, 9, 0Ah, 0Bh, 0Ch, 0Ch, 0FBh, 0Fh, 0Dh
    db 0Eh, 0Fh, 0Dh, 0Eh, 0Fh, 0F8h, 0FFh, 9, 0FDh, 7Ch
track_A626 label byte
    db 0, 9, 7 dup (0), 0F9h, 7 dup (0), 0FEh, 7Ch
track_A639 label byte
    db 9, 1Bh, 1Ch, 7Ch
track_A63D label byte
    db 0, 9, 7Ch
track_A640 label byte
    db 12h, 7Bh, 3, 20h, 21h, 0FBh, 3, 20h, 12h, 0FDh, 7Ch
track_A64B label byte
    db 0, 7Bh, 3, 9, 0, 0, 0F7h, 7Ch
track_A653 label byte
    db 0FBh, 10h, 12h, 13h, 13h, 14h, 7Bh, 2, 15h, 7Bh, 3, 16h, 17h, 7Bh, 2, 18h, 19h
    db 1Ah, 1Bh, 1Ch, 1Dh, 7Dh
track_A669 label byte
    db 7Bh, 0Ah, 0F8h, 2, 7Bh, 2, 0E7h, 0E6h, 0F4h, 44h, 4, 8, 7Ch
track_A676 label byte
    db 7Bh, 0Ah, 4, 1, 7Bh, 2, 0F7h, 0F5h, 1, 5, 1, 4, 7Ch
track_A683 label byte
    db 0, 0, 0, 0, 80h, 0, 0, 0, 1, 2, 0, 0, 1, 2, 0, 0, 1, 2
track_A695 label byte
    db 9, 0F8h, 18h, 10h, 11h, 12h, 0FBh, 7, 13h, 14h, 15h, 0F8h, 0FFh, 7Ah, 2, 80h, 12h
    db 1Eh, 1Fh, 7Bh, 6, 1Eh, 12h, 80h, 83h, 82h, 81h, 87h, 80h, 7Ch
track_A6B3 label byte
    db 0, 3, 0, 1, 5, 0FCh, 0FCh, 7Ah, 2, 0, 0, 8, 1, 7Bh, 6, 0FFh, 0F8h, 0, 2, 4, 5, 4
    db 2, 7Ch
track_A6CB label byte
    db 25h, 26h, 27h, 28h, 7Ah, 2, 7Bh, 3, 29h, 2Ah, 31h, 7Bh, 5, 29h, 2Ah, 28h, 7Bh, 2
    db 0FBh, 4, 2Bh, 2Ch, 7Bh, 2, 2Dh, 2Eh, 2Fh, 2Ch, 2Ch, 2Dh, 2Eh, 2Fh, 2Ch, 0FDh, 7Ch
track_A6EE label byte
    db 0, 0FDh, 0FAh, 0Ah, 7Ah, 2, 7Bh, 3, 0, 0, 0, 7Bh, 5, 5 dup (0), 0FBh, 0FFh, 7Ch
track_A703 label byte
    db 5, 2, 0, 0, 7Ah, 2, 7Bh, 3, 1, 0FFh, 0, 7Bh, 5, 1, 0FFh, 0, 0, 0, 4, 0Fh, 7Ch
track_A718 label byte
    db 0FFh, 0F7h, 4, 0Ch, 0F7h, 4, 0Ch, 0F7h, 4, 0Ch, 0F7h, 4, 0Ch, 0F7h, 4, 0Ch, 0F7h
    db 4, 0Ch, 0F7h, 4, 0Ch, 0F7h, 4, 0Ch, 0F7h, 4, 0Ch, 0F7h, 4, 0Ch, 0F7h, 4, 0Ch, 0F7h
    db 4, 0Ch, 0F7h, 4, 0Ch, 0F7h, 4, 0Ch, 0F7h, 4, 0Ch, 0F7h, 4, 0Ch, 0F7h, 4, 0Ch, 0F7h
    db 4, 0Ch, 0F7h, 4, 0Ch, 0F7h, 4, 0Ch, 0F7h, 4, 0Ch, 0F7h, 4, 0Ch, 0F7h, 4, 0Ch, 0F7h
    db 4, 0Ch, 0F7h, 4, 0Ch, 0F7h, 4, 0Ch, 0F7h, 4, 0Ch, 0F7h, 4, 0Ch, 0F7h, 4, 0Ch, 0F7h
    db 4, 0Ch, 10h, 11h, 12h, 13h, 14h, 15h, 16h, 17h, 18h, 7Eh, 90h, 0A7h
track_A77F label byte
    db 7Bh, 28h, 8, 7Ch
track_A783 label byte
    db 7Bh, 1Fh, 7, 2, 0FFh, 5, 0FDh, 2, 0, 1, 0FBh, 0F5h, 7Ch
    db 1Ah, 1Bh, 1Ch, 19h, 7Fh
track_A795 label byte
    db 0, 0F8h, 18h, 0, 1, 2, 3, 4, 5, 6, 7, 0F8h, 0FFh, 8, 0, 7Bh, 20h, 7, 0Ch, 0Ah, 11h
    db 0Fh, 0Eh, 9, 7Ch
track_A7AE label byte
    db 0, 0Ch, 0, 0FEh, 0FDh, 5, 0, 0, 0, 0F6h, 0FEh, 7Bh, 20h, 0FEh, 0, 0FCh, 0FEh, 0FFh
    db 0FEh, 0, 7Ch
track_A7C3 label byte
    db 11 dup (0), 7Bh, 20h, 0, 0, 0FDh, 0FCh, 0FDh, 0FDh, 0FEh, 7Ch
track_A7D8 label byte
    db 0FFh, 7Bh, 3, 0FBh, 4, 0Ch, 7Bh, 3, 7Dh
track_A7E1 label byte
    db 0, 20h, 25h, 24h, 27h, 7Ch
track_A7E7 label byte
    db 0, 0FCh, 0FEh, 0FFh, 0FBh, 7Ch
track_A7ED label byte
    db 21h, 22h, 0FBh, 12h, 23h, 24h, 23h, 22h, 0FBh, 12h, 23h, 24h, 23h, 24h, 25h, 13h
    db 21h, 29h, 2Ah, 0FBh, 4, 2Bh, 26h, 27h, 0FBh, 4, 28h, 29h, 2Ah, 0FBh, 4, 2Bh, 0FBh
    db 9, 1Ah, 1Bh, 1Ch, 1Dh, 0FBh, 6, 1Eh, 1Fh, 20h, 0FDh, 7Ch
track_A81A label byte
    db 0F9h, 0FDh, 8 dup (0), 3, 7, 0F9h, 0F0h, 0F5h, 0F0h, 0EDh, 0F7h, 0F0h, 0E8h, 0F5h
    db 0F0h, 0E6h, 0EBh, 0F9h, 0F6h, 0F2h, 8, 0, 7Ch
track_A838 label byte
    db 6, 0F6h, 0FEh, 2, 0FEh, 2, 0FEh, 2, 0FEh, 2, 4, 0, 6, 0F6h, 0FDh, 3, 1, 0FAh, 3, 3
    db 0FDh, 3, 0F9h, 7, 3, 10h, 17h, 0FBh, 9, 7Ch
track_A856 label byte
    db 0FBh, 8, 0FFh, 7Bh, 2, 10h, 12h, 7Bh, 3, 11h, 7Bh, 1, 12h, 7Bh, 3, 11h, 7Bh, 1
    db 12h, 7Eh, 94h, 0A8h
track_A86C label byte
    db 0, 0F6h, 0FAh, 0FBh, 2, 12 dup (0), 7Eh, 9Dh, 0A8h
track_A880 label byte
    db 0, 0, 0, 2, 0FCh, 12 dup (0), 7Eh, 0A4h, 0A8h, 0FBh, 11h, 7Bh, 3, 0Eh, 7Bh, 2, 12h
    db 7Fh, 7Bh, 3, 3, 1, 1, 0FFh, 7Fh, 7Bh, 3, 0F9h, 0FFh, 2, 9, 7Fh
track_A8AB label byte
    db 0FBh, 4, 28h, 29h, 7Bh, 4, 2Ah, 2Bh, 2Ch, 2Dh, 2Ah, 2Bh, 2Ch, 2Dh, 2Ah, 2Bh, 2Ch
    db 2Dh, 0FBh, 9, 2Eh, 2Fh, 30h, 31h, 32h, 33h, 7Dh
track_A8C6 label byte
    db 0, 0, 7Bh, 4, 1, 0, 6, 0FFh, 4, 0FFh, 6, 0FFh, 4, 0FFh, 6, 0FFh, 0FEh, 0, 0F8h, 7
    db 0FFh, 0FDh, 7Ch
track_A8DD label byte
    db 0FCh, 0FEh, 7Bh, 4, 0FAh, 0FDh, 10 dup (0FEh), 0FBh, 0F6h, 11h, 4, 0FDh, 2, 7Ch
track_A8F4 label byte
    db 0FBh, 12h, 0FFh, 0Fh, 10h, 11h, 0FBh, 12h, 12h, 13h, 14h, 15h, 0FBh, 12h, 16h, 17h
    db 18h, 7Dh
track_A906 label byte
    db 0, 0FFh, 0FEh, 0FEh, 1, 0FFh, 0FFh, 5, 0FEh, 0FEh, 1, 7Ch
track_A912 label byte
    db 0, 8, 45h, 46h, 47h, 48h, 49h, 0FEh, 24h, 7Bh, 12h, 0FFh, 25h, 24h, 25h, 24h, 25h
    db 24h, 70h, 0FBh, 0Fh, 0F8h, 0FEh, 34h, 35h, 36h, 37h, 38h, 0F8h, 14h, 67h, 66h, 68h
    db 67h, 66h, 68h, 67h, 66h, 68h, 67h, 66h, 68h, 67h, 69h, 6Ah, 0CAh, 80h, 0FDh, 7Ch
track_A943 label byte
    db 0, 1, 5, 5, 0Ah, 6, 7, 7Bh, 14h, 20h, 0FEh, 2, 0FEh, 2, 0FEh, 2, 4, 0, 0FAh, 0FFh
    db 0FCh, 3, 3, 12 dup (0FFh), 0FCh, 1, 0FAh, 3, 7Ch
track_A96B label byte
    db 0, 0, 0, 0, 1, 0, 0FEh, 7Bh, 14h, 0DAh, 0FFh, 5 dup (0), 4, 21h, 0F9h, 1, 1, 4, 5
    db 0, 4, 2, 0, 4, 2, 0, 4, 2, 0, 4, 2, 0FFh, 0FDh, 0F6h, 0, 7Ch
track_A993 label byte
    db 0, 37h, 45h, 3Ah, 3Ah, 45h, 4Bh, 37h, 0, 7Bh, 1Eh, 22h, 23h, 45h, 6Bh, 6Ch, 6Dh
    db 6Dh, 6Eh, 7Bh, 5, 0FEh, 7Bh, 0Bh, 71h, 0FFh, 71h, 71h, 72h, 73h, 74h, 75h, 0FDh
    db 7Ch
track_A9B5 label byte
    db 0, 7, 1, 0FFh, 0, 1, 0FFh, 0, 0FAh, 7Bh, 1Eh, 5, 1, 1, 8, 6, 7, 5, 0Ah, 7Bh, 5
    db 80h, 80h, 75h, 7Bh, 0Ch, 0, 2, 1, 1, 4, 1, 1, 7Ch
track_A9D7 label byte
    db 0, 0, 0FFh, 6 dup (0), 7Bh, 1Eh, 0, 0, 0, 3, 0F8h, 0F6h, 0FCh, 0FFh, 7Bh, 5, 0F2h
    db 7Bh, 0Ch, 0, 0FFh, 0FFh, 2, 4, 0FFh, 0FEh, 7Ch
track_A9F7 label byte
    db 0FBh, 0Fh, 0FFh, 7, 8, 9, 0FBh, 11h, 0F7h, 5, 0, 0F7h, 5, 0, 0F7h, 5, 0, 0F7h, 5
    db 0, 0F7h, 5, 0, 0F7h, 5, 0, 0F7h, 5, 0, 0F7h, 5, 0, 0F7h, 5, 0, 0F7h, 5, 0, 0, 7Bh
    db 0Ch, 19h, 1Ah, 1Bh, 1Ch, 1Dh, 1Eh, 0FBh, 0Fh, 7Dh
track_AA29 label byte
    db 0, 0F1h, 0F2h, 0EDh, 11 dup (0), 7Bh, 0Ch, 0E7h, 29h, 0Bh, 18h, 1Dh, 1Bh, 7Ch
track_AA41 label byte
    db 0, 0ECh, 0E8h, 0F4h, 11 dup (0), 7Bh, 0Ch, 10h, 1, 0EFh, 22h, 6, 0Ah, 7Ch
track_AA59 label byte
    db 0FBh, 0Fh, 0FFh, 0Bh, 0Ch, 0Dh, 7Bh, 18h, 1Fh, 20h, 21h, 22h, 7Bh, 8, 23h, 24h
    db 25h, 26h, 7Dh
track_AA6C label byte
    db 0, 0F1h, 0FCh, 0, 7Bh, 18h, 2Dh, 1Eh, 2Ch, 28h, 1Ah, 17h, 14h, 15h, 10h, 10h, 10h
    db 10h, 0Bh, 0Fh, 4, 2, 7Ch
track_AA83 label byte
    db 0, 0F2h, 0F9h, 0, 7Bh, 18h, 0F6h, 2, 0, 0, 0FCh, 0FDh, 0FEh, 0FEh, 7Bh, 4, 0FCh
    db 0Ch, 1, 3, 7Ch
track_AA98 label byte
    db 0FBh, 8, 2, 7Ch
track_AA9C label byte
    db 46 dup (0FFh), 7Ch
track_AACB label byte
    db 46 dup (1), 7Dh
track_AAFA label byte
    db 12h, 20h, 21h, 0FBh, 13h, 20h, 12h, 0FDh, 7Ch
track_AB03 label byte
    db 12h, 20h, 21h, 0FBh, 14h, 20h, 12h, 0FDh, 7Ch
track_AB0C label byte
    db 12h, 20h, 21h, 0FBh, 15h, 20h, 12h, 0FDh, 7Ch
track_AB15 label byte
    db 12h, 20h, 21h, 0FBh, 16h, 20h, 12h, 0FDh, 7Ch
track_AB1E label byte
    db 0, 0F8h, 17h, 18h, 1Bh, 18h, 1Bh, 18h, 1Bh, 18h, 19h, 1Ah, 1Bh, 1Ch, 0F8h, 0FFh, 0
    db 0FBh, 2, 0FDh, 7Ch
track_AB33 label byte
    db 0, 9, 10 dup (0), 0F7h, 7Ch
track_AB41 label byte
    db 7, 0FFh, 8, 0FBh, 4, 9, 0Ah, 0FBh, 7, 0Bh, 0Ch, 0, 7Ch
track_AB4E label byte
    db 0, 0F7h, 3, 0FFh, 3, 0, 2, 2, 7Ch
track_AB57 label byte
    db 0, 0F1h, 0FCh, 3, 1, 9, 8, 0FEh, 7Ch
track_AB60 label byte
    db 0FBh, 8, 7Ch
track_AB63 label byte
    db 59 dup (0FFh), 7Ch
track_AB9F label byte
    db 12h, 0F8h, 18h, 26h, 7Bh, 4, 0F8h, 0FFh, 12h, 0FDh, 7Ch
track_ABAA label byte
    db 0, 9, 7Bh, 4, 0F7h, 7Ch
track_ABB0 label byte
    db 0, 0FFh, 7Bh, 4, 1, 7Ch
track_ABB6 label byte
    db 0FBh, 0Fh, 0Ah, 0FBh, 0Fh, 0Bh, 0FBh, 0Fh, 0Ch, 7Ch
track_ABC0 label byte
    db 8, 8, 8, 7Ch
track_ABC4 label byte
    db 12h, 7Bh, 6, 0FBh, 2, 7Ch
track_ABCA label byte
    db 0FFh, 1Dh, 1Ch, 1Dh, 1Ch, 1Dh, 1Ch, 1Dh, 1Ch, 0FEh, 0FDh, 7Ch
track_ABD6 label byte
    db 12h, 27h, 0FBh, 17h, 28h, 7Bh, 13h, 27h, 12h, 0FDh, 7Ch
track_ABE1 label byte
    db 0, 8, 0, 7Bh, 13h, 0, 0F8h, 7Ch
track_ABE9 label byte
    db 0FBh, 10h, 10h, 11h, 0FBh, 10h, 12h, 13h, 0FBh, 18h, 14h, 15h, 16h, 17h, 18h, 19h
    db 1Ah, 1Bh, 7Dh
track_ABFC label byte
    db 12h, 0F8h, 18h, 29h, 2Ah, 2Bh, 0FBh, 4, 2Ch, 2Dh, 2Eh, 2Eh, 0FDh, 7Ch
track_AC0A label byte
    db 0, 3, 0FDh, 0FDh, 0, 3, 0, 0, 7Ch
track_AC13 label byte
    db 0, 0, 3, 6, 0, 0, 2, 0FBh, 7Ch
track_AC1C label byte
    db 0, 0F8h, 18h, 24h, 25h, 0FBh, 7, 24h, 25h, 0F8h, 0FFh, 0, 0FDh, 7Ch
track_AC2A label byte
    db 0, 0Ah, 0, 0, 0, 0F6h, 7Ch
track_AC31 label byte
    db 0, 2, 0, 0, 0, 0FEh, 7Ch
track_AC38 label byte
    db 0FFh, 7Bh, 3, 7Dh
track_AC3C label byte
    db 0, 0FAh, 6, 0FAh, 7Ch
track_AC41 label byte
    db 0FBh, 7, 22h, 7Bh, 9, 0FBh, 7, 7Ch
track_AC49 label byte
    db 0FBh, 7, 7Bh, 9, 0FBh, 7, 7Ch
track_AC50 label byte
    db 0FFh, 1, 2, 5, 10h, 17h, 10h, 0FEh, 2, 7Ch
track_AC5A label byte
    db 0, 0F8h, 18h, 24h, 24h, 23h, 23h, 24h, 24h, 23h, 23h, 24h, 24h, 23h, 23h, 0F8h
    db 0FFh, 7Ah, 2, 0, 0F8h, 18h, 1Ah, 1Bh, 27h, 28h, 0FDh, 7Ch
track_AC76 label byte
    db 0, 0Ah, 11 dup (0), 7Ah, 2, 0F6h, 8, 0FFh, 4, 0, 7Ch
track_AC8B label byte
    db 0, 1, 11 dup (0), 7Ah, 2, 0FFh, 3, 13h, 5, 1, 7Ch
track_ACA0 label byte
    db 0FCh, 0FCh, 7Ch
track_ACA3 label byte
    db 0FFh, 0FBh, 14h, 15h, 14h, 0FBh, 14h, 15h, 14h, 0FBh, 14h, 15h, 7Ch
track_ACB0 label byte
    db 0, 0F0h, 10h, 0F0h, 10h, 0F0h, 7Ch
track_ACB7 label byte
    db 0FFh, 0Fh, 0Fh, 10h, 10h, 11h, 7Ch
track_ACBE label byte
    db 0FBh, 7, 0FFh, 7Ch
track_ACC2 label byte
    db 0, 0F8h, 9, 80h, 81h, 82h, 83h, 83h, 82h, 0FBh, 4, 84h, 85h, 86h, 0F8h, 0FFh, 1, 2
    db 3, 0, 0FDh, 7Ch
track_ACD8 label byte
    db 0, 0Ah, 0Ch, 1Bh, 4, 4, 4, 11h, 16h, 1, 0FDh, 5, 4, 2, 7Ch
track_ACE7 label byte
    db 0, 9, 0F1h, 0ECh, 0, 0, 0, 9, 1Fh, 0F8h, 0F8h, 0, 0, 0, 7Ch
track_ACF6 label byte
    db 1Eh, 1Fh, 20h, 21h, 22h, 23h, 23h, 23h, 23h, 0FEh, 0, 0FFh, 0, 0, 0, 0FBh, 9, 1, 2
    db 0F8h, 0FFh, 9, 0FDh, 7Ch
track_AD0E label byte
    db 11 dup (0), 2, 0, 0, 0, 0FEh, 0FEh, 0F9h, 7Ch
track_AD21 label byte
    db 0F9h, 10 dup (0), 0Fh, 0Bh, 11h, 11h, 1Bh, 0F8h, 0F8h, 7Ch
track_AD34 label byte
    db 3Ah, 38h, 37h, 7Bh, 7, 7Dh
track_AD3A label byte
    db 0, 3, 18h, 9, 8, 0Bh, 0Eh, 0Eh, 10h, 1Bh, 7Ch
track_AD45 label byte
    db 0, 0E9h, 7, 0FAh, 1, 2, 0FDh, 0FCh, 0F3h, 0E7h, 7Ch
track_AD50 label byte
    db 12h, 0FDh, 7Ch
track_AD53 label byte
    db 0FBh, 3, 12h, 20h, 21h, 20h, 12h, 15h, 14h, 13h, 1Ah, 12h, 0FDh, 7Ch
track_AD61 label byte
    db 0, 9, 0, 0, 0F7h, 0FCh, 0FFh, 0FEh, 0FFh, 0FFh, 7Ch
track_AD6C label byte
    db 5 dup (0), 2, 2, 2, 3, 0FFh, 7Ch
track_AD77 label byte
    db 0FBh, 7, 1Ah, 1Bh, 1Ch, 1Ah, 1Bh, 1Ch, 1Ah, 1Bh, 1Ch, 1Ah, 1Bh, 1Ch, 1Ah, 1Bh, 1Ch
    db 1Ah, 1Bh, 1Ch, 1Ah, 1Bh, 1Ch, 1Ah, 1Bh, 1Ch, 1Ah, 1Bh, 1Ch, 1Ah, 1Bh, 1Ch, 1Ah
    db 1Bh, 1Ch, 1Ah, 1Bh, 1Ch, 7Dh
track_AD9E label byte
    db 8, 0FFh, 7Bh, 1, 0FEh, 0Ch, 0FFh, 7Bh, 4, 7Dh
track_ADA8 label byte
    db 4, 7Bh, 1, 5, 6, 4, 7Bh, 4, 5, 6, 7Bh, 1, 0FBh, 10h, 7, 7Dh
track_ADB8 label byte
    db 7Bh, 0Ch, 11h, 7Ch
track_ADBC label byte
    db 7Bh, 0Ch, 0B1h, 7Ch
track_ADC0 label byte
    db 0FFh, 11h, 12h, 7Dh
track_ADC4 label byte
    db 0FFh, 6, 7Ch
track_ADC7 label byte
    db 0FEh, 6, 7Ch
track_ADCA label byte
    db 0FFh, 0Fh, 7Dh, 0
state_ADCE label byte
    db 1
state_ADCF label byte
    db 1, 1, 1, 1
track_ADD3 label byte
    db 0FBh, 10h, 7Eh, 0D8h, 0ADh, 22h, 23h, 24h, 0FBh, 4, 21h, 7Fh
lookup_ADDF label byte
    db 1, 1, 22h, 0, 0, 0, 0, 0FAh, 0ADh, 1, 1, 22h, 0, 0, 0, 0, 0Ch, 0AEh, 1, 1, 22h, 0
    db 0, 0, 0, 1Eh, 0AEh, 0, 0, 0, 0, 2, 4, 30h, 0AEh, 1, 1, 35h, 0AEh, 4, 1, 42h, 0AEh
    db 4, 1, 0, 0, 0, 0, 2, 4, 44h, 0AEh, 1, 1, 48h, 0AEh, 3, 1, 55h, 0AEh, 3, 1, 0, 0, 0
    db 0, 2, 4, 57h, 0AEh, 1, 1, 5Ah, 0AEh, 2, 1, 67h, 0AEh, 2, 1, 22h, 23h, 24h, 25h
    db 7Ch, 5 dup (1), 0, 5 dup (0FFh), 0, 7Fh, 0FBh, 7Fh, 22h, 23h, 24h, 7Ch
    db 1, 1, 0, 1, 1, 0, 0FFh, 0FFh, 0, 0FFh, 0FFh, 0, 7Fh, 0FCh, 7Fh, 22h, 23h, 7Ch
    db 1, 0, 1, 0, 1, 0, 0FFh, 0, 0FFh, 0, 0FFh, 0, 7Fh, 0FDh, 7Fh
track_AE69 label byte
    db 8, 9, 0Ah, 9, 7Fh
track_AE6E label byte
    db 0FFh, 0FEh, 0FDh, 0FDh, 0FDh, 0FEh, 0FEh, 0FEh, 0FFh, 0, 7Fh
track_AE79 label byte
    db 7, 6, 6, 5, 5, 5, 4, 4, 4, 4, 5 dup (3), 6 dup (2), 7 dup (1), 8 dup (0), 0FFh
    db 0FFh, 0FFh, 0FFh, 0FEh, 0FEh, 0FEh, 0FEh, 0FDh, 0FDh, 0FDh, 0FCh, 0FCh, 0FBh, 0FAh
    db 0F9h, 0F8h, 0F7h, 7Dh
track_AEB0 label byte
    db 0FFh, 7Ch
track_AEB2 label byte
    db 0FFh, 0FEh, 0FDh, 0FDh, 0FDh, 0FEh, 0FEh, 0FEh, 0FFh, 0, 0FFh, 0FEh, 0FDh, 0FDh
    db 0FDh, 0FEh, 0FEh, 0FEh, 0FFh, 0, 0FFh, 0FEh, 5 dup (0FDh), 0FEh, 0FFh, 0
    db 18 dup (0FFh), 0, 5 dup (0FFh), 0, 0FFh, 0, 0FFh, 7Ch
track_AEED label byte
    db 7, 6, 6, 5, 5, 5, 4, 4, 4, 4, 5 dup (3), 6 dup (2), 7 dup (1), 8 dup (0), 2, 3, 3
    db 4, 4, 4, 14 dup (5), 4, 4, 3, 2, 2, 1, 1, 7Ch
track_AF2D label byte
    db 3Ah, 3Bh, 3Ch, 3Dh, 7Fh
track_AF32 label byte
    db 0FBh, 5, 0, 0, 7Fh
lookup_AF37 label byte
    db 1, 3, 30h, 0, 0, 0, 0, 52h, 0AFh, 1, 3, 30h, 0, 0, 0, 0, 64h, 0AFh, 1, 3, 30h, 0
    db 0, 0, 0, 76h, 0AFh, 0C8h, 0, 0, 0, 11h, 4, 88h, 0AFh, 1, 1, 0, 0, 1, 1, 9Ch, 0B0h
    db 1, 1, 0C8h, 0, 0, 0, 11h, 4, 0A8h, 0AFh, 1, 1, 0, 0, 1, 1, 9Ch, 0B0h, 1, 1, 0C8h
    db 0, 0, 0, 11h, 4, 0C8h, 0AFh, 1, 1, 0, 0, 1, 1, 9Ch, 0B0h, 1, 1, 0F7h, 3, 36h, 0FFh
    db 0F7h, 3, 36h, 0F7h, 3, 36h, 0F7h, 3, 36h, 0F7h, 3, 36h, 0F7h, 3, 36h, 0F7h, 3, 36h
    db 0F7h, 3, 36h, 0F7h, 3, 36h, 0F7h, 3, 36h, 7Dh, 0F7h, 3, 33h, 0FFh, 0F7h, 3, 33h
    db 0F7h, 3, 33h, 0F7h, 3, 33h, 0F7h, 3, 33h, 0F7h, 3, 33h, 0F7h, 3, 33h, 0F7h, 3, 33h
    db 0F7h, 3, 33h, 0F7h, 3, 33h, 7Dh, 0F7h, 3, 30h, 0FFh, 0F7h, 3, 30h, 0F7h, 3, 30h
    db 0F7h, 3, 30h, 0F7h, 3, 30h, 0F7h, 3, 30h, 0F7h, 3, 30h, 0F7h, 3, 30h, 0F7h, 3, 30h
    db 0F7h, 3, 30h, 7Dh
lookup_AFE8 label byte
    db 0FEh, 7Fh, 2, 7Fh
track_AFEC label byte
    db 9, 4Eh, 4Eh, 9, 0FDh, 7Ch
track_AFF2 label byte
    db 0, 2, 0, 0FEh, 7Ch
track_AFF7 label byte
    db 24h, 25h, 24h, 25h, 24h, 25h, 24h, 25h, 24h, 0FBh, 0, 26h, 26h, 0FEh, 7Ah, 1, 27h
    db 7Bh, 8, 0FFh, 7Eh, 0Eh, 0B0h, 28h, 29h, 2Ah, 2Bh, 2Ch, 27h, 7Fh
track_B015 label byte
    db 0, 0FEh, 2, 0FEh, 2, 0FEh, 2, 0FEh, 2, 5, 0, 7Ch
track_B021 label byte
    db 0Ah, 8 dup (0), 0Dh, 35h, 7Ch
track_B02D label byte
    db 9, 7Bh, 4, 0FDh, 7Ch
track_B032 label byte
    db 2, 5, 8, 7Ch
lookup_B036 label byte
    db 28h, 0, 19h, 0, 2Ah, 0, 18h, 0, 2Bh, 0, 34h, 0, 2Ah, 0, 2Bh, 0, 2Bh, 0, 22h, 0
    db 2Ah, 0, 19h, 0
track_B04E label byte
    db 0FFh, 5, 6, 0FEh, 4, 7Ch
track_B054 label byte
    db 0, 0FFh, 3, 7Ch
track_B058 label byte
    db 0, 1, 1, 7Ch
track_B05C label byte
    db 16h, 0FFh, 7Eh, 61h, 0B0h, 17h, 18h, 19h, 0FBh, 11h, 1Ah, 1Bh, 16h, 7Fh
track_B06A label byte
    db 0F8h, 0F8h, 0F8h, 0F6h, 0FAh, 0F8h, 7Fh
track_B071 label byte
    db 1, 0E5h, 0Ah, 9, 8, 0FFh, 7Fh, 0F7h, 3, 30h, 0FFh, 0F7h, 3, 30h, 0FBh, 6, 0FAh
    db 0F7h, 3, 30h, 0F9h, 0F7h, 3, 30h, 0F7h, 3, 30h, 0F7h, 3, 30h, 0F7h, 3, 30h, 0F7h
    db 3, 30h, 0F7h, 3, 30h, 0F7h, 3, 30h, 7Dh, 0, 0, 25h, 35h, 0FDh, 0FFh, 3, 5, 15h
    db 21h, 2Bh, 7Ch
track_B0A8 label byte
    db 7Bh, 6, 0F7h, 3, 30h, 0F7h, 3, 30h, 0F7h, 3, 30h, 0FBh, 6, 0FAh, 0F7h, 3, 30h
    db 0F9h, 0F7h, 3, 30h, 0F7h, 3, 30h, 0F7h, 3, 30h, 0F7h, 3, 30h, 0F7h, 3, 30h, 0F7h
    db 3, 30h, 0F7h, 3, 30h, 7Dh
track_B0D0 label byte
    db 1, 0FFh, 1, 0FFh, 1, 0FFh, 7Ch
track_B0D7 label byte
    db 7Bh, 6, 0Ah, 1Ah, 27h, 33h, 0FDh, 0FFh, 3, 5, 15h, 21h, 2Bh, 7Ch
track_B0E5 label byte
    db 0FBh, 8, 7Ch
track_B0E8 label byte
    db 2, 0FEh, 0FEh, 2, 7Ch
track_B0ED label byte
    db 0FBh, 12h, 0Bh, 0Ch, 0Dh, 0Eh, 0Eh, 0Eh, 7Dh
track_B0F6 label byte
    db 6, 8, 5, 5, 6, 5, 7Ch
track_B0FD label byte
    db 0, 6, 0FEh, 14h, 21h, 2Bh, 7Ch
track_B104 label byte
    db 0FFh, 7Bh, 3, 0FBh, 7, 7Bh, 6, 0FEh, 7Bh, 5, 7Ch
track_B10F label byte
    db 0, 15h, 1Eh, 21h, 0FDh, 1, 0Ch, 1Bh, 21h, 2Ah, 9Ch, 0A0h, 7Ch
track_B11C label byte
    db 0FFh, 7Bh, 0Ah, 7Dh
track_B120 label byte
    db 0, 15h, 1Eh, 21h, 7Ch
lookup_B125 label byte
    db 81h, 1, 1Dh, 0F0h, 0FFh, 0, 0, 37h, 0B1h, 81h, 1, 9Dh, 40h, 1, 0, 0, 49h, 0B1h
    db 0C8h, 0, 0, 0, 0FFh, 0FFh, 5Bh, 0B1h, 1, 1, 63h, 0B1h, 1, 1, 7Bh, 0B1h, 1, 1, 0C8h
    db 0, 0, 0, 0FFh, 0FFh, 6Bh, 0B1h, 1, 1, 73h, 0B1h, 1, 1, 7Bh, 0B1h, 1, 1, 0FBh, 0Fh
    db 1Eh, 1Fh, 20h, 21h, 1Dh, 7Fh, 6, 7Fh, 7, 7Fh, 8, 7Fh, 9, 7Fh, 0FBh, 10h, 9Eh, 9Fh
    db 0A0h, 0A1h, 9Dh, 7Fh, 0FAh, 7Fh, 0F9h, 7Fh, 0F8h, 7Fh, 0F7h, 7Fh, 0, 0FFh, 0FFh, 1
    db 1, 7Fh
track_B181 label byte
    db 0FFh, 25h, 26h, 0FBh, 6, 27h, 7Bh, 3, 28h, 29h, 2Ah, 7Ch
track_B18D label byte
    db 0, 0F0h, 0Eh, 0FBh, 7Bh, 3, 1, 0EEh, 3, 7Ch
track_B197 label byte
    db 0, 5Fh, 0DAh, 0Dh, 7Ch
track_B19C label byte
    db 5, 6, 7, 8, 0FBh, 6, 8, 8, 4, 7Bh, 4, 7Ch
track_B1A8 label byte
    db 0FAh, 3, 3, 0FCh, 0, 0, 4, 7Bh, 4, 7Ch
track_B1B2 label byte
    db 0F2h, 0F6h, 0F4h, 4, 1, 2, 1Dh, 7Bh, 4, 7Ch
track_B1BC label byte
    db 1Fh, 0FFh, 0FBh, 12h, 7Bh, 6, 20h, 21h, 22h, 23h, 24h, 25h, 26h, 27h, 28h, 29h
    db 2Ah, 2Bh, 2Ch, 2Dh, 2Eh, 2Fh, 30h, 30h, 30h, 30h, 31h, 32h, 1Fh, 7Ch
track_B1DA label byte
    db 0, 0, 0FEh, 0FCh, 0FCh, 0FCh, 0FBh, 0FBh, 0FCh, 0FCh, 0FEh, 0, 4, 2, 2, 0FDh, 0FBh
    db 0F8h, 0FBh, 0FDh, 0FDh, 0FFh, 0FFh, 0FCh, 0FCh, 0FDh, 0FBh, 0FCh, 0FCh, 0FCh, 0FCh
    db 0F8h, 0F8h, 0F9h, 0FCh, 0FBh, 0FBh, 0FBh, 7Ch
track_B201 label byte
    db 9 dup (0), 0FAh, 0, 1, 0FFh, 0FEh, 0, 0, 0FDh, 0, 0, 1, 0FCh, 0FCh, 0FCh, 0FDh, 0
    db 0, 3, 4, 4, 4, 2, 3, 3, 3, 2, 2, 1, 7Ch
track_B227 label byte
    db 9Fh, 0FFh, 0FBh, 12h, 7Bh, 6, 0A0h, 0A1h, 0A2h, 0A3h, 0A4h, 0A5h, 0A6h, 0A7h, 0A8h
    db 0A9h, 0AAh, 0ABh, 0ACh, 0ADh, 0AEh, 0AFh, 0B0h, 0B0h, 0B0h, 0B0h, 0B1h, 0B2h, 9Fh
    db 7Ch
track_B245 label byte
    db 0, 0, 2, 4, 4, 4, 5, 5, 4, 4, 2, 0, 0FCh, 0FEh, 0FEh, 3, 5, 8, 5, 3, 3, 1, 1, 4, 4
    db 3, 5, 4, 4, 4, 4, 8, 8, 7, 4, 5, 5, 5, 7Ch
lookup_B26C label byte
    db 81h, 1, 33h, 0, 0, 0, 0, 87h, 0B2h, 81h, 1, 33h, 0, 0, 0, 0, 99h, 0B2h, 81h, 1
    db 33h, 0, 0, 0, 0, 0ABh, 0B2h, 70h, 0FEh, 0, 0, 0FFh, 0FFh, 2Eh, 1Ah, 6, 1, 0, 0, 1
    db 1, 0BDh, 0B2h, 1, 1, 38h, 0FFh, 0, 0, 0FFh, 0FFh, 2Eh, 1Ah, 6, 1, 0, 0, 1, 1, 0C3h
    db 0B2h, 1, 1, 0, 0, 0, 0, 12h, 4, 0C9h, 0B2h, 6, 1, 0, 0, 1, 1, 0D3h, 0B2h, 1, 1
    db 5 dup (0Ah), 7Ch, 5 dup (12h), 7Ch, 3Ch, 0FBh, 12h, 3Dh, 3Eh, 3Fh, 40h, 41h, 42h
    db 7Dh, 5 dup (1Eh), 14h, 0FEh, 0, 3, 3, 2, 7, 7Ch
lookup_B2E0 label byte
    db 1, 7Fh, 2, 7Fh
track_B2E4 label byte
    db 0FBh, 16h, 0F8h, 6, 7Ah, 1, 0, 1, 2, 0, 1, 2, 0, 1, 2, 0, 1, 2, 3, 0F8h, 0FFh, 9
    db 0FDh, 7Ch
track_B2FC label byte
    db 16h, 17h, 18h, 19h, 1Ah, 13h, 14h, 15h, 16h, 17h, 18h, 19h, 1Ah, 13h, 14h, 15h
    db 12h, 0FDh, 7Ch
track_B30F label byte
    db 16 dup (0FEh), 0, 7Ch
track_B321 label byte
    db 0FBh, 4, 1Dh, 9, 0FDh, 7Ch
track_B327 label byte
    db 0, 0F6h, 7Ch
track_B32A label byte
    db 0FBh, 11h, 1Eh, 1Fh, 20h, 21h, 22h, 23h, 24h, 0FBh, 4, 25h, 0FDh, 7Ch
track_B338 label byte
    db 0, 0, 0FAh, 7Ch
track_B33C label byte
    db 2, 0F9h, 0, 1, 1, 4, 12h, 7Ch
track_B344 label byte
    db 28h, 29h, 2Ah, 29h, 2Ah, 2Bh, 2Ch, 2Dh, 0FBh, 5, 32h, 33h, 34h, 7Ch
track_B352 label byte
    db 5 dup (0), 0F9h, 5, 0, 1, 0F5h, 2, 7Ch
track_B35E label byte
    db 0FBh, 0FDh, 0FFh, 0FFh, 0FFh, 7, 2, 0FEh, 0Fh, 0Ah, 0FFh, 7Ch
track_B36A label byte
    db 14h, 15h, 15h, 16h, 0FBh, 13h, 17h, 18h, 0FBh, 13h, 19h, 13h, 7Ch
track_B377 label byte
    db 0, 0F6h, 0, 0, 0, 4, 6, 0, 0, 7Ch
track_B381 label byte
    db 0, 0FDh, 0, 0, 0, 3, 0, 0, 0, 7Ch
track_B38B label byte
    db 0FBh, 10h, 0FFh, 0Fh, 7Dh
track_B390 label byte
    db 0, 6, 7Ch
track_B393 label byte
    db 0, 0Ah, 7Ch, 1, 3, 2Ah, 0, 0, 0, 0, 9Fh, 0B3h
track_B39F label byte
    db 0, 0, 0, 0, 0FFh, 0FFh, 0B1h, 0B3h, 1, 2, 0B8h, 0B3h, 1, 2, 0BDh, 0B3h, 1, 2, 0FBh
    db 6, 0FFh, 2Bh, 2Ch, 2Dh, 7Dh, 0, 0F8h, 3, 5, 7Ch
    db 0, 0F8h, 3, 5, 7Ch
track_B3C2 label byte
    db 0FDh, 0, 0Dh, 0, 0FDh, 0, 19h, 0, 5, 1, 13h, 0, 7, 1, 19h, 0, 7, 1, 0Dh, 0, 0FFh
    db 0, 13h, 0
track_B3DA label byte
    db 0FBh, 9, 0F8h, 18h, 2Fh, 7Ch
track_B3E0 label byte
    db 0F8h, 0FFh, 0, 0FDh, 7Ch
track_B3E5 label byte
    db 7, 7Ch
track_B3E7 label byte
    db 6, 5, 7Ch
track_B3EA label byte
    db 7, 7Ch
track_B3EC label byte
    db 0FFh, 0Ch, 0Dh, 0Eh, 0Fh, 7Ah, 1, 10h, 11h, 12h, 13h, 14h, 0FEh, 0Bh, 7Ch
track_B3FB label byte
    db 0, 0FCh, 0F7h, 0F9h, 0FAh, 7Ah, 1, 0Fh, 0FEh, 0, 0, 17h, 0F5h, 1, 7Ch
track_B40A label byte
    db 0, 0, 3, 2Ah, 23h, 7Ah, 1, 1Dh, 0FEh, 0, 0, 2, 9, 8Ah, 7Ch
track_B419 label byte
    db 0FFh, 9, 0Ah, 0FEh, 8, 7Ch
track_B41F label byte
    db 0, 0F7h, 6, 3, 7Ch
track_B424 label byte
    db 0, 12h, 0Fh, 0DFh, 7Ch
track_B429 label byte
    db 0FBh, 11h, 0FFh, 16h, 17h, 18h, 19h, 1Ah, 1Bh, 1Ch, 1Dh, 1Fh, 20h, 21h, 22h, 23h
    db 20h, 21h, 22h, 23h, 20h, 21h, 22h, 23h, 20h, 0FEh, 15h, 7Ch
track_B445 label byte
    db 5 dup (0), 0FCh, 0F0h, 0F2h, 0F1h, 0EFh, 0F6h, 12 dup (0ECh), 80h, 80h, 74h, 7Ch
track_B460 label byte
    db 0, 0FEh, 2, 0FDh, 6, 0, 0, 3, 3, 0Bh, 4, 12 dup (0), 0E8h, 7Ch
track_B479 label byte
    db 12h, 4, 9, 0F8h, 16h, 1Dh, 7Bh, 5, 0FBh, 12h, 89h, 8Ah, 0FEh, 7Ch
track_B487 label byte
    db 0, 0FDh, 0F8h, 8, 7Bh, 5, 0F8h, 0F8h, 7Ch
track_B490 label byte
    db 0, 0, 0, 4, 7Bh, 5, 0CEh, 0C1h, 7Ch
track_B499 label byte
    db 0FFh, 28h, 29h, 2Ah, 2Bh, 2Ch, 2Dh, 2Eh, 2Ah, 2Fh, 30h, 31h, 30h, 32h, 2Eh, 33h
    db 0FDh, 7Ch
track_B4AB label byte
    db 0, 1, 0, 0, 0, 0F5h, 0F6h, 0Dh, 8, 0FFh, 0, 3, 0FDh, 0FEh, 0FBh, 7, 7Ch
track_B4BC label byte
    db 0, 0BBh, 0D7h, 4Dh, 0Bh, 0F2h, 0EEh, 6, 0Fh, 9, 0F2h, 0F3h, 0Dh, 7, 0EFh, 0Dh, 7Ch
track_B4CD label byte
    db 0FFh, 7Bh, 6, 38h, 39h, 3Ah, 7Ch
track_B4D4 label byte
    db 0, 0EDh, 0E9h, 0E3h, 0EEh, 0F0h, 0F8h, 0EBh, 0FAh, 5, 7Eh, 0Ch, 0B5h
track_B4E1 label byte
    db 0, 0Bh, 0Ch, 0Dh, 0Ah, 7, 7, 0FCh, 11h, 1Ch, 7Eh, 16h, 0B5h
track_B4EE label byte
    db 12h, 7Bh, 8, 0FBh, 9, 0F8h, 17h, 1Dh, 7Bh, 5, 0FCh, 7Ch
track_B4FA label byte
    db 0, 7Bh, 8, 7Ah, 1, 7, 7Eh, 0Ch, 0B5h
track_B503 label byte
    db 0, 7Bh, 8, 7Ah, 1, 0F4h, 7Eh, 16h, 0B5h, 0FCh, 0FEh, 0FDh, 0FBh, 4, 5, 2, 2, 2
    db 7Ch, 0FEh, 0FEh, 0FDh, 0F8h, 0EBh, 0F9h, 0FCh, 0FDh, 0FEh, 7Ch
track_B520 label byte
    db 9, 8, 7Ch
track_B523 label byte
    db 9, 0Ah, 7Ch
track_B526 label byte
    db 5, 6, 7Bh, 1, 0FBh, 15h, 5, 4, 7Bh, 2, 7Fh
track_B531 label byte
    db 4, 7Fh
track_B533 label byte
    db 0FEh, 7Ch
track_B535 label byte
    db 0Bh, 0FFh, 8, 7Ch, 1, 1
state_B53B label byte
    db 25h
state_B53C label byte
    dw 0
state_B53E label byte
    db 0, 0, 42h, 0B5h, 0C8h, 0, 0, 0, 0FFh, 0FFh, 54h, 0B5h, 1, 1, 0, 0, 1, 1, 0, 0, 1
    db 1, 0F7h, 4, 25h, 0F7h, 4, 25h, 7Dh, 0
