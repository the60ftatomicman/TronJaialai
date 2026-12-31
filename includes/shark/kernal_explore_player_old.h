;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
; The first player sprites, drawn by Andy. Not used by the game.
; To bring them back, copy them over the ones in kernal_explore_data.h
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
Player_Up
    .byte %00011000
    .byte %00111100
    .byte %01111110
    .byte %11111111
    .byte %11111111
    .byte %11111111
    .byte %01111110
    SPRITE_END Player_Up
Player_Down
    .byte %01111110
    .byte %11111111
    .byte %11111111
    .byte %11111111
    .byte %01111110
    .byte %00111100
    .byte %00011000
    SPRITE_END Player_Down
Player_Left
    .byte %01111111
    .byte %01111111
    .byte %11111111
    .byte %11111111
    .byte %01111111
    .byte %01111111
    .byte %01111111
    SPRITE_END Player_Left
Player_Right
    .byte %11111110
    .byte %11111110
    .byte %11111110
    .byte %11111111
    .byte %11111111
    .byte %11111110
    .byte %11111110
    SPRITE_END Player_Right
