; Sound  /  CS:7A46h

; SI is a speaker stream offset. Arm it with interrupts disabled, then enable
; interrupts. Save AX and DS.
start_tone:
    push    ax
    push    ds
    mov     ax, CURSE_DATA
    mov     ds, ax
    cli
    mov     word ptr [speaker_sequence], si
    mov     word ptr [speaker_ticks], 1
    mov     byte ptr [state_9924], 1
    sti
    pop     ds
    pop     ax
    ret

; Cancel the speaker stream and clear the two gate bits at port 61h. Save AX and DS.
stop_tone:
    push    ax
    push    ds
    mov     ax, CURSE_DATA
    mov     ds, ax
    mov     word ptr [speaker_sequence], 0
    in      al, 61h
    and     al, 0FCh
    out     61h, al
    pop     ds
    pop     ax
    ret

; Install the speaker timer using DOS interrupt services. Keep the previous far vector
; for chaining.
hook_sound_timer:
    push    ax
    push    bx
    push    ds
    push    es
    mov     ax, 3508h
    int     21h
    mov     word ptr cs:[old_sound_timer], bx
    mov     word ptr cs:[cs_7B2A], es
    mov     dx, cs
    mov     ds, dx
    mov     dx, offset sound_timer_interrupt
    mov     ax, 2508h
    int     21h
    mov     al, 36h
    out     43h, al
    mov     ax, 427Ch
    out     40h, al
    mov     al, ah
    out     40h, al
    pop     es
    pop     ds
    pop     bx
    pop     ax
    ret

; Restore the saved speaker timer vector.
unhook_sound_timer:
    push    ds
    mov     al, 36h
    out     43h, al
    xor     al, al
    out     40h, al
    jmp     short $+2
loc_7AB3:
    out     40h, al
    mov     dx, word ptr cs:[old_sound_timer]
    mov     ds, word ptr cs:[cs_7B2A]
    mov     ax, 2508h
    int     21h
    pop     ds
    ret

; Advance the current speaker stream once. Load PIT channel 2 when a duration expires.
; Zero terminates. Save AX, SI and DS.
advance_speaker:
    push    ax
    push    si
    push    ds
    mov     ax, CURSE_DATA
    mov     ds, ax
    mov     si, word ptr [speaker_sequence]
    or      si, si
    je      loc_7B09
    cld
    dec     word ptr [speaker_ticks]
    jne     loc_7B09
    lodsw
    or      ax, ax
    jne     loc_7AF2
    mov     byte ptr [state_9924], 0
    mov     word ptr [speaker_sequence], ax
    in      al, 61h
    and     al, 0FCh
    out     61h, al
    jmp     short loc_7B09
loc_7AF2:
    mov     word ptr [speaker_ticks], ax
    mov     al, 0B6h
    out     43h, al
    lodsb
    out     42h, al
    lodsb
    out     42h, al
    mov     word ptr [speaker_sequence], si
    in      al, 61h
    or      al, 3
    out     61h, al
loc_7B09:
    pop     ds
    pop     si
    pop     ax
    ret

; Timer interrupt entry. Accumulate ticks and chain to the saved handler on overflow.
sound_timer_interrupt:
    sti
    call    advance_speaker
    add     word ptr cs:[cs_7B26], 427Ch
    jae     loc_7B1F
    jmp     dword ptr cs:[old_sound_timer]
loc_7B1F:
    push    ax
    mov     al, 20h
    out     20h, al
    pop     ax
    iret
cs_7B26 label byte
    dw 0
old_sound_timer label byte
    dw 0
cs_7B2A label byte
    dw 0
midi_data_seg label byte
    dw 0

