; DS:B55Ch   Keyboard translation, menus, save slots, glyphs and end credits

menu_key_ascii label byte
    db 0
    db 1Bh
    db '1234567890-=', 0
    db 0
    db 'QWERTYUIOP[]', 0Dh, 0
    db 'ASDFGHJKL;''`', 0
    db '#ZXCVBNM,./', 73 dup (0)
file_menu_dat label byte
    db 'menu.dat', 0
file_icons_spr label byte
    db 'icons.spr', 0
file_font_spr label byte
    db 'font.spr', 0
save_file_name label byte
    db 'curse.sav', 0
    db 0
state_B602 label byte
    db 0
state_B603 label byte
    dw 0
state_B605 label byte
    dw 0
state_B607 label byte
    db 0
selected_icon label byte
    dw 0
selected_x label byte
    dw 0
menu_callbacks label byte
    dw 0
state_B60E label byte
    dw 0
state_B610 label byte
    db 16 dup (0)
menu_inventory label byte
    db 20 dup (0FFh)
state_B634 label byte
    dw 0
item_callback label byte
    dw 0
state_B638 label byte
    dw 0FFFFh
state_B63A label byte
    dw 0
state_B63C label byte
    dw 0
state_B63E label byte
    ; Three VGA ramps for the flashing selection border.
    level = 7
    rept 8
        db level, 0, 0
        level = level + 8
    endm
    level = 7
    rept 8
        db 0, level, 0
        level = level + 8
    endm
    level = 7
    rept 8
        db 0, 0, level
        level = level + 8
    endm

menu_handlers label byte
    dw offset menu_root    ; icon 00
    dw offset menu_world    ; icon 01
    dw offset menu_options    ; icon 02
    dw offset menu_action_03    ; icon 03
    dw offset menu_items    ; icon 04
    dw offset menu_action_05    ; icon 05
    dw offset menu_action_06    ; icon 06
    dw offset menu_action_07    ; icon 07
    dw offset menu_action_08    ; icon 08
    dw offset menu_action_09    ; icon 09
    dw offset load_game_menu    ; icon 10
    dw offset save_game_menu    ; icon 11
    dw offset delete_game_menu    ; icon 12
    dw offset cancel_action    ; icon 13
    dw offset cancel_action    ; icon 14
    dw offset menu_option    ; icon 15
    dw offset menu_option    ; icon 16
    dw offset menu_option    ; icon 17
    dw offset menu_option    ; icon 18
    dw offset menu_option    ; icon 19
    dw offset menu_option    ; icon 20
    dw offset menu_option    ; icon 21
    dw offset menu_option    ; icon 22
state_B6B4 label byte
    db 2Dh, 2Ah, 1Eh, 35 dup (0FFh), 1Fh, 0FFh, 0FFh, 0FFh, 0FFh, 2Ch, 0FFh, 1Bh, 0FFh
    db 0FFh, 20h, 21h, 22h, 23h, 24h, 25h, 26h, 27h, 28h, 29h, 1Ah, 0FFh, 0FFh, 0FFh
    db 0FFh, 2Bh, 0FFh, 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 0Ah, 0Bh, 0Ch, 0Dh, 0Eh, 0Fh, 10h
    db 11h, 12h, 13h, 14h, 15h, 16h, 17h, 18h, 19h, 1Ch, 0FFh, 1Dh, 41h, 42h, 43h, 44h
    db 45h, 46h, 47h, 48h, 49h, 4Ah, 4Bh, 4Ch, 4Dh, 4Eh, 4Fh, 50h, 51h, 52h, 53h, 54h
    db 55h, 56h, 57h, 58h, 59h, 5Ah, 3Ah, 2Dh, 5Bh, 5Dh, 0FFh, 26h, 30h, 31h, 32h, 33h
    db 34h, 35h, 36h, 37h, 38h, 39h, 0FFh, 3Fh, 2Bh, 0FFh
memory_error label byte
    db 'OUT OF MEMORY', 0FEh
    db 58h, 0B7h, 4, 0B8h, 0BAh, 0B8h, 0Bh, 0B9h, 0FFh
    db 0FFh
    db 0D8h, 0
    db 50h, 0
score_text label byte
    db 'YOUR SCORE IS         000', 0FFh
    db 'PERCENTAGE COMPLETE', 9
    db '  000', 0FFh
    db 25 dup (2Dh), 0FFh
credits label byte
    db 'ENCHANTIA CREDITS:-', 0FFh
    db 19 dup (2Dh), 0FFh
    db ' 8086 CODE - IAN SABINE', 0FFh
    db '68000 CODE - ROBERT TOONE', 0FEh
    db 0E0h, 0
    db 50h, 0
    db 'GRAPHICS - BILLY ALLISON', 0FFh
    db '         - STUART ATKINSON', 0FFh
    db 25 dup (2Dh), 0FFh
    db ' BACKGROUNDS - ROLF MOHR', 0FFh
    db 25 dup (2Dh), 0FFh
    db '  SOUND - MARTIN IVESON', 0FFh
    db '        - DAVID PRIDMORE', 0FEh
    db 0C0h, 0
    db 46h, 0
    db 'GAME DESIGN AND PUZZLE', 0FFh
    db ' CREATION:-', 0FFh
    db 0FFh
    db '  ROB TOONE', 0FFh
    db '   IAN SABINE', 0FFh
    db '    CHRIS LONG', 0FEh
    db 90h, 0
    db 32h, 0
    db '    THANKS', 0FFh
    db '  TO THE LADS', 0FFh
    db 'FOR ALL THE HELP', 0FFh
    db ' AND CRITICISM.', 0FEh
load_caption label byte
    db 'LOAD GAME :-', 0FFh
    db '              ', 0FFh
    db '              ', 0FFh
    db '              ', 0FFh
    db '              ', 0FFh
    db '              ', 0FFh
    db '              ', 0FFh
    db '              ', 0FFh
    db '              ', 0FFh
    db 0FEh
save_caption label byte
    db 'SAVE GAME :-', 0FFh
    db '              ', 0FFh
    db '              ', 0FFh
    db '              ', 0FFh
    db '              ', 0FFh
    db '              ', 0FFh
    db '              ', 0FFh
    db '              ', 0FFh
    db '              ', 0FFh
    db 0FEh
    db '              SAVE GAME :-', 0FFh
    db ' A B C D E F G', 0FFh
    db ' H I J K L M N', 0FFh
    db ' O P Q R S T U', 0FFh
    db ' V W X Y Z 0 1', 0FFh
    db ' 2 3 4 5 6 7 8', 0FFh
    db ' 9 ', 0
    db ' & + ? ', 1, 20h, 2, 0FFh
    db '              ', 0FFh
    db 5Bh
lookup_BADA label byte
    db 13 dup (2Dh), 5Dh, 0FEh
delete_caption label byte
    db 'DELETE GAME :-', 0FFh
    db '              ', 0FFh
    db '              ', 0FFh
    db '              ', 0FFh
    db '              ', 0FFh
    db '              ', 0FFh
    db '              ', 0FFh
    db '              ', 0FFh
    db '              ', 0FFh
    db 0FEh
    db 0FFh
no_files label byte
    db 'NO FILES', 0FEh
    db '[ NOT USED ] ', 0FEh
    db 135 dup (0FEh)
