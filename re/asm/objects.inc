; DS:35D0h   Initial room objects. Nine-byte records terminated by FFFFh

object_record macro flags, active, sprite, xpos, ypos, motion
    db flags, active, sprite
    dw xpos, ypos, motion
endm

initial_objects label byte
    ; Room index 0
    object_record 1, 1, 0, 0, 0, <offset motion_5529>
    object_record 1, 1, 80h, 100, -40, <offset motion_5529>
object_35E2 label byte
    object_record 1, 1, 3, 191, 123, <offset motion_55CB>
object_35EB label byte
    object_record 1, 1, 0Ch, 36, 88, <offset motion_55DD>
    object_record 1, 7, 2Ah, 290, 196, <offset motion_5451>
    object_record 1, 1, 2Fh, 30, 83, <offset motion_54E1>
object_3606 label byte
    object_record 1, 3, 36h, 42, 102, <offset motion_5601>
object_360F label byte
    object_record 1, 3, 2Ah, 205, 145, <offset motion_5613>
    object_record 1, 1, 29h, 125, 98, <offset motion_5625>
object_3621 label byte
    object_record 1, 3, 0Bh, 86, 109, <offset motion_5637>
    object_record 81h, 1, 21h, 172, 75, <offset motion_55EF>
    object_record 81h, 1, 11h, 188, 10, <offset motion_5649>
    object_record 81h, 3, 1Ah, 188, 30, <offset motion_565B>
    object_record 81h, 1, 1Ch, 176, 165, <offset motion_566D>
    object_record 81h, 1, 30h, 0, 190, <offset motion_567F>
    object_record 0, 1, 1, 0, 169, <0>
    object_record 0, 1, 2, 265, 99, <0>
    dw 0FFFFh
objects_01 label byte
    ; Room index 1
    object_record 1, 1, 0Ch, 1147, 120, <offset motion_5771>
object_3674 label byte
    object_record 1, 1, 0Dh, 1151, 131, <offset motion_5783>
    object_record 1, 7, 1Eh, 1110, 140, <offset motion_57B9>
    object_record 1, 3, 25h, 1113, 64, <offset motion_57CB>
object_368F label byte
    object_record 1, 1, 21h, 932, 118, <offset motion_57DD>
    object_record 1, 3, 21h, 1132, 126, <offset motion_57EF>
object_36A1 label byte
    object_record 1, 1, 1Dh, 675, 142, <offset motion_5463>
    object_record 1, 1, 18h, 884, 186, <offset motion_5487>
    object_record 1, 1, 19h, 729, 173, <offset motion_5499>
    object_record 1, 1, 1Ah, 477, 196, <offset motion_54AB>
    object_record 1, 1, 1Bh, 321, 158, <offset motion_54BD>
    object_record 1, 7, 1Ch, 110, 184, <offset motion_54CF>
    object_record 1, 1, 0, 892, 59, <offset motion_5595>
    object_record 1, 1, 3, 907, 78, <offset motion_573B>
    object_record 1, 1, 1, 796, 63, <offset motion_5595>
    object_record 1, 1, 4, 816, 83, <offset motion_574D>
    object_record 1, 1, 2, 700, 62, <offset motion_5595>
    object_record 1, 1, 5, 715, 83, <offset motion_575F>
    object_record 1, 1, 0, 220, 69, <offset motion_5595>
    object_record 1, 1, 3, 235, 88, <offset motion_573B>
    object_record 1, 1, 1, 412, 61, <offset motion_5595>
    object_record 1, 1, 4, 432, 81, <offset motion_574D>
    object_record 1, 1, 2, 316, 59, <offset motion_5595>
    object_record 1, 1, 5, 331, 80, <offset motion_575F>
    object_record 1, 1, 7, 650, 154, <offset motion_5595>
    object_record 1, 1, 12h, 931, 48, <offset motion_57A7>
    object_record 1, 1, 12h, 835, 48, <offset motion_57A7>
    object_record 1, 1, 12h, 739, 48, <offset motion_57A7>
    object_record 1, 1, 12h, 549, 50, <offset motion_57A7>
    object_record 1, 1, 12h, 453, 50, <offset motion_57A7>
    object_record 1, 1, 12h, 261, 50, <offset motion_57A7>
    object_record 1, 1, 8, 600, 0, <offset motion_54E1>
    object_record 82h, 1, 9, 202, 74, <offset motion_5795>
    object_record 82h, 1, 9, 299, 74, <offset motion_5795>
    object_record 82h, 1, 9, 395, 74, <offset motion_5795>
    object_record 82h, 1, 9, 491, 74, <offset motion_5795>
    object_record 82h, 1, 9, 587, 74, <offset motion_5795>
    object_record 82h, 1, 9, 683, 74, <offset motion_5795>
    object_record 82h, 1, 9, 779, 74, <offset motion_5795>
    object_record 82h, 1, 9, 875, 74, <offset motion_5795>
    object_record 82h, 1, 9, 971, 74, <offset motion_5795>
    object_record 82h, 1, 9, 1106, 72, <offset motion_5795>
    object_record 82h, 1, 9, 1176, 74, <offset motion_5795>
    object_record 0, 1, 6, 41, 184, <0>
    dw 0FFFFh
objects_02 label byte
    ; Room index 2
    object_record 1, 1, 0, 145, 91, <offset motion_586E>
    object_record 1, 1, 7, 172, 136, <offset motion_5880>
    object_record 1, 3, 21h, 158, 119, <offset motion_585C>
    object_record 81h, 1, 0Fh, 170, 162, <offset motion_5892>
    object_record 81h, 1, 1Bh, 146, 0, <offset motion_58A4>
    dw 0FFFFh
objects_03 label byte
    ; Room index 3
    object_record 1, 3, 19h, 0, 0, <offset motion_5932>
    object_record 1, 1, 6, 1470, 143, <offset motion_599E>
    object_record 1, 1, 27h, 1192, 186, <offset motion_597A>
    object_record 1, 3, 28h, 1200, 185, <offset motion_598C>
    object_record 1, 3, 26h, 0, 0, <offset motion_5920>
    object_record 1, 1, 1Bh, 1021, 112, <offset motion_59E6>
    object_record 1, 1, 4, 1060, 121, <offset motion_58FC>
    object_record 1, 1, 1Ah, 1013, 142, <offset motion_54E1>
    object_record 1, 1, 37h, 960, 63, <offset motion_5944>
    object_record 1, 7, 26h, 1497, 188, <offset motion_5475>
    object_record 1, 3, 41h, 740, 85, <offset motion_5A2E>
    object_record 1, 3, 34h, 960, 105, <offset motion_54E1>
    object_record 1, 1, 5, 715, 151, <offset motion_5A40>
