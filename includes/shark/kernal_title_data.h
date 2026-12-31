;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
; Data for the title kernal of shark.a
; Needs shark_constants.h included first
; Every table starts and ends inside one 256 byte page, because
; crossing a page would add a cycle and shift the drawing.
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
    align CONS_PAGE_SIZE
; Row 0 is at the horizon. The sky shows CONS_SKY_ROWS of them.
; The water uses this table too, so keep the last digit at 4 or more: the ripples subtract up to 4 from it.
SkyColors
    .byte $2C, $2A, $2A, $3A, $2A, $3A, $3A, $38, $3A, $38
    .byte $38, $38, $48, $38, $48, $46, $48, $46, $46, $46
    .byte $56, $46, $56, $54, $56, $54, $54, $64, $54, $64
    .byte $64, $64, $64, $74, $64, $74, $74, $74, $74, $84
    .byte $74, $84, $84, $84, $84, $84, $84, $84, $84, $84
SunColors
    .byte $1C, $1C, $1C, $1C, $1C, $1C, $1C, $1C, $1C, $1E
    .byte $1E, $1E, $1E, $1E, $1E, $1E, $1E, $1E, $1E, $1E
    .DS CONS_SUN_COLOR_PAD, CONS_SUN_TOP_COLOR
; Half the sun's width, in double width player pixels
SunWidth
    .byte 12  ; row 0
    .byte 12  ; row 1
    .byte 12  ; row 2
    .byte 12  ; row 3
    .byte 12  ; row 4
    .byte 12  ; row 5
    .byte 11  ; row 6
    .byte 11  ; row 7
    .byte 11  ; row 8
    .byte 11  ; row 9
    .byte 10  ; row 10
    .byte 10  ; row 11
    .byte 9   ; row 12
    .byte 9   ; row 13
    .byte 8   ; row 14
    .byte 8   ; row 15
    .byte 7   ; row 16
    .byte 6   ; row 17
    .byte 4   ; row 18
    .byte 3   ; row 19
    .DS CONS_SKY_ONLY_ROWS, CONS_NO_SUN  ; clear sky above the sun
; Middle of the sun, PF2
SunCore
    .byte %11111100  ; row 0
    .byte %11111100  ; row 1
    .byte %11111100  ; row 2
    .byte %11111100  ; row 3
    .byte %11111100  ; row 4
    .byte %11111100  ; row 5
    .byte %11111100  ; row 6
    .byte %11111100  ; row 7
    .byte %11111100  ; row 8
    .byte %11100000  ; row 9
    .byte %11100000  ; row 10
    .byte %11100000  ; row 11
    .byte %11100000  ; row 12
    .byte %11100000  ; row 13
    .byte %11100000  ; row 14
    .byte %11100000  ; row 15
    .byte %11100000  ; row 16
    .byte %11100000  ; row 17
    .byte %11000000  ; row 18
    .byte %10000000  ; row 19
    .DS CONS_SKY_ONLY_ROWS, CONS_NO_SUN
    align CONS_PAGE_SIZE
; Edge of the sun for each width, player 0. Player 1 is flipped.
EdgePattern
    .byte %00000000
    .byte %00000000
    .byte %00000000
    .byte %00000000
    .byte %00000000
    .byte %00000000
    .byte %00000000
    .byte %00000000
    .byte %00000001
    .byte %00000011
    .byte %00000111
    .byte %00001111
    .byte %00011111
    .byte %00111111
    .byte %01111111
    .byte %11111111
    .byte %11111111
    .byte %11111111
    .byte %11111111
;;;;;;;;;;;;;;;;;;;;;;;
; Ripples, 32 steps each
; Rows further away to mirror, 0 to 3
RippleRow
    .byte 0, 1, 2, 1, 0, 2, 3, 1, 0, 0, 2, 3, 2, 0, 1, 3
    .byte 1, 0, 2, 1, 3, 2, 0, 1, 2, 0, 3, 1, 0, 2, 3, 1
; Sun edges, 0 to 6, where 3 is no change
RippleLeft
    .byte 3, 5, 6, 4, 2, 0, 1, 3, 5, 5, 2, 1, 3, 6, 4, 1
    .byte 0, 2, 4, 6, 5, 3, 1, 2, 4, 5, 3, 0, 2, 4, 6, 4
RippleRight
    .byte 3, 1, 0, 3, 5, 6, 4, 3, 1, 2, 5, 6, 4, 0, 2, 5
    .byte 6, 4, 1, 0, 2, 4, 6, 4, 2, 0, 3, 6, 4, 1, 0, 2
