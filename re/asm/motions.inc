; DS:5451h   Motion descriptors addressed by the object records and their inline tracks

; The six-byte prefix is followed by three pairs of track pointer and timing bytes.
; The descriptors can share streams. Numbers without a known label retain their stored value.

motion_5451 label byte
    dw 0, 0, 5
    dw 0, 101h, 0, 101h, 0, 101h
motion_5463 label byte
    dw 0, 1Eh, 9
    dw 0, 101h, 0, 101h, 0, 101h
motion_5475 label byte
    dw 0, 0, 1Ah
    dw 0, 101h, 0, 101h, 0, 101h
motion_5487 label byte
    dw 0, 0, 0Ah
    dw 0, 101h, 0, 101h, 0, 101h
motion_5499 label byte
    dw 0, 0, 0Bh
    dw 0, 101h, 0, 101h, 0, 101h
motion_54AB label byte
    dw 0, 0, 0Ch
    dw 0, 101h, 0, 101h, 0, 101h
motion_54BD label byte
    dw 0, 14h, 0Dh
    dw 0, 101h, 0, 101h, 0, 101h
motion_54CF label byte
    dw 0, 0, 0Eh
    dw 0, 101h, 0, 101h, 0, 101h
motion_54E1 label byte
    dw 0, 0, 0FFFFh
    dw 0, 101h, 0, 101h, 0, 101h
motion_54F3 label byte
    dw 6, 0, 0FFFFh
    dw 0, 101h, 0, 101h, 0, 101h
    db 0Ch, 0, 0, 0, 0FFh, 0FFh, 0, 0, 1, 1, 0, 0, 1, 1, 0, 0, 1, 1
motion_5517 label byte
    dw 14h, 0, 0FFFFh
    dw 0, 101h, 0, 101h, 0, 101h
motion_5529 label byte
    dw 0C8h, 0, 0FFFFh
    dw 0, 101h, 0, 101h, 0, 101h
motion_553B label byte
    dw 190h, 0, 0FFFFh
    dw 0, 101h, 0, 101h, 0, 101h
    db 58h, 2, 0, 0, 0FFh, 0FFh, 0, 0, 1, 1, 0, 0, 1, 1, 0, 0, 1, 1
motion_555F label byte
    dw 0FFFAh, 0, 0FFFFh
    dw 0, 101h, 0, 101h, 0, 101h
motion_5571 label byte
    dw 0FFF4h, 0, 0FFFFh
    dw 0, 101h, 0, 101h, 0, 101h
    db 0ECh, 0FFh, 0, 0, 0FFh, 0FFh, 0, 0, 1, 1, 0, 0, 1, 1, 0, 0, 1, 1
motion_5595 label byte
    dw 0FF38h, 0, 0FFFFh
    dw 0, 101h, 0, 101h, 0, 101h
motion_55A7 label byte
    dw 0FE70h, 0, 0FFFFh
    dw 0, 101h, 0, 101h, 0, 101h
motion_55B9 label byte
    dw 0FDA8h, 0, 0FFFFh
    dw 0, 101h, 0, 101h, 0, 101h
motion_55CB label byte
    dw 0FF9Ch, 2, 2
    dw 0, 204h, 0, 204h, 0, 204h
motion_55DD label byte
    dw 0FF38h, 0, 4
    dw 0, 200h, 0, 200h, 0, 200h
motion_55EF label byte
    dw 0, 0, 0FFFFh
    dw 56DCh, 101h, 0, 101h, 0, 101h
motion_5601 label byte
    dw 0FFECh, 0, 0FFFFh
    dw 56BDh, 101h, 0, 201h, 0, 201h
motion_5613 label byte
    dw 0FF38h, 0Ah, 3
    dw 5691h, 101h, 0, 101h, 0, 101h
motion_5625 label byte
    dw 0FF38h, 28h, 0
    dw 0, 202h, 0, 202h, 0, 202h
motion_5637 label byte
    dw 64h, 0Ah, 1
    dw 0, 101h, 0, 101h, 0, 101h
motion_5649 label byte
    dw 0, 0, 0FFFFh
    dw 5699h, 101h, 0, 101h, 0, 101h
motion_565B label byte
    dw 0, 0, 0FFFFh
    dw 56A5h, 108h, 0, 108h, 56ACh, 108h
motion_566D label byte
    dw 0, 0, 0FFFFh
    dw 56B3h, 10Bh, 0, 202h, 0, 202h
motion_567F label byte
    dw 0, 0, 0FFFFh
    dw 56E0h, 214h, 56F3h, 214h, 5728h, 214h
    db 2Bh, 2Ch, 2Dh, 2Eh, 2Ah, 7Bh, 1Eh, 7Fh, 11h, 12h, 13h, 14h, 15h, 16h, 17h, 18h
    db 19h, 7Bh, 14h, 7Fh, 1Ah, 0FFh, 1Bh, 0FEh, 7Bh, 19h, 7Fh, 0, 0, 3Ch, 0C4h, 7Bh, 19h
    db 7Fh, 0FBh, 11h, 1Dh, 1Eh, 1Fh, 20h, 1Ch, 7Bh, 18h, 7Fh, 36h, 0FBh, 13h, 0FFh, 37h
    db 38h, 39h, 7Bh, 3, 3Ah, 3Bh, 3Ch, 3Dh, 7Bh, 7, 3Ch, 3Bh, 3Eh, 3Fh, 7Bh, 9, 0FBh
    db 13h, 40h, 41h, 37h, 36h, 0FEh, 7Bh, 32h, 7Fh, 0F7h, 3, 21h, 7Fh, 30h, 31h, 30h
    db 31h, 30h, 31h, 30h, 31h, 30h, 31h, 30h, 31h, 30h, 32h, 33h, 34h, 32h, 30h, 7Fh, 2
    db 3, 4, 5, 6, 7, 17 dup (8), 4, 3, 2, 1, 0, 1, 0, 0FFh, 0, 1, 0, 2, 4, 6, 11 dup (8)
    db 7, 6, 5, 3, 7Dh, 6 dup (0), 0FFh, 6 dup (0), 0FFh, 0FEh, 0FEh, 0FFh, 0, 7Fh
motion_573B label byte
    dw 0, 0, 0FFFFh
    dw 0, 101h, 580Ch, 201h, 5813h, 201h
motion_574D label byte
    dw 0, 0, 400h
    dw 0, 0, 0, 0, 0, 0
motion_575F label byte
    dw 0, 0, 0FFFFh
    dw 0, 401h, 5805h, 401h, 0, 401h
motion_5771 label byte
    dw 0, 1Eh, 6
    dw 0, 0, 0, 0, 0, 0
motion_5783 label byte
    dw 0, 24h, 7
    dw 581Ah, 101h, 582Fh, 101h, 0, 101h
motion_5795 label byte
    dw 0, 0, 0FFFFh
    dw 5801h, 101h, 0, 101h, 0, 101h
motion_57A7 label byte
    dw 0, 0, 407h
    dw 0, 101h, 0, 101h, 0, 101h
motion_57B9 label byte
    dw 0, 0, 8
    dw 0, 101h, 0, 101h, 0, 101h
motion_57CB label byte
    dw 0C8h, 0, 0FFFFh
    dw 0, 202h, 0, 101h, 0, 101h
motion_57DD label byte
    dw 0, 0, 408h
    dw 5844h, 202h, 0, 202h, 584Bh, 202h
motion_57EF label byte
    dw 0, 0, 409h
    dw 0, 201h, 0, 201h, 0, 201h
    db 0F7h, 3, 9, 7Fh, 1, 1, 0, 0FFh, 0FFh, 0, 7Fh, 0, 1, 1, 0, 0FFh, 0FFh, 7Fh, 0FFh, 0
    db 0, 1, 0, 0, 7Fh, 0Dh, 0Eh, 0Dh, 0Eh, 0Dh, 0Eh, 0Dh, 0Eh, 0Dh, 0Fh, 10h, 11h, 10h
    db 11h, 10h, 11h, 10h, 11h, 10h, 0Fh, 7Fh, 9 dup (1), 0, 9 dup (0FFh), 0, 7Fh, 22h
    db 23h, 24h, 0FBh, 4, 21h, 7Fh, 4, 4, 0, 0, 4, 4, 0, 0, 0FCh, 0FCh, 0, 0, 0FCh, 0FCh
    db 0, 0, 7Fh
motion_585C label byte
    dw 0, 0, 0FFFFh
    dw 58B6h, 22Ch, 58BAh, 22Ch, 58BEh, 22Ch
motion_586E label byte
    dw 0FF38h, 0, 0FFFFh
    dw 58C2h, 212h, 58CAh, 212h, 58D0h, 212h
