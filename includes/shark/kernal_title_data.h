;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
; Data for the title kernal of shark.a
; Needs shark_constants.h included first
; Every table starts and ends inside one 256 byte page, because
; crossing a page would add a cycle and shift the drawing.
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
    align CONS_PAGE_SIZE
; Sky colors, one table for each height of the sun, highest first.
; Row 0 is at the horizon. The water uses the same tables.
Palette_0  ; Day, sun high
    .byte $9E, $9E, $9C, $9E, $9C, $9C, $9C, $AC, $9C, $AC
    .byte $9C, $AC, $9C, $9C, $9A, $9C, $9A, $9A, $9A, $9A
    .byte $98, $9A, $98, $98, $98, $98, $98, $88, $98, $88
    .byte $88, $88, $88, $88, $86, $88, $86, $86, $86, $86
    .byte $86, $86, $86, $86, $86, $86, $84, $86, $84, $84
Palette_1  ; Late day
    .byte $2E, $2E, $3E, $2E, $3E, $4E, $3E, $4E, $9C, $4E
    .byte $9C, $9C, $9A, $9C, $9A, $9A, $9A, $98, $9A, $98
    .byte $98, $98, $98, $98, $88, $98, $88, $88, $88, $88
    .byte $88, $86, $88, $86, $86, $86, $86, $86, $86, $86
    .byte $86, $86, $86, $86, $86, $86, $86, $86, $86, $86
Palette_2  ; Golden pink
    .byte $2E, $2E, $3E, $2E, $3E, $3E, $3C, $3E, $3C, $4C
    .byte $3C, $4C, $4C, $5C, $4C, $5C, $5C, $6A, $5C, $6A
    .byte $6A, $6A, $7A, $6A, $7A, $7A, $7A, $78, $7A, $78
    .byte $78, $78, $78, $78, $88, $78, $88, $88, $88, $88
    .byte $88, $88, $88, $88, $88, $88, $88, $88, $88, $88
Palette_3  ; Pink
    .byte $2E, $2E, $3E, $3E, $3C, $3E, $3C, $3C, $4C, $3C
    .byte $4C, $4C, $4C, $5C, $4C, $5C, $5C, $5C, $5A, $5C
    .byte $5A, $5A, $5A, $6A, $5A, $6A, $6A, $6A, $68, $6A
    .byte $68, $68, $68, $68, $68, $78, $68, $78, $78, $78
    .byte $78, $78, $78, $78, $78, $78, $78, $78, $78, $78
Palette_4  ; Orange pink
    .byte $2C, $2C, $3C, $2C, $3C, $3C, $3A, $3C, $3A, $4A
    .byte $3A, $4A, $4A, $4A, $4C, $4A, $4C, $5A, $4C, $5A
    .byte $5A, $5A, $58, $5A, $58, $58, $58, $58, $66, $58
    .byte $66, $66, $66, $66, $66, $76, $66, $76, $76, $76
    .byte $76, $76, $76, $76, $76, $76, $76, $76, $76, $76
    align CONS_PAGE_SIZE
Palette_5  ; Sunset
    .byte $2C, $2A, $2A, $3A, $2A, $3A, $3A, $38, $3A, $38
    .byte $38, $38, $48, $38, $48, $46, $48, $46, $46, $46
    .byte $56, $46, $56, $54, $56, $54, $54, $64, $54, $64
    .byte $64, $64, $64, $74, $64, $74, $74, $74, $74, $84
    .byte $74, $84, $84, $84, $84, $84, $84, $84, $84, $84
Palette_6  ; Red sunset
    .byte $3A, $3A, $38, $3A, $38, $38, $38, $48, $38, $48
    .byte $48, $46, $48, $46, $46, $46, $56, $46, $56, $56
    .byte $56, $54, $56, $54, $54, $54, $64, $54, $64, $64
    .byte $64, $64, $62, $64, $62, $62, $62, $72, $62, $72
    .byte $72, $72, $72, $72, $72, $72, $72, $72, $72, $72
Palette_7  ; Pink dusk
    .byte $48, $48, $58, $48, $58, $58, $56, $58, $56, $56
    .byte $54, $56, $54, $54, $54, $64, $54, $64, $64, $64
    .byte $64, $62, $64, $62, $62, $62, $74, $62, $74, $74
    .byte $74, $74, $72, $74, $72, $72, $72, $72, $70, $72
    .byte $70, $70, $70, $70, $70, $70, $70, $70, $70, $70