; How much darker than the sky, 2 or 4
RippleShade
    .byte 2, 2, 4, 2, 2, 2, 4, 4, 2, 2, 2, 2, 4, 2, 2, 4
    .byte 2, 2, 2, 4, 4, 2, 2, 4, 2, 2, 2, 2, 4, 4, 2, 2
; Copy of the boat to use
RippleBoat
    .byte 16, 16, 32, 32, 16, 0, 0, 16, 16, 32, 16, 0, 0, 16, 32, 32
    .byte 16, 16, 0, 0, 16, 32, 16, 16, 0, 0, 16, 32, 32, 16, 0, 16
; Sun behind the boat's reflection, PF2
RippleCore
    .byte %11111100, %11111100, %11111000, %11111000, %11111100, %11111110, %11111110, %11111100
    .byte %11111100, %11111000, %11111100, %11111110, %11111100, %11111100, %11111000, %11111000
    .byte %11111100, %11111100, %11111110, %11111100, %11111100, %11111000, %11111100, %11111100
    .byte %11111110, %11111110, %11111100, %11111000, %11111000, %11111100, %11111110, %11111100
    align CONS_PAGE_SIZE
;;;;;;;;;;;;;;;;;;;;;;;
; The boat, 16 pixels wide, mast lowered from the stern to the bow.
; 3 copies, 16 bytes apart. The sky uses the middle one.
Boat_Left
    ; shifted 1 left, bottom line first
    .byte %00111111
    .byte %00111111
    .byte %01111111
    .byte %01111111
    .byte %11111111
    .byte %11111111
    .byte %01001111
    .byte %01001011
    .byte %01001111
    .byte %01001110
    .byte %01000011
    .byte %01011110
    .byte %11110000
    .byte %11000000
    .DS CONS_BOAT_PAD, CONS_BOAT_PAD_FILL
    ; as drawn, bottom line first
    .byte %00011111
    .byte %00011111
    .byte %00111111
    .byte %00111111
    .byte %01111111
    .byte %01111111
    .byte %00100111
    .byte %00100101
    .byte %00100111
    .byte %00100111
    .byte %00100001
    .byte %00101111
    .byte %01111000
    .byte %01100000
    .DS CONS_BOAT_PAD, CONS_BOAT_PAD_FILL
    ; shifted 1 right, bottom line first
    .byte %00001111
    .byte %00001111
    .byte %00011111
    .byte %00011111
    .byte %00111111
    .byte %00111111
    .byte %00010011
    .byte %00010010
    .byte %00010011
    .byte %00010011
    .byte %00010000
    .byte %00010111
    .byte %00111100
    .byte %00110000
    .DS CONS_BOAT_PAD, CONS_BOAT_PAD_FILL
Boat_Right
    ; shifted 1 left, bottom line first
    .byte %11110000
    .byte %11111000
    .byte %11111000
    .byte %11111100
    .byte %11111100
    .byte %11111100
    .byte %11000100
    .byte %01001100
    .byte %11011100
    .byte %11110000
    .byte %11000000
    .byte %00000000
    .byte %00000000
    .byte %00000000
    .DS CONS_BOAT_PAD, CONS_BOAT_PAD_FILL
    ; as drawn, bottom line first
    .byte %11111000
    .byte %11111100
    .byte %11111100
    .byte %11111110
    .byte %11111110
    .byte %11111110
    .byte %11100010
    .byte %10100110
    .byte %11101110
    .byte %01111000
    .byte %11100000
    .byte %00000000
    .byte %00000000
    .byte %00000000
    .DS CONS_BOAT_PAD, CONS_BOAT_PAD_FILL
    ; shifted 1 right, bottom line first
    .byte %11111100
    .byte %11111110
    .byte %11111110
    .byte %11111111
    .byte %11111111
    .byte %11111111
    .byte %11110001
    .byte %11010011
    .byte %11110111
    .byte %10111100
    .byte %11110000
    .byte %10000000
    .byte %00000000
    .byte %00000000
    .DS CONS_BOAT_PAD, CONS_BOAT_PAD_FILL
; Grass on the beach, bottom line first
Grass_Left
    .byte %00000000, %00000000, %00000000, %00000000
    .byte %00000000, %00000000, %00000000, %00000000
    .byte %00000000, %00000000, %00000000, %00000000
    .byte %00111100, %00111100, %00111100, %01111100
    .byte %01101100, %10101110, %10101010, %00101010
    .byte %01011010, %01001010, %00001001, %00001000
    .byte %00000000, %00000000