object_389D label byte
    object_record 1, 3, 3Ah, 0, 0, <offset motion_5A52>
    object_record 1, 1, 1Eh, 860, 135, <offset motion_5595>
    object_record 1, 1, 0Bh, 324, 140, <offset motion_5A0A>
    object_record 1, 1, 2, 60, 139, <offset motion_5A1C>
    object_record 1, 3, 35h, 1420, 160, <offset motion_54E1>
    object_record 0, 1, 38h, 1491, 168, <0>
    object_record 1, 1, 21h, 1292, 179, <offset motion_54E1>
    object_record 1, 1, 20h, 1473, 170, <offset motion_5595>
    object_record 1, 1, 39h, 1303, 125, <offset motion_590E>
    object_record 1, 1, 0Dh, 1260, 125, <offset motion_59B0>
    object_record 1, 1, 1Eh, 1230, 135, <offset motion_5595>
    object_record 1, 1, 1Fh, 1190, 142, <offset motion_5595>
    object_record 1, 1, 11h, 1165, 130, <offset motion_59C2>
    object_record 1, 1, 15h, 1140, 126, <offset motion_59D4>
    object_record 1, 1, 1Fh, 910, 142, <offset motion_5595>
    object_record 1, 1, 1Eh, 860, 135, <offset motion_5595>
    object_record 2, 1, 2Ch, 788, 137, <offset motion_59F8>
    object_record 2, 1, 2Ch, 785, 151, <offset motion_59F8>
    object_record 2, 1, 2Ch, 791, 166, <offset motion_59F8>
    object_record 1, 1, 0Dh, 688, 142, <offset motion_59B0>
    object_record 1, 1, 11h, 720, 144, <offset motion_59C2>
    object_record 1, 1, 15h, 710, 153, <offset motion_59D4>
    object_record 1, 1, 20h, 610, 140, <offset motion_5595>
    object_record 1, 1, 11h, 530, 135, <offset motion_59C2>
    object_record 1, 1, 15h, 497, 130, <offset motion_59D4>
    object_record 1, 1, 1Fh, 455, 137, <offset motion_5595>
    object_record 1, 1, 0Dh, 410, 133, <offset motion_59B0>
    object_record 1, 1, 11h, 390, 122, <offset motion_59C2>
    object_record 1, 1, 1Fh, 292, 135, <offset motion_5595>
    object_record 1, 1, 1Eh, 334, 149, <offset motion_5595>
    object_record 1, 1, 1Eh, 330, 178, <offset motion_5595>
    object_record 1, 1, 0Dh, 238, 132, <offset motion_59B0>
    object_record 1, 1, 11h, 210, 122, <offset motion_59C2>
    object_record 1, 1, 15h, 186, 127, <offset motion_59D4>
    object_record 1, 1, 20h, 136, 136, <offset motion_5595>
    object_record 1, 1, 3, 42, 156, <offset motion_5571>
    object_record 2, 1, 2Ch, 26, 169, <offset motion_59F8>
    object_record 2, 1, 2Ch, 18, 139, <offset motion_59F8>
    object_record 81h, 3, 22h, 978, 67, <offset motion_5968>
    object_record 81h, 3, 22h, 996, 73, <offset motion_5968>
    object_record 81h, 3, 22h, 1045, 70, <offset motion_5968>
    object_record 81h, 3, 22h, 1398, 132, <offset motion_5968>
    object_record 81h, 3, 22h, 1404, 133, <offset motion_5968>
    object_record 81h, 3, 22h, 1400, 134, <offset motion_5968>
    object_record 81h, 3, 22h, 1540, 152, <offset motion_5956>
    dw 0FFFFh
objects_04 label byte
    ; Room index 4
    object_record 1, 1, 2, 130, 170, <offset motion_5B7C>
    object_record 1, 1, 3, 401, 136, <offset motion_5B8E>
    object_record 1, 1, 4, 420, 108, <offset motion_5BA0>
    object_record 1, 1, 3, 63, 160, <offset motion_5BB2>
    object_record 1, 1, 0, 300, 20, <offset motion_5595>
    object_record 1, 1, 1, 112, 165, <offset motion_5595>
    object_record 1, 1, 0Dh, 77, 163, <offset motion_54E1>
    object_record 0, 1, 8, 0, 147, <0>
    object_record 0, 1, 0Ah, 64, 176, <0>
    object_record 0, 1, 0Bh, 256, 170, <0>
    object_record 0, 1, 0Ch, 576, 134, <0>
    dw 0FFFFh
objects_05 label byte
    ; Room index 5
    object_record 1, 1, 4, 50, 120, <offset motion_5BC4>
    object_record 1, 1, 3, 280, 136, <offset motion_5BD6>
    object_record 1, 1, 4, 201, 170, <offset motion_5BE8>
    object_record 1, 1, 2, 370, 140, <offset motion_5BFA>
    object_record 1, 1, 3, 410, 163, <offset motion_5C0C>
object_3AC6 label byte
    object_record 1, 3, 0Fh, 0, 0, <offset motion_5C30>
    object_record 1, 1, 1Bh, 800, 125, <offset motion_5C42>
    object_record 1, 1, 1Bh, 860, 164, <offset motion_5C42>
object_3AE1 label byte
    object_record 1, 3, 1Ch, 797, 132, <offset motion_5571>
    object_record 1, 3, 1Dh, 829, 150, <offset motion_54E1>
object_3AF3 label byte
    object_record 1, 3, 1Ah, 822, 143, <offset motion_5C1E>
    object_record 1, 1, 0, 100, 20, <offset motion_5595>
    object_record 1, 1, 0, 550, 20, <offset motion_5595>
    object_record 1, 1, 0, 1000, 20, <offset motion_5595>
    object_record 1, 1, 0Dh, 77, 163, <offset motion_54E1>
    object_record 1, 1, 0Eh, 135, 170, <offset motion_54E1>
    object_record 1, 1, 0Dh, 589, 163, <offset motion_54E1>
    object_record 1, 1, 0Eh, 647, 170, <offset motion_54E1>
    object_record 0, 1, 8, 0, 147, <0>
    object_record 0, 1, 9, 64, 173, <0>
    object_record 0, 1, 0Bh, 256, 170, <0>
    object_record 0, 1, 9, 576, 173, <0>
    object_record 0, 1, 0Bh, 768, 170, <0>
    object_record 0, 1, 0Ch, 1088, 134, <0>
    dw 0FFFFh
objects_06 label byte
    ; Room index 6
    object_record 1, 1, 4, 36, 113, <offset motion_5C54>
    object_record 1, 1, 2, 187, 174, <offset motion_5C66>
    object_record 1, 1, 3, 260, 142, <offset motion_5C78>
    object_record 1, 1, 2, 396, 161, <offset motion_5C8A>
    object_record 1, 1, 4, 610, 173, <offset motion_5C9C>
    object_record 1, 3, 23h, 829, 132, <offset motion_5529>
    object_record 1, 3, 26h, 955, 140, <offset motion_54E1>
    object_record 1, 3, 27h, 959, 140, <offset motion_54E1>
    object_record 1, 3, 4, 940, -16, <offset motion_54E1>
    object_record 1, 1, 0, 100, 20, <offset motion_5595>
    object_record 1, 1, 0, 1000, 20, <offset motion_5595>
    object_record 1, 1, 1, 112, 165, <offset motion_5595>
    object_record 1, 1, 1, 624, 165, <offset motion_5595>
    object_record 1, 1, 0Dh, 77, 163, <offset motion_54E1>
    object_record 1, 1, 0Dh, 589, 163, <offset motion_54E1>
    object_record 0, 1, 8, 0, 147, <0>
    object_record 0, 1, 0Ah, 64, 176, <0>
    object_record 0, 1, 0Bh, 256, 170, <0>
    object_record 0, 1, 0Ah, 576, 176, <0>
    object_record 0, 1, 0Bh, 768, 170, <0>
    object_record 0, 1, 0Ch, 1088, 134, <0>
    dw 0FFFFh
objects_07 label byte
    ; Room index 7
    object_record 1, 1, 2, 40, 142, <offset motion_5CAE>
    object_record 1, 1, 4, 230, 154, <offset motion_5CC0>
    object_record 1, 1, 3, 430, 169, <offset motion_5CD2>
    object_record 1, 1, 2, 586, 131, <offset motion_5CE4>
    object_record 1, 1, 28h, 300, 140, <offset motion_5CF6>
    object_record 1, 1, 0, 300, 20, <offset motion_5595>
    object_record 1, 1, 0, 500, 20, <offset motion_5595>
    object_record 1, 1, 1, 112, 165, <offset motion_5595>
    object_record 1, 1, 0Dh, 77, 163, <offset motion_54E1>
    object_record 0, 1, 8, 0, 147, <0>
    object_record 0, 1, 0Ah, 64, 176, <0>
    object_record 0, 1, 0Bh, 256, 170, <0>
    object_record 0, 1, 0Ch, 576, 134, <0>
    dw 0FFFFh
objects_08 label byte
    ; Room index 8
    object_record 1, 1, 6, 65, 47, <offset motion_5D11>
    object_record 1, 1, 22h, 130, 81, <offset motion_5D47>
    object_record 1, 7, 6, 180, 75, <offset motion_5D23>
    object_record 1, 7, 6, 180, 75, <offset motion_5D35>
    object_record 1, 1, 4, 96, 93, <offset motion_54E1>
    object_record 81h, 1, 12h, 49, 168, <offset motion_5D59>
    object_record 81h, 1, 16h, 174, 156, <offset motion_5D6B>
    object_record 81h, 1, 1Ah, 222, 178, <offset motion_5D7D>
    object_record 1, 3, 0, 0, 0, <offset motion_5D8F>
    object_record 0, 1, 0, 13, 54, <0>
    object_record 0, 1, 1, 274, 87, <0>
    object_record 0, 1, 2, 74, 47, <0>
    object_record 0, 1, 3, 57, 127, <0>
    object_record 0, 1, 5, 179, 146, <0>
    dw 0FFFFh
