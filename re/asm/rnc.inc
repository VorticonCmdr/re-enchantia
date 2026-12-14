; Rnc  /  CS:6345h

    db 0
raw_huffman label byte
    db 128 dup (0)
distance_huffman label byte
    db 128 dup (0)
length_huffman label byte
    db 132 dup (0)
unpacked_low label byte
    dw 0
unpacked_high label byte
    db 6 dup (0)
cs_64D2 label byte
    dw 0
cs_64D4 label byte
    dw 0
rnc_chunks label byte
    db 0
bit_buffer label byte
    dw 0
cs_64D9 label byte
    dw 0
cs_64DB label byte
    dw 0
cs_64DD label byte
    dw 0
bits_available label byte
    db 0

; DS:0 packed RNC method 1, ES:0 output. Header words are big endian. Save all general
; and segment registers, including AX and DX, on both exits.
unpack_rnc1:
    push    ax
    push    bx
    push    cx
    push    dx
    push    si
    push    di
    push    ds
    push    es
    push    bp
    cld
    xor     si, si
    xor     di, di
    lodsw
    cmp     ax, 4E52h
    je      loc_64F7
    jmp     near ptr loc_665E
loc_64F7:
    lodsw
    cmp     ax, 143h
    je      loc_6500
    jmp     near ptr loc_665E
loc_6500:
    call    read_rnc1_dword
    mov     word ptr cs:[unpacked_low], ax
    mov     word ptr cs:[unpacked_high], bx
    call    read_rnc1_dword
    add     ax, 12h
    adc     bx, 0
    call    paragraph_split_1
    mov     word ptr cs:[cs_64D2], ax
    mov     dx, ds
    mov     bx, es
    add     dx, ax
    cmp     dx, bx
    jbe     loc_6581
    mov     al, byte ptr ds:[10h]
    xor     ah, ah
    neg     cl
    and     cl, 0Fh
    add     ax, cx
    add     ax, word ptr cs:[unpacked_low]
    xor     bx, bx
    adc     bx, word ptr cs:[unpacked_high]
    call    paragraph_split_1
    mov     bx, es
    add     bx, ax
    cmp     bx, dx
    jbe     loc_6581
    std
loc_654A:
    mov     ax, 1000h
    cmp     ax, word ptr cs:[cs_64D2]
    jbe     loc_6558
    mov     ax, word ptr cs:[cs_64D2]
loc_6558:
    sub     word ptr cs:[cs_64D2], ax
    sub     dx, ax
    sub     bx, ax
    mov     ds, dx
    mov     es, bx
    mov     cl, 3
    shl     ax, cl
    mov     cx, ax
    shl     ax, 1
    dec     ax
    dec     ax
    mov     si, ax
    mov     di, ax
    rep movsw
    cmp     cx, word ptr cs:[cs_64D2]
    jne     loc_654A
    mov     es, dx
    mov     ds, bx
    cld
loc_6581:
    mov     si, 11h
    lodsb
    mov     byte ptr cs:[rnc_chunks], al
    xor     di, di
    mov     byte ptr cs:[bits_available], 0
    mov     ax, word ptr [si]
    mov     word ptr cs:[bit_buffer], ax
    push    es
    mov     al, 2
    call    read_rnc1_bits
loc_659D:
    mov     word ptr cs:[cs_64DB], ds
    mov     word ptr cs:[cs_64DD], es
    mov     dx, offset raw_huffman
    call    build_huffman
    mov     dx, offset distance_huffman
    call    build_huffman
    mov     dx, offset length_huffman
    call    build_huffman
    mov     al, 10h
    call    read_rnc1_bits
    mov     word ptr cs:[cs_64D4], ax
    jmp     short loc_65EA
loc_65C4:
    mov     dx, offset distance_huffman
    call    decode_huffman
    push    cx
    mov     dx, offset length_huffman
    call    decode_huffman
    add     cx, 2
    pop     ax
    inc     ax
    mov     dx, si
    mov     si, di
    sub     si, ax
    mov     ds, word ptr cs:[cs_64DD]
    rep movsb
    mov     ds, word ptr cs:[cs_64DB]
    mov     si, dx
loc_65EA:
    mov     dx, offset raw_huffman
    call    decode_huffman
    jcxz    loc_661E
    rep movsb
    mov     cl, byte ptr cs:[bits_available]
    mov     ax, word ptr [si]
    mov     bx, ax
    rol     ax, cl
    mov     dx, 1
    shl     dx, cl
    dec     dx
    and     word ptr cs:[bit_buffer], dx
    and     dx, ax
    mov     ax, word ptr [si + 2]
    shl     bx, cl
    shl     ax, cl
    or      ax, dx
    or      word ptr cs:[bit_buffer], bx
    mov     word ptr cs:[cs_64D9], ax
