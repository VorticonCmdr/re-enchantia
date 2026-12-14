; DS:7482h   Layout indices, counted lists of map strips and room assets

layout_indices label byte
    dw 1, 2, 0, 3, 8, 5, 9, 6
    dw 4, 10, 5, 7, 11, 12, 6, 13
    dw 14, 4, 4, 5, 6, 6, 7, 7
    dw 15, 16, 21, 24, 18, 19, 20, 21
    dw 22, 23, 17, 24, 25, 17, 26, 27
    dw 17, 28, 29, 17, 18, 18, 19, 30
    dw 20, 20, 21, 21, 35, 33, 32, 34
    dw 33, 32, 35, 34, 34, 35, 36, 33
    dw 37, 32, 38, 35, 39, 16, 32, 33
    dw 31, 27, 43, 41, 40, 42, 41, 43
    dw 42, 44, 45, 46, 47, 46, 48, 47
    dw 49, 48, 56, 50, 47, 51, 47, 52
    dw 48, 53, 48, 54, 49, 55, 49, 57
    dw 58, 59, 60, 63, 61, 62, 58, 24
    dw 64, 65, 77, 65, 66, 67, 68, 69
    dw 70, 69, 71, 69, 72, 73
strip_directory label byte
    dw offset strips_7648, offset strips_76E0, offset strips_7648
    dw offset strips_7707, offset strips_7685, offset strips_773A
    dw offset strips_773A, offset strips_7685, offset strips_7648
    dw offset strips_7648, offset strips_7648, offset strips_7648
    dw offset strips_761C, offset strips_7648, offset strips_7648
    dw offset strips_7648, offset strips_7648, offset strips_7648
    dw offset strips_7648, offset strips_7661, offset strips_7661
    dw offset strips_7661, offset strips_7648, offset strips_761C
    dw offset strips_763D, offset strips_761C, offset strips_7632
    dw offset strips_761C, offset strips_7648, offset strips_761C
    dw offset strips_775F, offset strips_7627, offset strips_7685
    dw offset strips_7685, offset strips_7648, offset strips_769A
    dw offset strips_7648, offset strips_763D, offset strips_7648
    dw offset strips_7648, offset strips_77A3, offset strips_77CB
    dw offset strips_77F1, offset strips_7816, offset strips_783A
    dw offset strips_7648, offset strips_7648, offset strips_7648
    dw offset strips_7648, offset strips_7648, offset strips_7648
    dw offset strips_7648, offset strips_7648, offset strips_7648
    dw offset strips_7648, offset strips_7648, offset strips_7648
    dw offset strips_7648, offset strips_7648, offset strips_7648
    dw offset strips_7648, offset strips_7648, offset strips_7648
    dw offset strips_7648, offset strips_761C, offset strips_7671
    dw offset strips_7648, offset strips_7671, offset strips_7648
    dw offset strips_7648, offset strips_7648, offset strips_7653
    dw offset strips_7661, offset strips_7648, offset strips_7648
    dw offset strips_7648, offset strips_7648, offset strips_7671
    dw offset strips_76B9
strips_761C label byte
    db 10     ; strip count
    db 0FFh, 0FFh, 0FFh, 0, 1, 2, 3, 0FFh, 0FFh, 0FFh
strips_7627 label byte
    db 10     ; strip count
    db 0FFh, 0FFh, 0, 1, 2, 3, 4, 5, 0FFh, 0FFh
strips_7632 label byte
    db 10     ; strip count
    db 0FFh, 0, 1, 2, 3, 4, 5, 6, 0FFh, 0FFh
strips_763D label byte
    db 10     ; strip count
    db 0FFh, 0, 1, 2, 3, 4, 5, 6, 7, 0FFh
strips_7648 label byte
    db 10     ; strip count
    db 0, 1, 2, 3, 4, 5, 6, 7, 8, 9
strips_7653 label byte
    db 13     ; strip count
    db 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 0Ah, 0Bh, 0Ch
strips_7661 label byte
    db 15     ; strip count
    db 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 0Ah, 0Bh, 0Ch, 0Dh, 0Eh
strips_7671 label byte
    db 19     ; strip count
    db 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 0Ah, 0Bh, 0Ch, 0Dh, 0Eh, 0Fh, 10h, 11h, 12h