objects_09 label byte
    ; Room index 9
    object_record 1, 1, 16h, 118, 82, <offset motion_54E1>
    object_record 1, 0, 0, 133, 126, <offset motion_54E1>
    object_record 1, 0, 10h, 192, 67, <offset motion_5DB8>
    object_record 1, 0, 0Fh, 220, 92, <offset motion_5DCA>
object_3D4D label byte
    object_record 1, 0, 11h, 236, 126, <offset motion_5DDC>
    object_record 1, 1, 17h, 0, 109, <offset motion_54E1>
    object_record 1, 1, 18h, 222, 94, <offset motion_54E1>
    object_record 1, 1, 19h, 269, 145, <offset motion_54E1>
    object_record 81h, 1, 4, 35, 97, <offset motion_5DEE>
    object_record 81h, 1, 4, 212, 88, <offset motion_5DEE>
    dw 0FFFFh
objects_10 label byte
    ; Room index 10
    object_record 1, 1, 7, 76, 140, <offset motion_5E13>
    object_record 1, 1, 0, 130, 88, <offset motion_54E1>
    object_record 1, 1, 0, 126, 89, <offset motion_54E1>
    object_record 1, 1, 0, 134, 90, <offset motion_54E1>
    object_record 1, 1, 0, 127, 91, <offset motion_54E1>
    object_record 1, 1, 1, 150, 86, <offset motion_54E1>
    object_record 1, 1, 1, 146, 87, <offset motion_54E1>
    object_record 1, 1, 1, 154, 88, <offset motion_54E1>
    object_record 1, 1, 1, 147, 89, <offset motion_54E1>
    object_record 1, 1, 2, 182, 82, <offset motion_54E1>
    object_record 1, 1, 2, 178, 83, <offset motion_54E1>
    object_record 1, 1, 2, 186, 84, <offset motion_54E1>
    object_record 1, 1, 2, 179, 85, <offset motion_54E1>
    object_record 82h, 1, 3, 8, 166, <offset motion_5E25>
    object_record 82h, 1, 3, 18, 116, <offset motion_5E25>
    object_record 82h, 1, 3, 144, 142, <offset motion_5E25>
    object_record 82h, 1, 3, 204, 143, <offset motion_5E25>
    object_record 82h, 1, 3, 211, 117, <offset motion_5E25>
    object_record 82h, 1, 3, 222, 115, <offset motion_5E25>
    object_record 82h, 1, 3, 230, 118, <offset motion_5E25>
    object_record 82h, 1, 3, 240, 153, <offset motion_5E25>
    object_record 82h, 1, 3, 250, 149, <offset motion_5E25>
    object_record 82h, 1, 3, 251, 95, <offset motion_5E25>
    object_record 82h, 1, 3, 262, 130, <offset motion_5E25>
    object_record 82h, 1, 3, 263, 164, <offset motion_5E25>
    object_record 82h, 1, 3, 274, 149, <offset motion_5E25>
    object_record 82h, 1, 3, 281, 90, <offset motion_5E25>
    dw 0FFFFh
objects_11 label byte
    ; Room index 11
    object_record 1, 1, 3, 70, 160, <offset motion_5E4D>
object_3E83 label byte
    object_record 1, 1, 0Ch, 127, 86, <offset motion_5E71>
object_3E8C label byte
    object_record 1, 3, 8, 150, 100, <offset motion_5E5F>
    object_record 1, 1, 1, 108, 141, <offset motion_5E83>
    object_record 1, 1, 2, 112, 82, <offset motion_5E95>
    object_record 0, 1, 0, 7, 113, <0>
    dw 0FFFFh
objects_12 label byte
    ; Room index 12
    object_record 1, 1, 0, 144, -3, <offset motion_5EA7>
    object_record 1, 1, 1, 133, 88, <offset motion_5595>
    dw 0FFFFh
objects_13 label byte
    ; Room index 13
    object_record 1, 3, 0Dh, 0, 0, <offset motion_54E1>
    object_record 1, 1, 1, 135, 94, <offset motion_5EB9>
object_3ED8 label byte
    object_record 1, 3, 1, 135, 94, <offset motion_5ECB>
    object_record 1, 1, 0Fh, 250, 170, <offset motion_5EDD>
    dw 0FFFFh
objects_14 label byte
    ; Room index 14
    object_record 1, 3, 0Dh, 0, 0, <offset motion_54E1>
    object_record 1, 3, 4, 74, 116, <offset motion_5F37>
    object_record 1, 3, 4, 203, 100, <offset motion_5F37>
    object_record 1, 3, 4, 261, 131, <offset motion_5F37>
object_3F10 label byte
    object_record 1, 3, 3, 258, 125, <offset motion_5F49>
    object_record 1, 1, 0, 63, 112, <offset motion_5EEF>
    object_record 1, 1, 1, 135, 94, <offset motion_5F01>
    object_record 1, 1, 2, 191, 89, <offset motion_5F13>
    object_record 1, 1, 3, 258, 125, <offset motion_5F25>
    dw 0FFFFh
objects_15 label byte
    ; Room index 15
    object_record 1, 1, 22h, 70, 124, <offset motion_5F5B>
    object_record 1, 1, 26h, 50, 132, <offset motion_5F6D>
    object_record 1, 1, 5, 74, 121, <offset motion_5F7F>
    object_record 1, 3, 2Ah, 84, 121, <offset motion_5F91>
    object_record 1, 3, 2Eh, 92, 116, <offset motion_5FA3>
    object_record 1, 3, 2Eh, 100, 100, <offset motion_5FB5>
    object_record 1, 3, 2Eh, 110, 105, <offset motion_5FC7>
    object_record 1, 3, 2Eh, 100, 105, <offset motion_5FD9>
    object_record 81h, 1, 32h, 10, 0, <offset motion_5FEB>
    object_record 1, 1, 0, 76, 55, <offset motion_54E1>
    object_record 1, 1, 1, 167, 24, <offset motion_54E1>
    object_record 0, 1, 2, 72, 174, <0>
    object_record 0, 1, 3, 272, 133, <0>
    object_record 0, 1, 4, 45, 170, <0>
    dw 0FFFFh
objects_16 label byte
    ; Room index 16
    object_record 1, 3, 4, 16, 54, <offset motion_624A>
object_3FC8 label byte
    object_record 1, 3, 14h, 159, 89, <offset motion_625C>
    object_record 1, 3, 19h, 161, 89, <offset motion_626E>
    object_record 1, 1, 1Dh, 156, 155, <offset motion_54E1>
    object_record 81h, 1, 1Eh, 194, 97, <offset motion_6280>
    object_record 81h, 1, 22h, 89, 92, <offset motion_6292>
    object_record 81h, 1, 26h, 51, 89, <offset motion_62A4>
    object_record 0, 1, 0, 24, 149, <0>
    object_record 1, 1, 1, 79, 133, <offset motion_54E1>
    object_record 0, 1, 2, 81, 176, <0>
    object_record 1, 1, 3, 126, 58, <offset motion_54E1>
    dw 0FFFFh
objects_17 label byte
    ; Room index 17
    object_record 1, 3, 0, 0, 0, <offset motion_633D>
object_402D label byte
    object_record 1, 3, 0Ch, 75, 161, <offset motion_54E1>
    object_record 1, 1, 8, 105, 51, <offset motion_634F>
    object_record 0, 1, 4, 0, 48, <0>
    object_record 0, 1, 5, 32, 84, <0>
    object_record 0, 1, 6, 256, 45, <0>
    object_record 0, 1, 7, 224, 96, <0>
    dw 0FFFFh
objects_18 label byte
    ; Room index 18
    object_record 1, 3, 0, 0, 0, <offset motion_633D>
    object_record 81h, 1, 4, 247, 0, <offset motion_6367>
    object_record 81h, 1, 0Ah, 159, 141, <offset motion_6379>
    dw 0FFFFh
objects_19 label byte
    ; Room index 19
    object_record 1, 3, 0, 0, 0, <offset motion_633D>
    object_record 1, 1, 4, 250, 166, <offset motion_54E1>
    object_record 1, 1, 5, 80, 109, <offset motion_54E1>
    object_record 1, 1, 6, 256, 136, <offset motion_54E1>
    object_record 81h, 1, 12h, 127, 0, <offset motion_6395>
    object_record 81h, 3, 7, 363, 138, <offset motion_63A7>
    object_record 81h, 3, 18h, 230, 176, <offset motion_63B9>
    object_record 81h, 3, 1Ch, 420, 100, <offset motion_63CB>
    object_record 81h, 3, 1Ch, 461, 112, <offset motion_63DD>
    dw 0FFFFh