; Probe MIDI interrupt vectors and initialize the detected interface. CF set on
; failure. Save DS and ES.
detect_midi_irq:
    push    ds
    push    es
    mov     word ptr cs:[midi_data_seg], CURSE_DATA
    mov     dx, cs
    mov     ds, dx
    mov     al, 0Ah
    mov     ah, 35h
    int     21h
    mov     word ptr cs:[cs_7C88], es
    mov     word ptr cs:[cs_7C86], bx
    mov     ah, 25h
    mov     dx, offset midi_probe_irq_2
    int     21h
    mov     al, 0Bh
    mov     ah, 35h
    int     21h
    mov     word ptr cs:[cs_7C9D], es
    mov     word ptr cs:[cs_7C9B], bx
    mov     ah, 25h
    mov     dx, offset midi_probe_irq_3
    int     21h
    mov     al, 0Ch
    mov     ah, 35h
    int     21h
    mov     word ptr cs:[cs_7CB2], es
    mov     word ptr cs:[cs_7CB0], bx
    mov     ah, 25h
    mov     dx, offset midi_probe_irq_4
    int     21h
    mov     al, 0Dh
    mov     ah, 35h
    int     21h
    mov     word ptr cs:[cs_7CC7], es
    mov     word ptr cs:[cs_7CC5], bx
    mov     ah, 25h
    mov     dx, offset midi_probe_irq_5
    int     21h
    mov     al, 0Eh
    mov     ah, 35h
    int     21h
    mov     word ptr cs:[cs_7CDC], es
    mov     word ptr cs:[cs_7CDA], bx
    mov     ah, 25h
    mov     dx, offset midi_probe_irq_6
    int     21h
    mov     al, 0Fh
    mov     ah, 35h
    int     21h
    mov     word ptr cs:[cs_7CF1], es
    mov     word ptr cs:[cs_7CEF], bx
    mov     ah, 25h
    mov     dx, offset midi_probe_irq_7
    int     21h
    mov     dx, 331h
    xor     cx, cx
loc_7BCA:
    in      al, dx
    test    al, 40h
    loopne  loc_7BCA
    jcxz    loc_7BD3
    jmp     short loc_7BD6
loc_7BD3:
    jmp     near ptr loc_7C72
loc_7BD6:
    in      al, 21h
    push    ax
    and     al, 3
    out     21h, al
    mov     al, 0FFh
    out     dx, al
    mov     ds, word ptr cs:[midi_data_seg]
    xor     cx, cx
loc_7BE7:
    cmp     byte ptr [state_9953], 0
    loope   loc_7BE7
    pop     ax
    jcxz    loc_7BF3
    jmp     short loc_7BF6
loc_7BF3:
    jmp     near ptr loc_7C72 - 10000h    ; force E9, same 16-bit IP
loc_7BF6:
    out     21h, al
    mov     ax, 250Ah
    lds     dx, dword ptr cs:[cs_7C86]
    int     21h
    mov     ax, 250Bh
    lds     dx, dword ptr cs:[cs_7C9B]
    int     21h
    mov     ax, 250Ch
    lds     dx, dword ptr cs:[cs_7CB0]
    int     21h
    mov     ax, 250Dh
    lds     dx, dword ptr cs:[cs_7CC5]
    int     21h
    mov     ax, 250Eh
    lds     dx, dword ptr cs:[cs_7CDA]
    int     21h
    mov     ax, 250Fh
    lds     dx, dword ptr cs:[cs_7CEF]
    int     21h
    mov     ds, word ptr cs:[midi_data_seg]
    mov     al, byte ptr [state_9953]
    mov     ah, 35h
    int     21h
    mov     word ptr cs:[cs_7DF7], es
    mov     word ptr cs:[cs_7DF5], bx
    mov     ah, 25h
    mov     dx, cs
    mov     ds, dx
    mov     dx, offset midi_interrupt
    int     21h
    mov     ds, word ptr cs:[midi_data_seg]
    in      al, 21h
    mov     bl, 0FEh
    mov     cl, byte ptr [state_9953]
    sub     cl, 8
    rol     bx, cl
    and     al, bl
    out     21h, al
    call    reset_midi
    clc
loc_7C6F:
    pop     es
    pop     ds
    ret
loc_7C72:
    stc
    jmp     short loc_7C6F

; Temporary hardware interrupt entry. Record the responding vector and preserve the
; interrupted program state.
midi_probe_irq_2:
    push    ds
    mov     ds, word ptr cs:[midi_data_seg]
    mov     byte ptr [state_9953], 0Ah
    pop     ds
    jmp     dword ptr cs:[cs_7C86]
cs_7C86 label byte
    dw 0
cs_7C88 label byte
    dw 0

; Temporary hardware interrupt entry. Record the responding vector and preserve the
; interrupted program state.
midi_probe_irq_3:
    push    ds
    mov     ds, word ptr cs:[midi_data_seg]
    mov     byte ptr [state_9953], 0Bh
    pop     ds
    jmp     dword ptr cs:[cs_7C9B]
cs_7C9B label byte
    dw 0
cs_7C9D label byte
    dw 0

; Temporary hardware interrupt entry. Record the responding vector and preserve the
; interrupted program state.
midi_probe_irq_4:
    push    ds
    mov     ds, word ptr cs:[midi_data_seg]
    mov     byte ptr [state_9953], 0Ch
    pop     ds
    jmp     dword ptr cs:[cs_7CB0]
cs_7CB0 label byte
    dw 0
cs_7CB2 label byte
    dw 0

