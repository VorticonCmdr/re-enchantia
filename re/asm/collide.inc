; Collide  /  CS:254Ah

; AX,BX,CX,DX bound the query. Test boxes in collision_box_seg and return action bits
; in AL and a selector in BL. Save DS and ES.
scan_collision_boxes:
    push    ds
    push    es
    mov     di, ax
    mov     si, CURSE_DATA
    mov     ds, si
    mov     es, si
    mov     byte ptr es:[18F0h], 0FFh
    cmp     di, word ptr [state_18F9]
    jg      loc_257A
    cmp     bx, word ptr [state_18FB]
    jg      loc_257A
    cmp     cx, word ptr [state_18F5]
    jl      loc_257A
    cmp     dx, word ptr [state_18F7]
    jl      loc_257A
    mov     al, byte ptr [state_18F4]
    mov     byte ptr es:[18F0h], al
loc_257A:
    mov     si, word ptr [state_0DF0]
    or      si, si
    jne     loc_2585
    jmp     near ptr loc_289E
loc_2585:
    mov     word ptr es:[18F1h], si
    mov     ds, word ptr cs:[collision_box_seg]
    xor     si, si
loc_2591:
    cmp     di, word ptr [si + 6]
    jle     loc_2599
    jmp     near ptr loc_2891
loc_2599:
    cmp     bx, word ptr [si + 8]
    jle     loc_25A1
    jmp     near ptr loc_2891
loc_25A1:
    cmp     cx, word ptr [si + 2]
    jge     loc_25A9
    jmp     near ptr loc_2891
loc_25A9:
    cmp     dx, word ptr [si + 4]
    jge     loc_25B1
    jmp     near ptr loc_2891
loc_25B1:
    mov     ax, word ptr [si]
    xchg    al, ah
    cmp     ah, 0
    je      loc_25D2
    cmp     ah, 1
    jne     loc_25C2
    jmp     near ptr loc_2861
loc_25C2:
    cmp     ah, 2
    je      loc_25D9
    cmp     ah, 3
    jne     loc_25CF
    jmp     near ptr loc_2868
loc_25CF:
    jmp     near ptr loc_2891
loc_25D2:
    mov     byte ptr es:[18F0h], al
    jmp     near ptr loc_2891
loc_25D9:
    cmp     al, 0
    jne     loc_25EB
    cmp     byte ptr es:[2CB0h], 10h
    je      loc_25E8
    jmp     near ptr loc_2891
loc_25E8:
    jmp     near ptr loc_2772
loc_25EB:
    cmp     al, 11h
    jne     loc_25FD
    cmp     byte ptr es:[2C4Dh], 0Dh
    je      loc_25FA
    jmp     near ptr loc_2891
loc_25FA:
    jmp     near ptr loc_2772
loc_25FD:
    cmp     al, 23h
    jne     loc_260F
    cmp     byte ptr es:[2C4Ch], 1
    jne     loc_260C
    jmp     near ptr loc_2891
loc_260C:
    jmp     near ptr loc_2772
loc_260F:
    cmp     al, 24h
    jne     loc_2621
    test    byte ptr es:[35C9h], 4
    je      loc_261E
    jmp     near ptr loc_2891
loc_261E:
    jmp     near ptr loc_2772
loc_2621:
    cmp     al, 26h
    jne     loc_2633
    cmp     byte ptr es:[2C4Ch], 1
    jne     loc_2630
    jmp     near ptr loc_2891
loc_2630:
    jmp     near ptr loc_2772
loc_2633:
    cmp     al, 3Fh
    jne     loc_2645
    cmp     byte ptr es:[358Ch], 0FFh
    je      loc_2642
    jmp     near ptr loc_2891
loc_2642:
    jmp     near ptr loc_2772
loc_2645:
    cmp     al, 42h
    jne     loc_2657
    cmp     byte ptr es:[2CD0h], 1
    je      loc_2654
    jmp     near ptr loc_2891
loc_2654:
    jmp     near ptr loc_2772
loc_2657:
    cmp     al, 44h
    jne     loc_2669
    cmp     byte ptr es:[2C6Dh], 1
    je      loc_2666
    jmp     near ptr loc_2891
loc_2666:
    jmp     near ptr loc_2772
loc_2669:
    cmp     al, 45h
    jne     loc_267C
    cmp     word ptr es:[2C90h], 127h
    je      loc_2679
    jmp     near ptr loc_2891
loc_2679:
    jmp     near ptr loc_2772
loc_267C:
    cmp     al, 48h
    jne     loc_268E
    cmp     byte ptr es:[2F44h], 44h
    je      loc_268B
    jmp     near ptr loc_2891
loc_268B:
    jmp     near ptr loc_2772
loc_268E:
    cmp     al, 4Ah
    jne     loc_26A0
    cmp     byte ptr es:[2C8Eh], 1
    je      loc_269D
    jmp     near ptr loc_2891
loc_269D:
    jmp     near ptr loc_2772
loc_26A0:
    cmp     al, 53h
    jne     loc_26B2
    cmp     byte ptr es:[2C6Dh], 0
    je      loc_26AF
    jmp     near ptr loc_2891
loc_26AF:
    jmp     near ptr loc_2772
loc_26B2:
    cmp     al, 54h
    jne     loc_26C4
    cmp     word ptr es:[2D16h], 1Eh
    je      loc_26C1
    jmp     near ptr loc_2891
loc_26C1:
    jmp     near ptr loc_2772
loc_26C4:
    cmp     al, 5Bh
    jne     loc_26D6
    cmp     byte ptr es:[4B2Ch], 1
    je      loc_26D3
    jmp     near ptr loc_2891
loc_26D3:
    jmp     near ptr loc_2772