motion_5880 label byte
    dw 0FF38h, 0, 0FFFFh
    dw 58D6h, 101h, 0, 101h, 0, 101h
motion_5892 label byte
    dw 0, 0, 0FFFFh
    dw 58DFh, 101h, 0, 101h, 0, 101h
motion_58A4 label byte
    dw 0, 0, 0FFFFh
    dw 58E8h, 201h, 58F0h, 201h, 58F6h, 201h
    db 0FFh, 22h, 23h, 7Dh, 0, 7, 0, 7Ch
    db 0, 0Fh, 6, 7Ch, 0FBh, 7, 1, 2, 3, 4, 5, 7Dh, 9, 8, 7, 3, 0, 7Dh, 1Dh, 13h, 0Ch, 7
    db 0Fh, 7Dh, 8, 9, 0Ah, 0Bh, 0Ch, 0Dh, 0Eh, 7, 7Fh, 10h, 11h, 12h, 13h, 14h, 15h, 16h
    db 0Fh, 7Fh, 0FBh, 10h, 1Ch, 1Dh, 20h, 1Fh, 1Eh, 7Ch
    db 0FFh, 6, 39h, 0, 0, 7Ch
    db 0, 0FFh, 3, 1, 2, 7Ch
motion_58FC label byte
    dw 0, 0Fh, 15h
    dw 0, 101h, 0, 101h, 0, 101h
motion_590E label byte
    dw 0, 0Fh, 13h
    dw 0, 101h, 0, 101h, 0, 101h
motion_5920 label byte
    dw 0FF38h, 0, 12h
    dw 0, 101h, 0, 101h, 0, 101h
motion_5932 label byte
    dw 32h, 0, 401h
    dw 0, 101h, 0, 101h, 0, 101h
motion_5944 label byte
    dw 0, 0, 0FFFFh
    dw 5B52h, 808h, 0, 101h, 0, 101h
motion_5956 label byte
    dw 0, 0, 0FFFFh
    dw 5A64h, 101h, 5A72h, 101h, 5A9Dh, 101h
motion_5968 label byte
    dw 0, 0, 0FFFFh
    dw 5AC8h, 101h, 5AD5h, 101h, 5AFFh, 101h
motion_597A label byte
    dw 0FF38h, 0, 10h
    dw 0, 101h, 0, 101h, 0, 101h
motion_598C label byte
    dw 0, 0, 11h
    dw 0, 101h, 0, 101h, 0, 101h
motion_599E label byte
    dw 0, 0Ah, 0Fh
    dw 5B57h, 101h, 0, 101h, 0, 101h
motion_59B0 label byte
    dw 0, 0, 0FFFFh
    dw 5B43h, 101h, 0, 101h, 0, 101h
motion_59C2 label byte
    dw 0, 0, 0FFFFh
    dw 5B48h, 101h, 0, 101h, 0, 101h
motion_59D4 label byte
    dw 0, 0, 0FFFFh
    dw 5B4Dh, 101h, 0, 101h, 0, 101h
motion_59E6 label byte
    dw 0FF38h, 0Fh, 14h
    dw 5B60h, 301h, 5B65h, 801h, 5B73h, 301h
motion_59F8 label byte
    dw 0FF38h, 0, 40Ah
    dw 5B29h, 101h, 5B32h, 101h, 0, 101h
motion_5A0A label byte
    dw 0, 0, 18h
    dw 5B3Bh, 801h, 0, 801h, 5B40h, 801h
motion_5A1C label byte
    dw 0, 0Ah, 19h
    dw 0, 801h, 0, 801h, 0, 801h
motion_5A2E label byte
    dw 0FF9Ch, 63h, 16h
    dw 0, 101h, 0, 101h, 0, 101h
motion_5A40 label byte
    dw 0, 0, 17h
    dw 0, 101h, 0, 101h, 0, 101h
motion_5A52 label byte
    dw 0C8h, 0, 40Ch
    dw 0, 101h, 0, 101h, 0, 101h
    db 78h, 28h, 0, 0FBh, 11h, 0FFh, 23h, 24h, 25h, 7Bh, 24h, 0FEh, 22h, 7Fh, 0, 0, 0, 0
    db 5 dup (1), 0, 5 dup (0FFh), 0, 5 dup (1), 0, 5 dup (0FFh), 0, 5 dup (1), 0
    db 5 dup (0FFh), 0, 0, 0, 7Fh, 0, 0, 0, 0, 36 dup (0FBh), 64h, 50h, 7Fh, 78h, 28h, 0
    db 0FBh, 11h, 0FFh, 23h, 24h, 7Bh, 24h, 0FEh, 22h, 7Fh, 0, 0, 0, 1, 1, 0, 1, 1, 0
    db 0FFh, 0FFh, 0, 0FFh, 0FFh, 0, 1, 1, 0, 1, 1, 0, 0FFh, 0FFh, 0, 0FFh, 0FFh, 0, 1, 1
    db 0, 1, 1, 0, 0FFh, 0FFh, 0, 0FFh, 0FFh, 0, 0, 0, 7Fh, 0, 0, 0, 36 dup (0FCh), 64h
    db 2Ch, 7Fh, 2Dh, 2Eh, 2Fh, 30h, 31h, 32h, 33h, 2Ch, 7Fh, 0FDh, 3, 0FFh, 1, 0FEh, 2
    db 0FEh, 2, 7Fh, 0FBh, 12h, 0Ch, 0Bh, 7Fh, 10h, 0F0h, 7Fh, 0Dh, 0Eh, 0Fh, 10h, 7Fh
    db 11h, 12h, 13h, 14h, 7Fh, 15h, 16h, 17h, 18h, 7Fh, 0FBh, 15h, 0FFh, 0FEh, 7Fh, 6, 6
    db 6, 7, 7, 7, 6, 7, 7Fh, 1Bh, 1Ch, 1Dh, 1Ch, 7Fh, 0, 0FFh, 0, 0FFh, 0, 1, 1, 0, 1, 1
    db 0FFh, 0, 0FFh, 7Fh, 0FFh, 0FFh, 0, 1, 1, 1, 0, 0FFh, 7Fh
motion_5B7C label byte
    dw 0, 0, 1Bh
    dw 0, 101h, 0, 101h, 0, 101h
motion_5B8E label byte
    dw 0, 0, 1Ch
    dw 0, 101h, 0, 101h, 0, 101h
motion_5BA0 label byte
    dw 0, 0, 1Dh
    dw 0, 101h, 0, 101h, 0, 101h
motion_5BB2 label byte
    dw 0, 0, 1Eh
    dw 0, 101h, 0, 101h, 0, 101h
motion_5BC4 label byte
    dw 0, 0, 1Fh
    dw 0, 101h, 0, 101h, 0, 101h
motion_5BD6 label byte
    dw 0, 0, 20h
    dw 0, 101h, 0, 101h, 0, 101h
motion_5BE8 label byte
    dw 0, 0, 21h
    dw 0, 101h, 0, 101h, 0, 101h
motion_5BFA label byte
    dw 0, 0, 22h
    dw 0, 101h, 0, 101h, 0, 101h
motion_5C0C label byte
    dw 0, 0, 23h
    dw 0, 101h, 0, 101h, 0, 101h
motion_5C1E label byte
    dw 0, 0, 25h
    dw 0, 101h, 0, 101h, 0, 101h
motion_5C30 label byte
    dw 0FFF6h, 0, 0FFFFh
    dw 0, 101h, 0, 101h, 0, 101h
motion_5C42 label byte
    dw 0, 0, 24h
    dw 0, 101h, 0, 101h, 0, 101h
motion_5C54 label byte
    dw 0, 0, 26h
    dw 0, 101h, 0, 101h, 0, 101h
motion_5C66 label byte
    dw 0, 0, 27h
    dw 0, 101h, 0, 101h, 0, 101h
motion_5C78 label byte
    dw 0, 0, 28h
    dw 0, 101h, 0, 101h, 0, 101h
motion_5C8A label byte
    dw 0, 0, 29h
    dw 0, 101h, 0, 101h, 0, 101h
motion_5C9C label byte
    dw 0, 0, 2Ah
    dw 0, 101h, 0, 101h, 0, 101h
motion_5CAE label byte
    dw 0, 0, 2Bh
    dw 0, 101h, 0, 101h, 0, 101h
motion_5CC0 label byte
    dw 0, 0, 2Ch
    dw 0, 101h, 0, 101h, 0, 101h
motion_5CD2 label byte
    dw 0, 0, 2Dh
    dw 0, 101h, 0, 101h, 0, 101h
motion_5CE4 label byte
    dw 0, 0, 2Eh
    dw 0, 101h, 0, 101h, 0, 101h