strips_7685 label byte
    db 20     ; strip count
    db 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 0Ah, 0Bh, 0Ch, 0Dh, 0Eh, 0Fh, 10h, 11h, 12h, 13h
strips_769A label byte
    db 30     ; strip count
    db 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 0Ah, 0Bh, 0Ch, 0Dh, 0Eh, 0Fh, 10h, 11h, 12h, 13h
    db 14h, 15h, 16h, 17h, 18h, 19h, 1Ah, 1Bh, 1Ch, 1Dh
strips_76B9 label byte
    db 38     ; strip count
    db 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 0Ah, 0Bh, 0Ch, 0Dh, 0Eh, 0Fh, 10h, 11h, 12h, 13h
    db 14h, 15h, 16h, 17h, 18h, 19h, 1Ah, 1Bh, 1Ch, 1Dh, 1Eh, 1Fh, 20h, 21h, 22h, 23h
    db 24h, 25h
strips_76E0 label byte
    db 38     ; strip count
    db 0, 1, 2, 3, 4, 5, 6, 7, 11h, 12h, 7, 8, 9, 7, 13h, 14h, 7, 11h, 12h, 7, 8, 9, 7
    db 13h, 14h, 7, 11h, 12h, 7, 13h, 14h, 0Ah, 0Bh, 0Ch, 0Dh, 0Eh, 0Fh, 10h
strips_7707 label byte
    db 50     ; strip count
    db 0, 1, 2, 3, 4, 0, 1, 2, 3, 4, 0, 1, 2, 3, 4, 0, 1, 2, 3, 4, 0, 1, 2, 3, 4, 0, 1, 2
    db 3, 4, 0Fh, 10h, 11h, 12h, 13h, 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 0Ah, 0Bh, 0Ch, 0Dh
    db 0Eh
strips_773A label byte
    db 36     ; strip count
    db 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 0Ah, 0Bh, 0Ch, 0Dh, 0Eh, 0Fh, 10h, 11h, 2, 3, 4, 5
    db 6, 7, 8, 9, 0Ah, 0Bh, 0Ch, 0Dh, 0Eh, 0Fh, 10h, 11h, 12h, 13h
strips_775F label byte
    db 67     ; strip count
    db 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 0Ah, 0Bh, 0Ch, 0Dh, 0Eh, 0Fh, 10h, 11h, 8, 9, 0Ah
    db 0Bh, 0Fh, 12h, 13h, 11h, 5, 6, 7, 8, 9, 0Ah, 0Bh, 0Ch, 0Dh, 0Eh, 0Ch, 0Dh, 0Eh, 8
    db 9, 0Ah, 0Bh, 0Fh, 10h, 11h, 8, 9, 0Ah, 0Bh, 0Fh, 12h, 12h, 13h, 11h, 5, 6, 7, 8, 9
    db 0Ah, 0Bh, 0Ch, 0Dh, 0Eh, 0Fh, 10h
strips_77A3 label byte
    db 39     ; strip count
    db 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 0Ah, 0Bh, 0Ch, 0Dh, 0Fh, 10h, 11h, 0Eh, 0Fh, 10h
    db 11h, 12h, 13h, 14h, 15h, 16h, 17h, 16h, 17h, 16h, 17h, 18h, 19h, 1Ah, 1Bh, 1Ch
    db 1Dh, 1Eh, 1Fh
strips_77CB label byte
    db 37     ; strip count
    db 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 0Ah, 0Bh, 0Ch, 0Dh, 0Eh, 0Fh, 10h, 11h, 12h, 13h
    db 14h, 15h, 16h, 17h, 18h, 19h, 1Ah, 1Bh, 1Ch, 1Dh, 17h, 18h, 19h, 1Eh, 1Fh, 20h
    db 21h
strips_77F1 label byte
    db 36     ; strip count
    db 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 0Ah, 0Bh, 8, 9, 0Ah, 0Bh, 8, 9, 0Ah, 0Bh, 0Ch, 0Dh
    db 0Eh, 0Fh, 10h, 11h, 12h, 13h, 14h, 15h, 16h, 17h, 18h, 19h, 1Ah, 1Bh
strips_7816 label byte
    db 35     ; strip count
    db 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 0Ah, 0Bh, 0Ch, 9, 0Ah, 0Bh, 0Ch, 0Dh, 0Eh, 0Fh, 10h
    db 11h, 12h, 11h, 12h, 11h, 12h, 13h, 14h, 15h, 16h, 17h, 18h, 19h, 1Ah
