; DS:0000h   Keyboard translation, PSP, working rectangles, resource paths and configuration

key_ascii label byte
    db 0
    db 1Bh
    db '1234567890-=', 0
    db 0
    db 'QWERTYUIOP[]', 0Dh, 0
    db 'ASDFGHJKL;''`', 0
    db '#ZXCVBNM,./', 73 dup (0)
    db 80h, 0
psp_segment label byte
    dw 0
data_directory label byte
    db 'DATA', 0
parent_directory label byte
    db '..', 0
pause_caption label byte
    db 78h, 0
    db 14h, 0
    db ' GAME PAUSED', 0FEh
queued_motion label byte
    dw 0
state_009E label byte
    dw 101h
state_00A0 label byte
    dw 0
state_00A2 label byte
    dw 0
state_00A4 label byte
    dw 0
state_00A6 label byte
    dw 0
state_00A8 label byte
    dw 101h
state_00AA label byte
    db 0, 0, 0, 0
state_00AE label byte
    dw 0
state_00B0 label byte
    dw 0
state_00B2 label byte
    dw 101h
state_00B4 label byte
    db 0, 0, 0, 0
state_00B8 label byte
    dw 0
state_00BA label byte
    dw 0
state_00BC label byte
    dw 101h
state_00BE label byte
    db 0, 0, 0, 0
state_00C2 label byte
    dw 0
state_00C4 label byte
    dw 0
state_00C6 label byte
    dw 101h
state_00C8 label byte
    db 6 dup (0)
    dw 65 dup (0, 101h, 0, 0, 0)
page_a_rects label byte
    db 702 dup (0)
page_b_rects label byte
    db 702 dup (0)
file_sprites_pal label byte
    db 'sprites.pal', 0
file_mouse_spr label byte
    db 'mouse.spr', 0
file_std_brd label byte
    db 'std.brd', 0
file_title_pal label byte
    db 'title.pal', 0
file_title_dat label byte
    db 'title.dat', 0
file_core_pal label byte
    db 'core.pal', 0
file_core_dat label byte
    db 'core.dat', 0
brad_files label byte
    dw offset file_mana_brd, offset file_dig_brd, offset file_plok_brd
    dw offset file_splat_brd, offset file_fall_brd, offset file_plunge_brd
    dw offset file_shock_brd, offset file_turtle_brd, offset file_prod_brd
    dw offset file_jump_brd, offset file_plug_brd, offset file_emerge_brd
    dw offset file_pushbutn_brd, offset file_flick_brd, offset file_lookhole_brd
    dw offset file_hathit_brd, offset file_country1_brd, offset file_swipe_brd
    dw offset file_opencurt_brd, offset file_change_brd, offset file_small_brd
    dw offset file_frog_brd, offset file_remote_brd, offset file_lost_brd
    dw offset file_snow_brd, offset file_grave_brd, offset file_graveyd_brd
    dw offset file_castle_brd, offset file_final_brd
file_mana_brd label byte
    db 'mana.brd', 0
file_dig_brd label byte
    db 'dig.brd', 0
file_plok_brd label byte
    db 'plok.brd', 0
file_splat_brd label byte
    db 'splat.brd', 0
file_fall_brd label byte
    db 'fall.brd', 0
file_plunge_brd label byte
    db 'plunge.brd', 0
file_shock_brd label byte
    db 'shock.brd', 0
file_turtle_brd label byte
    db 'turtle.brd', 0
file_prod_brd label byte
    db 'prod.brd', 0
file_jump_brd label byte
    db 'jump.brd', 0
file_plug_brd label byte
    db 'plug.brd', 0
file_emerge_brd label byte
    db 'emerge.brd', 0
file_pushbutn_brd label byte
    db 'pushbutn.brd', 0
file_flick_brd label byte
    db 'flick.brd', 0
file_lookhole_brd label byte
    db 'lookhole.brd', 0
file_hathit_brd label byte
    db 'hathit.brd', 0
file_country1_brd label byte
    db 'country1.brd', 0
file_swipe_brd label byte
    db 'swipe.brd', 0
file_opencurt_brd label byte
    db 'opencurt.brd', 0
file_change_brd label byte
    db 'change.brd', 0
file_small_brd label byte
    db 'small.brd', 0
file_frog_brd label byte
    db 'frog.brd', 0
file_remote_brd label byte
    db 'remote.brd', 0
file_lost_brd label byte
    db 'lost.brd', 0
file_snow_brd label byte
    db 'snow.brd', 0
file_grave_brd label byte
    db 'grave.brd', 0
file_graveyd_brd label byte
    db 'graveyd.brd', 0
file_castle_brd label byte
    db 'castle.brd', 0
file_final_brd label byte
    db 'final.brd', 0
    db 9, 7Eh, 97h, 0Ah, 12h, 7Eh, 8Eh, 0Ah, 80h, 7Eh, 0A9h, 0Ah, 0, 7Eh, 0A0h, 0Ah, 1, 2
    db 3, 4, 5, 6, 7, 8, 7Fh, 81h, 82h, 83h, 84h, 85h, 86h, 87h, 88h, 7Fh, 0Ah, 0Bh, 0Ch
    db 0Dh, 0Eh, 0Fh, 10h, 11h, 7Fh, 13h, 14h, 15h, 16h, 17h, 18h, 19h, 1Ah, 7Fh, 4, 7Fh
    db 0FCh, 7Fh, 2, 7Fh, 0FEh, 7Fh, 2, 7Fh, 0FEh, 7Fh, 1, 7Fh, 0FFh, 7Fh, 2, 7Fh, 0FEh
    db 7Fh, 2, 0, 7Fh, 0FEh, 0, 7Fh, 1, 0FFh, 7Fh, 0, 7Ch
state_0AD1 label byte
    db 1
state_0AD2 label byte
    db 0
config_option_ad3 label byte
    db 0
config_option_ad4 label byte
    db 0
input_device label byte
    db 0
config_option_ad6 label byte
    db 1
motion_track_x label byte
    db 0, 0, 0, 1, 2
motion_track_y label byte
    db 0, 0, 0, 1, 2
motion_frames label byte
    db 0, 0, 0, 1, 2
state_0AE6 label byte
    dw 0
state_0AE8 label byte
    dw 0
state_0AEA label byte
    dw 0
state_0AEC label byte
    db 0
state_0AED label byte
    dw 0
scene_palette label byte
    db 256 * 3 dup (0)
state_0DEF label byte
    db 0
state_0DF0 label byte
    dw 0
state_0DF2 label byte
    db 0, 0, 0, 0
state_0DF6 label byte
    dw 0
state_0DF8 label byte
    dw 0
state_0DFA label byte
    dw 0
state_0DFC label byte
    db 0
curse_config_filename label byte
    db 'curse.cfg', 0
intro_music_name label byte
    db 'curse.rs5', 0
standard_sounds label byte
    db 'std.sfx', 0