motion_5CF6 label byte
    dw 0, 0, 2Fh
    dw 5D08h, 101h, 0, 101h, 0, 101h
    db 29h, 2Ah, 2Bh, 2Ch, 2Dh, 28h, 7Bh, 14h, 7Fh
motion_5D11 label byte
    dw 0FF38h, 0, 0FFFFh
    dw 0, 801h, 0, 101h, 0, 101h
motion_5D23 label byte
    dw 0, 63h, 31h
    dw 0, 101h, 0, 101h, 0, 101h
motion_5D35 label byte
    dw 0, 0, 32h
    dw 0, 101h, 0, 101h, 0, 101h
motion_5D47 label byte
    dw 0, 1Eh, 0FFFFh
    dw 0, 101h, 0, 101h, 0, 101h
motion_5D59 label byte
    dw 0, 0, 0FFFFh
    dw 5DA1h, 301h, 0, 101h, 0, 101h
motion_5D6B label byte
    dw 0, 0, 0FFFFh
    dw 5DA8h, 301h, 0, 101h, 0, 101h
motion_5D7D label byte
    dw 0, 0, 0FFFFh
    dw 5DADh, 301h, 0, 101h, 0, 101h
motion_5D8F label byte
    dw 0, 0, 0FFFFh
    dw 5DB2h, 101h, 0, 101h, 0, 101h
    db 0FBh, 13h, 13h, 14h, 15h, 12h, 7Fh, 17h, 18h, 19h, 16h, 7Fh, 1Bh, 1Ch, 1Dh, 1Ah
    db 7Fh, 78h, 1Eh, 0Ah, 0FBh, 0Fh, 7Fh
motion_5DB8 label byte
    dw 0, 0, 33h
    dw 0, 101h, 0, 101h, 0, 101h
motion_5DCA label byte
    dw 0, 0, 34h
    dw 0, 101h, 0, 101h, 0, 101h
motion_5DDC label byte
    dw 0, 0, 35h
    dw 0, 101h, 0, 101h, 0, 101h
motion_5DEE label byte
    dw 0, 0, 0FFFFh
    dw 5E00h, 101h, 0, 101h, 0, 101h
    db 5, 6, 84h, 86h, 85h, 6, 5, 4, 85h, 84h, 86h, 4, 6, 5, 84h, 85h, 86h, 4, 7Fh
motion_5E13 label byte
    dw 0, 0Ah, 36h
    dw 5E37h, 201h, 0, 201h, 0, 201h
motion_5E25 label byte
    dw 0, 0, 0FFFFh
    dw 5E42h, 201h, 0, 201h, 0, 201h
    db 8, 0FBh, 9, 9, 0Ah, 0Bh, 0Ch, 0Dh, 0Eh, 7, 7Fh, 4, 5, 6, 4, 3, 6, 5, 4, 6, 3, 7Fh
motion_5E4D label byte
    dw 0FF38h, 0, 38h
    dw 0, 101h, 0, 101h, 0, 101h
motion_5E5F label byte
    dw 0C8h, 0, 3Dh
    dw 0, 101h, 0, 101h, 0, 101h
motion_5E71 label byte
    dw 0, 41h, 39h
    dw 0, 101h, 0, 101h, 0, 101h
motion_5E83 label byte
    dw 0, 0, 3Ah
    dw 0, 101h, 0, 101h, 0, 101h
motion_5E95 label byte
    dw 0, 41h, 3Bh
    dw 0, 101h, 0, 101h, 0, 101h
motion_5EA7 label byte
    dw 0, 0, 3Ch
    dw 0, 101h, 0, 101h, 0, 101h
motion_5EB9 label byte
    dw 0FF38h, 14h, 3Eh
    dw 0, 101h, 0, 101h, 0, 101h
motion_5ECB label byte
    dw 0, 14h, 3Fh
    dw 0, 101h, 0, 101h, 0, 101h
motion_5EDD label byte
    dw 0, 0, 3Dh
    dw 0, 101h, 0, 101h, 0, 101h
motion_5EEF label byte
    dw 0FF38h, 14h, 41h
    dw 0, 101h, 0, 101h, 0, 101h
motion_5F01 label byte
    dw 0FF38h, 14h, 42h
    dw 0, 101h, 0, 101h, 0, 101h
motion_5F13 label byte
    dw 0FF38h, 14h, 43h
    dw 0, 101h, 0, 101h, 0, 101h
motion_5F25 label byte
    dw 0FF38h, 14h, 44h
    dw 0, 101h, 0, 101h, 0, 101h
motion_5F37 label byte
    dw 0, 0, 45h
    dw 0, 101h, 0, 101h, 0, 101h
motion_5F49 label byte
    dw 0, 14h, 40h
    dw 0, 101h, 0, 101h, 0, 101h
motion_5F5B label byte
    dw 0, 0, 0FFFFh
    dw 5FFDh, 101h, 604Bh, 101h, 6097h, 101h
motion_5F6D label byte
    dw 0FFECh, 0, 0FFFFh
    dw 60E3h, 101h, 0, 101h, 0, 101h
motion_5F7F label byte
    dw 0, 0, 0FFFFh
    dw 612Fh, 201h, 6180h, 201h, 61B9h, 201h
motion_5F91 label byte
    dw 0C8h, 0, 4Ah
    dw 61F2h, 101h, 61FDh, 101h, 6206h, 101h
motion_5FA3 label byte
    dw 0C8h, 0, 0FFFFh
    dw 6212h, 12Fh, 6219h, 12Fh, 6226h, 12Fh
motion_5FB5 label byte
    dw 0C8h, 0, 0FFFFh
    dw 6212h, 139h, 6219h, 139h, 6226h, 139h
motion_5FC7 label byte
    dw 0C8h, 0, 0FFFFh
    dw 6212h, 143h, 6219h, 143h, 6226h, 143h
motion_5FD9 label byte
    dw 0C8h, 0, 0FFFFh
    dw 6212h, 14Dh, 6219h, 14Dh, 6226h, 14Dh
