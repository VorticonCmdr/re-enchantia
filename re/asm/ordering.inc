; DS:BC10h   Interface records and initial actor sort keys

menu_sprite label byte
    dw 24, 24
    dw plane_three - menu_pixels, plane_two - menu_pixels, plane_one - menu_pixels

; Each line is a row. A negative count skips transparent pixels, a positive
; count introduces that many palette indices and zero ends the row.
menu_pixels label byte
    db 1, 0, -2, 1, 0, 0
    db 0
    db -1, 2, 0, 0, -1, 2, 0, 0, 0
    db 0
    db -1, 2, 0, 0, -1, 2, 0, 0, 0
    db 0
    db 1, 0, -2, 1, 0, 0
    db 0
    db -1, 2, 0, 0, -1, 2, 0, 0, 0
    db 0
    db -1, 2, 0, 0, -1, 2, 0, 0, 0
    db 0
    db 1, 0, -2, 1, 0, 0
    db 0
    db -1, 2, 0, 0, -1, 2, 0, 0, 0
    db 0
    db -1, 2, 0, 0, -1, 2, 0, 0, 0
    db 0
    db 1, 0, -2, 1, 0, 0
    db 0
    db -1, 2, 0, 0, -1, 2, 0, 0, 0
    db 0
    db -1, 2, 0, 0, -1, 2, 0, 0, 0
    db 0

plane_one label byte
    db 0
    db 2, 0, 0, -1, 2, 0, 0, 0
    db 0
    db -2, 1, 0, -2, 1, 0, 0
    db 0
    db 2, 0, 0, -1, 2, 0, 0, 0
    db 0
    db 2, 0, 0, -1, 2, 0, 0, 0
    db 0
    db -2, 1, 0, -2, 1, 0, 0
    db 0
    db 2, 0, 0, -1, 2, 0, 0, 0
    db 0
    db 2, 0, 0, -1, 2, 0, 0, 0
    db 0
    db -2, 1, 0, -2, 1, 0, 0
    db 0
    db 2, 0, 0, -1, 2, 0, 0, 0
    db 0
    db 2, 0, 0, -1, 2, 0, 0, 0
    db 0
    db -2, 1, 0, -2, 1, 0, 0
    db 0
    db 2, 0, 0, -1, 2, 0, 0, 0

plane_two label byte
    db -1, 1, 0, -2, 1, 0, 0
    db 0
    db 1, 0, -1, 2, 0, 0, -1, 1, 0, 0
    db 0
    db 1, 0, -1, 2, 0, 0, -1, 1, 0, 0
    db 0
    db -1, 1, 0, -2, 1, 0, 0
    db 0
    db 1, 0, -1, 2, 0, 0, -1, 1, 0, 0
    db 0
    db 1, 0, -1, 2, 0, 0, -1, 1, 0, 0
    db 0
    db -1, 1, 0, -2, 1, 0, 0
    db 0
    db 1, 0, -1, 2, 0, 0, -1, 1, 0, 0
    db 0
    db 1, 0, -1, 2, 0, 0, -1, 1, 0, 0
    db 0
    db -1, 1, 0, -2, 1, 0, 0
    db 0
    db 1, 0, -1, 2, 0, 0, -1, 1, 0, 0
    db 0
    db 1, 0, -1, 2, 0, 0, -1, 1, 0, 0
    db 0

plane_three label byte
    db 0
    db -1, 2, 0, 0, -1, 2, 0, 0, 0
    db 0
    db 1, 0, -2, 1, 0, 0
    db 0
    db -1, 2, 0, 0, -1, 2, 0, 0, 0
    db 0
    db -1, 2, 0, 0, -1, 2, 0, 0, 0
    db 0
    db 1, 0, -2, 1, 0, 0
    db 0
    db -1, 2, 0, 0, -1, 2, 0, 0, 0
    db 0
    db -1, 2, 0, 0, -1, 2, 0, 0, 0
    db 0
    db 1, 0, -2, 1, 0, 0
    db 0
    db -1, 2, 0, 0, -1, 2, 0, 0, 0
    db 0
    db -1, 2, 0, 0, -1, 2, 0, 0, 0
    db 0
    db 1, 0, -2, 1, 0, 0
    db 0
    db -1, 2, 0, 0, -1, 2, 0, 0, 0

actor_order label byte
    dw 0
first_actor_ptr label byte
    dw offset player_slot
    dw 0
    dw offset actor_02
    dw 0
    dw offset actor_03
    dw 0
    dw offset actor_04
    dw 0
    dw offset actor_05
    dw 0
    dw offset actor_06
    dw 0
    dw offset actor_07
    dw 0
    dw offset actor_08
    dw 0
    dw offset actor_09
    dw 0
    dw offset actor_10
    dw 0
    dw offset actor_11
    dw 0
    dw offset actor_12
    dw 0
    dw offset actor_13
    dw 0
    dw offset actor_14
    dw 0
    dw offset actor_15
    dw 0
    dw offset actor_16
    dw 0
    dw offset actor_17
    dw 0
    dw offset actor_18
    dw 0
    dw offset actor_19
    dw 0
    dw offset actor_20
    dw 0
    dw offset actor_21
    dw 0
    dw offset actor_22
    dw 0
    dw offset actor_23
    dw 0
    dw offset actor_24
    dw 0
    dw offset actor_25
    dw 0
    dw offset actor_26
    dw 0
    dw offset actor_27
    dw 0
    dw offset actor_28
    dw 0
    dw offset actor_29
    dw 0
    dw offset actor_30
    dw 0
    dw offset actor_31
    dw 0
    dw offset actor_32
    dw 0
    dw offset actor_33
    dw 0
    dw offset actor_34
    dw 0
    dw offset actor_35
    dw 0
    dw offset actor_36
    dw 0
    dw offset actor_37
    dw 0
    dw offset actor_38
    dw 0
    dw offset actor_39
    dw 0
    dw offset actor_40
    dw 0
    dw offset actor_41
    dw 0
    dw offset actor_42
    dw 0
    dw offset actor_43
    dw 0
    dw offset actor_44
    dw 0
    dw offset actor_45
    dw 0
    dw offset actor_46
    dw 0
    dw offset actor_47
    dw 0
    dw offset actor_48
    dw 0
    dw offset actor_49
    dw 0
    dw offset actor_50
    dw 0
    dw offset actor_51
    dw 0
    dw offset actor_52
    dw 0
    dw offset actor_53
    dw 0
    dw offset actor_54
    dw 0
    dw offset actor_55
    dw 0
    dw offset actor_56
    dw 0
    dw offset actor_57
    dw 0
    dw offset actor_58
    dw 0
    dw offset actor_59
    dw 0
    dw offset actor_60
    dw 0
    dw offset actor_61
    dw 0
    dw offset actor_62
    dw 0
    dw offset actor_63
    dw 0
    dw offset actor_64
    dw 0
    dw offset actor_65
    dw 0
    dw offset actor_66
    dw 0
    dw offset actor_67
    dw 0
    dw offset actor_68
    dw 0
    dw offset actor_69