; Temporary hardware interrupt entry. Record the responding vector and preserve the
; interrupted program state.
midi_probe_irq_5:
    push    ds
    mov     ds, word ptr cs:[midi_data_seg]
    mov     byte ptr [state_9953], 0Dh
    pop     ds
    jmp     dword ptr cs:[cs_7CC5]
cs_7CC5 label byte
    dw 0
cs_7CC7 label byte
    dw 0

; Temporary hardware interrupt entry. Record the responding vector and preserve the
; interrupted program state.
midi_probe_irq_6:
    push    ds
    mov     ds, word ptr cs:[midi_data_seg]
    mov     byte ptr [state_9953], 0Eh
    pop     ds
    jmp     dword ptr cs:[cs_7CDA]
cs_7CDA label byte
    dw 0
cs_7CDC label byte
    dw 0

; Temporary hardware interrupt entry. Record the responding vector and preserve the
; interrupted program state.
midi_probe_irq_7:
    push    ds
    mov     ds, word ptr cs:[midi_data_seg]
    mov     byte ptr [state_9953], 0Fh
    pop     ds
    jmp     dword ptr cs:[cs_7CEF]
cs_7CEF label byte
    dw 0
cs_7CF1 label byte
    dw 0

; Wait for the MIDI stop request and restore its previous interrupt vector. Save DS.
wait_for_midi:
    push    ds
    mov     ds, word ptr cs:[midi_data_seg]
    cmp     byte ptr [state_994A], 0
    je      loc_7D0E
    mov     byte ptr [state_9955], 1
    xor     cx, cx
loc_7D07:
    cmp     byte ptr [state_994A], 0
    jne     loc_7D07
loc_7D0E:
    mov     al, byte ptr [state_9953]
    mov     ah, 25h
    lds     dx, dword ptr cs:[cs_7DF5]
    int     21h
    pop     ds
    ret

; Send reset messages and clear the MIDI state. Save BX, CX, SI and DS.
reset_midi:
    push    bx
    push    cx
    push    si
    push    ds
    mov     ds, word ptr cs:[midi_data_seg]
    mov     si, 9956h
    call    send_midi_sequence
    mov     byte ptr [state_994A], 0
    mov     byte ptr [state_994B], 0
    mov     byte ptr [state_994C], 0
    mov     byte ptr [state_994D], 0
    mov     byte ptr [state_994E], 0
    mov     byte ptr [state_994F], 0
    mov     byte ptr [state_9950], 0
    mov     byte ptr [state_9951], 0
    mov     byte ptr [state_9952], 0
    pop     ds
    pop     si
    pop     cx
    pop     bx
    ret

; Request a MIDI pause through the shared state. Save DS.
pause_midi:
    push    ds
    mov     ds, word ptr cs:[midi_data_seg]
    mov     byte ptr [state_9955], 1
    pop     ds
    ret

; Send a sequence from DS:SI through its FFh terminator. Advance SI. Save AX, CX and
; DX.
send_midi_sequence:
    push    ax
    push    cx
    push    dx
loc_7D6D:
    lodsb
    cmp     al, 0FFh
    je      loc_7D79
    mov     ah, al
    call    send_midi_message
    jmp     short loc_7D6D
loc_7D79:
    pop     dx
    pop     cx
    pop     ax
    ret

; AH selects the message length or mode, DS:SI the bytes. Poll port 331h between
; transfers. CF reports timeout.
send_midi_message:
    mov     dx, 331h
    xor     cx, cx
loc_7D82:
    in      al, dx
    test    al, 40h
    loopne  loc_7D82
    jcxz    loc_7DBD
    cli
    lodsb
    out     dx, al
loc_7D8C:
    xor     cx, cx
loc_7D8E:
    in      al, dx
    test    al, 80h
    loopne  loc_7D8E
    jcxz    loc_7DBD
    dec     dx
    in      al, dx
    cmp     al, 0FEh
    je      loc_7DA7
    push    ax
    push    dx
    push    si
    call    midi_event
    pop     si
    pop     dx
    pop     ax
    inc     dx
    jmp     short loc_7D8C
loc_7DA7:
    sti
    dec     ah
    jl      loc_7DBB
    inc     dx
    xor     cx, cx
loc_7DAF:
    in      al, dx
    test    al, 40h
    loopne  loc_7DAF
    jcxz    loc_7DBD
    dec     dx
    lodsb
    out     dx, al
    jmp     short loc_7DA7
loc_7DBB:
    clc
    ret
loc_7DBD:
    stc
    ret