objects_20 label byte
    ; Room index 20
    object_record 1, 3, 0, 0, 0, <offset motion_633D>
    object_record 1, 1, 17h, 12, 79, <offset motion_64BC>
    object_record 81h, 1, 14h, 167, 22, <offset motion_6498>
    object_record 81h, 3, 16h, 392, 17, <offset motion_64AA>
    object_record 81h, 1, 6, 422, 104, <offset motion_6462>
    object_record 81h, 1, 0Ah, 217, 0, <offset motion_6474>
    object_record 81h, 1, 0Eh, 238, 0, <offset motion_6486>
    object_record 0, 1, 4, 0, 121, <0>
    object_record 0, 1, 5, 243, 163, <0>
    dw 0FFFFh
objects_21 label byte
    ; Room index 21
    object_record 1, 1, 12h, 171, 107, <offset motion_5595>
object_4131 label byte
    object_record 1, 1, 23h, 282, 163, <offset motion_6557>
    object_record 1, 3, 14h, 448, 162, <offset motion_650F>
    object_record 1, 3, 17h, 420, 160, <offset motion_6521>
    object_record 1, 1, 1Eh, 86, 62, <offset motion_6533>
    object_record 1, 1, 0, 142, 85, <offset motion_6545>
    object_record 81h, 1, 0Ch, 182, 0, <offset motion_64EB>
    object_record 81h, 1, 3, 40, 183, <offset motion_64FD>
    dw 0FFFFh
objects_22 label byte
    ; Room index 22
    object_record 1, 3, 7, 115, 86, <offset motion_65B6>
    object_record 1, 3, 1Ah, 102, 74, <offset motion_5529>
    object_record 1, 3, 1Ah, 127, 74, <offset motion_5529>
object_418D label byte
    object_record 1, 3, 0, 0, 0, <offset motion_633D>
    object_record 1, 3, 28h, 111, 50, <offset motion_5529>
    object_record 1, 3, 29h, 246, 183, <offset motion_65A4>
    object_record 1, 1, 4, 21, 171, <offset motion_54E1>
    object_record 1, 1, 5, 297, 152, <offset motion_54E1>
    object_record 1, 1, 6, 205, 138, <offset motion_54E1>
    object_record 81h, 1, 20h, 20, 124, <offset motion_65C8>
    object_record 81h, 1, 24h, 294, 105, <offset motion_65DA>
    dw 0FFFFh
objects_23 label byte
    ; Room index 23
    object_record 1, 1, 4, 106, 75, <offset motion_5595>
object_41E0 label byte
    object_record 1, 3, 0, 0, 0, <offset motion_633D>
    dw 0FFFFh
objects_24 label byte
    ; Room index 24
    object_record 1, 0, 5, 92, 97, <offset motion_6671>
object_41F4 label byte
    object_record 1, 0, 0Fh, 92, 97, <offset motion_665F>
object_41FD label byte
    object_record 1, 3, 0, 0, 0, <offset motion_633D>
    object_record 1, 3, 15h, 98, 55, <offset motion_5529>
    object_record 0, 1, 4, 64, 82, <0>
    dw 0FFFFh
objects_25 label byte
    ; Room index 25
    object_record 1, 7, 0Bh, 119, 91, <offset motion_668D>
    object_record 1, 3, 0Eh, 0, 0, <offset motion_54E1>
object_422C label byte
    object_record 1, 3, 12h, 164, 94, <offset motion_5595>
object_4235 label byte
    object_record 1, 3, 0, 0, 0, <offset motion_633D>
    dw 0FFFFh
objects_26 label byte
    ; Room index 26
    object_record 1, 1, 1Bh, 180, 102, <offset motion_66B1>
    object_record 1, 3, 0Dh, 177, 68, <offset motion_54E1>
    object_record 1, 3, 0Eh, 155, 95, <offset motion_54E1>
    object_record 1, 1, 25h, 64, 67, <offset motion_66E7>
    object_record 1, 1, 1Dh, 133, 117, <offset motion_54E1>
    object_record 1, 1, 20h, 210, 170, <offset motion_54E1>
    object_record 1, 1, 21h, 89, 172, <offset motion_54E1>
    object_record 1, 1, 1Fh, 230, 136, <offset motion_54E1>
    object_record 83h, 1, 0, 76, 131, <offset motion_66C3>
    object_record 83h, 1, 0, 195, 129, <offset motion_66C3>
    object_record 81h, 1, 2Dh, 228, 98, <offset motion_66D5>
    object_record 81h, 1, 22h, 152, 58, <offset motion_669F>
    object_record 81h, 1, 22h, 159, 60, <offset motion_669F>
    object_record 81h, 1, 22h, 165, 56, <offset motion_669F>
    object_record 81h, 1, 22h, 169, 59, <offset motion_669F>
    object_record 81h, 1, 22h, 174, 57, <offset motion_669F>
    dw 0FFFFh
objects_27 label byte
    ; Room index 27
    object_record 1, 1, 5, 189, 124, <offset motion_54E1>
object_42DB label byte
    object_record 1, 3, 0, 0, 0, <offset motion_633D>
    dw 0FFFFh
objects_28 label byte
    ; Room index 28
    object_record 1, 1, 0, 87, 125, <offset motion_54E1>
    object_record 1, 3, 6, 99, 131, <offset motion_671D>
    object_record 1, 1, 5, 210, 91, <offset motion_54E1>
    object_record 1, 3, 7, 224, 94, <offset motion_672F>
    object_record 81h, 1, 8, 120, 69, <offset motion_6741>
    object_record 81h, 1, 0Bh, 74, 83, <offset motion_6753>
    dw 0FFFFh
objects_29 label byte
    ; Room index 29
    object_record 1, 1, 0, 148, 81, <offset motion_677B>
    object_record 1, 3, 0Ah, 141, 39, <offset motion_5529>
    object_record 1, 1, 9, 148, 110, <offset motion_54E1>
    object_record 1, 7, 0, 96, 81, <offset motion_678D>
    object_record 1, 7, 0, 192, 81, <offset motion_678D>
    dw 0FFFFh
objects_30 label byte
    ; Room index 30
    object_record 1, 1, 7, 979, 85, <offset motion_679F>
    object_record 1, 1, 12h, 651, 105, <offset motion_67B1>
    object_record 1, 1, 13h, 1087, 83, <offset motion_67C3>
    object_record 1, 1, 1, 461, 76, <offset motion_681D>
    object_record 1, 1, 2, 1382, 57, <offset motion_682F>
    object_record 1, 3, 4, 86, 72, <offset motion_6841>
    object_record 1, 3, 29h, 714, 107, <offset motion_5595>
    object_record 1, 1, 14h, 678, 91, <offset motion_67D5>
    object_record 1, 1, 14h, 683, 91, <offset motion_67E7>
    object_record 1, 1, 14h, 688, 91, <offset motion_67F9>
    object_record 1, 1, 14h, 693, 91, <offset motion_680B>
    object_record 1, 3, 16h, 0, 0, <offset motion_5529>
    object_record 1, 1, 30h, 600, -20, <offset motion_5529>
    object_record 1, 3, 36h, 1354, 2, <offset motion_5529>
    object_record 1, 1, 1Ch, 877, 115, <offset motion_6853>
    object_record 1, 3, 0Fh, 2052, 60, <offset motion_54E1>
    object_record 1, 1, 15h, 1587, 86, <offset motion_5595>
    object_record 1, 3, 26h, 1372, 112, <offset motion_5529>
    object_record 1, 3, 26h, 1457, 111, <offset motion_5529>
    object_record 1, 3, 26h, 503, 76, <offset motion_5529>
    object_record 1, 1, 30h, 1902, -20, <offset motion_5529>
    object_record 1, 3, 39h, 1378, 55, <offset motion_553B>
    object_record 1, 3, 3Ch, 1992, 9, <offset motion_55A7>
    object_record 1, 3, 3Dh, 1992, 9, <offset motion_5595>
    object_record 1, 1, 3, 487, 81, <offset motion_5595>
    object_record 1, 1, 10h, 2063, 92, <offset motion_6865>
    object_record 1, 1, 0, 140, 60, <offset motion_54E1>
    object_record 81h, 3, 22h, 1576, 1, <offset motion_6877>
    object_record 81h, 3, 22h, 1569, 0, <offset motion_6889>
    object_record 81h, 3, 22h, 1583, 1, <offset motion_689B>
    object_record 81h, 3, 22h, 1562, 1, <offset motion_68AD>
    object_record 81h, 3, 22h, 1580, 0, <offset motion_68BF>
    object_record 81h, 3, 22h, 1565, 1, <offset motion_68D1>
    object_record 81h, 3, 22h, 1579, 1, <offset motion_68E3>
    object_record 81h, 3, 22h, 1572, 0, <offset motion_68F5>
    object_record 81h, 3, 22h, 1580, 1, <offset motion_6907>
    dw 0FFFFh
