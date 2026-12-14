; DS:8C96h   Speaker tones, cue lists, sound bank numbers and sample cues

sample_cue macro priority, rate, skip_bytes, sample_id
    db priority, rate
    dw skip_bytes
    db sample_id
endm

tone_8C96 label byte
    ; Pairs of tick count and PIT divisor. Zero ticks stop playback.
    dw 8, 65535, 7, 61439, 6, 57343, 5, 53247
    dw 4, 49151, 3, 45055, 2, 40959, 1, 36863
    dw 0
tone_8CB8 label byte
    ; Pairs of tick count and PIT divisor. Zero ticks stop playback.
    dw 2, 4096, 2, 3840, 1, 2048, 1, 1792
    dw 1, 1552, 0
tone_8CCE label byte
    ; Pairs of tick count and PIT divisor. Zero ticks stop playback.
    dw 1, 0, 0
tone_8CD4 label byte
    ; Pairs of tick count and PIT divisor. Zero ticks stop playback.
    dw 3, 65535, 3, 36863, 3, 20479, 3, 61439
    dw 3, 53247, 3, 24575, 3, 61439, 3, 49151
    dw 3, 24575, 3, 32767, 3, 53247, 3, 24575
    dw 3, 28671, 3, 32767, 3, 36847, 1, 65535
    dw 0
tone_8D16 label byte
    ; Pairs of tick count and PIT divisor. Zero ticks stop playback.
    dw 3, 1792, 3, 1536, 3, 1664, 3, 1280
    dw 3, 1408, 3, 1024, 3, 1152, 3, 768
    dw 3, 896, 3, 512, 3, 640, 0
tone_8D44 label byte
    ; Pairs of tick count and PIT divisor. Zero ticks stop playback.
    dw 2, 256, 2, 272, 2, 288, 2, 304
    dw 2, 320, 2, 336, 2, 352, 2, 368
    dw 2, 384, 2, 416, 2, 256, 2, 528
    dw 2, 608, 2, 672, 0
tone_8D7E label byte
    ; Pairs of tick count and PIT divisor. Zero ticks stop playback.
    dw 3, 65535, 3, 57343, 3, 65535, 0
tone_8D8C label byte
    ; Pairs of tick count and PIT divisor. Zero ticks stop playback.
    dw 3, 1536, 3, 1280, 3, 1024, 3, 768
    dw 3, 512, 3, 768, 3, 1024, 3, 1280
    dw 3, 1536, 0
tone_8DB2 label byte
    ; Pairs of tick count and PIT divisor. Zero ticks stop playback.
    dw 3, 512, 3, 768, 3, 1024, 3, 1280
    dw 3, 1536, 3, 1280, 3, 1024, 3, 768
    dw 3, 512, 0
tone_8DD8 label byte
    ; Pairs of tick count and PIT divisor. Zero ticks stop playback.
    dw 5, 1536, 5, 1232, 5, 1024, 5, 768
    dw 0
tone_8DEA label byte
    ; Pairs of tick count and PIT divisor. Zero ticks stop playback.
    dw 2, 256, 1, 4096, 2, 512, 1, 2048
    dw 2, 1024, 1, 1024, 2, 2048, 1, 512
    dw 2, 4096, 1, 256, 0
speaker_cues label byte
    db 255
    dw offset tone_8DEA
    db 255
    dw offset tone_8D44
    db 254
    dw 0
    db 254
    dw offset tone_8D16
    db 50
    dw offset tone_8CCE
    db 50
    dw offset tone_8CCE
    db 50
    dw offset tone_8CD4
    db 50
    dw offset tone_8D7E
    db 50
    dw offset tone_8C96
    db 50
    dw offset tone_8D7E
    db 50
    dw offset tone_8D8C
    db 50
    dw offset tone_8D44
    db 50
    dw offset tone_8D16
    db 50
    dw offset tone_8D16
    db 50
    dw offset tone_8D16
speaker_banks label byte
    dw offset speaker_bank_00, offset speaker_bank_01, offset speaker_bank_02
    dw offset speaker_bank_03, offset speaker_bank_04, offset speaker_bank_05
    dw offset speaker_bank_06, offset speaker_bank_07, offset speaker_bank_08
    dw offset speaker_bank_09, offset speaker_bank_10, offset speaker_bank_11
    dw offset speaker_bank_12, offset speaker_bank_13, offset speaker_bank_14
    dw offset speaker_bank_15, offset speaker_bank_16, offset speaker_bank_20
    dw offset speaker_bank_20, offset speaker_bank_20, offset speaker_bank_20
