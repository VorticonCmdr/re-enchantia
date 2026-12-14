; DS:5225h   Inventory, icon attributes and the directory of object lists

inventory label byte
    dw 0FFFFh
state_5227 label byte
    dw 0FFFFh
state_5229 label byte
    dw 0FFFFh
state_522B label byte
    dw 0FFFFh
state_522D label byte
    dw 0FFFFh
state_522F label byte
    dw 0FFFFh
state_5231 label byte
    dw 0FFFFh
state_5233 label byte
    dw 0FFFFh
state_5235 label byte
    dw 0FFFFh
state_5237 label byte
    dw 0FFFFh
inventory_state label byte
    dw 1
state_523B label byte
    dw 0
state_523D label byte
    db 16 dup (0FFh)
item_icons label byte
    db 1
state_524E label byte
    db 1Ah, 3, 1Bh, 1, 1Ch, 3, 1Dh, 1, 1Eh, 3, 1Fh, 3, 20h, 1, 21h, 1, 1Eh, 3, 1Fh, 3
    db 22h, 3, 22h, 3, 22h, 3, 22h, 3, 22h, 1, 23h, 1, 24h, 3, 25h, 3, 26h, 1, 27h, 1
    db 28h, 1, 29h, 1, 2Ah, 3, 2Bh, 1, 2Ch, 1, 2Dh, 3, 1Fh, 3, 2Eh, 3, 2Fh, 3, 30h, 3
    db 2Fh, 3, 30h, 3, 2Fh, 3, 30h, 3, 2Eh, 3, 2Fh, 1, 33h, 3, 24h, 3, 30h, 3, 2Eh, 3
    db 2Fh, 3, 2Eh, 3, 30h, 3, 2Eh, 3, 30h, 3, 2Fh, 3, 2Eh, 3, 1Fh, 1, 34h, 3, 27h, 1
    db 36h, 3, 37h, 3, 38h, 3, 39h, 1, 3Bh, 1, 3Ah
state_52BD label byte
    dw 3C03h
state_52BF label byte
    db 1, 3Dh, 1, 36h, 4, 35h, 1, 3Eh
state_52C7 label byte
    db 3, 3Fh, 1, 48h, 1, 40h, 3, 42h, 1, 48h, 1, 48h, 1, 48h, 1, 48h, 1, 41h, 1, 47h, 1
    db 43h, 1, 44h, 1, 45h, 1, 46h, 3, 49h, 3, 37h, 1, 4Dh, 1, 9Ah, 3, 4Fh, 1, 65h, 1
    db 64h, 1, 4Ch, 1, 4Ah, 1, 4Bh, 1, 58h, 3, 6Fh, 3, 5Eh, 1, 34h, 1, 34h, 1, 34h, 1
    db 34h, 1, 36h, 1, 30h, 1, 2Eh, 3, 51h, 1, 57h, 1, 55h, 1, 5Fh, 3
state_5314 label byte
    db 90h, 3, 60h, 3, 5Ah, 1, 61h, 1, 52h, 1, 62h, 3, 59h, 3, 59h, 1, 91h, 3, 56h, 3
    db 5Dh, 3, 72h, 3, 53h, 3, 54h, 1, 63h, 1, 5Ch, 3, 6Eh, 1, 7Fh
state_5337 label byte
    dw 3C03h
state_5339 label byte
    db 3, 3Ch, 3, 5Bh, 3, 70h, 3, 73h, 1, 34h, 1, 1Eh, 3, 74h, 3, 3Ch, 1, 67h, 3, 6Dh, 3
    db 69h, 1, 66h, 3, 68h, 3, 6Ah, 3, 6Bh, 1, 8Fh, 3, 81h, 1, 7Ch
    db 1, 8Eh, 1, 9Ch, 1, 9Dh, 1, 9Eh, 3, 8Dh, 3, 87h, 1, 80h, 1, 83h, 3, 82h
state_536F label byte
    db 3, 8Bh, 1, 7Bh, 3, 7Dh, 1, 7Ah, 3, 8Ah
state_5379 label byte
    db 3, 89h, 3, 88h, 3, 7Eh
state_537F label byte
    dw 8603h
state_5381 label byte
    db 3, 8Eh, 1, 77h, 1, 77h, 1, 77h, 1, 77h, 1, 79h, 4, 78h, 3, 84h, 3, 85h, 3, 8Ch, 3
    db 76h, 3, 92h, 1, 9Bh, 3, 96h, 3, 98h, 3, 99h, 3, 93h, 3, 97h, 1, 94h, 3, 95h, 1
    db 0A0h, 3, 9Fh
state_53AD label byte
    db 0, 0A1h, 1, 0A2h
state_53B1 label byte
    dw 27A7h
objects_backup_seg label byte
    dw 0
room_objects label byte
    dw offset initial_objects, offset objects_01, offset objects_02
    dw offset objects_03, offset objects_04, offset objects_05
    dw offset objects_06, offset objects_07, offset objects_08
state_53C7 label byte
    dw offset objects_09, offset objects_10, offset objects_11
    dw offset objects_12, offset objects_13, offset objects_14
    dw offset objects_15, offset objects_16, offset objects_17
    dw offset objects_18, offset objects_19, offset objects_20
    dw offset objects_21, offset objects_22, offset objects_23
    dw offset objects_24, offset objects_25, offset objects_26
    dw offset objects_27, offset objects_28, offset objects_29
    dw offset objects_30, offset objects_31, offset objects_32
    dw offset objects_33, offset objects_34, offset objects_35
    dw offset objects_36, offset objects_37, offset objects_38
    dw offset objects_39, offset objects_40, offset objects_41
    dw offset objects_42, offset objects_43, offset objects_44
    dw offset objects_45, offset objects_46, offset objects_47
    dw offset objects_48, offset objects_49, offset objects_50
    dw offset objects_51, offset objects_52, offset objects_53
    dw offset objects_54, offset objects_55, offset objects_56
    dw offset objects_57, offset objects_58, offset objects_59
    dw offset objects_60, offset objects_61, offset objects_62
    dw offset objects_63, offset objects_64, offset objects_65
    dw offset objects_66, offset objects_67, offset objects_68
    dw offset objects_69, offset objects_70, offset objects_71
    dw offset objects_72, offset objects_73, offset objects_74
    dw offset objects_74, offset objects_74, offset objects_77