objects_31 label byte
    ; Room index 31
    object_record 1, 3, 0, 161, 98, <offset motion_6A18>
    object_record 1, 3, 0Eh, 118, 55, <offset motion_5529>
    object_record 1, 3, 10h, 125, 138, <offset motion_5529>
    object_record 1, 3, 10h, 138, 150, <offset motion_5529>
    object_record 1, 3, 10h, 110, 143, <offset motion_5529>
    object_record 1, 3, 10h, 113, 165, <offset motion_5529>
    object_record 1, 3, 10h, 133, 173, <offset motion_5529>
    object_record 1, 3, 10h, 120, 180, <offset motion_5529>
    object_record 1, 1, 7, 204, 97, <offset motion_6A3C>
    object_record 1, 1, 5, 196, 140, <offset motion_6A4E>
    object_record 81h, 3, 0Bh, 164, 73, <offset motion_6A2A>
    dw 0FFFFh
objects_32 label byte
    ; Room index 32
    object_record 1, 1, 0Ah, 122, 108, <offset motion_6AA7>
    object_record 1, 3, 24h, 290, 9, <offset motion_555F>
object_450A label byte
    object_record 1, 1, 14h, 337, 72, <offset motion_6AB9>
object_4513 label byte
    object_record 1, 1, 1Eh, 343, 110, <offset motion_6ACB>
object_451C label byte
    object_record 1, 1, 1Eh, 367, 110, <offset motion_6ADD>
object_4525 label byte
    object_record 1, 3, 2Bh, 133, 157, <offset motion_6A95>
    object_record 1, 3, 13h, 115, 72, <offset motion_54E1>
    object_record 1, 7, 1, 349, 142, <offset motion_6B13>
    object_record 1, 7, 1, 349, 142, <offset motion_6B01>
    object_record 1, 7, 2, 485, 97, <offset motion_6AEF>
    object_record 1, 1, 3, 579, 108, <offset motion_54E1>
    object_record 1, 1, 2, 485, 97, <offset motion_54E1>
    object_record 0, 1, 0, 0, 158, <0>
    object_record 0, 1, 1, 349, 142, <0>
    dw 0FFFFh
objects_33 label byte
    ; Room index 33
    object_record 1, 1, 9, 336, 126, <offset motion_6B48>
object_4581 label byte
    object_record 1, 3, 14h, 341, 126, <offset motion_54E1>
    object_record 1, 3, 15h, 339, 141, <offset motion_54E1>
    object_record 1, 3, 15h, 343, 137, <offset motion_54E1>
    object_record 1, 3, 16h, 344, 145, <offset motion_54E1>
    object_record 1, 7, 1, 57, 142, <offset motion_6B5A>
    object_record 1, 7, 5, 545, 120, <offset motion_6B6C>
    object_record 1, 1, 2, 219, 174, <offset motion_54E1>
    object_record 1, 1, 3, 369, 185, <offset motion_54E1>
    object_record 1, 1, 4, 415, 157, <offset motion_54E1>
    object_record 0, 1, 0, 234, 184, <0>
    object_record 0, 1, 1, 393, 185, <0>
    dw 0FFFFh
objects_34 label byte
    ; Room index 34
    object_record 1, 1, 4, 131, 149, <offset motion_5529>
    object_record 1, 7, 1, 86, 148, <offset motion_6B86>
    object_record 1, 1, 1, 86, 148, <offset motion_54E1>
    object_record 0, 1, 0, 0, 172, <0>
    object_record 0, 1, 2, 212, 143, <0>
    object_record 0, 1, 3, 9, 0, <0>
    dw 0FFFFh
objects_35 label byte
    ; Room index 35
    object_record 1, 1, 1Fh, 467, 100, <offset motion_6BF2>
object_4627 label byte
    object_record 1, 3, 45h, 734, 139, <offset motion_5517>
    object_record 1, 1, 44h, 89, 156, <offset motion_6BBC>
    object_record 1, 1, 43h, 925, 105, <offset motion_6B98>
    object_record 1, 3, 4Ch, 932, 81, <offset motion_5595>
    object_record 1, 1, 5, 724, 140, <offset motion_6BE0>
    object_record 1, 1, 6, 393, 124, <offset motion_6C5E>
    object_record 1, 7, 7, 484, 110, <offset motion_6BAA>
    object_record 1, 1, 8, 743, 97, <offset motion_6C04>
    object_record 1, 1, 8Bh, 744, 84, <offset motion_6C16>
    object_record 1, 1, 88h, 827, 98, <offset motion_6C04>
    object_record 1, 1, 0Bh, 828, 85, <offset motion_6C28>
    object_record 1, 1, 11h, 765, 73, <offset motion_6C3A>
    object_record 1, 1, 17h, 813, 82, <offset motion_6C4C>
    object_record 1, 3, 4Ch, 932, 81, <offset motion_5595>
    object_record 1, 1, 1, 197, 168, <offset motion_54E1>
    object_record 1, 1, 0, 640, 44, <offset motion_54E1>
    object_record 1, 1, 48h, 120, 0, <offset motion_6BCE>
    object_record 1, 1, 2, 873, 144, <offset motion_54E1>
    object_record 0, 1, 3, 606, 168, <0>
    object_record 0, 1, 4, 243, 162, <0>
    object_record 0, 1, 7, 484, 110, <0>
    dw 0FFFFh
objects_36 label byte
    ; Room index 36
    object_record 1, 1, 2, 35, 171, <offset motion_6C8E>
object_46EF label byte
    object_record 1, 1, 2, 56, 169, <offset motion_6CA0>
    object_record 1, 1, 13h, 276, 101, <offset motion_6CB2>
    object_record 81h, 1, 0Bh, 56, 110, <offset motion_6CC4>
    object_record 0, 1, 0, 190, 186, <0>
    object_record 0, 1, 1, 299, 152, <0>
    dw 0FFFFh
objects_37 label byte
    ; Room index 37
    object_record 1, 1, 1, 130, 71, <offset motion_54E1>
object_4727 label byte
    object_record 1, 1, 4, 156, 72, <offset motion_54E1>
object_4730 label byte
    object_record 1, 1, 2, 160, 76, <offset motion_54E1>
object_4739 label byte
    object_record 1, 1, 3, 126, 90, <offset motion_54E1>
object_4742 label byte
    object_record 1, 1, 5, 138, 103, <offset motion_54E1>
object_474B label byte
    object_record 1, 1, 1, 148, 96, <offset motion_54E1>
object_4754 label byte
    object_record 1, 1, 6, 170, 101, <offset motion_54E1>
object_475D label byte
    object_record 1, 1, 4, 180, 104, <offset motion_54E1>
object_4766 label byte
    object_record 1, 1, 2, 121, 111, <offset motion_54E1>
object_476F label byte
    object_record 1, 1, 5, 144, 128, <offset motion_54E1>
object_4778 label byte
    object_record 1, 1, 6, 151, 120, <offset motion_54E1>
object_4781 label byte
    object_record 1, 1, 4, 158, 127, <offset motion_54E1>
object_478A label byte
    object_record 1, 1, 3, 166, 111, <offset motion_54E1>
object_4793 label byte
    object_record 1, 3, 0Ch, 166, 129, <offset motion_6CE1>
    dw 0FFFFh