motion_5FEB label byte
    dw 0, 0, 0FFFFh
    dw 6235h, 101h, 0, 101h, 0, 101h
    db 23h, 23h, 24h, 24h, 25h, 25h, 22h, 22h, 23h, 23h, 24h, 24h, 25h, 25h, 22h, 22h
    db 23h, 23h, 24h, 24h, 25h, 25h, 22h, 22h, 23h, 23h, 24h, 24h, 25h, 25h, 22h, 22h
    db 23h, 23h, 24h, 24h, 25h, 25h, 22h, 22h, 7Bh, 6, 25h, 0FBh, 14h, 24h, 23h, 22h, 25h
    db 24h, 23h, 22h, 25h, 24h, 23h, 22h, 25h, 24h, 23h, 22h, 25h, 24h, 23h, 22h, 25h
    db 24h, 23h, 22h, 25h, 24h, 23h, 22h, 25h, 24h, 23h, 22h, 25h, 7Ch
    db 4, 0, 0, 0, 0FAh, 0, 2, 0, 4, 0, 0, 0, 0FAh, 0, 2, 0, 4, 0, 0, 0, 0FAh, 0, 2, 0, 4
    db 0, 0, 0, 0FAh, 0, 2, 0, 4, 0, 0, 0, 0FAh, 0, 2, 0, 7Bh, 6, 0FEh, 6, 0, 0FCh, 0FEh
    db 6, 0, 0FCh, 0FEh, 6, 0, 0FCh, 0FEh, 6, 0, 0FCh, 0FEh, 6, 0, 0FCh, 0FEh, 6, 0, 0FCh
    db 0FEh, 6, 0, 0FCh, 0FEh, 6, 0, 0FCh, 0FEh, 7Ch
    db 7, 0, 5, 0, 0, 0, 0F4h, 0, 7, 0, 5, 0, 0, 0, 0F4h, 0, 7, 0, 5, 0, 0, 0, 0F4h, 0, 7
    db 0, 5, 0, 0, 0, 0F4h, 0, 7, 0, 5, 0, 0, 0, 0F4h, 0, 7Bh, 6, 0Ch, 0, 0FBh, 0F9h, 0Ch
    db 0, 0FBh, 0F9h, 0Ch, 0, 0FBh, 0F9h, 0Ch, 0, 0FBh, 0F9h, 0Ch, 0, 0FBh, 0F9h, 0Ch, 0
    db 0FBh, 0F9h, 0Ch, 0, 0FBh, 0F9h, 0Ch, 0, 0FBh, 0F9h, 0Ch, 7Ch
    db 27h, 27h, 28h, 28h, 29h, 29h, 26h, 26h, 27h, 27h, 28h, 28h, 29h, 29h, 26h, 26h
    db 27h, 27h, 28h, 28h, 29h, 29h, 26h, 26h, 27h, 27h, 28h, 28h, 29h, 29h, 26h, 26h
    db 27h, 27h, 28h, 28h, 29h, 29h, 26h, 26h, 7Bh, 6, 29h, 28h, 27h, 26h, 29h, 28h, 27h
    db 26h, 29h, 28h, 27h, 26h, 29h, 28h, 27h, 26h, 29h, 28h, 27h, 26h, 29h, 28h, 27h
    db 26h, 29h, 28h, 27h, 26h, 29h, 28h, 27h, 26h, 29h, 7Ch
    db 6, 7, 8, 5, 6, 7, 8, 5, 6, 7, 8, 5, 6, 7, 8, 5, 6, 7, 8, 5, 9, 0FBh, 12h, 0Ah, 0Bh
    db 0Ch, 0Dh, 0Eh, 0Fh, 10h, 11h, 17h, 12h, 14h, 13h, 14h, 15h, 15h, 0FBh, 11h, 16h
    db 7Bh, 5, 17h, 0FBh, 12h, 7Ah, 1, 18h, 19h, 18h, 19h, 18h, 18h, 19h, 18h, 19h, 18h
    db 7Ah, 2, 1Ah, 1Ah, 1Bh, 1Ch, 1Dh, 1Eh, 0FEh, 7Bh, 5, 0FBh, 0Bh, 0FAh, 7Bh, 4, 0F9h
    db 1Fh, 0FFh, 20h, 21h, 0FDh, 7Dh, 7, 0FEh, 0F9h, 2, 7, 0FEh, 0F9h, 2, 7, 0FEh, 0F9h
    db 2, 7, 0FEh, 0F9h, 2, 7, 0FEh, 0F9h, 2, 0FFh, 0, 0, 3, 0EFh, 0F0h, 0Dh, 1Ch, 0, 0Ah
    db 3, 6 dup (0), 7Bh, 5, 0FDh, 14h, 0Ah, 6, 4, 2, 7, 0, 0F6h, 0E9h, 0BEh, 3, 7Bh, 0Bh
    db 1, 0, 0, 7Ch, 7, 0, 0, 0F9h, 7, 0, 0, 0F9h, 7, 0, 0, 0F9h, 7, 0, 0, 0F9h, 7, 0, 0
    db 0F9h, 0, 0, 0, 7, 0FFh, 0, 2, 0ECh, 0, 11h, 0ECh, 0, 0, 0, 0Ch, 0, 0, 7Bh, 5, 8
    db 0E3h, 0FDh, 0FFh, 1, 4, 1Ch, 0, 0E9h, 0, 19h, 1Ch, 7Bh, 0Bh, 0FBh, 2, 3, 7Ch
    db 7Bh, 56h, 0FFh, 7Bh, 5, 2Bh, 2Ch, 0FBh, 4, 2Dh, 7Ch
    db 7Bh, 56h, 0, 5 dup (0FEh), 7Ch, 7Bh, 56h, 0, 1, 3, 6, 0Ah, 0Fh, 2, 2, 5, 7Ch
    db 0FFh, 2Fh, 7Bh, 0Ah, 30h, 31h, 7Dh, 0, 0, 0FEh, 0FFh, 0, 1, 2, 1, 1, 0, 0FFh, 0FFh
    db 7Ch, 0, 0FCh, 10 dup (0FEh), 0FFh, 2, 7Ch
    db 0FBh, 0Fh, 33h, 34h, 32h, 0FBh, 16h, 33h, 34h, 32h, 0FBh, 17h, 33h, 34h, 32h, 0FBh
    db 15h, 33h, 34h, 32h, 7Fh
motion_624A label byte
    dw 0, 0, 0FFFFh
    dw 62C7h, 114h, 62F2h, 114h, 630Bh, 114h
motion_625C label byte
    dw 0C8h, 0, 4Bh
    dw 6324h, 12Bh, 632Fh, 12Bh, 6336h, 12Bh
motion_626E label byte
    dw 0, 0, 4Ch
    dw 0, 101h, 0, 101h, 0, 101h
motion_6280 label byte
    dw 0, 0, 0FFFFh
    dw 62B6h, 201h, 0, 101h, 0, 101h
motion_6292 label byte
    dw 0, 0, 0FFFFh
    dw 62BDh, 202h, 0, 101h, 0, 101h
motion_62A4 label byte
    dw 0, 0, 0FFFFh
    dw 62C2h, 201h, 0, 101h, 0, 101h
    db 0FBh, 0Fh, 1Fh, 20h, 21h, 1Eh, 7Fh, 23h, 24h, 25h, 22h, 7Fh, 27h, 28h, 29h, 26h
    db 7Fh, 0FFh, 0FBh, 13h, 4, 5, 6, 0FBh, 4, 7, 8, 0FBh, 4, 8, 8, 0FBh, 4, 0Ah, 0Bh
    db 0Ch, 0FBh, 4, 0Dh, 0Eh, 0Fh, 0FBh, 4, 0Ah, 0Bh, 0Ch, 0FBh, 4, 0Dh, 0Eh, 0Fh, 0FBh
    db 4, 9, 0FBh, 9, 9, 9, 10h, 7Ch
    db 0, 0Dh, 0Dh, 0Dh, 11h, 0, 0, 0, 6, 6, 8, 2, 6, 6, 5, 6, 8, 2, 6, 6, 0Dh, 5, 1, 8
    db 7Ch, 0, 0FBh, 0, 12h, 21h, 0FEh, 0, 0, 0FDh, 2, 4, 0FFh, 2, 2, 0, 2, 4, 0FFh, 2, 2
    db 0EEh, 0FBh, 0FFh, 3Fh, 7Ch, 0FFh, 15h, 16h, 17h, 0FBh, 14h, 17h, 0FBh, 7, 18h, 7Ch
    db 6, 10h, 10h, 16h, 2, 2, 7Ch
    db 0FEh, 7, 2, 0Ch, 15h, 1Bh, 7Ch
motion_633D label byte
    dw 24h, 0, 410h
    dw 0, 101h, 0, 101h, 0, 101h
motion_634F label byte
    dw 0, 0, 0FFFFh
    dw 6361h, 101h, 0, 101h, 0, 101h
    db 0FBh, 0Fh, 9, 0Ah, 8, 7Fh
motion_6367 label byte
    dw 0, 0, 0FFFFh
    dw 638Bh, 202h, 0, 101h, 0, 101h
motion_6379 label byte
    dw 0, 0, 0FFFFh
    dw 6392h, 202h, 0, 101h, 0, 101h
    db 5, 6, 7, 8, 9, 4, 7Fh, 0Bh, 0Ah, 7Fh
motion_6395 label byte
    dw 0, 0, 0FFFFh
    dw 63EFh, 202h, 0, 101h, 0, 101h
motion_63A7 label byte
    dw 0C8h, 0, 0FFFFh
    dw 6415h, 202h, 0, 101h, 0, 101h
motion_63B9 label byte
    dw 0, 0, 0FFFFh
    dw 63F6h, 101h, 6403h, 101h, 640Ch, 101h
motion_63CB label byte
    dw 0, 0, 0FFFFh
    dw 643Ch, 201h, 6448h, 101h, 6455h, 101h
motion_63DD label byte
    dw 0, 0, 0FFFFh
    dw 643Ch, 205h, 6448h, 105h, 6455h, 105h
    db 13h, 14h, 15h, 16h, 17h, 12h, 7Fh, 0FFh, 19h, 1Ah, 0FBh, 0Fh, 1Bh, 0FBh, 0FFh
    db 0FEh, 18h, 7Bh, 29h, 7Fh, 0, 0FDh, 0FAh, 0FDh, 0Ch, 0, 7Bh, 29h, 7Fh, 0, 1, 7
    db 0FDh, 0FBh, 0, 7Bh, 29h, 7Fh, 0FFh, 8, 9, 0Ah, 0Bh, 7Bh, 5, 7Ah, 4, 0Ch, 0Bh, 0Ch
    db 0Bh, 0Dh, 7Ah, 1, 0Eh, 0FBh, 1Eh, 0Fh, 0Eh, 0Fh, 0Eh, 0Fh, 0Eh, 0Fh, 0FBh, 0FFh
    db 0Bh, 7Bh, 5, 7Ah, 2, 10h, 11h, 0FEh, 7Bh, 43h, 7Fh, 0FBh, 1Bh, 0FFh, 1Dh, 1Eh
    db 0FEh, 1Ch, 0FBh, 1Ch, 7Bh, 0Ah, 7Fh, 0, 1, 2, 2, 1, 2, 0F8h, 0, 0, 0, 7Bh, 14h
    db 7Fh, 0, 0FCh, 0FAh, 0F8h, 0F8h, 0F8h, 22h, 0, 0, 0, 7Bh, 14h, 7Fh
