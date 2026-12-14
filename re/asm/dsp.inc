; Dsp  /  CS:7EEDh

cs_7EED label byte
    db 0
dsp_reset_port label byte
    dw 0
dsp_read_port label byte
    dw 0
dsp_write_port label byte
    dw 0
dsp_status_port label byte
    dw 0

; Program DMA from the segment and sample parameters. This earlier entry is separate
; from the directly called playback path.
program_dma:
    mov     word ptr cs:[dma_remaining], ax
    mov     word ptr cs:[cs_8355], dx
    mov     ax, ds
    and     ax, 0F000h
    rol     ax, 1
    rol     ax, 1
    rol     ax, 1
    rol     ax, 1
    mov     byte ptr cs:[dma_page], al
    mov     ax, ds
    and     ax, 0FFFh
    shl     ax, 1
    shl     ax, 1
    shl     ax, 1
    shl     ax, 1
    add     ax, si
    mov     word ptr cs:[cs_7FAF], ax
    cmp     word ptr cs:[cs_8355], 0
    jne     loc_7F32
    add     ax, word ptr cs:[dma_remaining]
    jae     loc_7F3C
loc_7F32:
    mov     ax, 0FFFFh
    sub     ax, word ptr cs:[cs_7FAF]
    jmp     short loc_7F41
loc_7F3C:
    mov     ax, word ptr cs:[dma_remaining]
    dec     ax
loc_7F41:
    mov     word ptr cs:[cs_7FB1], ax
    sub     word ptr cs:[dma_remaining], ax
    sbb     word ptr cs:[cs_8355], 0
    sub     word ptr cs:[dma_remaining], 1
    sbb     word ptr cs:[cs_8355], 0
    mov     al, 40h
    call    write_dsp
    mov     al, bl
    call    write_dsp
    mov     al, 5
    out     0Ah, al
    xor     al, al
    out     0Ch, al
    mov     al, 45h
    out     0Bh, al
    mov     al, byte ptr cs:[cs_7FAF]
    out     2, al
    mov     al, byte ptr cs:[cs_7FB0]
    out     2, al
    mov     al, byte ptr cs:[dma_page]
    out     83h, al
    mov     al, byte ptr cs:[cs_7FB1]
    out     3, al
    mov     al, byte ptr cs:[cs_7FB2]
    out     3, al
    mov     al, 1
    out     0Ah, al
    mov     al, 24h
    call    write_dsp
    mov     al, byte ptr cs:[cs_7FB1]
    call    write_dsp
    mov     al, byte ptr cs:[cs_7FB2]
    call    write_dsp
    mov     byte ptr cs:[dsp_mode], 2
    ret
    db 0
cs_7FAF label byte
    db 0
cs_7FB0 label byte
    db 0
cs_7FB1 label byte
    db 0
cs_7FB2 label byte
    db 0

; DS:SI sample, AX remaining length, DX skip, BL rate. Halt the DSP, configure DMA and
; start playback. Update the busy flag.
play_sample:
    mov     word ptr cs:[dma_remaining], ax
    mov     word ptr cs:[cs_8355], dx
    mov     al, 0D0h
    call    write_dsp
    mov     ax, ds
    xor     dx, dx
    shl     ax, 1
    rcl     dx, 1
    shl     ax, 1
    rcl     dx, 1
    shl     ax, 1
    rcl     dx, 1
    shl     ax, 1
    rcl     dx, 1
    add     ax, si
    adc     dx, 0
    mov     byte ptr cs:[dma_page], dl
    mov     word ptr cs:[cs_806F], ax
    cmp     word ptr cs:[cs_8355], 0
    jne     loc_7FF2
    add     ax, word ptr cs:[dma_remaining]
    jae     loc_7FFC
loc_7FF2:
    mov     ax, 0FFFFh
    sub     ax, word ptr cs:[cs_806F]
    jmp     short loc_8001
loc_7FFC:
    mov     ax, word ptr cs:[dma_remaining]
    dec     ax