strips_783A label byte
    db 19     ; strip count
    db 0, 1, 2, 3, 4, 5, 6, 5, 6, 5, 6, 7, 8, 9, 0Ah, 0Bh, 0Ch, 0Dh, 0Eh
room_files label byte
    ; Map, sprites, effects, fourth word
    dw offset file_dungeon_map, offset file_dungeon_spr, offset file_dungeon_sfx, 0    ; room 00
    dw offset file_corridor_map, offset file_corridor_spr, offset file_dungeon_sfx, 0    ; room 01
    dw offset file_drop_map, offset file_drop_spr, offset file_dungeon_sfx, 0    ; room 02
    dw offset file_lakebed_map, offset file_lakebed_spr, offset file_lakebed_sfx, 0    ; room 03
    dw offset file_cavecor_map, offset file_cavecor_spr, offset file_caves_sfx, 0    ; room 04
    dw offset file_cavecor_map, offset file_cavecor_spr, offset file_caves_sfx, 0    ; room 05
    dw offset file_cavecor_map, offset file_cavecor_spr, offset file_caves_sfx, 0    ; room 06
    dw offset file_cavecor_map, offset file_cavecor_spr, offset file_caves_sfx, 0    ; room 07
    dw offset file_pool_map, offset file_pool_spr, offset file_pool_sfx, 0    ; room 08
    dw offset file_well_map, offset file_well_spr, offset file_caves_sfx, 0    ; room 09
    dw offset file_caverbmi_map, offset file_caverbmi_spr, offset file_caves_sfx, 0    ; room 10
    dw offset file_seesaw_map, offset file_seesaw_spr, offset file_caves_sfx, 0    ; room 11
    dw offset file_shaft_map, offset file_shaft_spr, offset file_caves_sfx, 0    ; room 12
    dw offset file_cave_map, offset file_cave_spr, offset file_caves_sfx, 0    ; room 13
    dw offset file_cave_map, offset file_cave_spr, offset file_caves_sfx, 0    ; room 14
    dw offset file_country1_map, offset file_country1_spr, offset file_town_sfx, 0    ; room 15
    dw offset file_country2_map, offset file_country2_spr, offset file_town_sfx, 0    ; room 16
    dw offset file_xroads_map, offset file_xroads_spr, offset file_town_sfx, 0    ; room 17
    dw offset file_sorcery_map, offset file_sorcery_spr, offset file_town_sfx, 0    ; room 18
    dw offset file_rogue_map, offset file_rogue_spr, offset file_town_sfx, 0    ; room 19
    dw offset file_gypsy_map, offset file_gypsy_spr, offset file_town_sfx, 0    ; room 20
    dw offset file_dragon_map, offset file_dragon_spr, offset file_town_sfx, 0    ; room 21
    dw offset file_mage_map, offset file_mage_spr, offset file_town_sfx, 0    ; room 22
    dw offset file_derelict_map, offset file_derelict_spr, offset file_town_sfx, 0    ; room 23
    dw offset file_benn_map, offset file_benn_spr, offset file_town_sfx, 0    ; room 24
    dw offset file_change_map, offset file_change_spr, offset file_town_sfx, 0    ; room 25
    dw offset file_sally_map, offset file_sally_spr, offset file_town_sfx, 0    ; room 26
    dw offset file_derelict_map, offset file_derelict_spr, offset file_town_sfx, 0    ; room 27
    dw offset file_innside_map, offset file_innside_spr, offset file_town_sfx, 0    ; room 28
    dw offset file_franks_map, offset file_franks_spr, offset file_town_sfx, 0    ; room 29
    dw offset file_edge_map, offset file_edge_spr, offset file_edge_sfx, 0    ; room 30
    dw offset file_wise_map, offset file_wise_spr, offset file_edge_sfx, 0    ; room 31
    dw offset file_dino_map, offset file_dino_spr, offset file_dino_sfx, 0    ; room 32
    dw offset file_celeste_map, offset file_celeste_spr, offset file_celeste_sfx, 0    ; room 33
    dw offset file_remote_map, offset file_remote_spr, offset file_dino_sfx, 0    ; room 34
    dw offset file_post_map, offset file_post_spr, offset file_post_sfx, 0    ; room 35
    dw offset file_hold_map, offset file_hold_spr, offset file_celeste_sfx, 0    ; room 36
    dw offset file_ghetto_map, offset file_ghetto_spr, offset file_dino_sfx, 0    ; room 37
    dw offset file_cloud_map, offset file_cloud_spr, offset file_post_sfx, 0    ; room 38
    dw offset file_electro_map, offset file_electro_spr, offset file_celeste_sfx, 0    ; room 39
    dw offset file_snowast1_map, offset file_snowast3_spr, offset file_snowast1_sfx, 0    ; room 40
    dw offset file_snowast2_map, offset file_snowast2_spr, offset file_snowast2_sfx, 0    ; room 41
    dw offset file_snowast3_map, offset file_snowast3_spr, offset file_snowast3_sfx, 0    ; room 42
    dw offset file_snowast4_map, offset file_snowast4_spr, offset file_snowast4_sfx, 0    ; room 43
    dw offset file_icelake_map, offset file_icelake_spr, offset file_icelake_sfx, 0    ; room 44
    dw offset file_icepal_map, offset file_icepal_spr, offset file_icelake_sfx, 0    ; room 45
    dw offset file_iceroom_map, offset file_iceroom_spr, offset file_icepal_sfx, 0    ; room 46
    dw offset file_icecorr_map, offset file_icecorr_spr, offset file_icepal_sfx, 0    ; room 47
    dw offset file_icecorr_map, offset file_icecorr_spr, offset file_icepal_sfx, 0    ; room 48
    dw offset file_icecorr_map, offset file_icecorr_spr, offset file_icepal_sfx, 0    ; room 49
    dw offset file_iceroom_map, offset file_iceroom_spr, offset file_icepal_sfx, 0    ; room 50
    dw offset file_iceroom_map, offset file_iceroom_spr, offset file_icepal_sfx, 0    ; room 51
    dw offset file_iceroom_map, offset file_iceroom_spr, offset file_icepal_sfx, 0    ; room 52
    dw offset file_iceroom_map, offset file_iceroom_spr, offset file_icepal_sfx, 0    ; room 53
    dw offset file_iceroom_map, offset file_iceroom_spr, offset file_icepal_sfx, 0    ; room 54
    dw offset file_iceroom_map, offset file_iceroom_spr, offset file_icepal_sfx, 0    ; room 55
    dw offset file_iceroom_map, offset file_iceroom_spr, offset file_icepal_sfx, 0    ; room 56
    dw offset file_icequeen_map, offset file_icequeen_spr, offset file_icepal_sfx, 0    ; room 57
    dw offset file_iceroom_map, offset file_iceroom_spr, offset file_icepal_sfx, 0    ; room 58
    dw offset file_iceroom_map, offset file_iceroom_spr, offset file_icepal_sfx, 0    ; room 59
    dw offset file_iceroom_map, offset file_iceroom_spr, offset file_icepal_sfx, 0    ; room 60
    dw offset file_iceroom_map, offset file_iceroom_spr, offset file_icepal_sfx, 0    ; room 61
    dw offset file_iceroom_map, offset file_iceroom_spr, offset file_icepal_sfx, 0    ; room 62
    dw offset file_iceguard_map, offset file_iceguard_spr, offset file_icepal_sfx, 0    ; room 63
    dw offset file_grave_map, offset file_grave_spr, 0, 0    ; room 64
    dw offset file_graveyd1_map, offset file_graveyd_spr, offset file_graveyd_sfx, 0    ; room 65
    dw offset file_copse_map, offset file_copse_spr, offset file_final_sfx, 0    ; room 66
    dw offset file_gate_map, offset file_gate_spr, offset file_final_sfx, 0    ; room 67
    dw offset file_castlent_map, offset file_castlent_spr, offset file_final_sfx, 0    ; room 68
    dw offset file_casthall_map, offset file_casthall_spr, offset file_final_sfx, 0    ; room 69
    dw offset file_study_map, offset file_study_spr, offset file_final_sfx, 0    ; room 70
    dw offset file_library_map, offset file_library_spr, offset file_final_sfx, 0    ; room 71
    dw offset file_final_map, offset file_final_spr, offset file_final_sfx, 0    ; room 72
    dw offset file_basebat_map, offset file_outro_spr, offset file_endgame_sfx, 0    ; room 73
    dw offset file_dungeon_map, offset file_dungeon_spr, 0, 0    ; room 74
    dw offset file_dungeon_map, offset file_dungeon_spr, 0, 0    ; room 75
    dw offset file_dungeon_map, offset file_dungeon_spr, 0, 0    ; room 76
    dw offset file_graveyd2_map, offset file_graveyd_spr, offset file_graveyd_sfx, 0    ; room 77
    dw offset file_graveyd_map, 0, 0, 0    ; room 78