motion_6462 label byte
    dw 0C8h, 0, 0FFFFh
    dw 64CEh, 202h, 0, 101h, 0, 101h
motion_6474 label byte
    dw 0, 0, 0FFFFh
    dw 64D3h, 202h, 0, 101h, 0, 101h
motion_6486 label byte
    dw 0, 0, 0FFFFh
    dw 64D8h, 202h, 0, 101h, 0, 101h
motion_6498 label byte
    dw 0, 0, 0FFFFh
    dw 64DFh, 202h, 0, 101h, 0, 101h
motion_64AA label byte
    dw 0, 0, 0FFFFh
    dw 64E2h, 101h, 0, 101h, 0, 101h
motion_64BC label byte
    dw 0, 0, 40Fh
    dw 0, 101h, 0, 101h, 0, 101h
    db 7, 8, 9, 6, 7Fh, 0Bh, 0Ch, 0Dh, 0Ah, 7Fh, 0Fh, 10h, 11h, 12h, 13h, 0Eh, 7Fh, 15h
    db 14h, 7Fh, 78h, 14h, 0, 0FFh, 78h, 14h, 0, 0FEh, 7Fh
motion_64EB label byte
    dw 0, 0, 0FFFFh
    dw 6569h, 202h, 0, 101h, 0, 101h
motion_64FD label byte
    dw 0, 0, 0FFFFh
    dw 656Eh, 202h, 0, 101h, 0, 101h
motion_650F label byte
    dw 0, 0, 40Dh
    dw 6578h, 11Eh, 657Eh, 11Eh, 6581h, 11Eh
motion_6521 label byte
    dw 0, 0, 40Dh
    dw 6584h, 11Eh, 658Ah, 11Eh, 6590h, 11Eh
motion_6533 label byte
    dw 0, 0, 0FFFFh
    dw 6596h, 301h, 0, 101h, 0, 101h
motion_6545 label byte
    dw 0, 0, 0FFFFh
    dw 659Fh, 503h, 0, 101h, 0, 101h
motion_6557 label byte
    dw 0, 0, 4Ch
    dw 0, 101h, 0, 101h, 0, 101h
    db 0Dh, 0Eh, 0Fh, 0Ch, 7Fh, 4, 5, 6, 7, 8, 9, 0Ah, 0Bh, 3, 7Fh, 0FFh, 15h, 7Bh, 8
    db 16h, 7Ch, 0, 0F8h, 7Ch, 0, 0F7h, 7Ch
    db 0FFh, 18h, 7Bh, 8, 19h, 7Ch
    db 0, 0F8h, 7Bh, 8, 3, 7Ch
    db 0, 0EDh, 7Bh, 8, 1, 7Ch
    db 1Fh, 20h, 21h, 22h, 21h, 20h, 1Fh, 1Eh, 7Fh, 1, 2, 1, 0, 7Fh
motion_65A4 label byte
    dw 0FF38h, 0, 0FFFFh
    dw 65ECh, 20Ah, 6613h, 20Ah, 6630h, 20Ah
motion_65B6 label byte
    dw 0FE70h, 63h, 4Dh
    dw 664Dh, 24Eh, 0, 201h, 0, 201h
motion_65C8 label byte
    dw 14h, 0, 0FFFFh
    dw 6655h, 201h, 0, 201h, 0, 201h
motion_65DA label byte
    dw 14h, 0, 0FFFFh
    dw 665Ah, 201h, 0, 201h, 0, 201h
    db 0FBh, 14h, 0FFh, 2Ah, 2Bh, 2Ch, 2Dh, 0FBh, 14h, 2Eh, 2Fh, 30h, 31h, 32h, 0FBh, 14h
    db 33h, 34h, 35h, 36h, 37h, 38h, 39h, 0FEh, 7Bh, 0Ah, 3Ah, 0FBh, 1Dh, 0FFh, 3Bh, 3Ch
    db 3Dh, 3Eh, 3Fh, 40h, 41h, 42h, 7Dh, 0, 0D7h, 0D5h, 0, 0FFh, 5, 0F3h, 0DAh, 0CDh
    db 0F1h, 0FFh, 0FDh, 3, 0E4h, 6Bh, 5, 1, 7Bh, 0Ch, 0F7h, 4, 0FEh, 0FCh, 0FAh, 0EEh
    db 0FCh, 0Ch, 0Fh, 7Ch, 0, 0EAh, 0B9h, 0D7h, 0FCh, 4, 2, 0FEh, 0EBh, 3, 0, 0Eh, 0F3h
    db 0E0h, 0, 0, 0, 7Bh, 0Ch, 0, 0, 0, 24h, 1Bh, 0Ch, 2, 22h, 3, 7Ch
    db 0FFh, 7Bh, 4, 8, 9, 0FBh, 0FFh, 7Ch
    db 21h, 22h, 23h, 20h, 7Fh, 25h, 26h, 27h, 24h, 7Fh
motion_665F label byte
    dw 0, 0, 4Fh
    dw 0, 201h, 0, 201h, 0, 201h
motion_6671 label byte
    dw 0, 0, 4Eh
    dw 6683h, 201h, 0, 201h, 0, 201h
    db 7Bh, 5, 0FFh, 6, 7, 8, 9, 0Ah, 0Bh, 7Ch
motion_668D label byte
    dw 0, 0, 50h
    dw 0, 201h, 0, 201h, 0, 201h
motion_669F label byte
    dw 0, 0, 0FFFFh
    dw 66F9h, 201h, 0, 201h, 0, 201h
motion_66B1 label byte
    dw 6, 32h, 51h
    dw 0, 201h, 0, 201h, 0, 201h
motion_66C3 label byte
    dw 0Ah, 0, 0FFFFh
    dw 66FDh, 201h, 0, 201h, 0, 201h
motion_66D5 label byte
    dw 0Ah, 0, 0FFFFh
    dw 670Bh, 201h, 0, 201h, 0, 201h
motion_66E7 label byte
    dw 0FF38h, 0, 0FFFFh
    dw 6710h, 201h, 0, 201h, 0, 201h
    db 0F7h, 3, 22h, 7Fh, 1, 2, 3, 4, 5, 6, 7, 8, 9, 0Ah, 0Bh, 0Ch, 0, 7Fh, 2Eh, 2Fh, 30h
    db 2Dh, 7Fh, 25h, 26h, 27h, 28h, 29h, 0FBh, 14h, 2Ah, 2Ah, 2Bh, 2Ch, 25h, 7Ch
motion_671D label byte
    dw 0C8h, 46h, 52h
    dw 6765h, 101h, 0, 101h, 0, 101h
motion_672F label byte
    dw 0C8h, 0, 0FFFFh
    dw 676Ch, 101h, 0, 101h, 0, 101h
motion_6741 label byte
    dw 0, 0, 0FFFFh
    dw 6773h, 202h, 0, 101h, 0, 101h
motion_6753 label byte
    dw 0, 0, 0FFFFh
    dw 6777h, 202h, 0, 101h, 0, 101h
    db 7Bh, 28h, 0FFh, 7Bh, 1, 0FEh, 7Fh, 7Bh, 35h, 0FFh, 7Bh, 1, 0FEh, 7Fh, 0F7h, 3, 8
    db 7Fh, 0F7h, 4, 0Bh, 7Fh
motion_677B label byte
    dw 0, 14h, 53h
    dw 0, 101h, 0, 101h, 0, 101h
motion_678D label byte
    dw 0, 32h, 54h
    dw 0, 101h, 0, 101h, 0, 101h
motion_679F label byte
    dw 0, 0, 55h
    dw 6919h, 202h, 0, 101h, 0, 101h
motion_67B1 label byte
    dw 0, 0, 56h
    dw 0, 101h, 0, 101h, 0, 101h
motion_67C3 label byte
    dw 0, 0, 57h
    dw 0, 101h, 0, 101h, 0, 101h
motion_67D5 label byte
    dw 0, 14h, 58h
    dw 0, 101h, 0, 101h, 0, 101h
motion_67E7 label byte
    dw 0, 14h, 59h
    dw 0, 101h, 0, 101h, 0, 101h
motion_67F9 label byte
    dw 0, 14h, 5Ah
    dw 0, 101h, 0, 101h, 0, 101h
motion_680B label byte
    dw 0, 14h, 5Bh
    dw 0, 101h, 0, 101h, 0, 101h
motion_681D label byte
    dw 0FF9Ch, 0, 5Ch
    dw 0, 101h, 0, 101h, 0, 101h
motion_682F label byte
    dw 0FF38h, 0, 5Dh
    dw 0, 101h, 0, 101h, 0, 101h
motion_6841 label byte
    dw 0C8h, 0, 0FFFFh
    dw 691Eh, 208h, 6924h, 208h, 6928h, 208h