loc_8001:
    mov     word ptr cs:[cs_8071], ax
    sub     word ptr cs:[dma_remaining], ax
    sbb     word ptr cs:[cs_8355], 0
    sub     word ptr cs:[dma_remaining], 1
    sbb     word ptr cs:[cs_8355], 0
    mov     al, 40h
    call    write_dsp
    mov     al, bl
    call    write_dsp
    mov     al, 5
    out     0Ah, al
    xor     al, al
    out     0Ch, al
    mov     al, 49h
    out     0Bh, al
    mov     al, byte ptr cs:[cs_806F]
    out     2, al
    mov     al, byte ptr cs:[cs_8070]
    out     2, al
    mov     al, byte ptr cs:[dma_page]
    out     83h, al
    mov     al, byte ptr cs:[cs_8071]
    out     3, al
    mov     al, byte ptr cs:[cs_8072]
    out     3, al
    mov     al, 1
    out     0Ah, al
    mov     al, 14h
    call    write_dsp
    mov     al, byte ptr cs:[cs_8071]
    call    write_dsp
    mov     al, byte ptr cs:[cs_8072]
    call    write_dsp
    mov     byte ptr cs:[dsp_mode], 1
    ret
    db 0
cs_806F label byte
    db 0
cs_8070 label byte
    db 0
cs_8071 label byte
    db 0
cs_8072 label byte
    db 0

; Probe DSP ports and candidate IRQs. Save the original vectors, install the audio
; handler on success. CF set on failure.
detect_dsp_irq:
    mov     word ptr cs:[dsp_reset_port], 226h
    mov     word ptr cs:[dsp_read_port], 22Ah
    mov     word ptr cs:[dsp_write_port], 22Ch
    mov     word ptr cs:[dsp_status_port], 22Eh
    call    reset_dsp
    jb      loc_8097
    jmp     near ptr loc_8142
loc_8097:
    mov     word ptr cs:[dsp_reset_port], 236h
    mov     word ptr cs:[dsp_read_port], 23Ah
    mov     word ptr cs:[dsp_write_port], 23Ch
    mov     word ptr cs:[dsp_status_port], 23Eh
    call    reset_dsp
    jb      loc_80BB
    jmp     near ptr loc_8142
loc_80BB:
    mov     word ptr cs:[dsp_reset_port], 246h
    mov     word ptr cs:[dsp_read_port], 24Ah
    mov     word ptr cs:[dsp_write_port], 24Ch
    mov     word ptr cs:[dsp_status_port], 24Eh
    call    reset_dsp
    jae     loc_8142
    mov     word ptr cs:[dsp_reset_port], 256h
    mov     word ptr cs:[dsp_read_port], 25Ah
    mov     word ptr cs:[dsp_write_port], 25Ch
    mov     word ptr cs:[dsp_status_port], 25Eh
    call    reset_dsp
    jae     loc_8142
    mov     word ptr cs:[dsp_reset_port], 266h
    mov     word ptr cs:[dsp_read_port], 26Ah
    mov     word ptr cs:[dsp_write_port], 26Ch
    mov     word ptr cs:[dsp_status_port], 26Eh
    call    reset_dsp
    jae     loc_8142
    mov     word ptr cs:[dsp_reset_port], 216h
    mov     word ptr cs:[dsp_read_port], 21Ah
    mov     word ptr cs:[dsp_write_port], 21Ch
    mov     word ptr cs:[dsp_status_port], 21Eh
    call    reset_dsp
    jae     loc_8142
    jmp     near ptr loc_8240
loc_8142:
    mov     al, 40h
    call    write_dsp
    mov     al, 83h
    call    write_dsp
    mov     ax, cs
    mov     ds, ax
    mov     ax, 350Ah
    int     21h
    mov     word ptr cs:[cs_8248], bx
    mov     word ptr cs:[cs_824A], es
    mov     ax, 250Ah
    mov     dx, offset dsp_probe_irq_2
    int     21h
    mov     ax, 350Bh
    int     21h
    mov     word ptr cs:[cs_824C], bx
    mov     word ptr cs:[cs_824E], es
    mov     ax, 250Bh
    mov     dx, offset dsp_probe_irq_3
    int     21h
    mov     ax, 350Dh
    int     21h
    mov     word ptr cs:[cs_8250], bx
    mov     word ptr cs:[cs_8252], es
    mov     ax, 250Dh
    mov     dx, offset dsp_probe_irq_5
    int     21h
    mov     ax, 350Fh
    int     21h
    mov     word ptr cs:[cs_8254], bx
    mov     word ptr cs:[cs_8256], es
    mov     ax, 250Fh
    mov     dx, offset dsp_probe_irq_7
    int     21h
    in      al, 21h
    push    ax
    and     al, 53h
    out     21h, al
    mov     si, CURSE_DATA
    mov     ds, si
    xor     si, si
    mov     ax, 1
    xor     dx, dx
    call    play_sample
    mov     byte ptr cs:[dsp_mode], 0
    xor     cx, cx
