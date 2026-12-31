;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
; Data for the explore kernal of shark.a
; Needs shark_constants.h and shark_macros.h included first
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
; The map is in kernal_explore_map.h
;;;;;;;;;;;;;;;;;;;;;;;
; THE PLAYER, one sprite for left and one for right. 8 pixels wide, up to 7 rows
; from top to bottom, 1 = white. SPRITE_END fills up missing rows. Walls
; stop the full 8 by 7 square, also where a sprite has gaps.
; It is the boat of the title at half size. Going up or down it keeps the
; side it had.
Player_Left
    .byte %00000011
    .byte %00011101
    .byte %01111101
    .byte %01010101
    .byte %11111111
    .byte %11111110
    .byte %01111110
    SPRITE_END Player_Left
Player_Right
    .byte %11000000
    .byte %10111000
    .byte %10111110
    .byte %10101010
    .byte %11111111
    .byte %01111111
    .byte %01111110
    SPRITE_END Player_Right
;;;;;;;;;;;;;;;;;;;;;;;
; THE HUNTER, the sprite that comes from behind. Up to 7 rows too.
; It touches the player where a 1 in one meets a 1 in the other.
; It is a shark fin seen from the side: up is a copy of left, down is a
; copy of right.
Hunter_Up
    .byte %00000110
    .byte %00011110
    .byte %00111100
    .byte %01111100
    .byte %01111100
    .byte %11111110
    .byte %11111111
    SPRITE_END Hunter_Up
Hunter_Down
    .byte %01100000
    .byte %01111000
    .byte %00111100
    .byte %00111110
    .byte %00111110
    .byte %01111111
    .byte %11111111
    SPRITE_END Hunter_Down
Hunter_Left
    .byte %00000110
    .byte %00011110
    .byte %00111100
    .byte %01111100
    .byte %01111100
    .byte %11111110
    .byte %11111111
    SPRITE_END Hunter_Left
Hunter_Right
    .byte %01100000
    .byte %01111000
    .byte %00111100
    .byte %00111110
    .byte %00111110
    .byte %01111111
    .byte %11111111
    SPRITE_END Hunter_Right
;;;;;;;;;;;;;;;;;;;;;;;
; THE LABEL, SHELLS in 3 parts of 8 pixels, 5 rows from top to bottom
Label_0
    .byte %11101010
    .byte %10001010
    .byte %11101110
    .byte %00101010
    .byte %11101010
Label_1
    .byte %11101001
    .byte %10001001
    .byte %11001001
    .byte %10001001
    .byte %11101101
Label_2
    .byte %00111000
    .byte %00100000
    .byte %00111000
    .byte %00001000
    .byte %10111000
; Its digits, 0 to 9, 3 pixels wide. Each row has the digit twice.
Digits
    .byte %01110111  ; 0
    .byte %01010101
    .byte %01010101
    .byte %01010101
    .byte %01110111
    .byte %00100010  ; 1
    .byte %01100110
    .byte %00100010
    .byte %00100010
    .byte %01110111
    .byte %01110111  ; 2
    .byte %00010001
    .byte %01110111
    .byte %01000100
    .byte %01110111
    .byte %01110111  ; 3
    .byte %00010001
    .byte %00110011
    .byte %00010001
    .byte %01110111
    .byte %01010101  ; 4
    .byte %01010101
    .byte %01110111
    .byte %00010001
    .byte %00010001
    .byte %01110111  ; 5
    .byte %01000100
    .byte %01110111
    .byte %00010001
    .byte %01110111
    .byte %01110111  ; 6
    .byte %01000100
    .byte %01110111
    .byte %01010101
    .byte %01110111
    .byte %01110111  ; 7
    .byte %00010001
    .byte %00010001
    .byte %00100010
    .byte %00100010
    .byte %01110111  ; 8
    .byte %01010101
    .byte %01110111
    .byte %01010101
    .byte %01110111
    .byte %01110111  ; 9
    .byte %01010101
    .byte %01110111
    .byte %00010001
    .byte %01110111
;;;;;;;;;;;;;;;;;;;;;;;
; THE SHOP, the building. Up to 7 rows, like the player.
Shop_Sprite
    .byte %00011000
    .byte %00111100
    .byte %01111110
    .byte %11111111
    .byte %01111110
    .byte %01100110
    .byte %01100110
    SPRITE_END Shop_Sprite
;;;;;;;;;;;;;;;;;;;;;;;
; THE SHOPS: column, row, the gear it sells, what to announce then, and the
; price in shells. The prices are CONS_SHOP_PRICE_ in shark_constants.h. The
; player buys by pressing the button right next to the shop.
; Column 0 to 58 and row 0 to 19 are blocks of kernal_explore_map.h, for the
; top left corner. A shop is 2 blocks wide and 2 tall, on land or on water.
; The player has to be able to get right next to it. At an odd column the
; shop disappears a little early at the side of the screen.
; Only one is open: the first from the top with gear the player does not
; own yet. When there is none the last one stays open, and CONS_GEAR_NONE
; there means that it has nothing to sell. The announcements are in
; kernal_announce_data.h.
Shops
    SHOP 28, 10, CONS_GEAR_TRACKER, CONS_ANNOUNCE_TRACKER, CONS_SHOP_PRICE_TRACKER
    SHOP 14,  7, CONS_GEAR_SUBMERSIBLE, CONS_ANNOUNCE_SUBMERSIBLE, CONS_SHOP_PRICE_SUBMERSIBLE
    SHOP 46,  4, CONS_GEAR_NONE, CONS_ANNOUNCE_NONE, CONS_SHOP_PRICE_NONE