motion_6853 label byte
    dw 0, 0, 5Fh
    dw 0, 101h, 0, 101h, 0, 101h
motion_6865 label byte
    dw 0FF38h, 1Eh, 61h
    dw 0, 101h, 0, 101h, 0, 101h
motion_6877 label byte
    dw 0, 0, 0FFFFh
    dw 692Ch, 101h, 6941h, 101h, 695Dh, 101h
motion_6889 label byte
    dw 0, 0, 0FFFFh
    dw 697Ah, 103h, 698Fh, 103h, 69ADh, 103h
motion_689B label byte
    dw 0, 0, 0FFFFh
    dw 69CCh, 105h, 69E1h, 105h, 69FCh, 105h
motion_68AD label byte
    dw 0, 0, 0FFFFh
    dw 692Ch, 107h, 6941h, 107h, 695Dh, 107h
motion_68BF label byte
    dw 0, 0, 0FFFFh
    dw 697Ah, 109h, 698Fh, 109h, 69ADh, 109h
motion_68D1 label byte
    dw 0, 0, 0FFFFh
    dw 69CCh, 10Bh, 69E1h, 10Bh, 69FCh, 10Bh
motion_68E3 label byte
    dw 0, 0, 0FFFFh
    dw 692Ch, 10Dh, 6941h, 10Dh, 695Dh, 10Dh
motion_68F5 label byte
    dw 0, 0, 0FFFFh
    dw 697Ah, 10Fh, 698Fh, 10Fh, 69ADh, 10Fh
motion_6907 label byte
    dw 0, 0, 0FFFFh
    dw 69CCh, 111h, 69E1h, 111h, 69FCh, 111h
    db 8, 9, 0Ah, 7, 7Fh, 0FFh, 5, 6, 0FEh, 4, 7Ch
    db 0, 0FFh, 3, 7Ch, 0, 0FDh, 0FDh, 7Ch
    db 0FFh, 7Bh, 8, 23h, 7Bh, 2, 0FBh, 4, 24h, 25h, 22h, 7Bh, 6, 23h, 23h, 23h, 0FEh
    db 22h, 7Bh, 32h, 7Fh, 0, 0, 4, 0, 4, 0, 4, 0, 4, 2, 0, 0, 0FEh, 1, 2, 0, 0, 0, 4, 0
    db 4, 2, 0, 0, 0E3h, 7Bh, 33h, 7Fh, 0, 8 dup (2), 8, 18h, 22h, 1Ah, 0FEh, 3, 0, 0, 2
    db 2, 2, 2, 8, 1Bh, 26h, 9Ch, 0A6h, 7Bh, 32h, 7Fh, 0FFh, 7Bh, 9, 23h, 7Bh, 3, 0FBh, 4
    db 24h, 25h, 22h, 7Bh, 6, 23h, 23h, 23h, 0FEh, 22h, 7Bh, 30h, 7Fh, 0, 4, 0, 4, 0, 4
    db 0, 4, 0, 2, 2, 0, 0, 0, 0FEh, 2, 2, 0, 0, 4, 0, 4, 0, 2, 0, 0, 0E0h, 7Bh, 31h, 7Fh
    db 0, 9 dup (2), 5, 12h, 1Ah, 1Bh, 0Eh, 0FEh, 3, 0, 0, 2, 2, 2, 2, 9, 13h, 1Bh, 9Ch
    db 0B8h, 7Bh, 30h, 7Fh, 0FFh, 7Bh, 8, 23h, 7Bh, 2, 0FBh, 4, 24h, 25h, 22h, 7Bh, 5
    db 23h, 23h, 23h, 0FEh, 22h, 7Bh, 33h, 7Fh, 0, 0, 4, 0, 4, 0, 4, 0, 4, 2, 1, 0, 0FEh
    db 1, 2, 0, 0, 0, 4, 2, 2, 1, 1, 0E2h, 7Bh, 34h, 7Fh, 0, 8 dup (2), 5, 1Ch, 25h, 15h
    db 0FEh, 3, 0, 0, 2, 2, 2, 0Dh, 21h, 25h, 9Ch, 9Fh, 7Bh, 33h, 7Fh
motion_6A18 label byte
    dw 0, 0, 0FFFFh
    dw 0, 101h, 0, 101h, 0, 101h
motion_6A2A label byte
    dw 0, 0, 0FFFFh
    dw 6A60h, 101h, 0, 101h, 0, 101h
motion_6A3C label byte
    dw 0, 0, 0FFFFh
    dw 6A69h, 201h, 0, 201h, 6A78h, 201h
motion_6A4E label byte
    dw 0, 0, 0FFFFh
    dw 6A85h, 201h, 0, 201h, 0, 201h
    db 0FFh, 0Ch, 0Dh, 0FEh, 0Bh, 78h, 0Ah, 14h, 7Fh, 8, 9, 0FBh, 0Dh, 0Ah, 9, 0Ah, 9
    db 0Ah, 9, 8, 7, 7Bh, 23h, 7Fh, 0, 0FAh, 0FFh, 1, 0FFh, 1, 0FFh, 1, 6, 0, 7Bh, 23h
    db 7Fh, 6, 5, 0FBh, 11h, 4, 5, 6, 5, 0FBh, 11h, 4, 5, 78h, 32h, 32h, 7Fh
motion_6A95 label byte
    dw 0, 0, 63h
    dw 0, 101h, 0, 101h, 0, 101h
motion_6AA7 label byte
    dw 0, 0, 62h
    dw 0, 101h, 0, 101h, 0, 101h
motion_6AB9 label byte
    dw 0, 0, 66h
    dw 0, 101h, 0, 101h, 0, 101h
motion_6ACB label byte
    dw 0C8h, 0, 0FFFFh
    dw 6B25h, 101h, 6B32h, 101h, 6B3Dh, 101h
motion_6ADD label byte
    dw 0C8h, 0, 0FFFFh
    dw 6B25h, 103h, 6B32h, 103h, 6B3Dh, 103h
motion_6AEF label byte
    dw 0, 0, 64h
    dw 0, 101h, 0, 101h, 0, 101h
motion_6B01 label byte
    dw 0, 0, 65h
    dw 0, 101h, 0, 101h, 0, 101h
motion_6B13 label byte
    dw 0, 0, 6Dh
    dw 0, 101h, 0, 101h, 0, 101h
    db 0FFh, 0FBh, 12h, 1Fh, 20h, 21h, 22h, 23h, 0FEh, 1Eh, 7Bh, 1Eh, 7Fh, 0, 0FCh, 0FAh
    db 0FEh, 0FFh, 0FFh, 0Eh, 0, 7Bh, 1Eh, 7Fh, 0, 1, 1, 0FEh, 0FDh, 0FDh, 6, 0, 7Bh, 1Eh
    db 7Fh
motion_6B48 label byte
    dw 0, 0, 67h
    dw 6B7Eh, 301h, 0, 301h, 0, 301h
motion_6B5A label byte
    dw 0, 0, 69h
    dw 0, 101h, 0, 101h, 0, 101h
motion_6B6C label byte
    dw 0, 0, 6Bh
    dw 0, 101h, 0, 101h, 0, 101h
    db 0FBh, 11h, 0Ah, 0Bh, 0Ch, 0Eh, 9, 7Fh
motion_6B86 label byte
    dw 0, 0, 6Ch
    dw 0, 101h, 0, 101h, 0, 101h
motion_6B98 label byte
    dw 0, 28h, 74h
    dw 0, 101h, 0, 101h, 0, 101h
motion_6BAA label byte
    dw 0, 0, 6Eh
    dw 0, 101h, 0, 101h, 0, 101h
motion_6BBC label byte
    dw 0FF38h, 0, 73h
    dw 0, 101h, 0, 101h, 0, 101h
motion_6BCE label byte
    dw 0, 0, 0FFFFh
    dw 6C89h, 201h, 0, 201h, 0, 201h
motion_6BE0 label byte
    dw 0, 0, 71h
    dw 0, 204h, 0, 204h, 0, 204h
motion_6BF2 label byte
    dw 0, 0, 6Fh
    dw 0, 101h, 0, 101h, 0, 101h
motion_6C04 label byte
    dw 0, 0, 0FFFFh
    dw 6C70h, 101h, 0, 101h, 0, 101h
motion_6C16 label byte
    dw 23h, 0, 0FFFFh
    dw 6C78h, 101h, 0, 101h, 0, 101h
motion_6C28 label byte
    dw 23h, 0, 0FFFFh
    dw 6C7Ch, 101h, 0, 101h, 0, 101h
motion_6C3A label byte
    dw 0, 0, 0FFFFh
    dw 6C80h, 101h, 0, 101h, 0, 101h