speaker_bank_00 label byte
    db 100
    dw offset tone_8D7E
    db 10
    dw offset tone_8C96
    db 100
    dw offset tone_8CB8
    db 200
    dw 0
    db 100
    dw offset tone_8C96
    db 200
    dw offset tone_8D7E
speaker_bank_01 label byte
    db 110
    dw offset tone_8C96
    db 110
    dw offset tone_8D44
    db 10
    dw offset tone_8D7E
    db 110
    dw offset tone_8D7E
    db 110
    dw offset tone_8DD8
    db 110
    dw offset tone_8D44
    db 110
    dw offset tone_8C96
    db 110
    dw offset tone_8D7E
    db 110
    dw offset tone_8C96
    db 10
    dw offset tone_8D7E
speaker_bank_02 label byte
    db 110
    dw offset tone_8CB8
    db 110
    dw offset tone_8CD4
    db 110
    dw offset tone_8CD4
    db 110
    dw offset tone_8D16
    db 110
    dw 0
speaker_bank_03 label byte
    db 10
    dw offset tone_8CD4
    db 100
    dw offset tone_8D44
    db 10
    dw offset tone_8D16
    db 100
    dw offset tone_8CD4
    db 10
    dw offset tone_8CD4
    db 10
    dw offset tone_8CB8
    db 100
    dw offset tone_8CB8
    db 10
    dw offset tone_8CB8
    db 10
    dw offset tone_8D16
    db 51
    dw offset tone_8D8C
speaker_bank_04 label byte
    db 10
    dw offset tone_8CD4
    db 10
    dw 0
    db 50
    dw offset tone_8CB8
    db 50
    dw offset tone_8CD4
    db 50
    dw offset tone_8CD4
    db 20
    dw offset tone_8D16
    db 10
    dw offset tone_8CD4
    db 10
    dw offset tone_8CD4
    db 10
    dw offset tone_8CD4
    db 10
    dw 0
    db 50
    dw offset tone_8DB2
    db 50
    dw offset tone_8CD4
    db 10
    dw offset tone_8CD4
    db 10
    dw offset tone_8CD4
    db 50
    dw offset tone_8D16
    db 50
    dw offset tone_8CD4
    db 50
    dw offset tone_8CD4
speaker_bank_05 label byte
    db 10
    dw 0
    db 10
    dw 0
    db 20
    dw offset tone_8CD4
    db 50
    dw offset tone_8CD4
    db 100
    dw offset tone_8D8C
    db 50
    dw offset tone_8DB2
    db 50
    dw offset tone_8D16
speaker_bank_06 label byte
    db 10
    dw 0
    db 10
    dw 0
    db 20
    dw offset tone_8DB2
    db 20
    dw offset tone_8D16
    db 20
    dw offset tone_8D44
    db 30
    dw offset tone_8D16
    db 40
    dw offset tone_8D44
speaker_bank_07 label byte
    db 10
    dw 0
    db 10
    dw 0
    db 20
    dw offset tone_8D8C
    db 25
    dw offset tone_8DB2
    db 10
    dw offset tone_8CD4
    db 10
    dw offset tone_8CD4
    db 5
    dw offset tone_8CD4
    db 25
    dw offset tone_8CD4
speaker_bank_08 label byte
    db 10
    dw 0
    db 10
    dw 0
    db 20
    dw offset tone_8DB2
    db 25
    dw offset tone_8D8C
    db 30
    dw offset tone_8D8C
speaker_bank_09 label byte
    db 20
    dw offset tone_8CD4
    db 50
    dw offset tone_8D44
    db 30
    dw offset tone_8D44
    db 10
    dw offset tone_8DB2
    db 40
    dw offset tone_8CD4
speaker_bank_10 label byte
    db 10
    dw 0
    db 10
    dw 0
    db 40
    dw offset tone_8CD4
    db 90
    dw offset tone_8CD4
    db 40
    dw offset tone_8CD4
    db 40
    dw offset tone_8CD4
    db 60
    dw offset tone_8D44
speaker_bank_11 label byte
    db 60
    dw offset tone_8D16
    db 10
    dw offset tone_8CD4
speaker_bank_12 label byte
    db 60
    dw offset tone_8D16
    db 40
    dw offset tone_8CD4
    db 20
    dw offset tone_8CD4
    db 30
    dw offset tone_8D44