Shops_End
;;;;;;;;;;;;;;;;;;;;;;;
; The tables below make the kernal work. No need to change them.
;;;;;;;;;;;;;;;;;;;;;;;
Sprite_Low                  ; left, right
    .byte <Player_Left, <Player_Right
Sprite_High
    .byte >Player_Left, >Player_Right
; Directions in the order up, down, left, right, and then the shop
Hunter_Low
    .byte <Hunter_Up, <Hunter_Down, <Hunter_Left, <Hunter_Right, <Shop_Sprite
Hunter_High
    .byte >Hunter_Up, >Hunter_Down, >Hunter_Left, >Hunter_Right, >Shop_Sprite
HunterFrom                  ; where it starts, behind a player that goes this way
    .byte CONS_EXPLORE_HUNTER_AWAY, CONS_EXPLORE_HUNTER_TOP, CONS_EXPLORE_HUNTER_RIGHT, CONS_EXPLORE_HUNTER_LEFT
HunterPan                   ; how far it moves on the screen when the view pans, 248 is 8 back
    .byte 0, 0, 8, 248
DirectionBit                ; in SWCHA
    .byte %00010000, %00100000, %01000000, %10000000
DirectionX                  ; 255 is one back. Also the way the view pans
    .byte 0, 0, 255, 1
DirectionY
    .byte 255, 1, 0, 0
PanHalfway                  ; 252 is 4 back
    .byte 0, 0, 4, 252
FirstCheck                  ; first of 3 entries in CheckX and CheckY
    .byte 0, 3, 6, 9
; Points on the leading side of the player, from its top left corner
CheckX
    .byte 0, CONS_PLAYER_MIDDLE_PIXEL, CONS_PLAYER_LAST_PIXEL
    .byte 0, CONS_PLAYER_MIDDLE_PIXEL, CONS_PLAYER_LAST_PIXEL
    .byte 0, 0, 0
    .byte CONS_PLAYER_LAST_PIXEL, CONS_PLAYER_LAST_PIXEL, CONS_PLAYER_LAST_PIXEL
CheckY
    .byte 0, 0, 0
    .byte CONS_PLAYER_LAST_ROW, CONS_PLAYER_LAST_ROW, CONS_PLAYER_LAST_ROW
    .byte 0, CONS_PLAYER_MIDDLE_ROW, CONS_PLAYER_LAST_ROW
    .byte 0, CONS_PLAYER_MIDDLE_ROW, CONS_PLAYER_LAST_ROW
; The pulse on each place of its way across: the pixel it is at, from
; right to left, and how far it reaches from the red line plus 1. It
; grows until halfway and shrinks back to nothing.
Pulse_X
PulseFrame SET 0
    REPEAT CONS_EXPLORE_PULSE_PATH
    .byte CONS_EXPLORE_PULSE_RIGHT*(CONS_EXPLORE_PULSE_LAST-PulseFrame)/CONS_EXPLORE_PULSE_LAST
PulseFrame SET PulseFrame+1
    REPEND
Pulse_Reach
PulseFrame SET 0
    REPEAT CONS_EXPLORE_PULSE_PATH
PulseGrowth SET PulseFrame+1
    if PulseGrowth > CONS_EXPLORE_PULSE_LAST-PulseFrame
PulseGrowth SET CONS_EXPLORE_PULSE_LAST-PulseFrame
    endif
    .byte (CONS_EXPLORE_PULSE_SIZE*PulseGrowth*2+CONS_EXPLORE_PULSE_PATH/2)/CONS_EXPLORE_PULSE_PATH+1
PulseFrame SET PulseFrame+1
    REPEND
; The speed table: how far the pulse goes in 1 frame, for each speed. The
; frames to change are CONS_EXPLORE_PULSE_FRAMES_0 to _5 in
; shark_constants.h.
PulseStep_Low
    PULSE_STEP CONS_EXPLORE_PULSE_FRAMES_0, CONS_EXPLORE_PULSE_EVERY_0
    .byte <PulseStep
    PULSE_STEP CONS_EXPLORE_PULSE_FRAMES_1, CONS_EXPLORE_PULSE_EVERY_1
    .byte <PulseStep
    PULSE_STEP CONS_EXPLORE_PULSE_FRAMES_2, CONS_EXPLORE_PULSE_EVERY_2
    .byte <PulseStep
    PULSE_STEP CONS_EXPLORE_PULSE_FRAMES_3, CONS_EXPLORE_PULSE_EVERY_3
    .byte <PulseStep
    PULSE_STEP CONS_EXPLORE_PULSE_FRAMES_4, CONS_EXPLORE_PULSE_EVERY_4
    .byte <PulseStep
    PULSE_STEP CONS_EXPLORE_PULSE_FRAMES_5, CONS_EXPLORE_PULSE_EVERY_5
    .byte <PulseStep