motion_6C4C label byte
    dw 0, 0, 0FFFFh
    dw 6C74h, 101h, 0, 101h, 0, 101h
motion_6C5E label byte
    dw 0, 63h, 72h
    dw 0, 101h, 0, 101h, 0, 101h
    db 9, 0Ah, 8, 7Fh, 18h, 19h, 17h, 7Fh, 0F7h, 6, 8Bh, 7Fh, 0F7h, 6, 0Bh, 7Fh, 0FBh
    db 11h, 12h, 13h, 14h, 15h, 16h, 11h, 7Fh, 49h, 4Ah, 4Bh, 48h, 7Fh
motion_6C8E label byte
    dw 0FF38h, 0, 75h
    dw 0, 101h, 0, 101h, 0, 101h
motion_6CA0 label byte
    dw 0FF38h, 0, 76h
    dw 0, 101h, 0, 101h, 0, 101h
motion_6CB2 label byte
    dw 0, 0, 77h
    dw 0, 101h, 0, 101h, 0, 101h
motion_6CC4 label byte
    dw 0FF38h, 0, 0FFFFh
    dw 6CD6h, 201h, 0, 101h, 0, 101h
    db 0FBh, 13h, 0Ch, 0Dh, 0Eh, 0Fh, 10h, 11h, 12h, 0Bh, 7Fh
motion_6CE1 label byte
    dw 0, 0, 78h
    dw 0, 101h, 0, 101h, 0, 101h
motion_6CF3 label byte
    dw 0, 0, 79h
    dw 0, 101h, 0, 101h, 0, 101h
motion_6D05 label byte
    dw 0FF38h, 28h, 7Bh
    dw 0, 101h, 0, 101h, 0, 101h
motion_6D17 label byte
    dw 0, 28h, 0FFFFh
    dw 0, 101h, 0, 101h, 0, 101h
motion_6D29 label byte
    dw 0, 28h, 7Ah
    dw 0, 101h, 0, 101h, 0, 101h
motion_6D3B label byte
    dw 0, 0, 7Ch
    dw 0, 101h, 0, 101h, 0, 101h
motion_6D4D label byte
    dw 0FE70h, 0, 0FFFFh
    dw 6D5Fh, 101h, 6D6Ah, 101h, 0, 101h
    db 0FBh, 15h, 9, 0Ah, 0Bh, 0Ch, 0Dh, 0Eh, 0Fh, 8, 7Fh, 1, 1, 0, 0FFh, 1, 0, 0, 0FEh
    db 7Fh
motion_6D73 label byte
    dw 0FF38h, 0, 7Dh
    dw 0, 101h, 0, 101h, 0, 101h
motion_6D85 label byte
    dw 0FFF6h, 0, 7Eh
    dw 0, 101h, 0, 101h, 0, 101h
motion_6D97 label byte
    dw 0FF38h, 0, 7Fh
    dw 0, 101h, 0, 101h, 0, 101h
motion_6DA9 label byte
    dw 28h, 0, 80h
    dw 6DCDh, 201h, 6DE2h, 201h, 6DF3h, 201h
motion_6DBB label byte
    dw 0FF38h, 0, 0FFFFh
    dw 6E04h, 201h, 0, 101h, 0, 101h
    db 27h, 28h, 29h, 2Ah, 29h, 2Ah, 2Bh, 2Ch, 2Dh, 0FBh, 12h, 2Eh, 2Fh, 30h, 31h, 0FEh
    db 7Bh, 2, 26h, 0FFh, 7Fh, 4, 5 dup (0), 0F9h, 5, 0, 2, 0FAh, 1, 3, 7Bh, 4, 0FEh, 7Fh
    db 0F3h, 0FBh, 0FDh, 0FFh, 0FFh, 0FFh, 7, 2, 0FEh, 17h, 0FEh, 0, 3, 7Bh, 4, 0F9h, 7Fh
    db 0Ch, 0Dh, 0Eh, 0Bh, 7Fh
motion_6E09 label byte
    dw 2, 0, 85h
    dw 0, 101h, 0, 101h, 0, 101h
motion_6E1B label byte
    dw 0, 0, 84h
    dw 0, 101h, 0, 101h, 0, 101h
motion_6E2D label byte
    dw 0, 0, 83h
    dw 6E3Fh, 201h, 0, 101h, 0, 101h
    db 1Ah, 1Bh, 1Ch, 19h, 7Fh
motion_6E44 label byte
    dw 0, 0, 86h
    dw 0, 101h, 0, 101h, 0, 101h
motion_6E56 label byte
    dw 0FFFEh, 0, 87h
    dw 0, 101h, 0, 101h, 0, 101h
motion_6E68 label byte
    dw 0, 0, 0FFFFh
    dw 6F2Eh, 201h, 6F3Ah, 201h, 6F58h, 601h
motion_6E7A label byte
    dw 0, 0, 0FFFFh
    dw 6F31h, 201h, 6F3Ah, 201h, 6F58h, 601h
motion_6E8C label byte
    dw 0, 0, 0FFFFh
    dw 6F34h, 201h, 6F3Ah, 201h, 6F58h, 601h
motion_6E9E label byte
    dw 0, 0, 0FFFFh
    dw 6F37h, 201h, 6F3Dh, 201h, 6F5Ch, 601h
motion_6EB0 label byte
    dw 0, 0, 88h
    dw 0, 101h, 0, 101h, 0, 101h
motion_6EC2 label byte
    dw 0, 0, 89h
    dw 0, 101h, 0, 101h, 0, 101h
motion_6ED4 label byte
    dw 0, 0, 8Ah
    dw 0, 101h, 0, 101h, 0, 101h
motion_6EE6 label byte
    dw 0, 0, 8Bh
    dw 0, 101h, 0, 101h, 0, 101h
motion_6EF8 label byte
    dw 0, 0, 0FFFFh
    dw 6F60h, 201h, 0, 201h, 0, 201h
motion_6F0A label byte
    dw 0, 0, 0FFFFh
    dw 6F71h, 201h, 0, 201h, 0, 201h
motion_6F1C label byte
    dw 0, 0, 0FFFFh
    dw 6F76h, 201h, 0, 201h, 0, 201h
    db 4, 5, 7Fh, 6, 7, 7Fh, 8, 9, 7Fh, 0Ah, 0Bh, 7Fh, 3, 3, 7Fh, 9 dup (3), 5, 6
    db 6 dup (0), 1, 2, 3, 4, 5, 6, 7, 8, 4, 7Fh, 7Bh, 14h, 0FFh, 79h, 7Bh, 14h, 0FFh
    db 79h, 78h, 0C8h, 32h, 0FFh, 0Dh, 0Eh, 0Fh, 0Eh, 0Fh, 0Eh, 0Fh, 0Eh, 0Fh, 0Dh, 0Ch
    db 0FEh, 7Fh, 11h, 12h, 13h, 10h, 7Fh, 15h, 16h, 17h, 14h, 7Fh
motion_6F7B label byte
    dw 0, 19h, 8Ch
    dw 0, 101h, 0, 101h, 0, 101h
motion_6F8D label byte
    dw 0, 0, 8Dh
    dw 0, 101h, 0, 101h, 0, 101h
motion_6F9F label byte
    dw 0, 14h, 8Eh
    dw 0, 101h, 0, 101h, 0, 101h
motion_6FB1 label byte
    dw 0, 3Ch, 8Fh
    dw 0, 101h, 0, 101h, 0, 101h
motion_6FC3 label byte
    dw 0, 1Eh, 90h
    dw 0, 101h, 0, 101h, 0, 101h
motion_6FD5 label byte
    dw 0, 1Eh, 91h
    dw 0, 101h, 0, 101h, 0, 101h
motion_6FE7 label byte
    dw 0FE70h, 1Eh, 92h
    dw 0, 101h, 0, 101h, 0, 101h
motion_6FF9 label byte
    dw 0FFFEh, 0, 93h
    dw 0, 101h, 0, 101h, 0, 101h
motion_700B label byte
    dw 0FFF2h, 0, 95h
    dw 0, 101h, 0, 101h, 0, 101h
motion_701D label byte
    dw 0FFFEh, 0, 96h
    dw 0, 101h, 0, 101h, 0, 101h
motion_702F label byte
    dw 0FFFEh, 0, 97h
    dw 0, 101h, 0, 101h, 0, 101h
motion_7041 label byte
    dw 0FFFEh, 0, 98h
    dw 0, 101h, 0, 101h, 0, 101h
motion_7053 label byte
    dw 0FFFDh, 0, 99h
    dw 0, 101h, 0, 101h, 0, 101h
motion_7065 label byte
    dw 0, 0, 9Ah
    dw 0, 101h, 0, 101h, 0, 101h