objects_38 label byte
    ; Room index 38
    object_record 1, 1, 3, 253, 95, <offset motion_6CF3>
    object_record 1, 1, 4, 500, 0, <offset motion_5529>
    object_record 1, 1, 4, 500, 0, <offset motion_5529>
    object_record 1, 1, 4, 500, 0, <offset motion_5529>
    object_record 1, 1, 4, 500, 0, <offset motion_5529>
    object_record 81h, 1, 0, 50, 96, <offset motion_54E1>
    object_record 81h, 1, 1, 50, 106, <offset motion_54E1>
    object_record 81h, 1, 2, 50, 120, <offset motion_54E1>
    dw 0FFFFh
objects_39 label byte
    ; Room index 39
    object_record 1, 1, 3, 128, 0, <offset motion_54E1>
    object_record 1, 1, 2, 84, 0, <offset motion_5595>
    object_record 1, 1, 7, 275, 92, <offset motion_6D05>
    object_record 1, 3, 10h, 37, 122, <offset motion_6D29>
    object_record 1, 3, 13h, 30, 118, <offset motion_6D17>
    object_record 1, 3, 14h, 123, 129, <offset motion_5595>
    object_record 1, 3, 11h, 116, 168, <offset motion_5595>
    object_record 1, 1, 12h, 259, 144, <offset motion_6D3B>
    object_record 81h, 1, 8, 105, 151, <offset motion_6D4D>
    object_record 1, 1, 1, 275, 92, <offset motion_54E1>
    object_record 0, 1, 0, 82, 0, <0>
    dw 0FFFFh
objects_40 label byte
    ; Room index 40
    object_record 1, 0, 39h, 133, 122, <offset motion_5595>
object_4856 label byte
    object_record 1, 1, 23h, 531, 147, <offset motion_6D73>
    object_record 1, 3, 3Bh, 551, 123, <offset motion_5529>
    object_record 1, 3, 3Eh, 136, 87, <offset motion_54E1>
    object_record 1, 1, 0, 191, 153, <offset motion_54E1>
    object_record 1, 1, 1, 296, 188, <offset motion_54E1>
    object_record 1, 1, 2, 452, 172, <offset motion_54E1>
    object_record 1, 1, 3, 751, 121, <offset motion_54E1>
    object_record 1, 1, 85h, 1084, 102, <offset motion_54E1>
    object_record 1, 1, 6, 1100, 91, <offset motion_54E1>
    dw 0FFFFh
objects_41 label byte
    ; Room index 41
    object_record 1, 1, 11h, 848, 122, <offset motion_6D85>
object_48B2 label byte
    object_record 1, 1, 26h, 269, 134, <offset motion_6DA9>
object_48BB label byte
    object_record 1, 3, 10h, 267, 143, <offset motion_5595>
object_48C4 label byte
    object_record 1, 3, 0Fh, 848, 150, <offset motion_6D97>
    object_record 1, 3, 0B5h, 855, 81, <offset motion_5529>
    object_record 1, 1, 0Bh, 265, 146, <offset motion_6DBB>
    object_record 1, 1, 0Bh, 897, 167, <offset motion_6DBB>
    object_record 1, 1, 2, 121, 147, <offset motion_54E1>
    object_record 1, 1, 4, 216, 168, <offset motion_54E1>
    object_record 1, 1, 1, 250, 194, <offset motion_54E1>
    object_record 1, 1, 6, 672, 113, <offset motion_54E1>
    dw 0FFFFh
objects_42 label byte
    ; Room index 42
    object_record 1, 1, 32h, 979, 93, <offset motion_6E09>
object_4917 label byte
    object_record 1, 1, 38h, 1043, 115, <offset motion_54E1>
    object_record 1, 1, 0Bh, 600, 129, <offset motion_6E1B>
object_4929 label byte
    object_record 1, 1, 24h, 505, 106, <offset motion_54E1>
object_4932 label byte
    object_record 1, 3, 30h, 493, 148, <offset motion_5595>
object_493B label byte
    object_record 1, 3, 0Ch, 537, 143, <offset motion_6E2D>
    dw 0FFFFh
objects_43 label byte
    ; Room index 43
    object_record 1, 1, 13h, 747, 82, <offset motion_54E1>
    object_record 1, 1, 0Bh, 564, 145, <offset motion_6E44>
    object_record 1, 3, 0Eh, 743, 82, <offset motion_5529>
    object_record 1, 1, 8, 228, 187, <offset motion_54E1>
    object_record 1, 1, 9, 994, 185, <offset motion_54E1>
    dw 0FFFFh
objects_44 label byte
    ; Room index 44
    object_record 1, 1, 27h, 122, 169, <offset motion_6E56>
    object_record 1, 3, 0Eh, 143, 151, <offset motion_5595>
    object_record 1, 3, 6, 222, 159, <offset motion_5595>
    object_record 1, 3, 0Eh, 226, 178, <offset motion_5595>
    object_record 1, 3, 0Ah, 131, 165, <offset motion_5595>
    object_record 1, 3, 0Eh, 125, 168, <offset motion_5595>
    object_record 1, 3, 5, 194, 169, <offset motion_5595>
    object_record 1, 1, 39h, 0, 149, <offset motion_54E1>
    dw 0FFFFh
objects_45 label byte
    ; Room index 45
    object_record 1, 1, 1, 121, 23, <offset motion_55A7>
    object_record 1, 1, 0, 120, 79, <offset motion_55A7>
    object_record 1, 1, 3, 120, 0, <offset motion_5595>
    object_record 1, 7, 4, 262, 130, <offset motion_6EB0>
    object_record 1, 7, 4, 217, 130, <offset motion_6EC2>
    object_record 1, 7, 4, 239, 130, <offset motion_6ED4>
    object_record 1, 7, 4, 227, 130, <offset motion_6EE6>
    object_record 1, 1, 4, -20, 152, <offset motion_6E68>
    object_record 1, 1, 4, -30, 153, <offset motion_6E7A>
    object_record 1, 1, 4, -40, 155, <offset motion_6E8C>
    object_record 1, 1, 4, -50, 157, <offset motion_6E9E>
    object_record 1, 3, 0Ch, 267, 121, <offset motion_6EF8>
    object_record 1, 3, 0Ch, 222, 118, <offset motion_6EF8>
    object_record 1, 3, 0Ch, 244, 115, <offset motion_6EF8>
    object_record 1, 3, 0Ch, 232, 111, <offset motion_6EF8>
    object_record 3, 1, 10h, 265, 182, <offset motion_6F0A>
    object_record 3, 1, 14h, 4, 186, <offset motion_6F1C>
    object_record 3, 1, 10h, 89, 195, <offset motion_6F0A>
    object_record 3, 1, 14h, 151, 191, <offset motion_6F1C>
    object_record 3, 1, 10h, 229, 187, <offset motion_6F0A>
    object_record 3, 1, 14h, 287, 177, <offset motion_6F1C>
    object_record 3, 1, 10h, 283, 194, <offset motion_6F0A>
    object_record 3, 1, 14h, 190, 192, <offset motion_6F1C>
    object_record 3, 1, 10h, 62, 184, <offset motion_6F0A>
    object_record 3, 1, 14h, 18, 197, <offset motion_6F1C>
    dw 0FFFFh
objects_46 label byte
    ; Room index 46
    object_record 1, 1, 0, 254, 132, <offset motion_6F7B>
    object_record 1, 3, 12h, 222, 45, <offset motion_5595>
    object_record 1, 3, 1, 248, 56, <offset motion_54E1>
    object_record 1, 3, 1, 238, 65, <offset motion_54E1>
    object_record 1, 3, 1, 257, 67, <offset motion_54E1>
    object_record 1, 1, 1Dh, 39, 131, <offset motion_6F8D>
    object_record 1, 1, 24h, 149, 30, <offset motion_5595>
    object_record 1, 1, 25h, 149, 89, <offset motion_55A7>
    object_record 1, 1, 26h, 147, 29, <offset motion_54E1>
    object_record 1, 1, 0Dh, 244, 130, <offset motion_5595>
    dw 0FFFFh
objects_47 label byte
    ; Room index 47
    object_record 1, 1, 9, 76, 106, <offset motion_6F9F>
object_4B07 label byte
    object_record 1, 1, 0Eh, 233, 89, <offset motion_6FB1>
object_4B10 label byte
    object_record 1, 3, 0Eh, 233, 113, <offset motion_6FD5>
object_4B19 label byte
    object_record 1, 3, 0Eh, 233, 113, <offset motion_6FC3>
    object_record 1, 1, 0Dh, 78, 18, <offset motion_5595>
object_4B2B label byte
    object_record 1, 0, 2, 32, 73, <offset motion_55A7>