loc_81CA:
    cmp     byte ptr cs:[cs_8243], 0
    loope   loc_81CA
    pop     ax
    out     21h, al
    mov     ax, 250Ah
    lds     dx, dword ptr cs:[cs_8248]
    int     21h
    mov     ax, 250Bh
    lds     dx, dword ptr cs:[cs_824C]
    int     21h
    mov     ax, 250Dh
    lds     dx, dword ptr cs:[cs_8250]
    int     21h
    mov     ax, 250Fh
    lds     dx, dword ptr cs:[cs_8254]
    int     21h
    cmp     byte ptr cs:[cs_8243], 0
    je      loc_8240
    mov     al, byte ptr cs:[cs_8243]
    mov     ah, 35h
    int     21h
    mov     word ptr cs:[cs_8244], bx
    mov     word ptr cs:[cs_8246], es
    mov     ah, 25h
    mov     dx, cs
    mov     ds, dx
    mov     dx, offset dsp_interrupt
    int     21h
    mov     ax, CURSE_DATA
    mov     ds, ax
    in      al, 21h
    mov     bl, 0FEh
    mov     cl, byte ptr cs:[cs_8243]
    sub     cl, 8
    rol     bx, cl
    and     al, bl
    out     21h, al
    mov     al, 0D1h
    call    write_dsp
    clc
loc_823F:
    ret
loc_8240:
    stc
    jmp     short loc_823F
cs_8243 label byte
    db 0
cs_8244 label byte
    dw 0
cs_8246 label byte
    dw 0
cs_8248 label byte
    dw 0
cs_824A label byte
    dw 0
cs_824C label byte
    dw 0
cs_824E label byte
    dw 0
cs_8250 label byte
    dw 0
cs_8252 label byte
    dw 0
cs_8254 label byte
    dw 0
cs_8256 label byte
    dw 0

; Temporary hardware interrupt entry. Record the responding vector and preserve the
; interrupted program state.
dsp_probe_irq_2:
    push    ax
    push    dx
    mov     dx, word ptr cs:[dsp_status_port]
    in      al, dx
    mov     byte ptr cs:[cs_8243], 0Ah
    mov     al, 20h
    out     20h, al
    pop     dx
    pop     ax
    iret

; Temporary hardware interrupt entry. Record the responding vector and preserve the
; interrupted program state.
dsp_probe_irq_3:
    push    ax
    push    dx
    mov     dx, word ptr cs:[dsp_status_port]
    in      al, dx
    mov     byte ptr cs:[cs_8243], 0Bh
    mov     al, 20h
    out     20h, al
    pop     dx
    pop     ax
    iret

; Temporary hardware interrupt entry. Record the responding vector and preserve the
; interrupted program state.
dsp_probe_irq_5:
    push    ax
    push    dx
    mov     dx, word ptr cs:[dsp_status_port]
    in      al, dx
    mov     byte ptr cs:[cs_8243], 0Dh
    mov     al, 20h
    out     20h, al
    pop     dx
    pop     ax
    iret

; Temporary hardware interrupt entry. Record the responding vector and preserve the
; interrupted program state.
dsp_probe_irq_7:
    push    ax
    push    dx
    mov     dx, word ptr cs:[dsp_status_port]
    in      al, dx
    mov     byte ptr cs:[cs_8243], 0Fh
    mov     al, 20h
    out     20h, al
    pop     dx
    pop     ax
    iret

; Stop DSP transfers and restore the selected IRQ vector. Save DS.
restore_dsp_irq:
    push    ds
    mov     al, 0D3h
    call    write_dsp
    mov     al, 0D0h
    call    write_dsp
    mov     al, byte ptr cs:[cs_8243]
    mov     ah, 25h
    lds     dx, dword ptr cs:[cs_8244]
    int     21h
    pop     ds
    ret