Palette_8  ; Violet dusk
    .byte $56, $56, $54, $56, $54, $54, $64, $54, $64, $64
    .byte $64, $62, $64, $62, $62, $62, $74, $62, $74, $74
    .byte $74, $72, $74, $72, $72, $72, $82, $72, $82, $82
    .byte $82, $82, $82, $80, $82, $80, $80, $80, $80, $80
    .byte $80, $80, $80, $80, $80, $80, $80, $80, $80, $80
Palette_9  ; Night, sun set
    .byte $84, $84, $84, $84, $84, $84, $84, $84, $84, $84
    .byte $84, $84, $82, $84, $82, $82, $82, $82, $82, $82
    .byte $82, $82, $82, $82, $82, $80, $82, $80, $80, $80
    .byte $80, $80, $80, $80, $80, $80, $80, $80, $80, $80
    .byte $80, $80, $80, $80, $80, $80, $80, $80, $80, $80
;;;;;;;;;;;;;;;;;;;;;;;
    align CONS_PAGE_SIZE
; The sun, 32 rows, with clear sky below and above it. SunShift picks
; where to start reading, which is what moves the sun.
; Middle of the sun, PF2
SunCore
    .DS CONS_SUN_SKY_BELOW, CONS_NO_SUN
    .byte %10000000
    .byte %11000000
    .byte %11000000
    .byte %11100000
    .byte %11100000
    .byte %11100000
    .byte %11100000
    .byte %11100000
    .byte %11100000
    .byte %11100000
    .byte %11100000
    .byte %11100000
    .byte %11100000
    .byte %11100000
    .byte %11100000
    .byte %11100000
    .byte %11100000
    .byte %11100000
    .byte %11100000
    .byte %11100000
    .byte %11100000
    .byte %11100000
    .byte %11100000
    .byte %11100000
    .byte %11100000
    .byte %11100000
    .byte %11100000
    .byte %11100000
    .byte %11100000
    .byte %11000000
    .byte %11000000
    .byte %10000000
    .DS CONS_SUN_SKY_ABOVE, CONS_NO_SUN
; Edge of the sun, player 0. Player 1 is flipped.
SunEdge
    .DS CONS_SUN_SKY_BELOW, CONS_NO_SUN
    .byte %00000000
    .byte %00000000
    .byte %00000000
    .byte %00000011
    .byte %00000111
    .byte %00001111
    .byte %00001111
    .byte %00001111
    .byte %00011111
    .byte %00011111
    .byte %00011111
    .byte %00111111
    .byte %00111111
    .byte %00111111
    .byte %00111111
    .byte %00111111
    .byte %00111111
    .byte %00111111
    .byte %00111111
    .byte %00111111
    .byte %00111111
    .byte %00011111
    .byte %00011111
    .byte %00011111
    .byte %00001111
    .byte %00001111
    .byte %00001111
    .byte %00000111
    .byte %00000011
    .byte %00000000
    .byte %00000000
    .byte %00000000
    .DS CONS_SUN_SKY_ABOVE, CONS_NO_SUN
; Whole width of the sun for the rows by the horizon, PF2
SunWide
    .DS CONS_SUN_SKY_BELOW, CONS_NO_SUN
    .byte %10000000
    .byte %11000000
    .byte %11100000
    .byte %11100000
    .byte %11100000
    .byte %11110000
    .byte %11110000
    .byte %11110000
    .byte %11110000
    .byte %11111000
    .byte %11111000
    .byte %11111000
    .byte %11111000
    .byte %11111000
    .byte %11111000
    .byte %11111000
    .byte %11111000
    .byte %11111000
    .byte %11111000
    .byte %11111000
    .byte %11111000
    .byte %11111000
    .byte %11111000
    .byte %11110000
    .byte %11110000
    .byte %11110000
    .byte %11110000
    .byte %11100000
    .byte %11100000
    .byte %11100000
    .byte %11000000
    .byte %10000000
    .DS CONS_SUN_WIDE_ABOVE, CONS_NO_SUN
    align CONS_PAGE_SIZE