object_4B34 label byte
    object_record 1, 0, 83h, 231, 91, <offset motion_55A7>
object_4B3D label byte
    object_record 1, 0, 4, 98, 101, <offset motion_55A7>
object_4B46 label byte
    object_record 1, 0, 85h, 197, 108, <offset motion_55A7>
object_4B4F label byte
    object_record 1, 0, 6, 127, 119, <offset motion_55A7>
object_4B58 label byte
    object_record 1, 0, 87h, 178, 124, <offset motion_55A7>
    dw 0FFFFh
objects_48 label byte
    ; Room index 48
    object_record 1, 1, 1, 140, 74, <offset motion_55A7>
object_4B6C label byte
    object_record 1, 0, 8, 304, 35, <offset motion_5595>
object_4B75 label byte
    object_record 1, 0, 2, 32, 73, <offset motion_5595>
object_4B7E label byte
    object_record 1, 0, 83h, 231, 91, <offset motion_5595>
object_4B87 label byte
    object_record 1, 0, 4, 98, 101, <offset motion_5595>
object_4B90 label byte
    object_record 1, 0, 85h, 197, 108, <offset motion_5595>
    dw 0FFFFh
objects_49 label byte
    ; Room index 49
    object_record 1, 1, 0Fh, 153, 113, <offset motion_5595>
    object_record 1, 3, 1Ch, 140, 67, <offset motion_5595>
object_4BAD label byte
    object_record 1, 3, 1Eh, 256, 187, <offset motion_6FF9>
    object_record 1, 3, 1Fh, 144, 121, <offset motion_54E1>
    object_record 1, 1, 0, 128, 45, <offset motion_6FE7>
object_4BC8 label byte
    object_record 1, 0, 8, 304, 35, <offset motion_5595>
object_4BD1 label byte
    object_record 1, 0, 2, 32, 73, <offset motion_5595>
object_4BDA label byte
    object_record 1, 0, 83h, 231, 91, <offset motion_5595>
    dw 0FFFFh
objects_50 label byte
    ; Room index 50
    object_record 1, 1, 13h, 111, 150, <offset motion_700B>
    object_record 1, 1, 27h, 271, 82, <offset motion_5595>
    dw 0FFFFh
objects_51 label byte
    ; Room index 51
    object_record 1, 1, 1Eh, 237, 154, <offset motion_701D>
    object_record 1, 1, 0A7h, 32, 82, <offset motion_5595>
    dw 0FFFFh
objects_52 label byte
    ; Room index 52
    object_record 1, 1, 17h, 150, 89, <offset motion_702F>
    object_record 1, 3, 1Ch, 153, 100, <offset motion_54E1>
    object_record 1, 1, 23h, 140, 92, <offset motion_5595>
    object_record 1, 1, 27h, 271, 82, <offset motion_5595>
    dw 0FFFFh
objects_53 label byte
    ; Room index 53
    object_record 1, 1, 19h, 104, 176, <offset motion_7041>
    object_record 1, 1, 0A7h, 32, 82, <offset motion_5595>
    dw 0FFFFh
objects_54 label byte
    ; Room index 54
    object_record 1, 1, 1Bh, 154, 166, <offset motion_7053>
    object_record 1, 1, 27h, 271, 82, <offset motion_5595>
    dw 0FFFFh
objects_55 label byte
    ; Room index 55
    object_record 1, 1, 21h, 165, 89, <offset motion_7065>
    object_record 1, 3, 1Ch, 169, 108, <offset motion_54E1>
    object_record 1, 1, 20h, 165, 36, <offset motion_5595>
    object_record 1, 1, 0A7h, 32, 82, <offset motion_5595>
    dw 0FFFFh
objects_56 label byte
    ; Room index 56
    object_record 1, 1, 31h, 258, 161, <offset motion_7077>
    object_record 1, 1, 31h, 74, 151, <offset motion_7089>
    object_record 1, 1, 31h, 33, 187, <offset motion_709B>
    object_record 1, 1, 31h, 273, 187, <offset motion_70AD>
    object_record 1, 3, 31h, 255, 162, <offset motion_55A7>
    object_record 1, 3, 31h, 74, 151, <offset motion_55A7>
    object_record 1, 3, 31h, 28, 189, <offset motion_55A7>
    object_record 1, 3, 31h, 268, 189, <offset motion_55A7>
    object_record 1, 1, 2Eh, 258, 22, <offset motion_54E1>
    object_record 1, 1, 2Fh, 257, 163, <offset motion_70D1>
    object_record 1, 1, 32h, 261, 40, <offset motion_54E1>
    object_record 1, 3, 33h, 78, 155, <offset motion_5595>
    object_record 1, 3, 34h, 37, 155, <offset motion_5595>
    object_record 1, 3, 35h, 37, 190, <offset motion_5595>
    object_record 1, 3, 36h, 261, 33, <offset motion_54E1>
    object_record 1, 1, 28h, 271, 77, <offset motion_70BF>
    object_record 1, 3, 14h, 268, 141, <offset motion_54E1>
    object_record 1, 3, 0Fh, 273, 141, <offset motion_54E1>
    object_record 1, 1, 27h, 271, 82, <offset motion_55B9>
    object_record 1, 1, 29h, 271, 37, <offset motion_5595>
    dw 0FFFFh
objects_57 label byte
    ; Room index 57
    object_record 1, 1, 5, 253, 116, <offset motion_54E1>
    object_record 1, 3, 0Bh, 257, 0, <offset motion_5529>
    object_record 1, 3, 8, 245, 152, <offset motion_5529>
    object_record 1, 3, 15h, 256, 118, <offset motion_5529>
    object_record 1, 3, 27h, 197, 128, <offset motion_5595>
    object_record 1, 5, 4, 116, 73, <offset motion_70E6>
    object_record 0, 3, 0, 49, 167, <0>
    object_record 0, 3, 1, 204, 174, <0>
    object_record 0, 3, 2, 236, 181, <0>
    object_record 0, 3, 3, 292, 185, <0>
    dw 0FFFFh
objects_58 label byte
    ; Room index 58
    object_record 1, 3, 37h, 0, 0, <offset motion_5595>
    object_record 1, 1, 25h, 149, 89, <offset motion_55A7>
    dw 0FFFFh
objects_59 label byte
    ; Room index 59
    object_record 1, 1, 25h, 105, 89, <offset motion_55A7>
    dw 0FFFFh
objects_60 label byte
    ; Room index 60
    object_record 1, 1, 25h, 105, 89, <offset motion_55A7>
    object_record 1, 1, 25h, 193, 89, <offset motion_55A7>
    dw 0FFFFh
objects_61 label byte
    ; Room index 61
    object_record 1, 1, 25h, 149, 89, <offset motion_55A7>
    dw 0FFFFh
objects_62 label byte
    ; Room index 62
    object_record 1, 1, 16h, 70, 156, <offset motion_70FD>
    object_record 1, 1, 25h, 193, 89, <offset motion_55A7>
    dw 0FFFFh
objects_63 label byte
    ; Room index 63
    object_record 1, 1, 4, 189, 99, <offset motion_710F>
    object_record 1, 1, 8, 217, 99, <offset motion_54E1>
    object_record 1, 3, 19h, 241, 120, <offset motion_54E1>
    object_record 1, 1, 1Dh, 201, 119, <offset motion_7121>
    object_record 1, 3, 0Dh, 200, 20, <offset motion_54E1>
    object_record 1, 3, 10h, 220, 130, <offset motion_54E1>
    object_record 1, 3, 0Eh, 220, 29, <offset motion_54E1>
    object_record 1, 3, 1Eh, 151, 94, <offset motion_54E1>
    object_record 1, 1, 2, 94, 83, <offset motion_54E1>
    object_record 0, 1, 0, 25, 182, <0>
    object_record 0, 1, 1, 48, 160, <0>
    object_record 0, 1, 3, 268, 137, <0>
    dw 0FFFFh
objects_64 label byte
    ; Room index 64
    object_record 1, 3, 1, 147, 101, <offset motion_5595>
    object_record 1, 7, 0, 137, 116, <offset motion_7133>
    object_record 1, 1, 0, 137, 116, <offset motion_54E1>
    dw 0FFFFh