Grass_Right
    .byte %00000000, %00000000, %00000000, %00000000
    .byte %00111100, %00111100, %00111100, %00111110
    .byte %00110110, %01110101, %01010101, %01010100
    .byte %01011010, %01010010, %10010000, %00010000
    .byte %00000000, %00000000, %00000000, %00000000
    .byte %00000000, %00000000, %00000000, %00000000
    .byte %00000000, %00000000
    align CONS_PAGE_SIZE
;;;;;;;;;;;;;;;;;;;;;;;
; Beach silhouette, bottom line first
Beach_Left_PF0
    .byte %11110000, %11110000, %11110000, %11110000
    .byte %11110000, %11110000, %11110000, %11110000
    .byte %11110000, %11110000, %11110000, %11110000
    .byte %11110000, %11110000, %11110000, %11110000
    .byte %11110000, %11110000, %11110000, %11110000
    .byte %11110000, %11110000, %11110000, %11110000
    .byte %11110000, %00000000
Beach_Left_PF1
    .byte %11111111, %11111111, %11111111, %11111111
    .byte %11111111, %11111111, %11111111, %11111111
    .byte %11111111, %11111110, %11111100, %11111100
    .byte %11111000, %11111000, %11111000, %11110000
    .byte %11110000, %11100000, %11100000, %11000000
    .byte %11000000, %10000000, %10000000, %00000000
    .byte %00000000, %00000000
Beach_Left_PF2
    .byte %11111111, %01111111, %00011111, %00001111
    .byte %00000111, %00000011, %00000001, %00000000
    .byte %00000000, %00000000, %00000000, %00000000
    .byte %00000000, %00000000, %00000000, %00000000
    .byte %00000000, %00000000, %00000000, %00000000
    .byte %00000000, %00000000, %00000000, %00000000
    .byte %00000000, %00000000
Beach_Right_PF0
    .byte %00110000, %00000000, %00000000, %00000000
    .byte %00000000, %00000000, %00000000, %00000000
    .byte %00000000, %00000000, %00000000, %00000000
    .byte %00000000, %00000000, %00000000, %00000000
    .byte %00000000, %00000000, %00000000, %00000000
    .byte %00000000, %00000000, %00000000, %00000000
    .byte %00000000, %00000000
Beach_Right_PF1
    .byte %00011111, %00000111, %00000011, %00000001
    .byte %00000001, %00000000, %00000000, %00000000
    .byte %00000000, %00000000, %00000000, %00000000
    .byte %00000000, %00000000, %00000000, %00000000
    .byte %00000000, %00000000, %00000000, %00000000
    .byte %00000000, %00000000, %00000000, %00000000
    .byte %00000000, %00000000
Beach_Right_PF2
    .byte %11111111, %11111111, %11111111, %11111111
    .byte %11111111, %11111111, %11111110, %11111110
    .byte %11111100, %11111000, %11110000, %11100000
    .byte %11000000, %10000000, %00000000, %00000000
    .byte %00000000, %00000000, %00000000, %00000000
    .byte %00000000, %00000000, %00000000, %00000000
    .byte %00000000, %00000000
; "SHARK", 5 by 8 letters across four 8 pixel strips, bottom line first
Caption_0
    .byte %11110010
    .byte %00001010
    .byte %00001010
    .byte %00001010
    .byte %01110011
    .byte %10000010
    .byte %10000010
    .byte %01111010
Caption_1
    .byte %00101000
    .byte %00101000
    .byte %00101000
    .byte %00101111
    .byte %11101000
    .byte %00101000
    .byte %00101000
    .byte %00100111
Caption_2
    .byte %10100010
    .byte %10100010
    .byte %10100100
    .byte %10101000
    .byte %10111100
    .byte %10100010
    .byte %10100010
    .byte %00111100
Caption_3
    .byte %10001000
    .byte %10001000
    .byte %10010000
    .byte %10100000
    .byte %11000000
    .byte %10100000
    .byte %10010000
    .byte %10001000
; "PRESS TO PLAY", 3 by 5 letters across six 8 pixel strips, bottom line first
Prompt_0
    .byte %01000101
    .byte %01000101
    .byte %01110110
    .byte %01010101
    .byte %01110111
Prompt_1
    .byte %01110111
    .byte %01000001
    .byte %01100111
    .byte %01000100
    .byte %01110111
Prompt_2
    .byte %01110000
    .byte %00010000
    .byte %01110000
    .byte %01000000
    .byte %01110001
Prompt_3
    .byte %10011100
    .byte %10010100
    .byte %10010100
    .byte %10010100
    .byte %11011100
Prompt_4
    .byte %01000111
    .byte %01000100
    .byte %01110100
    .byte %01010100
    .byte %01110100
Prompt_5
    .byte %01010010
    .byte %01010010
    .byte %01110111
    .byte %01010101
    .byte %01110101