; MIDI interrupt, hardware stack frame. Handle pending input then chain through the
; saved vector.
midi_interrupt:
    sti
    push    ax
    push    bx
    push    cx
    push    dx
    push    si
    push    di
    push    ds
    push    es
    cld
    mov     ds, word ptr cs:[midi_data_seg]
    mov     dx, 331h
    in      al, dx
    test    al, 80h
    jne     loc_7DE8
    dec     dx
    in      al, dx
    call    midi_event
    mov     al, 20h
    out     20h, al
    pop     es
    pop     ds
    pop     di
    pop     si
    pop     dx
    pop     cx
    pop     bx
    pop     ax
    iret
loc_7DE8:
    pop     es
    pop     ds
    pop     di
    pop     si
    pop     dx
    pop     cx
    pop     bx
    pop     ax
    jmp     dword ptr cs:[cs_7DF5]
cs_7DF5 label byte
    dw 0
cs_7DF7 label byte
    dw 0

; AL is the MIDI input byte. Update the sequencer state or append to the event buffer.
midi_event:
    cmp     al, 0FDh
    jne     loc_7E21
    cmp     byte ptr [state_9954], 12h
    jne     loc_7E0A
    mov     si, 9961h
    call    send_midi_sequence
loc_7E0A:
    dec     byte ptr [state_9954]
    jle     loc_7E13
    jmp     near ptr loc_7EEC
loc_7E13:
    mov     si, 9966h
    call    send_midi_sequence
    mov     byte ptr [state_9952], 1
    jmp     near ptr loc_7EEC
loc_7E21:
    cmp     al, 0F0h
    jae     loc_7E28
    jmp     near ptr loc_7EC4
loc_7E28:
    cmp     al, 0F7h
    jbe     loc_7E2F
    jmp     near ptr loc_7EC4
loc_7E2F:
    mov     byte ptr [state_994A], 1
    cmp     byte ptr [state_9955], 0
    jne     loc_7EA5
    push    ds
    mov     bl, al
    sub     bl, 0F0h
    xor     bh, bh
    shl     bx, 1
    shl     bx, 1
    lds     si, dword ptr [bx + state_9926]
    cmp     byte ptr [si], 0FFh
    jne     loc_7E53
    mov     si, word ptr [si + 1]
loc_7E53:
    mov     dx, 331h
loc_7E56:
    in      al, dx
    test    al, 40h
    jne     loc_7E56
    dec     dx
    lodsb
    out     dx, al
    inc     dx
    cmp     al, 0F0h
    jae     loc_7E9E
loc_7E63:
    in      al, dx
    test    al, 40h
    jne     loc_7E63
    dec     dx
    lodsb
    out     dx, al
    inc     dx
    cmp     al, 0F0h
    jae     loc_7E9E
    cmp     al, 80h
    jb      loc_7E86
    mov     ah, al
    mov     byte ptr cs:[cs_7EED], ah
loc_7E7B:
    in      al, dx
    test    al, 40h
    jne     loc_7E7B
    dec     dx
    lodsb
    out     dx, al
    inc     dx
    jmp     short loc_7E8B
loc_7E86:
    mov     ah, byte ptr cs:[cs_7EED]
loc_7E8B:
    cmp     ah, 0C0h
    jb      loc_7E95
    cmp     ah, 0E0h
    jb      loc_7E9E
loc_7E95:
    in      al, dx
    test    al, 40h
    jne     loc_7E95
    dec     dx
    lodsb
    out     dx, al
    inc     dx
loc_7E9E:
    pop     ds
    mov     word ptr [bx + state_9926], si
    jmp     short loc_7EEC
loc_7EA5:
    mov     byte ptr [state_9955], 0
    mov     si, 995Eh
    mov     dx, 331h
loc_7EB0:
    in      al, dx
    test    al, 40h
    jne     loc_7EB0
    dec     dx
    lodsb
    out     dx, al
    inc     dx
loc_7EB9:
    in      al, dx
    test    al, 40h
    jne     loc_7EB9
    dec     dx
    lodsb
    out     dx, al
    inc     dx
    jmp     short loc_7EEC
loc_7EC4:
    cmp     al, 0FCh
    jne     loc_7EDA
    mov     si, 995Bh
    call    send_midi_sequence
    mov     byte ptr [state_994A], 0
    mov     byte ptr [state_9952], 0
    jmp     short loc_7EEC
loc_7EDA:
    cmp     byte ptr [state_9952], 0
    je      loc_7EEC
    push    es
    les     di, dword ptr [state_9946]
    stosb
    pop     es
    inc     word ptr [state_9946]
loc_7EEC:
    ret