loc_661E:
    dec     word ptr cs:[cs_64D4]
    jne     loc_65C4
    mov     bx, di
    and     di, 0Fh
    add     di, 8000h
    mov     cl, 4
    shr     bx, cl
    mov     ax, es
    add     ax, bx
    sub     ax, 800h
    mov     es, ax
    mov     bx, si
    and     si, 0Fh
    shr     bx, cl
    mov     ax, ds
    add     ax, bx
    mov     ds, ax
    dec     byte ptr cs:[rnc_chunks]
    je      loc_6652
    jmp     near ptr loc_659D
loc_6652:
    pop     ds
    mov     ax, word ptr cs:[unpacked_low]
    mov     dx, word ptr cs:[unpacked_high]
    jmp     short loc_666C
loc_665E:
    mov     ax, 0
    jmp     short loc_666B
    mov     ax, 0FFFFh
    jmp     short loc_666B
    mov     ax, 0FFFEh
loc_666B:
    cwd
loc_666C:
    pop     bp
    pop     es
    pop     ds
    pop     di
    pop     si
    pop     dx
    pop     cx
    pop     bx
    pop     ax
    ret

; DS:SI big-endian input. Return BX:AX, advancing SI by four. Fall through for the low
; half.
read_rnc1_dword:
    call    read_rnc1_word
    mov     bx, ax

; DS:SI big-endian input. Return AX, advancing SI by two. Flags unaffected.
read_rnc1_word:
    lodsw
    xchg    ah, al
    ret

; BL:AX byte count to rounded-up paragraphs in AX. Low nibble in CX. BX is scratch.
paragraph_split_1:
    mov     cl, 4
    xor     bh, bh
    ror     bx, cl
    push    ax
    shr     ax, cl
    or      ah, bh
    pop     cx
    and     cx, 0Fh
    je      loc_6691
    inc     ax
loc_6691:
    ret

; DX is the CS table offset, DS:SI the compressed stream. Match the reservoir against a
; canonical code and extend the value into CX.
decode_huffman:
    xchg    dx, si
    mov     cx, word ptr cs:[bit_buffer]
    mov     ax, cs
    mov     ds, ax
loc_669D:
    lodsw
    mov     bx, ax
    and     bx, cx
    lodsw
    cmp     ax, bx
    jne     loc_669D
    mov     cx, word ptr [si + 3Ch]
    mov     ds, word ptr cs:[cs_64DB]
    xchg    dx, si
    mov     al, ch
    call    read_rnc1_bits
    xor     ch, ch
    cmp     cl, 2
    jb      loc_66CD
    dec     cl
    mov     al, cl
    call    read_rnc1_bits
    mov     bx, 1
    shl     bx, cl
    or      ax, bx
    mov     cx, ax
loc_66CD:
    ret

; AL bit count, DS:SI input. Return bits in AX and advance the two-word reservoir. Save
; CX.
read_rnc1_bits:
    push    cx
    mov     cl, al
    mov     ax, word ptr cs:[cs_64D9]
    mov     bx, word ptr cs:[bit_buffer]
    mov     ch, byte ptr cs:[bits_available]
    mov     dx, 1
    shl     dx, cl
    dec     dx
    and     dx, bx
    push    dx
    sub     ch, cl
    jae     loc_670D
    add     ch, cl
    xchg    cl, ch
    mov     dx, 1
    shl     dx, cl
    dec     dx
    and     dx, ax
    ror     dx, cl
    shr     ax, cl
    shr     bx, cl
    or      bx, dx
    add     si, 2
    mov     ax, word ptr [si]
    xchg    cl, ch
    sub     cl, ch
    mov     ch, 10h
    sub     ch, cl
loc_670D:
    mov     dx, 1
    shl     dx, cl
    dec     dx
    and     dx, ax
    ror     dx, cl
    shr     ax, cl
    shr     bx, cl
    or      bx, dx
    mov     word ptr cs:[cs_64D9], ax
    mov     word ptr cs:[bit_buffer], bx
    mov     byte ptr cs:[bits_available], ch
    pop     ax
    pop     cx
    ret

; Build the canonical table at CS:DX from the bitstream. Reserve 16 stack bytes for
; code lengths. Restore ES, DI, DX and CX.
build_huffman:
    push    es
    push    di
    push    dx
    sub     sp, 10h
    mov     al, 5
    call    read_rnc1_bits
    mov     cx, ax
    jcxz    loc_67A6
    mov     di, sp
    push    cx