objects_65 label byte
    ; Room index 65
    object_record 1, 3, 1Fh, 424, 111, <offset motion_7145>
    object_record 1, 3, 12h, 192, 169, <offset motion_5529>
    object_record 1, 3, 11h, 288, 185, <offset motion_5529>
    object_record 1, 3, 0Ah, 551, 154, <offset motion_5529>
    object_record 1, 3, 5Bh, 316, 112, <offset motion_5529>
object_4E9D label byte
    object_record 1, 1, 18h, 433, 134, <offset motion_7157>
    object_record 1, 3, 0, 0, 0, <offset motion_54E1>
    object_record 1, 3, 0, 0, 0, <offset motion_54E1>
    object_record 1, 1, 1Bh, 462, 171, <offset motion_7169>
    object_record 1, 1, 1Ch, 371, 192, <offset motion_717B>
    object_record 1, 1, 1Eh, 97, 190, <offset motion_71C3>
    object_record 1, 1, 69h, 165, 167, <offset motion_719F>
    object_record 1, 1, 6Ah, 225, 187, <offset motion_71B1>
    object_record 1, 1, 1, 122, 132, <offset motion_54F3>
    object_record 1, 1, 2, 368, 96, <offset motion_54E1>
    object_record 1, 1, 7, 350, 145, <offset motion_54E1>
    object_record 3, 1, 5Fh, 295, 171, <offset motion_71D5>
    object_record 3, 1, 5Fh, 323, 167, <offset motion_71D5>
    object_record 1, 3, 0, 319, 0, <offset motion_71E7>
    object_record 0, 1, 0, 72, 155, <offset motion_54E1>
    object_record 0, 1, 3, 380, 143, <offset motion_54E1>
    object_record 0, 1, 4, 504, 150, <offset motion_54E1>
    dw 0FFFFh
objects_66 label byte
    ; Room index 66
    object_record 1, 1, 0, 134, 63, <offset motion_7270>
    object_record 1, 1, 1, 216, 36, <offset motion_7282>
    object_record 1, 1, 2, 270, 64, <offset motion_54E1>
    object_record 1, 1, 5, 82, 148, <offset motion_54F3>
    object_record 0, 1, 3, 167, 148, <offset motion_54E1>
    object_record 0, 1, 4, 255, 149, <offset motion_54E1>
    object_record 0, 1, 7, 98, 183, <offset motion_54E1>
    dw 0FFFFh
objects_67 label byte
    ; Room index 67
    object_record 1, 1, 2, 178, 107, <offset motion_72A0>
    object_record 1, 1, 19h, 277, 133, <offset motion_55A7>
    object_record 1, 1, 1Ah, 278, 149, <offset motion_5595>
    object_record 1, 1, 1Bh, 302, 147, <offset motion_5595>
    object_record 1, 3, 7, 83, 88, <offset motion_72B2>
    object_record 1, 3, 7, 197, 91, <offset motion_72B2>
    object_record 1, 1, 1, 187, 103, <offset motion_54F3>
    object_record 1, 1, 1Ch, 316, 139, <offset motion_5595>
    object_record 1, 3, 0, 319, 0, <offset motion_7270>
    object_record 1, 3, 0, 319, 0, <offset motion_7282>
    object_record 0, 1, 0, 36, 184, <0>
    object_record 0, 1, 6, 296, 195, <0>
    object_record 0, 1, 18h, 275, 134, <0>
    dw 0FFFFh
objects_68 label byte
    ; Room index 68
    object_record 1, 1, 0, 160, 125, <offset motion_72EA>
    dw 0FFFFh
objects_69 label byte
    ; Room index 69
    object_record 1, 3, 0, 144, 134, <offset motion_5595>
    object_record 1, 1, 1, 144, 48, <offset motion_730A>
    object_record 1, 1, 5, 23, 73, <offset motion_54E1>
    object_record 1, 1, 6, 52, 82, <offset motion_54E1>
    object_record 1, 1, 7, 229, 81, <offset motion_54E1>
    object_record 1, 1, 8, 278, 91, <offset motion_54E1>
    dw 0FFFFh
objects_70 label byte
    ; Room index 70
    object_record 1, 1, 5, 202, 152, <offset motion_7320>
    object_record 1, 1, 1, 110, 144, <offset motion_7332>
    object_record 1, 1, 1, 294, 105, <offset motion_7344>
    object_record 1, 1, 6, 30, 65, <offset motion_7356>
    object_record 0, 1, 0, 8, 153, <0>
    dw 0FFFFh
objects_71 label byte
    ; Room index 71
    object_record 1, 7, 8, 155, 122, <offset motion_7370>
    object_record 1, 1, 4, 187, 97, <offset motion_55A7>
    object_record 1, 1, 5, 98, 109, <offset motion_7382>
    object_record 1, 1, 5, 167, 107, <offset motion_7382>
    object_record 1, 1, 5, 228, 107, <offset motion_7382>
    object_record 1, 1, 0, 0, 98, <offset motion_54E1>
    object_record 1, 1, 2, 155, 97, <offset motion_5595>
    object_record 1, 1, 3, 93, 97, <offset motion_54E1>
    object_record 0, 1, 1, 55, 101, <0>
    dw 0FFFFh
objects_72 label byte
    ; Room index 72
    object_record 1, 1, 10h, 347, 36, <offset motion_7398>
    object_record 1, 3, 3, 195, 130, <offset motion_73AA>
    object_record 1, 3, 0Dh, 340, 30, <offset motion_5595>
    object_record 1, 3, 0Dh, 382, 34, <offset motion_5595>
    object_record 1, 3, 26h, 266, 68, <offset motion_5595>
    object_record 1, 3, 26h, 276, 76, <offset motion_5595>
    object_record 1, 3, 31h, 317, 57, <offset motion_54E1>
    object_record 1, 3, 37h, 218, 108, <offset motion_54E1>
    object_record 1, 3, 3Ah, 218, 112, <offset motion_54E1>
    object_record 1, 3, 3Bh, 225, 108, <offset motion_54E1>
    object_record 0, 1, 0, 64, 46, <0>
    object_record 0, 1, 1, 103, 44, <0>
    object_record 0, 1, 2, 388, 40, <0>
    dw 0FFFFh
objects_77 label byte
    ; Room index 77
    object_record 1, 0, 22h, 107, 126, <offset motion_54E1>
    object_record 1, 3, 0Fh, 310, 173, <offset motion_5529>
    object_record 1, 3, 53h, 91, 149, <offset motion_5529>
    object_record 1, 3, 1Bh, 180, 133, <offset motion_54E1>
    object_record 1, 1, 16h, 494, 12, <offset motion_54E1>
    object_record 1, 3, 0, 0, 0, <offset motion_54E1>
    object_record 1, 3, 0, 0, 0, <offset motion_54E1>
    object_record 1, 1, 6Bh, 166, 123, <offset motion_718D>
    object_record 1, 1, 5, 14, 98, <offset motion_54E1>
    object_record 1, 1, 8, 116, 101, <offset motion_54E1>
    object_record 1, 1, 0Ch, 349, 130, <offset motion_54E1>
    object_record 1, 1, 0Eh, 271, 114, <offset motion_54E1>
    object_record 1, 1, 13h, 302, 134, <offset motion_54E1>
    object_record 1, 1, 15h, 518, 87, <offset motion_54E1>
    object_record 3, 1, 5Fh, 199, 131, <offset motion_71D5>
    object_record 3, 1, 5Fh, 241, 129, <offset motion_71D5>
    object_record 3, 1, 5Fh, 365, 137, <offset motion_71D5>
    object_record 1, 3, 0, 319, 0, <offset motion_71E7>
    object_record 0, 1, 6, 85, 98, <offset motion_54E1>
    object_record 0, 1, 9, 78, 182, <offset motion_54E1>
    object_record 0, 1, 0Bh, 439, 163, <offset motion_54E1>
    object_record 0, 1, 0Dh, 283, 170, <offset motion_54E1>
    object_record 0, 1, 10h, 163, 147, <offset motion_54E1>
    object_record 0, 1, 14h, 512, 163, <offset motion_54E1>
    dw 0FFFFh
objects_73 label byte
    ; Room index 73
    object_record 1, 1, 0, 130, 36, <offset motion_73CD>
    object_record 1, 1, 0Ah, -150, 24, <offset motion_73DF>
    object_record 1, 1, 0Bh, 326, 24, <offset motion_73F1>
    dw 0FFFFh
objects_74 label byte
    ; Room index 74, 75, 76
    dw 0FFFFh