loc_26D6:
    cmp     al, 5Dh
    jne     loc_26E8
    cmp     byte ptr es:[4B35h], 1
    je      loc_26E5
    jmp     near ptr loc_2891
loc_26E5:
    jmp     near ptr loc_2772
loc_26E8:
    cmp     al, 5Fh
    jne     loc_26F9
    cmp     byte ptr es:[4B3Eh], 1
    je      loc_26F7
    jmp     near ptr loc_2891
loc_26F7:
    jmp     short loc_2772
loc_26F9:
    cmp     al, 61h
    jne     loc_270A
    cmp     byte ptr es:[4B47h], 1
    je      loc_2708
    jmp     near ptr loc_2891
loc_2708:
    jmp     short loc_2772
loc_270A:
    cmp     al, 63h
    jne     loc_271B
    cmp     byte ptr es:[4B50h], 1
    je      loc_2719
    jmp     near ptr loc_2891
loc_2719:
    jmp     short loc_2772
loc_271B:
    cmp     al, 65h
    jne     loc_272C
    cmp     byte ptr es:[4B59h], 1
    je      loc_272A
    jmp     near ptr loc_2891
loc_272A:
    jmp     short loc_2772
loc_272C:
    cmp     al, 67h
    jne     loc_273D
    cmp     byte ptr es:[358Ch], 18h
    je      loc_273B
    jmp     near ptr loc_2891
loc_273B:
    jmp     short loc_2772
loc_273D:
    cmp     al, 74h
    jne     loc_2759
    cmp     byte ptr es:[2CD1h], 16h
    jne     loc_274C
    jmp     near ptr loc_2891
loc_274C:
    cmp     byte ptr es:[2C4Ch], 0
    je      loc_2757
    jmp     near ptr loc_2891
loc_2757:
    jmp     short loc_2772
loc_2759:
    cmp     al, 7Ch
    jne     loc_2772
    push    ax
    mov     ax, word ptr es:[2C6Fh]
    add     ax, word ptr es:[3591h]
    cmp     ax, 9Bh
    pop     ax
    je      loc_2770
    jmp     near ptr loc_2891
loc_2770:
    jmp     short $+2
loc_2772:
    cmp     al, 38h
    jne     loc_277F
    mov     word ptr es:[2C3Bh], 18FDh
    jmp     short loc_27F9
loc_277F:
    cmp     al, 4Ch
    jne     loc_278C
    mov     word ptr es:[2C3Bh], 1907h
    jmp     short loc_27F9
loc_278C:
    cmp     al, 4Eh
    jne     loc_2799
    mov     word ptr es:[2C3Bh], 1911h
    jmp     short loc_27F9
loc_2799:
    cmp     al, 50h
    jne     loc_27A6
    mov     word ptr es:[2C3Bh], 191Bh
    jmp     short loc_27F9
loc_27A6:
    mov     bl, al
    cmp     al, 46h
    jne     loc_27BA
    mov     ax, 2
    call    random_word
    or      ax, ax
    je      loc_27F3
    mov     bl, 34h
    jmp     short loc_27F3
loc_27BA:
    cmp     al, 69h
    jne     loc_27CC
    mov     ax, 2
    call    random_word
    or      ax, ax
    je      loc_27F3
    inc     bl
    jmp     short loc_27F3
loc_27CC:
    cmp     al, 6Bh
    jne     loc_27E1
    push    ds
    mov     ds, word ptr cs:[saved_data_segment]
    mov     ax, 0A1h
    call    has_inventory_item
    pop     ds
    jae     loc_27F3
    inc     bl
loc_27E1:
    cmp     al, 6Ch
    jne     loc_27F3
    mov     ax, 2
    call    random_word
    or      ax, ax
    je      loc_27F3
    inc     bl
    jmp     short $+2
loc_27F3:
    mov     ax, 2
    jmp     near ptr loc_28AF
loc_27F9:
    mov     byte ptr es:[3594h], 0
    mov     byte ptr es:[3595h], 0
    mov     byte ptr es:[3596h], 0
    mov     word ptr es:[359Ah], 0
    mov     word ptr es:[0DFAh], 0
    mov     byte ptr es:[2C3Dh], 0
    mov     byte ptr es:[2C3Eh], 1
    mov     byte ptr es:[2C3Fh], 1
    mov     word ptr es:[2C40h], 1925h
    mov     byte ptr es:[2C42h], 0
    mov     byte ptr es:[2C43h], 1
    mov     byte ptr es:[2C44h], 1
    mov     word ptr es:[2C45h], 192Eh
    mov     byte ptr es:[2C47h], 0
    mov     byte ptr es:[2C48h], 1
    mov     byte ptr es:[2C49h], 1
    xor     ax, ax
    jmp     short loc_28AF
loc_2861:
    mov     bl, al
    mov     ax, 4
    jmp     short loc_28AF
loc_2868:
    cmp     al, 0
    je      loc_288A
    cmp     al, 1
    je      loc_288A
    cmp     al, 2
    je      loc_288A
    cmp     al, 3
    je      loc_288A
    cmp     al, 4
    je      loc_288A
    cmp     al, 9
    je      loc_288A
    cmp     al, 0Ah
    je      loc_288A
    cmp     al, 0Bh
    je      loc_288A
    jmp     short loc_2891
loc_288A:
    mov     bl, al
    mov     ax, 8
    jmp     short loc_28AF
loc_2891:
    add     si, 0Ah
    dec     word ptr es:[18F1h]
    jle     loc_289E
    jmp     near ptr loc_2591
loc_289E:
    xor     ax, ax
    cmp     byte ptr es:[18F0h], 0FFh
    je      loc_28AF
    mov     al, 1
    mov     bl, byte ptr es:[18F0h]
loc_28AF:
    pop     es
    pop     ds
    ret