file_dungeon_sfx label byte
    db 'dungeon.sfx', 0
file_lakebed_sfx label byte
    db 'lakebed.sfx', 0
file_pool_sfx label byte
    db 'pool.sfx', 0
file_caves_sfx label byte
    db 'caves.sfx', 0
file_town_sfx label byte
    db 'town.sfx', 0
file_edge_sfx label byte
    db 'edge.sfx', 0
file_post_sfx label byte
    db 'post.sfx', 0
file_celeste_sfx label byte
    db 'celeste.sfx', 0
file_dino_sfx label byte
    db 'dino.sfx', 0
file_graveyd_sfx label byte
    db 'graveyd.sfx', 0
file_final_sfx label byte
    db 'final.sfx', 0
file_snowast1_sfx label byte
    db 'snowast1.sfx', 0
file_snowast2_sfx label byte
    db 'snowast2.sfx', 0
file_snowast3_sfx label byte
    db 'snowast3.sfx', 0
file_snowast4_sfx label byte
    db 'snowast4.sfx', 0
file_icelake_sfx label byte
    db 'icelake.sfx', 0
file_icepal_sfx label byte
    db 'icepal.sfx', 0
file_dungeon_map label byte
    db 'dungeon.map', 0
file_dungeon_spr label byte
    db 'dungeon.spr', 0
