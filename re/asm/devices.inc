; DS:988Ch   Keyboard, mouse, speaker, MIDI and joystick state

last_scancode label byte
    db 0FFh
key_down label byte
    db 128 dup (0)
keyboard_vector label byte
    dw 0
keyboard_vector_seg label byte
    db 0, 0, 0
mouse_x label byte
    dw 0A0h
mouse_y label byte
    dw 64h
mouse_left label byte
    dw 0
mouse_right label byte
    dw 13Fh
mouse_top label byte
    dw 0
mouse_bottom label byte
    dw 0C7h
mouse_buttons label byte
    dw 0
speaker_sequence label byte
    dw 0
speaker_ticks label byte
    dw 0
state_9924 label byte
    dw 0
state_9926 label byte
    dw 0
state_9928 label byte
    db 30 dup (0)
state_9946 label byte
    db 0, 0, 0, 0
state_994A label byte
    db 0
state_994B label byte
    db 0
state_994C label byte
    db 0
state_994D label byte
    db 0
state_994E label byte
    db 0
state_994F label byte
    db 0
state_9950 label byte
    db 0
state_9951 label byte
    db 0
state_9952 label byte
    db 0
state_9953 label byte
    db 0
state_9954 label byte
    db 0
state_9955 label byte
    db 0, 0, 0FFh, 0, 33h, 0FFh, 0, 5, 0FFh, 0, 0FCh, 0FFh, 0, 83h, 0, 8Bh, 0FFh, 0, 22h
    db 0, 94h, 0, 8Ah, 0FFh, 0, 11h, 0, 90h, 0FFh
state_9972 label byte
    dw 0
state_9974 label byte
    db 0FFh
state_9975 label byte
    db 0FFh, 0, 7Ch, 60 dup (0)
state_99B4 label byte
    dw 0
state_99B6 label byte
    dw 0
state_99B8 label byte
    dw 0
joystick_calibration label word
    dw 342h
state_99BC label byte
    dw 0AEDh
joystick_calibration_y label word
    dw 2F4h
state_99C0 label byte
    dw 0B9Dh
state_99C2 label byte
    db 0
joystick_buttons label byte
    db 0
joystick_x label word
    dw 0
joystick_y label word
    dw 0