loc_6740:
    mov     al, 4
    call    read_rnc1_bits
    mov     byte ptr ss:[di], al
    inc     di
    loop    loc_6740
    pop     cx
    push    si
    mov     si, sp
    add     si, 2
    mov     di, word ptr ss:[si + 10h]
    mov     al, 1
    xor     bx, bx
    mov     dx, 8000h
    push    cs
    pop     es
loc_675F:
    push    cx
    push    si
loc_6761:
    cmp     al, byte ptr ss:[si]
    jne     loc_6798
    push    ax
    push    bx
    push    cx
    mov     cl, al
    mov     ax, 1
    shl     ax, cl
    dec     ax
    stosw
    mov     al, cl
    mov     cl, 10h
    sub     cl, al
    shr     bx, cl
    mov     cl, al
    xor     ax, ax
loc_677E:
    rcr     bx, 1
    rcl     ax, 1
    loop    loc_677E
    stosw
    mov     ax, si
    sub     ax, sp
    sub     ax, 0Ch
    mov     ah, byte ptr ss:[si]
    mov     word ptr es:[di + 3Ch], ax
    pop     cx
    pop     bx
    pop     ax
    add     bx, dx
loc_6798:
    inc     si
    loop    loc_6761
    pop     si
    pop     cx
    shr     dx, 1
    inc     al
    cmp     al, 11h
    jne     loc_675F
    pop     si
loc_67A6:
    add     sp, 10h
    pop     dx
    pop     di
    pop     es
    ret
    db 5 dup (0)
rnc2_low label byte
    dw 0
rnc2_high label byte
    db 6 dup (0)
cs_67BA label byte
    dw 0

; DS:0 packed RNC method 2, ES:0 output. Process literals and backward copies. Restore
; all saved registers even on a failed signature check.
unpack_rnc2:
    push    ax
    push    bx
    push    cx
    push    dx
    push    si
    push    di
    push    ds
    push    es
    push    bp
    cld
    xor     si, si
    xor     di, di
    lodsw
    cmp     ax, 4E52h
    je      loc_67D3
    jmp     near ptr loc_698B
loc_67D3:
    lodsw
    cmp     ax, 243h
    je      loc_67DC
    jmp     near ptr loc_698B
loc_67DC:
    call    read_rnc2_dword
    mov     word ptr cs:[rnc2_low], ax
    mov     word ptr cs:[rnc2_high], bx
    call    read_rnc2_dword
    add     ax, 12h
    adc     bx, 0
    call    paragraph_split_2
    mov     word ptr cs:[cs_67BA], ax
    mov     dx, ds
    mov     bx, es
    add     dx, ax
    cmp     dx, bx
    jbe     loc_685D
    mov     al, byte ptr ds:[10h]
    xor     ah, ah
    neg     cl
    and     cl, 0Fh
    add     ax, cx
    add     ax, word ptr cs:[rnc2_low]
    xor     bx, bx
    adc     bx, word ptr cs:[rnc2_high]
    call    paragraph_split_2
    mov     bx, es
    add     bx, ax
    cmp     bx, dx
    jbe     loc_685D
    std
loc_6826:
    mov     ax, 1000h
    cmp     ax, word ptr cs:[cs_67BA]
    jbe     loc_6834
    mov     ax, word ptr cs:[cs_67BA]
loc_6834:
    sub     word ptr cs:[cs_67BA], ax
    sub     dx, ax
    sub     bx, ax
    mov     ds, dx
    mov     es, bx
    mov     cl, 3
    shl     ax, cl
    mov     cx, ax
    shl     ax, 1
    dec     ax
    dec     ax
    mov     si, ax
    mov     di, ax
    rep movsw
    cmp     cx, word ptr cs:[cs_67BA]
    jne     loc_6826
    mov     es, dx
    mov     ds, bx
    cld
loc_685D:
    mov     si, 12h
    xor     di, di
    stc
    lodsb
    adc     al, al
    add     al, al
    jmp     near ptr loc_68F6
loc_686B:
    lodsb
    adc     al, al
    jmp     short loc_6876
loc_6870:
    mov     cl, 4
loc_6872:
    add     al, al
    je      loc_686B
loc_6876:
    adc     bh, bh
    loop    loc_6872
    mov     cl, 3
    add     cl, bh
    add     cl, cl
    rep movsw
    jmp     short loc_68F6
loc_6884:
    lodsb
    adc     al, al
    jmp     short loc_68AB
loc_6889:
    lodsb
    adc     al, al
    jmp     short loc_68B1
loc_688E:
    lodsb
    adc     al, al
    jmp     short loc_68B7
loc_6893:
    lodsb
    adc     al, al
    jmp     short loc_68C3