file_corridor_map label byte
    db 'corridor.map', 0
file_corridor_spr label byte
    db 'corridor.spr', 0
file_drop_map label byte
    db 'drop.map', 0
file_drop_spr label byte
    db 'drop.spr', 0
file_lakebed_map label byte
    db 'lakebed.map', 0
file_lakebed_spr label byte
    db 'lakebed.spr', 0
file_cavecor_map label byte
    db 'cavecor.map', 0
file_cavecor_spr label byte
    db 'cavecor.spr', 0
file_pool_map label byte
    db 'pool.map', 0
file_pool_spr label byte
    db 'pool.spr', 0
file_well_map label byte
    db 'well.map', 0
file_well_spr label byte
    db 'well.spr', 0
file_caverbmi_map label byte
    db 'caverbmi.map', 0
file_caverbmi_spr label byte
    db 'caverbmi.spr', 0
file_seesaw_map label byte
    db 'seesaw.map', 0
file_seesaw_spr label byte
    db 'seesaw.spr', 0
file_shaft_map label byte
    db 'shaft.map', 0
file_shaft_spr label byte
    db 'shaft.spr', 0
file_cave_map label byte
    db 'cave.map', 0
file_cave_spr label byte
    db 'cave.spr', 0
file_country1_map label byte
    db 'country1.map', 0
file_country1_spr label byte
    db 'country1.spr', 0
file_country2_map label byte
    db 'country2.map', 0
file_country2_spr label byte
    db 'country2.spr', 0
file_xroads_map label byte
    db 'xroads.map', 0
file_xroads_spr label byte
    db 'xroads.spr', 0
file_sorcery_map label byte
    db 'sorcery.map', 0
file_sorcery_spr label byte
    db 'sorcery.spr', 0
file_rogue_map label byte
    db 'rogue.map', 0
file_rogue_spr label byte
    db 'rogue.spr', 0
file_gypsy_map label byte
    db 'gypsy.map', 0
file_gypsy_spr label byte
    db 'gypsy.spr', 0
file_dragon_map label byte
    db 'dragon.map', 0
file_dragon_spr label byte
    db 'dragon.spr', 0
file_mage_map label byte
    db 'mage.map', 0
file_mage_spr label byte
    db 'mage.spr', 0
file_derelict_map label byte
    db 'derelict.map', 0
file_derelict_spr label byte
    db 'derelict.spr', 0
file_benn_map label byte
    db 'benn.map', 0
file_benn_spr label byte
    db 'benn.spr', 0
file_change_map label byte
    db 'change.map', 0