; DSP interrupt, hardware stack frame. Acknowledge and advance or finish the pending
; sample transfer.
dsp_interrupt:
    sti
    push    ax
    push    dx
    push    ds
    mov     ax, CURSE_DATA
    mov     ds, ax
    mov     dx, word ptr cs:[dsp_status_port]
    in      al, dx
    cmp     word ptr cs:[dma_remaining], 0
    jne     loc_82ED
    cmp     word ptr cs:[cs_8355], 0
    jne     loc_82ED
    mov     byte ptr cs:[dsp_mode], 0
    jmp     short loc_8349
loc_82ED:
    mov     al, 5
    out     0Ah, al
    xor     al, al
    out     0Ch, al
    xor     al, al
    out     2, al
    out     2, al
    inc     byte ptr cs:[dma_page]
    mov     al, byte ptr cs:[dma_page]
    out     83h, al
    cmp     word ptr cs:[cs_8355], 0
    jne     loc_831C
    mov     ax, word ptr cs:[dma_remaining]
    mov     word ptr cs:[dma_remaining], 0
    dec     ax
    jmp     short loc_8324
loc_831C:
    dec     word ptr cs:[cs_8355]
    mov     ax, 0FFFFh
loc_8324:
    push    ax
    out     3, al
    mov     al, ah
    out     3, al
    mov     al, 1
    out     0Ah, al
    cmp     byte ptr cs:[dsp_mode], 1
    jne     loc_833B
    mov     al, 14h
    jmp     short loc_833D
loc_833B:
    mov     al, 24h
loc_833D:
    call    write_dsp
    pop     ax
    call    write_dsp
    mov     al, ah
    call    write_dsp
loc_8349:
    mov     al, 20h
    out     20h, al
    pop     ds
    pop     dx
    pop     ax
    iret
dsp_mode label byte
    db 0
dma_page label byte
    db 0
dma_remaining label byte
    dw 0
cs_8355 label byte
    dw 0

; Pulse the reset line and wait for AAh. CF set if absent. Preserve the registers used
; by the pulse delay.
reset_dsp:
    push    ax
    push    dx
    mov     dx, word ptr cs:[dsp_reset_port]
    mov     al, 1
    out     dx, al
    push    ax
    push    bx
    push    dx
    cli
    xor     al, al
    out     43h, al
    in      al, 40h
    mov     bl, al
    in      al, 40h
    mov     bh, al
    sti
loc_8372:
    cli
    xor     al, al
    out     43h, al
    in      al, 40h
    mov     dl, al
    in      al, 40h
    mov     dh, al
    sti
    sub     dx, bx
    neg     dx
    cmp     dx, 3
    jbe     loc_8372
    pop     dx
    pop     bx
    pop     ax
    xor     al, al
    out     dx, al
    call    read_dsp
    jb      loc_839C
    cmp     al, 0AAh
    jne     loc_839C
    clc
loc_8399:
    pop     dx
    pop     ax
    ret
loc_839C:
    stc
    jmp     short loc_8399

; AL command byte. Wait for DSP write readiness. CF set on timeout. Save AX, CX and DX.
write_dsp:
    push    ax
    push    cx
    push    dx
    mov     ah, al
    mov     dx, word ptr cs:[dsp_write_port]
    xor     cx, cx
loc_83AB:
    in      al, dx
    test    al, 80h
    loopne  loc_83AB
    jcxz    loc_83BA
    mov     al, ah
    out     dx, al
    clc
loc_83B6:
    pop     dx
    pop     cx
    pop     ax
    ret
loc_83BA:
    call    reset_dsp
    jmp     short loc_83B6

; Read a DSP byte into AL with a bounded status poll. CF set on timeout. Save CX and
; DX.
read_dsp:
    push    cx
    push    dx
    mov     dx, word ptr cs:[dsp_status_port]
    xor     cx, cx
loc_83C8:
    in      al, dx
    test    al, 80h
    loope   loc_83C8
    jcxz    loc_83D9
    mov     dx, word ptr cs:[dsp_read_port]
    in      al, dx
    clc
loc_83D6:
    pop     dx
    pop     cx
    ret
loc_83D9:
    call    reset_dsp
    jmp     short loc_83D6