loc_6898:
    lodsb
    adc     al, al
    jmp     short loc_68C9
loc_689D:
    lodsb
    adc     al, al
    jmp     short loc_68CF
loc_68A2:
    lodsb
    adc     al, al
    jmp     short loc_68DB
loc_68A7:
    add     al, al
    je      loc_6884
loc_68AB:
    adc     cl, cl
    add     al, al
    je      loc_6889
loc_68B1:
    jae     loc_68BF
    add     al, al
    je      loc_688E
loc_68B7:
    dec     cx
    adc     cl, cl
    cmp     cl, 9
    je      loc_6870
loc_68BF:
    add     al, al
    je      loc_6893
loc_68C3:
    jae     loc_68DD
    add     al, al
    je      loc_6898
loc_68C9:
    adc     bh, bh
    add     al, al
    je      loc_689D
loc_68CF:
    jb      loc_6925
    or      bh, bh
    jne     loc_68DD
    inc     bh
loc_68D7:
    add     al, al
    je      loc_68A2
loc_68DB:
    adc     bh, bh
loc_68DD:
    mov     bl, byte ptr [si]
    inc     si
    mov     bp, si
    mov     si, di
    dec     si
    sub     si, bx
    cli
    rep movs byte ptr es:[di], byte ptr es:[si]    ; both windows in ES
    sti
    mov     si, bp
    jmp     short loc_68F6
loc_68F0:
    lodsb
    adc     al, al
    jb      loc_6901
loc_68F5:
    movsb
loc_68F6:
    add     al, al
    jb      loc_68FF
    movsb
    add     al, al
    jae     loc_68F5
loc_68FF:
    je      loc_68F0
loc_6901:
    mov     cx, 2
    sub     bh, bh
    add     al, al
    je      loc_6936
loc_690A:
    jae     loc_68A7
    add     al, al
    je      loc_693B
loc_6910:
    jae     loc_68DD
    inc     cx
    add     al, al
    je      loc_6940
loc_6917:
    jae     loc_68BF
    mov     cl, byte ptr [si]
    inc     si
    or      cl, cl
    je      loc_694F
    add     cx, 8
    jmp     short loc_68BF
loc_6925:
    add     al, al
    je      loc_6945
loc_6929:
    adc     bh, bh
    or      bh, 4
    add     al, al
    je      loc_694A
loc_6932:
    jb      loc_68DD
    jmp     short loc_68D7
loc_6936:
    lodsb
    adc     al, al
    jmp     short loc_690A
loc_693B:
    lodsb
    adc     al, al
    jmp     short loc_6910
loc_6940:
    lodsb
    adc     al, al
    jmp     short loc_6917
loc_6945:
    lodsb
    adc     al, al
    jmp     short loc_6929
loc_694A:
    lodsb
    adc     al, al
    jmp     short loc_6932
loc_694F:
    push    ax
    mov     bx, di
    and     di, 0Fh
    add     di, 8000h
    mov     cl, 4
    shr     bx, cl
    mov     ax, es
    add     ax, bx
    sub     ax, 800h
    mov     es, ax
    mov     bx, si
    and     si, 0Fh
    shr     bx, cl
    mov     ax, ds
    add     ax, bx
    mov     ds, ax
    pop     ax
    add     al, al
    jne     loc_697B
    lodsb
    adc     al, al
loc_697B:
    jae     loc_6980
    jmp     near ptr loc_68F6
loc_6980:
    mov     ax, word ptr cs:[rnc2_low]
    mov     dx, word ptr cs:[rnc2_high]
    jmp     short loc_6998
loc_698B:
    xor     ax, ax
    jmp     short loc_6997
    mov     ax, 0FFFFh
    jmp     short loc_6997
    mov     ax, 0FFFEh
loc_6997:
    cwd
loc_6998:
    pop     bp
    pop     es
    pop     ds
    pop     di
    pop     si
    pop     dx
    pop     cx
    pop     bx
    pop     ax
    ret

; As at 6676h, read four big-endian bytes from DS:SI into BX:AX.
read_rnc2_dword:
    call    read_rnc2_word
    mov     bx, ax

; As at 667Bh, read two bytes from DS:SI into AX and swap the halves.
read_rnc2_word:
    lodsw
    xchg    ah, al
    ret

; Method 2 copy of the BL:AX paragraph conversion. Return AX and the low nibble in CX.
paragraph_split_2:
    mov     cl, 4
    xor     bh, bh
    ror     bx, cl
    push    ax
    shr     ax, cl
    or      ah, bh
    pop     cx
    and     cx, 0Fh
    je      loc_69BD
    inc     ax
loc_69BD:
    ret