file_change_spr label byte
    db 'change.spr', 0
file_sally_map label byte
    db 'sally.map', 0
file_sally_spr label byte
    db 'sally.spr', 0
file_innside_map label byte
    db 'innside.map', 0
file_innside_spr label byte
    db 'innside.spr', 0
file_franks_map label byte
    db 'franks.map', 0
file_franks_spr label byte
    db 'franks.spr', 0
file_edge_map label byte
    db 'edge.map', 0
file_edge_spr label byte
    db 'edge.spr', 0
file_wise_map label byte
    db 'wise.map', 0
file_wise_spr label byte
    db 'wise.spr', 0
file_dino_map label byte
    db 'dino.map', 0
file_dino_spr label byte
    db 'dino.spr', 0
file_celeste_map label byte
    db 'celeste.map', 0
file_celeste_spr label byte
    db 'celeste.spr', 0
file_remote_map label byte
    db 'remote.map', 0
file_remote_spr label byte
    db 'remote.spr', 0
file_post_map label byte
    db 'post.map', 0
file_post_spr label byte
    db 'post.spr', 0
file_hold_map label byte
    db 'hold.map', 0
file_hold_spr label byte
    db 'hold.spr', 0
file_ghetto_map label byte
    db 'ghetto.map', 0
file_ghetto_spr label byte
    db 'ghetto.spr', 0
file_cloud_map label byte
    db 'cloud.map', 0
file_cloud_spr label byte
    db 'cloud.spr', 0
file_electro_map label byte
    db 'electro.map', 0
file_electro_spr label byte
    db 'electro.spr', 0
file_snowast1_map label byte
    db 'snowast1.map', 0
file_snowast1_spr label byte
    db 'snowast1.spr', 0
file_snowast2_map label byte
    db 'snowast2.map', 0
file_snowast2_spr label byte
    db 'snowast2.spr', 0
file_snowast3_map label byte
    db 'snowast3.map', 0
file_snowast3_spr label byte
    db 'snowast3.spr', 0
file_snowast4_map label byte
    db 'snowast4.map', 0
file_snowast4_spr label byte
    db 'snowast4.spr', 0
file_icelake_map label byte
    db 'icelake.map', 0
file_icelake_spr label byte
    db 'icelake.spr', 0
file_icepal_map label byte
    db 'icepal.map', 0
file_icepal_spr label byte
    db 'icepal.spr', 0
file_iceroom_map label byte
    db 'iceroom.map', 0
file_iceroom_spr label byte
    db 'iceroom.spr', 0
file_icecorr_map label byte
    db 'icecorr.map', 0
file_icecorr_spr label byte
    db 'icecorr.spr', 0
file_icequeen_map label byte
    db 'icequeen.map', 0
file_icequeen_spr label byte
    db 'icequeen.spr', 0
file_iceguard_map label byte
    db 'iceguard.map', 0
file_iceguard_spr label byte
    db 'iceguard.spr', 0
file_grave_map label byte
    db 'grave.map', 0
file_grave_spr label byte
    db 'grave.spr', 0
file_graveyd1_map label byte
    db 'graveyd1.map', 0
file_graveyd_spr label byte
    db 'graveyd.spr', 0
file_copse_map label byte
    db 'copse.map', 0
file_copse_spr label byte
    db 'copse.spr', 0
file_gate_map label byte
    db 'gate.map', 0
file_gate_spr label byte
    db 'gate.spr', 0
file_castlent_map label byte
    db 'castlent.map', 0
file_castlent_spr label byte
    db 'castlent.spr', 0
file_casthall_map label byte
    db 'casthall.map', 0
file_casthall_spr label byte
    db 'casthall.spr', 0
file_study_map label byte
    db 'study.map', 0
file_study_spr label byte
    db 'study.spr', 0
file_library_map label byte
    db 'library.map', 0
file_library_spr label byte
    db 'library.spr', 0
file_final_map label byte
    db 'final.map', 0
file_final_spr label byte
    db 'final.spr', 0
file_basebat_map label byte
    db 'basebat.map', 0
file_outro_spr label byte
    db 'outro.spr', 0
file_endgame_sfx label byte
    db 'endgame.sfx', 0
file_graveyd2_map label byte
    db 'graveyd2.map', 0
file_graveyd_map label byte
    db 'graveyd.map', 0