motion_7077 label byte
    dw 0FDA8h, 0, 9Bh
    dw 0, 101h, 0, 101h, 0, 101h
motion_7089 label byte
    dw 0FDA8h, 0, 9Ch
    dw 0, 101h, 0, 101h, 0, 101h
motion_709B label byte
    dw 0FDA8h, 0, 9Dh
    dw 0, 101h, 0, 101h, 0, 101h
motion_70AD label byte
    dw 0FDA8h, 0, 9Eh
    dw 0, 101h, 0, 101h, 0, 101h
motion_70BF label byte
    dw 0FE70h, 0Ah, 9Fh
    dw 0, 101h, 0, 101h, 0, 101h
motion_70D1 label byte
    dw 0, 0, 0FFFFh
    dw 70E3h, 201h, 0, 101h, 0, 101h
    db 30h, 2Fh, 7Fh
motion_70E6 label byte
    dw 0FF38h, 0, 0A0h
    dw 70F8h, 101h, 0, 101h, 0, 101h
    db 0FBh, 16h, 0FFh, 0FEh, 7Fh
motion_70FD label byte
    dw 0, 0, 0A1h
    dw 0, 101h, 0, 101h, 0, 101h
motion_710F label byte
    dw 0FF38h, 0, 0A3h
    dw 0, 101h, 0, 101h, 0, 101h
motion_7121 label byte
    dw 0FF38h, 0, 0A4h
    dw 0, 101h, 0, 101h, 0, 101h
motion_7133 label byte
    dw 0, 0, 0A5h
    dw 0, 101h, 0, 101h, 0, 101h
motion_7145 label byte
    dw 0, 0, 0FFFFh
    dw 7203h, 23Ch, 7224h, 23Ch, 723Dh, 23Ch
motion_7157 label byte
    dw 0, 0, 0ACh
    dw 0, 101h, 0, 101h, 0, 101h
motion_7169 label byte
    dw 0, 0, 0ADh
    dw 0, 101h, 0, 101h, 0, 101h
motion_717B label byte
    dw 0, 0, 0AAh
    dw 0, 101h, 0, 101h, 0, 101h
motion_718D label byte
    dw 0, 0, 0ABh
    dw 0, 101h, 0, 101h, 0, 101h
motion_719F label byte
    dw 0, 0, 0A8h
    dw 0, 101h, 0, 101h, 0, 101h
motion_71B1 label byte
    dw 0, 0, 0A9h
    dw 0, 101h, 0, 101h, 0, 101h
motion_71C3 label byte
    dw 0, 0, 0A7h
    dw 0, 101h, 0, 101h, 0, 101h
motion_71D5 label byte
    dw 0, 0, 0FFFFh
    dw 7256h, 201h, 0, 201h, 0, 201h
motion_71E7 label byte
    dw 0, 0, 0FFFFh
    dw 71F9h, 201h, 0, 201h, 0, 201h
    db 78h, 28h, 28h, 0FBh, 12h, 7Bh, 8, 0FBh, 12h, 7Fh, 0FFh, 20h, 21h, 22h, 23h, 24h
    db 0FBh, 13h, 25h, 24h, 25h, 24h, 25h, 24h, 26h, 27h, 28h, 0FBh, 4, 29h, 27h, 28h
    db 0FBh, 4, 29h, 27h, 28h, 0FBh, 4, 29h, 27h, 28h, 7Ch
    db 0, 0FEh, 0, 0, 0FFh, 0FBh, 6 dup (0), 0F4h, 0ECh, 0F1h, 0F7h, 0EFh, 0F2h, 0F7h
    db 0EFh, 0F2h, 0F7h, 0EFh, 0F2h, 7Ch
    db 0, 0FFh, 0, 0, 2, 0F6h, 6 dup (0), 11h, 0FEh, 4, 0FEh, 0FCh, 6, 0FEh, 0FCh, 6
    db 0FEh, 0FCh, 6, 7Ch, 5Fh, 60h, 61h, 62h, 63h, 64h, 5Fh, 5Fh, 60h, 61h, 63h, 64h
    db 5Fh, 5Fh, 60h, 61h, 63h, 61h, 63h, 61h, 63h, 61h, 63h, 64h, 5Fh, 7Fh
motion_7270 label byte
    dw 0, 0, 0FFFFh
    dw 7294h, 101h, 0, 101h, 0, 101h
motion_7282 label byte
    dw 0, 0, 0FFFFh
    dw 729Ah, 101h, 0, 101h, 0, 101h
    db 78h, 14h, 0Ah, 0FBh, 0Fh, 7Fh, 78h, 14h, 0Ah, 0FBh, 10h, 7Fh
motion_72A0 label byte
    dw 0, 14h, 0AEh
    dw 0, 101h, 0, 101h, 0, 101h
motion_72B2 label byte
    dw 0C8h, 0, 0FFFFh
    dw 72C4h, 101h, 72D4h, 101h, 72DFh, 101h
    db 78h, 3Ch, 1Eh, 0FBh, 11h, 0FFh, 8, 9, 0Ah, 0Bh, 0Ch, 0Dh, 0Eh, 0FEh, 7, 7Fh, 0
    db 0E9h, 0EEh, 0F7h, 0FBh, 0, 1, 2, 34h, 0, 7Fh, 0, 8, 12h, 5, 0F4h, 0F7h, 0FDh, 0FDh
    db 0FCh, 0, 7Fh
motion_72EA label byte
    dw 0FF38h, 0, 0FFFFh
    dw 72FCh, 428h, 7302h, 428h, 7306h, 428h
    db 0FBh, 7, 1, 2, 3, 7Ch
    db 1, 1, 2, 7Ch, 7, 2, 2, 7Ch
motion_730A label byte
    dw 0FF38h, 0, 0FFFFh
    dw 731Ch, 201h, 0, 201h, 0, 201h
    db 0F7h, 3, 1, 7Fh
motion_7320 label byte
    dw 0FF38h, 0, 0AFh
    dw 0, 201h, 0, 201h, 0, 201h
motion_7332 label byte
    dw 0C8h, 0, 0FFFFh
    dw 7368h, 201h, 0, 201h, 0, 201h
motion_7344 label byte
    dw 0FF38h, 0, 0FFFFh
    dw 7368h, 201h, 0, 201h, 0, 201h
motion_7356 label byte
    dw 0FF38h, 0, 0FFFFh
    dw 736Ch, 201h, 0, 201h, 0, 201h
    db 0F7h, 4, 1, 7Fh, 0F7h, 3, 6, 7Fh
motion_7370 label byte
    dw 0, 63h, 0B0h
    dw 0, 201h, 0, 201h, 0, 201h
motion_7382 label byte
    dw 3Bh, 0, 0FFFFh
    dw 7394h, 201h, 0, 201h, 0, 201h
    db 0F7h, 3, 5, 7Fh
motion_7398 label byte
    dw 0FC19h, 0, 0B1h
    dw 0, 201h, 0, 201h, 0, 201h
motion_73AA label byte
    dw 0FC19h, 0, 0FFFFh
    dw 73BCh, 101h, 0, 101h, 0, 101h
    db 7Bh, 22h, 0FFh, 7Eh, 0C2h, 73h, 4, 5, 6, 7, 8, 9, 0Ah, 0Bh, 0Ch, 3, 7Fh
motion_73CD label byte
    dw 0, 0, 0FFFFh
    dw 7403h, 201h, 7415h, 201h, 7424h, 201h
motion_73DF label byte
    dw 0, 0, 0FFFFh
    dw 0, 101h, 7433h, 101h, 0, 101h
motion_73F1 label byte
    dw 0, 0, 0FFFFh
    dw 0, 101h, 7459h, 101h, 0, 101h
    db 1, 2, 3, 4, 5, 7Bh, 5, 6, 7Bh, 0Ah, 7, 7, 8, 0FBh, 0Fh, 9, 0FCh, 7Ch
    db 0FCh, 0, 0FFh, 0, 2, 7Bh, 5, 0, 7Bh, 0Ah, 1, 0, 0FDh, 0, 7Ch
    db 27h, 1Ah, 13h, 2, 1, 7Bh, 5, 0, 7Bh, 0Ah, 2, 0, 0FDh, 0E5h, 7Ch
    db 16 dup (0Ah), 0F8h, 0FCh, 0FEh, 0FFh, 0, 1, 2, 4, 8, 0FCh, 0FEh, 0FFh, 0, 1, 2, 4
    db 0FEh, 0FFh, 0, 1, 2, 7Ch
    db 16 dup (0F6h), 8, 4, 2, 1, 0, 0FFh, 0FEh, 0FCh, 0F8h, 4, 2, 1, 0, 0FFh, 0FEh, 0FCh
    db 2, 1, 0, 0FFh, 0FEh, 7Ch
    db 0, 0, 0