PulseStep_High
    PULSE_STEP CONS_EXPLORE_PULSE_FRAMES_0, CONS_EXPLORE_PULSE_EVERY_0
    .byte >PulseStep
    PULSE_STEP CONS_EXPLORE_PULSE_FRAMES_1, CONS_EXPLORE_PULSE_EVERY_1
    .byte >PulseStep
    PULSE_STEP CONS_EXPLORE_PULSE_FRAMES_2, CONS_EXPLORE_PULSE_EVERY_2
    .byte >PulseStep
    PULSE_STEP CONS_EXPLORE_PULSE_FRAMES_3, CONS_EXPLORE_PULSE_EVERY_3
    .byte >PulseStep
    PULSE_STEP CONS_EXPLORE_PULSE_FRAMES_4, CONS_EXPLORE_PULSE_EVERY_4
    .byte >PulseStep
    PULSE_STEP CONS_EXPLORE_PULSE_FRAMES_5, CONS_EXPLORE_PULSE_EVERY_5
    .byte >PulseStep
PulseEvery                  ; frames from one pulse to the next
    .byte CONS_EXPLORE_PULSE_EVERY_0
    .byte CONS_EXPLORE_PULSE_EVERY_1
    .byte CONS_EXPLORE_PULSE_EVERY_2
    .byte CONS_EXPLORE_PULSE_EVERY_3
    .byte CONS_EXPLORE_PULSE_EVERY_4
    .byte CONS_EXPLORE_PULSE_EVERY_5
TrackerRange                ; farthest distance for each speed
    .byte CONS_EXPLORE_FARTHEST
    .byte CONS_EXPLORE_RANGE_1
    .byte CONS_EXPLORE_RANGE_2
    .byte CONS_EXPLORE_RANGE_3
    .byte CONS_EXPLORE_RANGE_4
    .byte CONS_EXPLORE_RANGE_5
WaterShade
    .byte CONS_EXPLORE_WATER_0
    .byte CONS_EXPLORE_WATER_1
    .byte CONS_EXPLORE_WATER_2
    .byte CONS_EXPLORE_WATER_3
; The 4 blocks of the map a target covers
TargetBlockX
    .byte 0, 1, 0, 1
TargetBlockY
    .byte 0, 0, 1, 1
; Where each column of map bytes starts
MapColumns_Low
MapTable SET 0
    REPEAT CONS_MAP_TABLES
    .byte <(MapColumns+(MapTable/CONS_MAP_TABLES_PER_PAGE)*CONS_PAGE_SIZE+(MapTable%CONS_MAP_TABLES_PER_PAGE)*CONS_MAP_ROWS)
MapTable SET MapTable+1
    REPEND
MapColumns_High
MapTable SET 0
    REPEAT CONS_MAP_TABLES
    .byte >(MapColumns+(MapTable/CONS_MAP_TABLES_PER_PAGE)*CONS_PAGE_SIZE+(MapTable%CONS_MAP_TABLES_PER_PAGE)*CONS_MAP_ROWS)
MapTable SET MapTable+1
    REPEND
; The map, turned into columns of 21 playfield bytes. Each pass of this
; loop reads the whole map file and stores 1 column.
    align CONS_PAGE_SIZE
MapColumns
MapTable SET 0
    REPEAT CONS_MAP_TABLES
    if MapTable%CONS_MAP_TABLES_PER_PAGE == 0
    align CONS_PAGE_SIZE
    endif
MapReversed SET MapTable < CONS_MAP_REVERSED
    if MapReversed
MapStart SET CONS_MAP_REVERSED_START+MapTable*CONS_MAP_TABLE_SPACING
    else
MapStart SET CONS_MAP_FORWARD_START+(MapTable-CONS_MAP_REVERSED)*CONS_MAP_TABLE_SPACING
    endif
MapRowCount SET 0
    list off                ; keeps the .lst file short
    include "./includes/shark/kernal_explore_map.h"
    list on
    if MapRowCount != CONS_MAP_ROWS
        echo "SHARK ERROR: the explore map must have 21 rows"
        err
    endif
MapTable SET MapTable+1
    REPEND
; Map row for each step, plus one entry past the end
MapRow
MapStep SET 0
    REPEAT CONS_EXPLORE_STEPS+1
    .byte MapStep/CONS_MAP_ROW_STEPS
MapStep SET MapStep+1
    REPEND
; Shows the 7 rows of the player and hides the steps above and below
    .DS CONS_EXPLORE_STEPS, CONS_PLAYER_HIDE
PlayerMask
    .DS CONS_PLAYER_ROWS, CONS_PLAYER_SHOW
    .DS CONS_EXPLORE_STEPS, CONS_PLAYER_HIDE