; Half the sun's width, in double width player pixels
SunWidth
    .DS CONS_SUN_SKY_BELOW, CONS_NO_SUN
    .byte 2
    .byte 4
    .byte 4
    .byte 6
    .byte 7
    .byte 8
    .byte 8
    .byte 8
    .byte 9
    .byte 9
    .byte 9
    .byte 10
    .byte 10
    .byte 10
    .byte 10
    .byte 10
    .byte 10
    .byte 10
    .byte 10
    .byte 10
    .byte 10
    .byte 9
    .byte 9
    .byte 9
    .byte 8
    .byte 8
    .byte 8
    .byte 7
    .byte 6
    .byte 4
    .byte 4
    .byte 2
    .DS CONS_SUN_WIDTH_ABOVE, CONS_NO_SUN
; Table of sky colors for each SunShift
PaletteForShift
    .byte 0, 0, 0, 0, 1, 1, 1, 1, 1, 2
    .byte 2, 2, 2, 2, 3, 3, 3, 3, 3, 4
    .byte 4, 4, 4, 5, 5, 5, 5, 5, 5, 6
    .byte 6, 6, 6, 7, 7, 7, 7, 8, 8, 8
    .byte 8, 9, 9
Palette_Low
    .byte <Palette_0
    .byte <Palette_1
    .byte <Palette_2
    .byte <Palette_3
    .byte <Palette_4
    .byte <Palette_5
    .byte <Palette_6
    .byte <Palette_7
    .byte <Palette_8
    .byte <Palette_9
Palette_High
    .byte >Palette_0
    .byte >Palette_1
    .byte >Palette_2
    .byte >Palette_3
    .byte >Palette_4
    .byte >Palette_5
    .byte >Palette_6
    .byte >Palette_7
    .byte >Palette_8
    .byte >Palette_9
Palette_Sun
    .byte $1E  ; Day, sun high
    .byte $1E  ; Late day
    .byte $1E  ; Golden pink
    .byte $1E  ; Pink
    .byte $1E  ; Orange pink
    .byte $1C  ; Sunset
    .byte $2C  ; Red sunset
    .byte $3C  ; Pink dusk
    .byte $3A  ; Violet dusk
    .byte $36  ; Night, sun set
Palette_SunReflect
    .byte $1C  ; Day, sun high
    .byte $1C  ; Late day
    .byte $1C  ; Golden pink
    .byte $1C  ; Pink
    .byte $1C  ; Orange pink
    .byte $1A  ; Sunset
    .byte $2A  ; Red sunset
    .byte $3A  ; Pink dusk
    .byte $38  ; Violet dusk
    .byte $34  ; Night, sun set
Palette_BoatReflect
    .byte $92  ; Day, sun high
    .byte $92  ; Late day
    .byte $22  ; Golden pink
    .byte $22  ; Pink
    .byte $12  ; Orange pink
    .byte $12  ; Sunset
    .byte $22  ; Red sunset
    .byte $30  ; Pink dusk
    .byte $50  ; Violet dusk
    .byte $00  ; Night, sun set
; Sway of the sun behind the boat's reflection, 1 wider, 255 narrower
RippleCore
    .byte 0, 0, 255, 255, 0, 1, 1, 0, 0, 255, 0, 1, 0, 0, 255, 255
    .byte 0, 0, 1, 0, 0, 255, 0, 0, 1, 1, 0, 255, 255, 0, 1, 0
    align CONS_PAGE_SIZE
; Edge of the sun's reflection for each width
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
; Rounds off the reflection of the sun, water rows 0 to 23
FadeCore
    .byte $FF, $FF, $FF, $FF, $FF, $FF, $FF, $FF, $FF, $FF, $FF, $FF
    .byte $FF, $FF, $FF, $FF, $FF, $FF, $FF, $FF, $FF, $E0, $C0, $80
FadeEdge
    .byte $FF, $FF, $FF, $FF, $FF, $FF, $FF, $FF, $FF, $FF, $FF, $FF
    .byte $FF, $FF, $FF, $FF, $7F, $3F, $1F, $1F, $0F, $03, $00, $00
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
    align CONS_PAGE_SIZE
;;;;;;;;;;;;;;;;;;;;;;;
; The boat, 16 pixels wide, facing left, mast lowered from the bow to
; the stern.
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