speaker_bank_13 label byte
    db 60
    dw offset tone_8D16
    db 10
    dw offset tone_8D16
    db 10
    dw offset tone_8CD4
speaker_bank_14 label byte
    db 60
    dw offset tone_8D16
    db 70
    dw offset tone_8D44
    db 90
    dw offset tone_8D16
    db 80
    dw offset tone_8CD4
    db 40
    dw offset tone_8CD4
speaker_bank_15 label byte
    db 20
    dw offset tone_8D16
    db 40
    dw offset tone_8D16
    db 50
    dw offset tone_8CD4
    db 10
    dw offset tone_8CD4
    db 20
    dw offset tone_8D16
    db 21
    dw offset tone_8D16
    db 22
    dw offset tone_8D16
    db 23
    dw offset tone_8D16
speaker_bank_16 label byte
    db 60
    dw offset tone_8D44
    db 40
    dw offset tone_8CD4
    db 40
    dw offset tone_8CD4
    db 80
    dw offset tone_8D16
    db 10
    dw offset tone_8D44
    db 80
    dw offset tone_8D16
    db 80
    dw offset tone_8CD4
    db 10
    dw offset tone_8CD4
    db 80
    dw offset tone_8D16
    db 10
    dw offset tone_8D16
speaker_bank_20 label byte
    db 110
    dw 0
shared_sound_cues label byte
    sample_cue 255, 131, 0, 0
    sample_cue 255, 131, 0, 1
    sample_cue 254, 131, 0, 2
    sample_cue 254, 131, 0, 3
    sample_cue 50, 131, 0, 4
    sample_cue 50, 114, 0, 4
    sample_cue 50, 131, 0, 5
    sample_cue 50, 131, 0, 6
    sample_cue 50, 131, 0, 7
    sample_cue 50, 131, 0, 8
    sample_cue 50, 213, 0, 3
    sample_cue 50, 131, 1300, 5
    sample_cue 50, 213, 0, 0
    sample_cue 50, 213, 0, 1
    sample_cue 50, 213, 0, 0
cue_directory label byte
    dw offset bank_00_cues, offset bank_01_cues, offset bank_02_cues
    dw offset bank_03_cues, offset bank_04_cues, offset bank_05_cues
    dw offset bank_06_cues, offset bank_07_cues, offset bank_08_cues
    dw offset bank_09_cues, offset bank_10_cues, offset bank_11_cues
    dw offset bank_12_cues, offset bank_13_cues, offset bank_14_cues
    dw offset bank_15_cues, offset bank_16_cues, offset last_cue
    dw offset last_cue, offset last_cue, offset last_cue
room_sound_banks label byte
    db 0, 0, 0, 1, 3, 3, 3, 3, 2, 6 dup (3), 15 dup (4), 5, 5, 8, 7, 8, 6, 7, 8, 6, 7
    db 0Bh, 0Ch, 0Dh, 0Eh, 0Fh, 0Fh, 18 dup (10h), 0, 9, 7 dup (0Ah), 14h, 0, 0, 0, 9
bank_00_cues label byte
    sample_cue 100, 131, 0, 0
    sample_cue 10, 131, 0, 1
    sample_cue 100, 131, 0, 2
    sample_cue 200, 131, 0, 4
    sample_cue 100, 131, 0, 3
    sample_cue 200, 131, 0, 5
bank_01_cues label byte
    sample_cue 100, 131, 0, 0
    sample_cue 200, 131, 0, 1
    sample_cue 20, 131, 0, 2
    sample_cue 100, 131, 0, 3
    sample_cue 100, 131, 0, 4
    sample_cue 200, 131, 0, 5
    sample_cue 90, 131, 0, 6
    sample_cue 200, 131, 0, 7
    sample_cue 255, 131, 0, 8
    sample_cue 10, 131, 0, 9
bank_02_cues label byte
    sample_cue 10, 131, 0, 0
    sample_cue 100, 6, 0, 1
    sample_cue 100, 131, 0, 2
    sample_cue 100, 131, 0, 3
    sample_cue 10, 131, 0, 4
bank_03_cues label byte
    sample_cue 10, 131, 300, 0
    sample_cue 100, 90, 0, 1
    sample_cue 10, 131, 1000, 2
    sample_cue 100, 131, 0, 1
    sample_cue 10, 131, 0, 3
    sample_cue 10, 131, 0, 2
    sample_cue 100, 114, 0, 1
    sample_cue 10, 131, 0, 4
    sample_cue 10, 213, 0, 5
    sample_cue 51, 131, 0, 6
bank_04_cues label byte
    sample_cue 10, 131, 0, 0
    sample_cue 10, 131, 0, 1
    sample_cue 50, 131, 0, 2
    sample_cue 50, 6, 0, 3
    sample_cue 50, 90, 0, 4
    sample_cue 20, 131, 0, 5
    sample_cue 10, 139, 0, 0
    sample_cue 10, 145, 0, 0
    sample_cue 10, 151, 0, 0
    sample_cue 10, 131, 0, 1
    sample_cue 50, 90, 0, 6
    sample_cue 50, 90, 0, 7
    sample_cue 10, 131, 0, 8
    sample_cue 10, 131, 0, 9
    sample_cue 50, 90, 0, 8
    sample_cue 50, 131, 0, 10
bank_05_cues label byte
    sample_cue 10, 131, 0, 0
    sample_cue 10, 145, 0, 0
    sample_cue 20, 131, 0, 1
    sample_cue 50, 90, 0, 2
    sample_cue 100, 131, 0, 3
    sample_cue 50, 131, 0, 4
    sample_cue 50, 131, 0, 5
bank_06_cues label byte
    sample_cue 10, 131, 0, 0
    sample_cue 10, 145, 0, 0
    sample_cue 20, 6, 0, 1
    sample_cue 20, 131, 0, 2
    sample_cue 20, 6, 0, 3
    sample_cue 30, 213, 0, 4
    sample_cue 40, 131, 1300, 5
bank_07_cues label byte
    sample_cue 10, 131, 0, 0
    sample_cue 10, 145, 0, 0
    sample_cue 20, 90, 0, 1
    sample_cue 25, 90, 0, 2
    sample_cue 10, 131, 0, 3
    sample_cue 10, 145, 0, 3
    sample_cue 5, 6, 0, 4
    sample_cue 25, 6, 0, 4
bank_08_cues label byte
    sample_cue 10, 131, 0, 0
    sample_cue 10, 145, 0, 0
    sample_cue 20, 6, 0, 1
    sample_cue 25, 131, 0, 2
    sample_cue 30, 131, 0, 3
bank_09_cues label byte
    sample_cue 20, 131, 0, 0
    sample_cue 50, 6, 0, 1
    sample_cue 30, 6, 0, 2
    sample_cue 10, 90, 0, 3
    sample_cue 40, 6, 0, 4
bank_10_cues label byte
    sample_cue 10, 131, 0, 0
    sample_cue 10, 145, 0, 0
    sample_cue 40, 6, 0, 1
    sample_cue 90, 131, 0, 2
    sample_cue 40, 6, 0, 3
    sample_cue 40, 131, 0, 4
    sample_cue 60, 90, 0, 5
bank_11_cues label byte
    sample_cue 60, 131, 0, 0
    sample_cue 10, 131, 0, 1
bank_12_cues label byte
    sample_cue 60, 131, 0, 0
    sample_cue 40, 131, 0, 1
    sample_cue 20, 131, 0, 2
    sample_cue 30, 131, 0, 3
bank_13_cues label byte
    sample_cue 60, 131, 0, 0
    sample_cue 10, 131, 0, 1
    sample_cue 10, 131, 0, 2
bank_14_cues label byte
    sample_cue 60, 131, 0, 0
    sample_cue 70, 131, 0, 1
    sample_cue 90, 131, 0, 2
    sample_cue 80, 6, 0, 3
    sample_cue 40, 131, 0, 4
bank_15_cues label byte
    sample_cue 20, 131, 0, 0
    sample_cue 40, 131, 0, 1
    sample_cue 50, 6, 0, 2
    sample_cue 10, 131, 0, 3
    sample_cue 20, 114, 1, 4
    sample_cue 21, 131, 1, 4
    sample_cue 22, 145, 1, 4
    sample_cue 23, 156, 1, 4
bank_16_cues label byte
    sample_cue 60, 131, 0, 0
    sample_cue 40, 6, 0, 1
    sample_cue 40, 173, 0, 2
    sample_cue 80, 131, 0, 3
    sample_cue 10, 131, 0, 4
    sample_cue 80, 131, 0, 5
    sample_cue 80, 131, 0, 6
    sample_cue 10, 131, 0, 7
    sample_cue 80, 131, 0, 8
    sample_cue 10, 213, 0, 8
