;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
; Constants for shark.a
; Needs colors.h and constants.h included first
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
; ---- LABEL POSITIONS
; Lines from the top of the solid beach. HIGHER NUMBER = LOWER ON SCREEN.
; The build stops with a message if a value is out of range.
CONS_TITLE_Y                EQU 2    ; SHARK,         2 to CONS_PROMPT_Y - 11
CONS_PROMPT_Y               EQU 13   ; PRESS TO PLAY, CONS_TITLE_Y + 11 to CONS_SOLID_BEACH - 6
; Height of the solid beach the labels sit on, even, 20 to 60. Raise it
; for more room. The scene moves up to match and the sky loses lines.
CONS_SOLID_BEACH            EQU 22
; ---- SPEED, frames per step, higher is slower
CONS_RIPPLE_SPEED           EQU 6
CONS_SHADE_SPEED            EQU 9
CONS_BOAT_SPEED             EQU 2    ; frames per pixel while the joystick is held
CONS_SUN_SPEED              EQU 4    ; frames per row while the joystick is held
; ---- STARTING POSITIONS
CONS_BOAT_START_X           EQU 78   ; 0 to 159
CONS_BOAT_START_FACING      EQU CONS_BOAT_FACE_RIGHT
CONS_SUN_START_SHIFT        EQU 26   ; CONS_SUN_SHIFT_UP to CONS_SUN_SHIFT_DOWN, 26 is half set
; ---- COLORS
CONS_LABEL_COLOR            EQU CONS_COLOR_WHITE
CONS_CAPTION_BG             EQU CONS_COLOR_BLACK
; ---- TIME
CONS_FRAMES_PER_SECOND      EQU 60
; ---- GEAR, what the player owns. One byte in RAM, Gear, with one bit for
; each piece. All gameplay kernals can read and change it.
CONS_GEAR_NONE              EQU %00000000
CONS_GEAR_TRACKER           EQU %00000001  ; the red line, its pulse and the beep on the map
CONS_GEAR_SUBMERSIBLE       EQU %00000010  ; for the encounter, does nothing yet
; Shops in kernal_explore_data.h says which shop sells what.
; EDIT THIS: the gear a new game starts with. Join more pieces with |
CONS_GEAR_START             EQU CONS_GEAR_NONE

; What the shops ask for each piece of gear, in shells, 0 to 99. 0 is free.
CONS_SHOP_PRICE_TRACKER     EQU 1
CONS_SHOP_PRICE_SUBMERSIBLE EQU 2
CONS_SHOP_PRICE_NONE        EQU 0    ; for the shop with nothing to sell
; ---- MEMORY
CONS_RAM_START              EQU $80
CONS_PAGE_SIZE              EQU 256
CONS_POINTER_SIZE           EQU 2
CONS_POINTER_HIGH           EQU 1    ; the high byte comes second
; ---- BANKS, a 16K F6 cartridge: 4 banks of 4K, one visible at a time
; ORG is where a bank goes in the ROM file, START the address it runs at.
; The console sees all starts as the same 4K. They differ so that Stella
; shows which bank an address belongs to.
CONS_BANK_TITLE_ORG         EQU $C000
CONS_BANK_TITLE_START       EQU $D000
CONS_BANK_EXPLORE_ORG       EQU $D000
CONS_BANK_EXPLORE_START     EQU $F000
CONS_BANK_ENCOUNTER_ORG     EQU $E000
CONS_BANK_ENCOUNTER_START   EQU $B000
CONS_BANK_ANNOUNCE_ORG      EQU $F000
CONS_BANK_ANNOUNCE_START    EQU $9000
CONS_HOTSPOT_TITLE          EQU $FFF6  ; touching this address selects bank 0
CONS_HOTSPOT_EXPLORE        EQU $FFF7  ; bank 1
CONS_HOTSPOT_ENCOUNTER      EQU $FFF8  ; bank 2
CONS_HOTSPOT_ANNOUNCE       EQU $FFF9  ; bank 3
CONS_SWITCH_OFFSET          EQU $0FD0  ; where BANK_SWITCH sits in all banks
CONS_SWITCH_TO_EXPLORE      EQU 0      ; entry points of BANK_SWITCH, a new game
CONS_SWITCH_TO_EXPLORE_RETURN EQU 6    ; back to the map
CONS_SWITCH_TO_ENCOUNTER    EQU 12
CONS_SWITCH_TO_TITLE        EQU 18
CONS_SWITCH_TO_ANNOUNCE     EQU 24
CONS_VECTORS_OFFSET         EQU $0FFC
; ---- BEAM
CONS_VBLANK_ON              EQU %00000010
CONS_VBLANK_OFF             EQU %00000000
CONS_TITLE_PRESCREEN_LINES  EQU CONS_PRESCREEN_LINES-1  ; the sky loop opens with a WSYNC
; ---- TITLE SCREEN LAYOUT (192 lines, one row = 2 lines)
; sky      counted UP from the horizon, gets the lines the rest leaves
; water    rows 0-27 counted DOWN from the horizon  56 lines
; beach    rows 28-40, still water behind it        26 lines
; caption  solid beach with the title and prompt    CONS_SOLID_BEACH
CONS_LINES_PER_ROW          EQU 2
CONS_WATER_ROWS             EQU 28
CONS_WATER_LINES            EQU CONS_WATER_ROWS*CONS_LINES_PER_ROW
CONS_BEACH_LINES            EQU 26
CONS_BEACH_TOP_LINE         EQU CONS_BEACH_LINES-1
CONS_BEACH_FIRST_ROW        EQU CONS_WATER_ROWS
CONS_WATER_COLOR_ROWS       EQU CONS_WATER_ROWS+(CONS_BEACH_LINES/CONS_LINES_PER_ROW)
CONS_SKY_LINES              EQU CONS_ONSCREEN_LINES-CONS_WATER_LINES-CONS_BEACH_LINES-CONS_SOLID_BEACH
CONS_SKY_ROWS               EQU CONS_SKY_LINES/CONS_LINES_PER_ROW
CONS_SKY_TOP_ROW            EQU CONS_SKY_ROWS-1
CONS_SCENE_CTRLPF           EQU %00000001  ; mirrored playfield
; ---- SUN
CONS_SUN_LEFT_PLAYER        EQU 0
CONS_SUN_RIGHT_PLAYER       EQU 1
; SetHorizPos lands 9 pixels left of the number it is given
CONS_SUN_LEFT_X             EQU 64   ; lands on 55
CONS_SUN_RIGHT_X            EQU 96   ; lands on 87
CONS_SUN_NUSIZ              EQU %00000101  ; double width
CONS_SUN_RIGHT_REFP         EQU %00001000  ; flipped
CONS_SUN_WIDE_ROWS          EQU 10   ; rows by the horizon where the playfield alone draws the sun
CONS_SKY_LOOP_END           EQU CONS_SUN_WIDE_ROWS-1
CONS_SUN_ROWS               EQU 32   ; height of the whole sun
CONS_SUN_SKY_BELOW          EQU 10   ; clear rows under the sun in its tables
CONS_SUN_SKY_ABOVE          EQU 45   ; clear rows over it in SunCore and SunEdge
CONS_SUN_WIDE_ABOVE         EQU 10   ; clear rows over it in SunWide
CONS_SUN_WIDTH_ABOVE        EQU 27   ; clear rows over it in SunWidth
CONS_NO_SUN                 EQU 0
; ---- SUN HEIGHT. SunShift 0 has its lowest row on sky row 10
CONS_SUN_SHIFT_DOWN         EQU CONS_SUN_SKY_BELOW+CONS_SUN_ROWS  ; all of it under the horizon
CONS_SUN_ROOM               EQU CONS_SUN_SHIFT_DOWN-CONS_SKY_ROWS ; above 0 when a tall beach leaves too little sky
    if CONS_SUN_ROOM > 0
CONS_SUN_SHIFT_UP           EQU CONS_SUN_ROOM
    else
CONS_SUN_SHIFT_UP           EQU 0
    endif
CONS_SUN_TIMER_READY        EQU 1    ; next press moves the sun at once
CONS_SUN_BAND_FIRST         EQU 0
; ---- SUN REFLECTION
CONS_SUN_REFLECT_NUSIZ      EQU CONS_SUN_NUSIZ
CONS_SUN_REFLECT_REFP       EQU CONS_SUN_RIGHT_REFP
CONS_WATER_SWAP_ROW         EQU 8    ; players are sun edges again after this row
CONS_WATER_SWAP_LINE        EQU 15   ; entry of BoatRipple_Core that row uses
CONS_SUN_REFLECT_END        EQU 24   ; first water row with no sun in it
CONS_SUN_REFLECT_LAST_ROW   EQU CONS_SUN_REFLECT_END-1
; ---- BOAT
CONS_BOAT_LINES             EQU 14
CONS_BOAT_TOP_LINE          EQU CONS_BOAT_LINES-1
CONS_BOAT_SETUP             EQU 0    ; normal width, black
CONS_BOAT_CENTER_COPY       EQU 16   ; the middle one of the 3 copies in the data
CONS_BOAT_PAD               EQU CONS_BOAT_CENTER_COPY-CONS_BOAT_LINES
CONS_BOAT_PAD_FILL          EQU 0
CONS_BOAT_SKY_ROWS          EQU CONS_BOAT_LINES/CONS_LINES_PER_ROW
CONS_SUN_BAND_ROWS          EQU CONS_BOAT_SKY_ROWS
CONS_BOAT_TOP_ROW           EQU CONS_BOAT_SKY_ROWS-1
CONS_BOAT_SWAP_ROW_2        EQU 8    ; rows where the players change from sun to boat
CONS_BOAT_SWAP_ROW_3        EQU 7
; ---- BOAT MOVEMENT
CONS_SCREEN_WIDTH           EQU 160
CONS_BOAT_MIN_X             EQU 0
CONS_BOAT_MAX_X             EQU CONS_SCREEN_WIDTH-1
CONS_BOAT_PAST_LEFT         EQU 255  ; one left of 0
CONS_BOAT_WRAP_WIDTH        EQU CONS_SCREEN_WIDTH
CONS_BOAT_HALF_WIDTH        EQU 8
CONS_BOAT_FACE_LEFT         EQU %00000000  ; as drawn
CONS_BOAT_FACE_RIGHT        EQU %00001000  ; flipped, bit 3 of REFP0 and REFP1
CONS_BOAT_OTHER_PLAYER      EQU 1    ; turns 0 into 1 and 1 into 0
CONS_BOAT_TIMER_READY       EQU 1    ; next press moves the boat at once
; ---- PLACING THE BOAT, see kernal_title_aim_player
CONS_AIM_FIRST_PASSES       EQU 4    ; stops at pixel 3
CONS_AIM_PASSES_BEFORE      EQU CONS_AIM_FIRST_PASSES-1
CONS_AIM_DIVISOR            EQU 15   ; pixels per pass
CONS_AIM_OFFSET             EQU 11
CONS_AIM_WRAP_X             EQU 154
CONS_AIM_WRAP_TARGET        EQU 163  ; pixel 3 plus a screen width
CONS_AIM_FLIP               EQU %11111111
CONS_AIM_LATE_HMOVE         EQU %10000000
; ---- JOYSTICK, bits of SWCHA for the left player
CONS_JOY_LEFT               EQU %01000000
CONS_JOY_LEFT_RIGHT         EQU %11000000
CONS_JOY_UP                 EQU %00010000
CONS_JOY_UP_DOWN            EQU %00110000
; ---- BOAT REFLECTION
CONS_BOAT_REFLECT_SECOND    EQU 1    ; the 1st line is written out before the loop
CONS_BOAT_REFLECT_LINES     EQU CONS_BOAT_LINES
CONS_BOAT_REFLECT_CLEAR     EQU 0
CONS_BOAT_RIPPLE_LINES      EQU 16   ; water rows 0 to 7
CONS_BOAT_RIPPLE_LAST_LINE  EQU CONS_BOAT_RIPPLE_LINES-1
; ---- RIPPLES, the ripple tables have 32 steps
CONS_RIPPLE_SUN_MASK        EQU 31
CONS_RIPPLE_SHADE_MASK      EQU CONS_RIPPLE_SUN_MASK
CONS_RIPPLE_COLOR_MASK      EQU CONS_RIPPLE_SUN_MASK
CONS_RIPPLE_BOAT_MASK       EQU CONS_RIPPLE_SUN_MASK
CONS_BRIGHTNESS_MASK        EQU %00001111  ; a color is hue then brightness
CONS_HUE_MASK               EQU %11110000
CONS_WATER_FRAME_MASK       EQU %00000001  ; odd rows on one frame, even on the next
; ---- GRASS
CONS_GRASS_SETUP            EQU 0    ; no graphics yet, normal width, black, unmirrored playfield
; ---- SHARK LABEL
CONS_CAPTION_LINES          EQU 8    ; height of the letters
CONS_TITLE_TOP_LINE         EQU CONS_CAPTION_LINES-1
CONS_TITLE_NUSIZ            EQU %00000001  ; two copies, 16 pixels apart
CONS_TITLE_HMP1             EQU %00010000  ; 1 pixel left
CONS_TITLE_CLEAR            EQU 0
CONS_TITLE_MIN_Y            EQU 2    ; lines used to set the players up
CONS_TITLE_EXTRA_LINES      EQU CONS_TITLE_Y-CONS_TITLE_MIN_Y
; ---- PRESS TO PLAY LABEL
CONS_PROMPT_LINES           EQU 5    ; height of the letters
CONS_PROMPT_TOP_ROW         EQU CONS_PROMPT_LINES-1
CONS_PROMPT_ROW_STEP        EQU 1
CONS_PROMPT_NUSIZ           EQU %00000011  ; three copies, 16 pixels apart
CONS_PROMPT_HMP0            EQU %00010000  ; 1 pixel left
CONS_PROMPT_HMP1            EQU %00100000  ; 2 pixels left
CONS_PROMPT_CLEAR           EQU 0
CONS_PROMPT_SETUP_LINES     EQU 3    ; lines used to set the players up
CONS_PROMPT_MIN_GAP         EQU CONS_CAPTION_LINES+CONS_PROMPT_SETUP_LINES
CONS_PROMPT_EXTRA_LINES     EQU CONS_PROMPT_Y-CONS_TITLE_Y-CONS_PROMPT_MIN_GAP
CONS_BOTTOM_LINES           EQU CONS_SOLID_BEACH-CONS_PROMPT_Y-CONS_PROMPT_LINES
; ---- OVERSCAN
CONS_OVERSCAN_CLEAR         EQU 0
; ---- SetHorizPos
CONS_HPOS_DIVISOR           EQU 15   ; pixels per pass of the loop
CONS_HPOS_FINE_FLIP         EQU 7
; ---- DELAYS in cycles. These place sprites, so changing one moves or
; breaks the drawing.
CONS_BOAT_HMOVE_DELAY       EQU 54
CONS_SUN_POS_DELAY          EQU 36
CONS_SUN_POS_GAP            EQU 8
CONS_GRASS_LEFT_DELAY       EQU 26
CONS_GRASS_RIGHT_DELAY      EQU 32
CONS_TITLE_POS_DELAY        EQU 31
CONS_TITLE_ENTRY_DELAY      EQU 3
CONS_TITLE_COPY_DELAY       EQU 37
CONS_PROMPT_POS_DELAY       EQU 15
CONS_PROMPT_DELAY           EQU 24
CONS_HPOS_DELAY             EQU 24
; ---- RANGE CHECKS, no code
    if (CONS_SUN_START_SHIFT < CONS_SUN_SHIFT_UP) || (CONS_SUN_START_SHIFT > CONS_SUN_SHIFT_DOWN)
        echo "SHARK ERROR: CONS_SUN_START_SHIFT must be CONS_SUN_SHIFT_UP to 42"
        err
    endif
    if CONS_BOAT_START_X > CONS_BOAT_MAX_X
        echo "SHARK ERROR: CONS_BOAT_START_X must be 0 to 159"
        err
    endif
; ---- LIMITS for the label positions
CONS_SOLID_BEACH_MIN        EQU 20
CONS_SOLID_BEACH_MAX        EQU 60
CONS_BOTTOM_LINES_MIN       EQU 1
    if (CONS_SOLID_BEACH < CONS_SOLID_BEACH_MIN) || (CONS_SOLID_BEACH > CONS_SOLID_BEACH_MAX) || (CONS_SOLID_BEACH % CONS_LINES_PER_ROW)
        echo "SHARK ERROR: CONS_SOLID_BEACH must be even, 20 to 60"
        err
    endif
    if CONS_TITLE_Y < CONS_TITLE_MIN_Y
        echo "SHARK ERROR: CONS_TITLE_Y must be 2 or more"
        err
    endif
    if CONS_PROMPT_Y < CONS_TITLE_Y + CONS_PROMPT_MIN_GAP
        echo "SHARK ERROR: CONS_PROMPT_Y must be at least CONS_TITLE_Y + 11"
        err
    endif
    if CONS_PROMPT_Y > CONS_SOLID_BEACH - CONS_PROMPT_LINES - CONS_BOTTOM_LINES_MIN
        echo "SHARK ERROR: CONS_PROMPT_Y must be at most CONS_SOLID_BEACH - 6"
        err
    endif
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
; kernal_explore
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
; ---- EDIT THESE
CONS_EXPLORE_BG             EQU $80  ; dark blue
; The water: each band of 8 lines has one of these 4 shades. Use a shade
; twice to see more of it, or the same 4 times for still water
CONS_EXPLORE_WATER_0        EQU CONS_EXPLORE_BG
CONS_EXPLORE_WATER_1        EQU $82
CONS_EXPLORE_WATER_2        EQU $90
CONS_EXPLORE_WATER_3        EQU $92
CONS_EXPLORE_WATER_SPEED    EQU 6    ; frames until the next band changes, 1 to 255, higher is calmer
CONS_EXPLORE_PF             EQU CONS_COLOR_GREEN
CONS_EXPLORE_PLAYER         EQU CONS_COLOR_WHITE
CONS_EXPLORE_LINE_GAP       EQU 10   ; lines between the water and the red line, 0 to 15, higher moves the line down
CONS_EXPLORE_GAP            EQU CONS_COLOR_BLACK  ; color of that gap
CONS_EXPLORE_LINE           EQU CONS_COLOR_RED    ; the line under the map
CONS_EXPLORE_LINE_LINES     EQU 3    ; and how many lines tall it is
CONS_EXPLORE_BELOW          EQU CONS_COLOR_BLACK  ; the space under that line. Its 1st line stays black at the left edge
CONS_EXPLORE_PULSE          EQU CONS_EXPLORE_LINE ; color of the pulse that crosses the red line
CONS_EXPLORE_LABEL          EQU CONS_COLOR_WHITE ; SHELLS and its digits
CONS_EXPLORE_SHELLS_TENS    EQU 0    ; the 2 digits at the start, 0 to 9 each. The game can change
CONS_EXPLORE_SHELLS_ONES    EQU 0    ; ShellsTens and ShellsOnes at any time
; Tracker ranges: the pulse gets this speed when the target is this near
; or nearer, in pixels. 4 is one block of the map, sideways or up and
; down. Keep them in order, farthest first. Speed 0 is for farther away.
CONS_EXPLORE_RANGE_1        EQU 120
CONS_EXPLORE_RANGE_2        EQU 80
CONS_EXPLORE_RANGE_3        EQU 50
CONS_EXPLORE_RANGE_4        EQU 28
CONS_EXPLORE_RANGE_5        EQU 12
; The way to kernal_encounter: it comes after a random time on the map, from
; WAIT_MIN to WAIT_MAX seconds, 1 to 255 each, as soon as the player moves.
; While the tracker is at the critical speed or faster the clock stands
; still and the encounter can't come.
CONS_EXPLORE_WAIT_MIN       EQU 30
CONS_EXPLORE_WAIT_MAX       EQU 120
CONS_EXPLORE_CRITICAL_SPEED EQU 5    ; 1 to 5, 5 = only within CONS_EXPLORE_RANGE_5. 6 = never stands still
; The hunter, the second sprite: it comes from behind after the player has
; been in the closest range for this many seconds without a break, 1 to 255.
; The encounter starts when it touches the player.
CONS_EXPLORE_HUNTER_WAIT    EQU 5
CONS_EXPLORE_HUNTER_SPEED   EQU 2    ; steps per frame, 1 to 4. The player does 1, so 1 can't catch a player on the run
CONS_EXPLORE_HUNTER         EQU $08  ; its color, grey. $00 is black, $0E white
CONS_EXPLORE_SHOP           EQU $1A  ; color of the open shop, yellow. The list of shops is in kernal_explore_data.h
; Seconds the map stands still before the encounter, however it starts.
; 0 to 255, 0 = no freeze
CONS_EXPLORE_FREEZE_SECONDS EQU 2
; The boat bobs 1 pixel of the sprite: this many frames up, then as many
; down, 1 to 255. 30 is once every second.
CONS_EXPLORE_BOB_FRAMES     EQU 30
; The speed table: frames it takes to cross the screen, 2 to 120
CONS_EXPLORE_PULSE_FRAMES_0 EQU 60   ; 1 second
CONS_EXPLORE_PULSE_FRAMES_1 EQU 30   ; 1/2 second
CONS_EXPLORE_PULSE_FRAMES_2 EQU 20   ; 1/3 second
CONS_EXPLORE_PULSE_FRAMES_3 EQU 15   ; 1/4 second
CONS_EXPLORE_PULSE_FRAMES_4 EQU 10   ; 1/6 second
CONS_EXPLORE_PULSE_FRAMES_5 EQU 2    ; the fastest, it only flashes
; And frames from one beep to the next at each speed, 60 = 1 second, up to 255
CONS_EXPLORE_PULSE_EVERY_0  EQU 240
CONS_EXPLORE_PULSE_EVERY_1  EQU 150
CONS_EXPLORE_PULSE_EVERY_2  EQU 100
CONS_EXPLORE_PULSE_EVERY_3  EQU 60
CONS_EXPLORE_PULSE_EVERY_4  EQU 36
CONS_EXPLORE_PULSE_EVERY_5  EQU 18
CONS_EXPLORE_PULSE_TALLEST  EQU 21   ; lines it reaches above and below the red line in the middle,
                                     ; or less when the gap or the space below has no room for that
CONS_EXPLORE_SPEED          EQU 1    ; frames per step while the joystick is held, higher is slower
CONS_EXPLORE_START_X        EQU 76   ; pixels from the left of the screen, 0 to 152
CONS_EXPLORE_START_Y        EQU 42   ; steps of 2 lines from the top, 0 to 77. Keep it clear of walls
CONS_EXPLORE_START_DIRECTION EQU CONS_DIRECTION_RIGHT
CONS_EXPLORE_START_PAN      EQU 0    ; where the view starts, 0 = left end of the map, 10 = right end
CONS_EXPLORE_PAN_LEFT       EQU 48   ; the view pans when the player walks left at this pixel or before
CONS_EXPLORE_PAN_RIGHT      EQU 104  ; and right at this pixel or after. Multiples of 8 work best
CONS_EXPLORE_BEEP_TONE      EQU 4    ; the beep in the middle: kind of sound, 0 to 15, 4 = pure, 12 = pure and much lower
CONS_EXPLORE_BEEP_PITCH     EQU 25   ; 0 to 31, higher is lower in pitch
CONS_EXPLORE_BEEP_VOLUME    EQU 8    ; 0 to 15, 0 = no beep
CONS_EXPLORE_BEEP_FRAMES    EQU 6    ; how long it lasts, 1 to 255
; ---- DIRECTIONS, the order of the tables in kernal_explore_data.h
CONS_DIRECTION_UP           EQU 0
CONS_DIRECTION_DOWN         EQU 1
CONS_DIRECTION_LEFT         EQU 2
CONS_DIRECTION_RIGHT        EQU 3
CONS_EXPLORE_LAST_DIRECTION EQU CONS_DIRECTION_RIGHT
CONS_EXPLORE_FIRST_LOOK     EQU CONS_DIRECTION_LEFT ; from here on they turn the boat
    if CONS_EXPLORE_START_DIRECTION >= CONS_EXPLORE_FIRST_LOOK
CONS_EXPLORE_START_LOOK     EQU CONS_EXPLORE_START_DIRECTION
    else
CONS_EXPLORE_START_LOOK     EQU CONS_DIRECTION_RIGHT
    endif
; ---- SCREEN, 21 map rows of 8 lines, the gap, the red line, then free lines
CONS_MAP_ROWS               EQU 21
CONS_MAP_ROW_STEPS          EQU 4
CONS_EXPLORE_STEP_LINES     EQU 2
CONS_EXPLORE_STEPS          EQU CONS_MAP_ROWS*CONS_MAP_ROW_STEPS
CONS_EXPLORE_MAP_LINES      EQU CONS_EXPLORE_STEPS*CONS_EXPLORE_STEP_LINES
CONS_EXPLORE_BELOW_LINES    EQU CONS_ONSCREEN_LINES-CONS_EXPLORE_MAP_LINES-CONS_EXPLORE_LINE_GAP-CONS_EXPLORE_LINE_LINES
CONS_EXPLORE_NO_LINES       EQU 0
CONS_EXPLORE_LINE_FULL      EQU %11111111
CONS_EXPLORE_ON_LINE        EQU 0    ; lines from the red line
CONS_EXPLORE_UNDER_LINE     EQU 1
; ---- LABEL, on the last lines of the screen
CONS_EXPLORE_LABEL_ROWS     EQU 5
CONS_EXPLORE_LABEL_TOP      EQU 0
CONS_EXPLORE_LABEL_LINE     EQU CONS_EXPLORE_BELOW_LINES-CONS_EXPLORE_LABEL_ROWS+1 ; from the red line to its top row
CONS_EXPLORE_LABEL_ROOM     EQU CONS_EXPLORE_LABEL_ROWS+1 ; and 1 line to get ready
; Player 1 has to be at pixel 23, 8 to the right of player 0
    if CONS_EXPLORE_LINE_GAP > CONS_EXPLORE_NO_LINES
CONS_EXPLORE_LABEL_SHIFT_P1 EQU $E0  ; it lands on 21, so 2 to the right
    else
CONS_EXPLORE_LABEL_SHIFT_P1 EQU $B0  ; it lands on 18, so 5 to the right
    endif
CONS_EXPLORE_LABEL_COPIES   EQU %00000001 ; 2 copies, 16 pixels apart
CONS_EXPLORE_PLAYER_COPIES  EQU %00000000 ; 1 copy
CONS_EXPLORE_LABEL_DELAY    EQU 3
CONS_EXPLORE_LINE_DELAY     EQU 2
CONS_EXPLORE_LINE_HIDDEN    EQU CONS_EXPLORE_BELOW ; without the tracker
CONS_EXPLORE_DIGIT_LEFT     EQU %11110000
CONS_EXPLORE_DIGIT_RIGHT    EQU %00001111
; ---- PULSE
CONS_EXPLORE_PULSE_SHOW     EQU %00000010 ; for ENABL
CONS_EXPLORE_PULSE_HIDE     EQU %00000000
CONS_EXPLORE_PULSE_NONE     EQU 0
CONS_EXPLORE_PULSE_START    EQU 0
CONS_EXPLORE_PULSE_RIGHT    EQU 159  ; pixel it starts at
CONS_EXPLORE_PULSE_PATH     EQU 60   ; places on its way across
CONS_EXPLORE_PULSE_LAST     EQU CONS_EXPLORE_PULSE_PATH-1
CONS_EXPLORE_PULSE_MIDDLE   EQU CONS_EXPLORE_PULSE_LAST/2 ; the tallest one, on pixel 80
CONS_EXPLORE_PULSE_HEAD_START EQU 60 ; frames taken off the wait for the 1st pulse
CONS_EXPLORE_PULSE_ONE      EQU 256  ; parts in 1 place on the path
CONS_EXPLORE_PULSE_FASTEST  EQU 2    ; frames
CONS_EXPLORE_PULSE_SLOWEST  EQU 120
CONS_EXPLORE_PULSE_LAST_SPEED EQU 5
CONS_EXPLORE_PULSE_FIRST_SPEED EQU 0 ; until there is a target
CONS_EXPLORE_BEEP_OFF       EQU 0
; ---- WATER
CONS_EXPLORE_WATER_LAST_BAND EQU CONS_MAP_ROWS-1
CONS_EXPLORE_WATER_BAND_BITS EQU %00011111
CONS_EXPLORE_WATER_SHADE_BITS EQU %00000011
CONS_EXPLORE_RANDOM_ONE_TURN EQU 1
; ---- THE WAY TO kernal_encounter
CONS_EXPLORE_SECOND         EQU CONS_FRAMES_PER_SECOND
CONS_EXPLORE_WAIT_CHOICES   EQU CONS_EXPLORE_WAIT_MAX-CONS_EXPLORE_WAIT_MIN+1
CONS_EXPLORE_WAIT_NONE      EQU 0
CONS_EXPLORE_NO_FREEZE      EQU 0
CONS_EXPLORE_FREEZE_SECOND  EQU CONS_FRAMES_PER_SECOND
CONS_EXPLORE_FREEZE_LIMIT   EQU 255
; ---- SHOPS
CONS_SHOP_BYTES             EQU 6    ; for each one in Shops
CONS_SHOP_COLUMN            EQU 0
CONS_SHOP_ROW               EQU 1
CONS_SHOP_GEAR              EQU 2
CONS_SHOP_ANNOUNCE          EQU 3
CONS_SHOP_PRICE_TENS        EQU 4    ; the price as 2 digits, like ShellsTens and ShellsOnes
CONS_SHOP_PRICE_ONES        EQU 5
CONS_SHOP_PRICE_MOST        EQU 99
CONS_SHOP_PRICE_DIGIT       EQU 10   ; what 1 in the tens is worth
CONS_SHOP_FIRST             EQU 0
CONS_SHOP_LAST_COLUMN       EQU 58   ; it is 2 blocks wide and 2 tall
CONS_SHOP_LAST_ROW          EQU CONS_MAP_ROWS-2
CONS_EXPLORE_SHOP_LOOK      EQU 4    ; comes after the 4 directions of the hunter
CONS_EXPLORE_FIRE_FRAMES    EQU %00000011  ; bits of FireHistory, this frame and the one before
CONS_EXPLORE_FIRE_PRESSED   EQU %00000010  ; pressed now, not pressed before
CONS_EXPLORE_SHOP_REACH     EQU 8    ; pixels and steps from the shop to the player, 8 = right next to it
; ---- BOBBING
CONS_EXPLORE_BOB_DOWN       EQU 0
CONS_EXPLORE_BOB_FLIP       EQU 1    ; turns 0 into 1 and 1 into 0
CONS_EXPLORE_BOB_LIMIT      EQU 255
CONS_EXPLORE_NOT_MOVED      EQU 0
CONS_EXPLORE_MOVED          EQU 1
CONS_EXPLORE_SET_UP_LINES   EQU 200  ; of the black frame, the timer can't do much more
CONS_EXPLORE_SET_UP_REST    EQU CONS_PRESCREEN_LINES+CONS_ONSCREEN_LINES+CONS_OFFSCREEN_LINES-CONS_EXPLORE_SET_UP_LINES
CONS_EXPLORE_WAIT_BITS      EQU 8    ; in a random byte
CONS_EXPLORE_WAIT_LIMIT     EQU 255
CONS_EXPLORE_CRITICAL_NEVER EQU 6
; ---- DRAWING THE MAP
CONS_EXPLORE_ROW_BYTES      EQU 6    ; playfield bytes on a line, left to right
CONS_EXPLORE_ROW_LEFT_PF0   EQU 0
CONS_EXPLORE_ROW_LEFT_PF1   EQU 1
CONS_EXPLORE_ROW_LEFT_PF2   EQU 2
CONS_EXPLORE_ROW_RIGHT_PF0  EQU 3
CONS_EXPLORE_ROW_RIGHT_PF1  EQU 4
CONS_EXPLORE_ROW_RIGHT_PF2  EQU 5
CONS_EXPLORE_TOGETHER       EQU 1    ; for VDELP0: both sprites change at once
CONS_EXPLORE_APART          EQU 0
CONS_EXPLORE_WATER_DELAY    EQU 3
CONS_EXPLORE_SHOW_DELAY_1   EQU 7
CONS_EXPLORE_SHOW_DELAY_2   EQU 5
CONS_EXPLORE_SHOW_DELAY_3   EQU 5
; ---- HUNTER
CONS_EXPLORE_HUNTER_RANGE   EQU CONS_EXPLORE_PULSE_LAST_SPEED ; the closest range
CONS_EXPLORE_HUNTER_SECOND  EQU CONS_FRAMES_PER_SECOND
CONS_EXPLORE_HUNTER_SPRITE  EQU 1
CONS_EXPLORE_HUNTER_AWAY    EQU CONS_EXPLORE_STEPS ; just below the map
CONS_EXPLORE_HUNTER_FASTEST EQU 4
CONS_EXPLORE_HUNTER_LIMIT   EQU 255
CONS_EXPLORE_HUNTER_TOP     EQU 0
CONS_EXPLORE_HUNTER_LEFT    EQU 0
CONS_EXPLORE_HUNTER_RIGHT   EQU CONS_EXPLORE_WIDTH_LIMIT-1
; ---- TRACKER
CONS_EXPLORE_FARTHEST       EQU 255
CONS_EXPLORE_FLIP_SIGN      EQU %11111111
CONS_EXPLORE_FLIP_SIGN_ADD  EQU 1
CONS_EXPLORE_TARGET_NONE    EQU 255
CONS_EXPLORE_TARGET_COLUMNS EQU 59   ; it is 2 blocks wide, on a map of 60
CONS_EXPLORE_TARGET_ROWS    EQU CONS_MAP_ROWS-1
CONS_EXPLORE_TARGET_COLUMN_BITS EQU %00111111
CONS_EXPLORE_TARGET_ROW_BITS EQU %00011111
CONS_EXPLORE_TARGET_LAST_BLOCK EQU 3
CONS_EXPLORE_RANDOM_NOT_0   EQU %00000001 ; it would stay 0 forever
CONS_EXPLORE_RANDOM_TAPS    EQU $B4  ; goes through all 65535 numbers
CONS_EXPLORE_RANDOM_TURNS   EQU 8
CONS_EXPLORE_PULSE_LIMIT    EQU 255
CONS_EXPLORE_PLAYER_SPRITE  EQU 0
CONS_EXPLORE_PULSE_SPRITE   EQU 4    ; the ball
CONS_EXPLORE_BALL_SHIFT     EQU 1    ; it lands this much to the left
    if CONS_EXPLORE_LINE_GAP < CONS_EXPLORE_BELOW_LINES
CONS_EXPLORE_PULSE_ROOM     EQU CONS_EXPLORE_LINE_GAP
    else
CONS_EXPLORE_PULSE_ROOM     EQU CONS_EXPLORE_BELOW_LINES
    endif
    if CONS_EXPLORE_PULSE_TALLEST < CONS_EXPLORE_PULSE_ROOM
CONS_EXPLORE_PULSE_SIZE     EQU CONS_EXPLORE_PULSE_TALLEST
    else
CONS_EXPLORE_PULSE_SIZE     EQU CONS_EXPLORE_PULSE_ROOM
    endif
CONS_EXPLORE_FIRST_STEP     EQU 0
CONS_EXPLORE_VBLANK_ON      EQU CONS_VBLANK_ON
CONS_EXPLORE_VBLANK_OFF     EQU CONS_VBLANK_OFF
CONS_EXPLORE_PRESCREEN_LINES EQU CONS_PRESCREEN_LINES-1  ; the drawing opens with a WSYNC
CONS_EXPLORE_OFFSCREEN_LINES EQU CONS_OFFSCREEN_LINES
CONS_EXPLORE_CLEAR          EQU 0
CONS_EXPLORE_SCREEN_CLEAR   EQU 0
; ---- MAP
; The ROM holds a column of 21 bytes for each place a playfield byte can
; start, 2 blocks apart. The reversed ones are for PF0 and PF2.
CONS_MAP_REVERSED           EQU 30   ; columns stored backwards
CONS_MAP_FORWARD            EQU 21   ; and forwards, for PF1
CONS_MAP_TABLES             EQU CONS_MAP_REVERSED+CONS_MAP_FORWARD
CONS_MAP_TABLES_PER_PAGE    EQU 12   ; so that none crosses a page
CONS_MAP_TABLE_SPACING      EQU 2    ; blocks
CONS_MAP_REVERSED_START     EQU 6    ; 1st block of the 1st table, plus 10
CONS_MAP_FORWARD_START      EQU 14   ; same for the 1st forward one
CONS_MAP_GROUP              EQU 10   ; blocks in a group of a map row
CONS_MAP_GROUP_VALUES       EQU 1024
CONS_MAP_GROUP_SHIFT        EQU 12   ; 2 groups less the 8 blocks of a byte
CONS_MAP_LEFT_PF0           EQU 0    ; table for each playfield byte at pan 0
CONS_MAP_LEFT_PF1           EQU CONS_MAP_REVERSED
CONS_MAP_LEFT_PF2           EQU 8
CONS_MAP_RIGHT_PF0          EQU 10
CONS_MAP_RIGHT_PF1          EQU CONS_MAP_REVERSED+10
CONS_MAP_RIGHT_PF2          EQU 18
CONS_MAP_EVEN_COLUMN        EQU %00010000 ; bits in a reversed table
CONS_MAP_ODD_COLUMN         EQU %00100000
CONS_MAP_ALL                EQU %11111111
CONS_MAP_NO_BITS            EQU %00000000
CONS_BIT_0                  EQU %00000001
CONS_BIT_1                  EQU %00000010
CONS_BIT_2                  EQU %00000100
CONS_BIT_3                  EQU %00001000
CONS_BIT_4                  EQU %00010000
CONS_BIT_5                  EQU %00100000
CONS_BIT_6                  EQU %01000000
CONS_BIT_7                  EQU %10000000
; ---- PLAYER
CONS_PLAYER_ROWS            EQU 7    ; rows in each sprite, one step each
CONS_PLAYER_LAST_ROW        EQU CONS_PLAYER_ROWS-1
CONS_PLAYER_MIDDLE_ROW      EQU 3
CONS_PLAYER_WIDTH           EQU 8
CONS_PLAYER_LAST_PIXEL      EQU CONS_PLAYER_WIDTH-1
CONS_PLAYER_MIDDLE_PIXEL    EQU 4
CONS_PLAYER_SHOW            EQU %11111111
CONS_PLAYER_HIDE            EQU %00000000
CONS_EXPLORE_WIDTH_LIMIT    EQU CONS_SCREEN_WIDTH-CONS_PLAYER_WIDTH+1
CONS_EXPLORE_HEIGHT_LIMIT   EQU CONS_EXPLORE_STEPS-CONS_PLAYER_ROWS+1
CONS_EXPLORE_CHECKS         EQU 3
CONS_EXPLORE_NO_CARRY       EQU 0
CONS_EXPLORE_TIMER_READY    EQU 1    ; next press moves the player at once
CONS_EXPLORE_PAN_LAST       EQU 10   ; right end of the map
CONS_EXPLORE_PAN_PIXELS     EQU 8
CONS_EXPLORE_PAN_SPEED      EQU CONS_EXPLORE_SPEED*CONS_EXPLORE_PAN_PIXELS
CONS_EXPLORE_PAN_SPEED_LIMIT EQU 255
; ---- JOYSTICK AND SWITCHES
CONS_EXPLORE_JOY_FLIP       EQU %11111111
CONS_EXPLORE_JOY_ALL        EQU %11110000
CONS_EXPLORE_RESET_SWITCH   EQU %00000001  ; bit of SWCHB
; ---- PLACING THE PLAYER
CONS_EXPLORE_HPOS_DIVISOR   EQU 15
CONS_EXPLORE_HPOS_FINE_FLIP EQU 7
; ---- RANGE CHECKS, no code
    if CONS_EXPLORE_START_X >= CONS_EXPLORE_WIDTH_LIMIT
        echo "SHARK ERROR: CONS_EXPLORE_START_X must be 0 to 152"
        err
    endif
    if CONS_EXPLORE_START_Y >= CONS_EXPLORE_HEIGHT_LIMIT
        echo "SHARK ERROR: CONS_EXPLORE_START_Y must be 0 to 77"
        err
    endif
    if CONS_EXPLORE_START_PAN > CONS_EXPLORE_PAN_LAST
        echo "SHARK ERROR: CONS_EXPLORE_START_PAN must be 0 to 10"
        err
    endif
    if CONS_EXPLORE_PAN_LEFT >= CONS_EXPLORE_PAN_RIGHT || CONS_EXPLORE_PAN_RIGHT >= CONS_EXPLORE_WIDTH_LIMIT
        echo "SHARK ERROR: CONS_EXPLORE_PAN_LEFT must be less than CONS_EXPLORE_PAN_RIGHT, and that at most 152"
        err
    endif
    if CONS_EXPLORE_PAN_SPEED > CONS_EXPLORE_PAN_SPEED_LIMIT
        echo "SHARK ERROR: CONS_EXPLORE_SPEED must be 1 to 31"
        err
    endif
    if CONS_EXPLORE_LINE_LINES <= CONS_EXPLORE_NO_LINES || CONS_EXPLORE_LINE_GAP+CONS_EXPLORE_LINE_LINES > CONS_ONSCREEN_LINES-CONS_EXPLORE_MAP_LINES-CONS_EXPLORE_LABEL_ROOM
        echo "SHARK ERROR: CONS_EXPLORE_LINE_GAP plus CONS_EXPLORE_LINE_LINES must be 18 or less"
        err
    endif
    if CONS_EXPLORE_RANGE_1 >= CONS_EXPLORE_FARTHEST || CONS_EXPLORE_RANGE_2 >= CONS_EXPLORE_RANGE_1 || CONS_EXPLORE_RANGE_3 >= CONS_EXPLORE_RANGE_2 || CONS_EXPLORE_RANGE_4 >= CONS_EXPLORE_RANGE_3 || CONS_EXPLORE_RANGE_5 >= CONS_EXPLORE_RANGE_4
        echo "SHARK ERROR: CONS_EXPLORE_RANGE_1 to _5 must each be smaller than the one before, and at most 254"
        err
    endif
    if CONS_EXPLORE_SHELLS_TENS > 9 || CONS_EXPLORE_SHELLS_ONES > 9
        echo "SHARK ERROR: CONS_EXPLORE_SHELLS_TENS and CONS_EXPLORE_SHELLS_ONES must be 0 to 9"
        err
    endif
    if CONS_EXPLORE_WAIT_MIN < 1 || CONS_EXPLORE_WAIT_MAX < CONS_EXPLORE_WAIT_MIN || CONS_EXPLORE_WAIT_MAX > CONS_EXPLORE_WAIT_LIMIT
        echo "SHARK ERROR: CONS_EXPLORE_WAIT_MIN and _MAX must be 1 to 255, and MIN not more than MAX"
        err
    endif
    if CONS_EXPLORE_FREEZE_SECONDS < 0 || CONS_EXPLORE_FREEZE_SECONDS > CONS_EXPLORE_FREEZE_LIMIT
        echo "SHARK ERROR: CONS_EXPLORE_FREEZE_SECONDS must be 0 to 255"
        err
    endif
    if CONS_EXPLORE_BOB_FRAMES < 1 || CONS_EXPLORE_BOB_FRAMES > CONS_EXPLORE_BOB_LIMIT
        echo "SHARK ERROR: CONS_EXPLORE_BOB_FRAMES must be 1 to 255"
        err
    endif
    if CONS_EXPLORE_HUNTER_WAIT < 1 || CONS_EXPLORE_HUNTER_WAIT > CONS_EXPLORE_HUNTER_LIMIT
        echo "SHARK ERROR: CONS_EXPLORE_HUNTER_WAIT must be 1 to 255"
        err
    endif
    if CONS_EXPLORE_HUNTER_SPEED < 1 || CONS_EXPLORE_HUNTER_SPEED > CONS_EXPLORE_HUNTER_FASTEST
        echo "SHARK ERROR: CONS_EXPLORE_HUNTER_SPEED must be 1 to 4"
        err
    endif
    if CONS_EXPLORE_CRITICAL_SPEED < 1 || CONS_EXPLORE_CRITICAL_SPEED > CONS_EXPLORE_CRITICAL_NEVER
        echo "SHARK ERROR: CONS_EXPLORE_CRITICAL_SPEED must be 1 to 6"
        err
    endif
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
; kernal_encounter
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
; ---- EDIT THESE
CONS_ENCOUNTER_BG           EQU $9C  ; light blue
CONS_ENCOUNTER_FLOOR        EQU $22  ; brown. The floor is in kernal_encounter_map.h
CONS_ENCOUNTER_SHARK        EQU $06  ; grey. The shark is in kernal_encounter_shark.h
CONS_ENCOUNTER_SHELL        EQU $0E  ; white. The shell is in kernal_encounter_shell.h
CONS_ENCOUNTER_DIVER        EQU $1C  ; yellow, and the shot too. The sprites are in kernal_encounter_diver.h
CONS_ENCOUNTER_SECONDS      EQU 60   ; the time limit, then the game goes back to the map. 1 to 255
CONS_DIVER_START_X          EQU 72   ; pixels, 1 to 144
CONS_DIVER_START_Y          EQU 34   ; steps of 2 lines, 0 to 86. Not deeper than CONS_SHELL_LAND_Y allows
CONS_DIVER_START_LOOK       EQU CONS_DIRECTION_RIGHT
CONS_DIVER_SPEED            EQU 1    ; frames per step while the joystick is held, 1 to 255, higher is slower
CONS_DIVER_KICK_FRAMES      EQU 8    ; frames for each of the 2 swimming pictures, 1 to 255, higher is calmer
CONS_SHOT_SPEED             EQU 3    ; pixels per frame, 1 to 4
CONS_SHOT_ROW               EQU 6    ; pair of rows of the diver sprite that shoots, 1 to 6, 0 is the top pair
CONS_FLOOR_ROWS             EQU 9    ; rows in kernal_encounter_map.h, 4 lines each, 1 to 35
; The sharks in the bands, when the time on the map ran out. The water above the floor holds as many as fit, 1 for each 16 lines
CONS_SHARK_SPEED_FAST       EQU 1    ; frames for each block of 4 pixels, 1 to 255, higher is slower
CONS_SHARK_SPEED_MEDIUM     EQU 2
CONS_SHARK_SPEED_SLOW       EQU 3
CONS_SHARK_WAIT_MIN         EQU 20   ; frames out of sight before the next dash, 1 to 128
CONS_SHARK_WAIT_RANDOM      EQU 127  ; up to this many more, by chance. 0, 1, 3, 7, 15, 31, 63 or 127
; The hunter, when it caught the player on the map. The same shark, 3 times as tall
CONS_HUNT_SPEED             EQU 1    ; blocks of 4 pixels for each frame, 1 to 4, higher is faster. 1 is twice CONS_SHARK_SPEED_MEDIUM
CONS_HUNT_WAIT_MIN          EQU CONS_SHARK_WAIT_MIN ; frames out of sight before the next dash, 1 to 128
CONS_HUNT_WAIT_RANDOM       EQU 63   ; up to this many more, by chance. 0, 1, 3, 7, 15, 31, 63 or 127
; The shell that a shark drops when it is shot
CONS_SHELL_LAND_Y           EQU 5    ; lines between the shell and the bottom of the screen when it has landed, 1 to 149 in steps of 2.
                                     ; The diver can swim down to there too
CONS_SHELL_SPEED            EQU 2    ; frames for each 2 lines it sinks, 1 to 255, higher is slower
; ---- SCREEN
CONS_ENCOUNTER_SECOND       EQU CONS_FRAMES_PER_SECOND
CONS_ENCOUNTER_STEP_LINES   EQU 2
CONS_ENCOUNTER_STEPS        EQU CONS_ONSCREEN_LINES/CONS_ENCOUNTER_STEP_LINES
CONS_ENCOUNTER_SET_UP_LINES EQU 200
CONS_ENCOUNTER_SET_UP_REST  EQU CONS_PRESCREEN_LINES+CONS_ONSCREEN_LINES+CONS_OFFSCREEN_LINES-CONS_ENCOUNTER_SET_UP_LINES
CONS_ENCOUNTER_CLEAR        EQU 0
CONS_ENCOUNTER_VDELP_ON     EQU %00000001
CONS_ENCOUNTER_FLIP         EQU %11111111
CONS_ENCOUNTER_LINE_2_DELAY EQU 8    ; cycles, so both lines of a step write the floor at the same time
CONS_ENCOUNTER_NUSIZ        EQU %00100101  ; one diver, twice as wide, and a shot 4 pixels wide
CONS_ENCOUNTER_DIVER_SPRITE EQU 0    ; player 0
CONS_ENCOUNTER_SHELL_SPRITE EQU 1    ; player 1
CONS_ENCOUNTER_SHOT_SPRITE  EQU 2    ; missile 0
CONS_ENCOUNTER_HPOS_DIVISOR EQU 15
CONS_ENCOUNTER_HPOS_FINE_FLIP EQU 7
CONS_ENCOUNTER_PRESCREEN_LINES EQU CONS_PRESCREEN_LINES
CONS_ENCOUNTER_OFFSCREEN_LINES EQU CONS_OFFSCREEN_LINES
CONS_ENCOUNTER_VBLANK_ON    EQU CONS_VBLANK_ON
CONS_ENCOUNTER_VBLANK_OFF   EQU CONS_VBLANK_OFF
CONS_ENCOUNTER_RESET_SWITCH EQU %00000001  ; bit of SWCHB
CONS_ENCOUNTER_SECONDS_LIMIT EQU 255
CONS_ENCOUNTER_TIME_UP      EQU 0    ; seconds left
CONS_ENCOUNTER_JOY_FLIP     EQU %11111111
CONS_ENCOUNTER_JOY_ALL      EQU %11110000
CONS_ENCOUNTER_FIRE_FRAMES  EQU CONS_EXPLORE_FIRE_FRAMES
CONS_ENCOUNTER_FIRE_PRESSED EQU CONS_EXPLORE_FIRE_PRESSED
; ---- THE BANDS OF SHARKS
CONS_SHARK_WIDTH            EQU 10   ; blocks of 4 pixels
CONS_SHARK_ROWS             EQU 7    ; 1 step each
CONS_SHARK_FIRST_ROW        EQU 1    ; step 0 of a band is open water
CONS_SHARK_BAND_STEPS       EQU CONS_SHARK_ROWS+CONS_SHARK_FIRST_ROW
; ---- THE DIVER
CONS_DIVER_WIDTH            EQU 16   ; 8 dots, 2 pixels each
CONS_DIVER_LINES            EQU 14   ; rows in each sprite, 1 line each
CONS_DIVER_ROWS             EQU CONS_DIVER_LINES/CONS_ENCOUNTER_STEP_LINES ; pairs of them, 1 step each
CONS_DIVER_FRAMES           EQU 2    ; swimming pictures
CONS_DIVER_OTHER_FRAME      EQU %00000001
CONS_DIVER_HALVES           EQU 2    ; the lines of a sprite go in 2 tables, in turn
CONS_DIVER_NOT_FLIPPED      EQU %00000000  ; for REFP0, the sprites look right
CONS_DIVER_FLIPPED          EQU %00001000
CONS_DIVER_SHIFT            EQU 1
CONS_DIVER_HIDE             EQU %00000000
CONS_DIVER_PAD              EQU CONS_ENCOUNTER_STEPS-CONS_DIVER_ROWS ; empty steps between the sprites
CONS_DIVER_PAD_FIRST        EQU CONS_DIVER_PAD+CONS_SHARK_BAND_STEPS ; and at the top of each page of them
CONS_DIVER_PAD_LAST         EQU CONS_PAGE_SIZE-CONS_DIVER_PAD_FIRST-CONS_DIVER_ROWS*CONS_DIVER_FRAMES-CONS_DIVER_PAD
CONS_DIVER_LAST_DIRECTION   EQU CONS_DIRECTION_RIGHT
CONS_DIVER_FIRST_LOOK       EQU CONS_DIRECTION_LEFT ; from here on they turn the diver
CONS_DIVER_WIDTH_LIMIT      EQU CONS_SCREEN_WIDTH-CONS_DIVER_WIDTH+1
CONS_DIVER_HEIGHT_LIMIT     EQU (CONS_ONSCREEN_LINES-CONS_SHELL_LAND_Y-CONS_DIVER_LINES)/CONS_ENCOUNTER_STEP_LINES+1 ; as deep as the shell
CONS_DIVER_TIMER_READY      EQU 1    ; next press moves the diver at once
CONS_DIVER_LAST_ROW         EQU CONS_DIVER_ROWS-1
CONS_DIVER_SPEED_LIMIT      EQU 255
; ---- THE SHOT
CONS_SHOT_WIDTH             EQU 4
CONS_SHOT_WIDTH_LIMIT       EQU CONS_SCREEN_WIDTH-CONS_SHOT_WIDTH+1
CONS_SHOT_SHIFT             EQU 1
CONS_SHOT_NONE              EQU 255
CONS_SHOT_STEP_BELOW        EQU 1    ; from ShotAbove to the shot
CONS_SHOT_PARKED            EQU 0    ; where it waits, out of sight
CONS_SHOT_SHOW              EQU %00000010
CONS_SHOT_HIDE              EQU %00000000
CONS_SHOT_SPEED_LIMIT       EQU 4    ; so it can't jump over a block of a shark
; ---- THE FLOOR
CONS_FLOOR_ROW_STEPS        EQU 2
CONS_FLOOR_ROWS_LIMIT       EQU 35   ; the hunter needs the room above
CONS_FLOOR_STEPS            EQU CONS_FLOOR_ROWS*CONS_FLOOR_ROW_STEPS
CONS_FLOOR_FIRST_STEP       EQU CONS_ENCOUNTER_STEPS-CONS_FLOOR_STEPS
CONS_FLOOR_OPEN             EQU 0
CONS_FLOOR_TABLES           EQU 6    ; PF0, PF1 and PF2 for the left half and for the right half
CONS_SHARK_CHANGE_STEPS     EQU 1    ; open water between the last band and the floor, for the color
CONS_SHARK_BANDS            EQU (CONS_FLOOR_FIRST_STEP-CONS_SHARK_CHANGE_STEPS)/CONS_SHARK_BAND_STEPS
CONS_FLOOR_TABLE_STEPS      EQU CONS_ENCOUNTER_STEPS-CONS_SHARK_BAND_STEPS*(CONS_SHARK_BANDS-1) ; they begin at the last band
CONS_FLOOR_TABLE_OPEN       EQU CONS_FLOOR_TABLE_STEPS-CONS_FLOOR_STEPS
CONS_FLOOR_TABLES_PER_PAGE  EQU CONS_PAGE_SIZE/CONS_FLOOR_TABLE_STEPS
CONS_FLOOR_TABLE_0          EQU CONS_PAGE_SIZE*(0/CONS_FLOOR_TABLES_PER_PAGE)+CONS_FLOOR_TABLE_STEPS*(0%CONS_FLOOR_TABLES_PER_PAGE) ; where each table begins
CONS_FLOOR_TABLE_1          EQU CONS_PAGE_SIZE*(1/CONS_FLOOR_TABLES_PER_PAGE)+CONS_FLOOR_TABLE_STEPS*(1%CONS_FLOOR_TABLES_PER_PAGE)
CONS_FLOOR_TABLE_2          EQU CONS_PAGE_SIZE*(2/CONS_FLOOR_TABLES_PER_PAGE)+CONS_FLOOR_TABLE_STEPS*(2%CONS_FLOOR_TABLES_PER_PAGE)
CONS_FLOOR_TABLE_3          EQU CONS_PAGE_SIZE*(3/CONS_FLOOR_TABLES_PER_PAGE)+CONS_FLOOR_TABLE_STEPS*(3%CONS_FLOOR_TABLES_PER_PAGE)
CONS_FLOOR_TABLE_4          EQU CONS_PAGE_SIZE*(4/CONS_FLOOR_TABLES_PER_PAGE)+CONS_FLOOR_TABLE_STEPS*(4%CONS_FLOOR_TABLES_PER_PAGE)
CONS_FLOOR_TABLE_5          EQU CONS_PAGE_SIZE*(5/CONS_FLOOR_TABLES_PER_PAGE)+CONS_FLOOR_TABLE_STEPS*(5%CONS_FLOOR_TABLES_PER_PAGE)
CONS_FLOOR_GROUP            EQU 10   ; blocks in each group of a FLOOR_ROW
CONS_FLOOR_GROUP_VALUES     EQU 1024
CONS_FLOOR_GROUP_SHIFT      EQU 12
CONS_FLOOR_PF0_SHIFT        EQU 6
CONS_FLOOR_ALL              EQU %11111111
CONS_FLOOR_NO_BITS          EQU 0
; ---- THE SHELL
CONS_SHELL_WIDTH            EQU 8
CONS_SHELL_ROWS             EQU 6    ; 1 step each
CONS_SHELL_NUSIZ            EQU %00000000  ; one shell, normal width
CONS_SHELL_WIDTH_LIMIT      EQU CONS_SCREEN_WIDTH-CONS_SHELL_WIDTH+1
CONS_SHELL_AWAY             EQU CONS_ENCOUNTER_STEPS
CONS_SHELL_RISE             EQU 2    ; steps from the top of the shell to ShotAbove
CONS_SHELL_HIDE             EQU %00000000
CONS_SHELL_SHOW_LINE        EQU 1    ; it shows from the 2nd line of a step on
CONS_SHELL_LAND_STEP        EQU (CONS_ONSCREEN_LINES-CONS_SHELL_SHOW_LINE-CONS_SHELL_LAND_Y)/CONS_ENCOUNTER_STEP_LINES-CONS_SHELL_ROWS
CONS_SHELL_PAD_BEFORE       EQU CONS_ENCOUNTER_STEPS+CONS_SHARK_BAND_STEPS ; empty steps around the sprite
CONS_SHELL_PAD_AFTER        EQU CONS_ENCOUNTER_STEPS-CONS_SHELL_ROWS+1
CONS_SHELL_FIRST_DIGIT      EQU 0    ; for SHELLS on the map
CONS_SHELL_LAST_DIGIT       EQU 9
CONS_SHELL_SPEED_LIMIT      EQU 255
CONS_SHELL_LAND_LIMIT       EQU 149
; ---- THE SHARKS
CONS_SHARK_HIDE             EQU %00000000
CONS_SHARK_POINTERS         EQU 6
CONS_SHARK_SPEEDS           EQU 3
; Places: how many blocks a shark is into its way across, counted from the left.
; 0 and 50 are out of sight. A shark that swims to the left has CONS_SHARK_LEFT_END more.
CONS_SHARK_BLOCKS           EQU 40   ; across the screen
CONS_SHARK_RIGHT_START      EQU 0
CONS_SHARK_RIGHT_END        EQU CONS_SHARK_RIGHT_START+CONS_SHARK_BLOCKS+CONS_SHARK_WIDTH
CONS_SHARK_LEFT_END         EQU 54   ; far enough that the 2 parts of SharkLow don't mix
CONS_SHARK_LEFT_START       EQU CONS_SHARK_LEFT_END+CONS_SHARK_BLOCKS+CONS_SHARK_WIDTH
; Where the 6 pieces of the playfield look in SharkLow. 32 minus the first block of each
CONS_SHARK_COLUMN_0         EQU 36   ; PF0 shows only its last 4 blocks, so it begins at -4
CONS_SHARK_COLUMN_1         EQU 28
CONS_SHARK_COLUMN_2         EQU 20
CONS_SHARK_COLUMN_3         EQU 16
CONS_SHARK_COLUMN_4         EQU 8
CONS_SHARK_COLUMN_5         EQU 0
CONS_SHARK_SLICES           EQU CONS_SHARK_WIDTH+7 ; ways a byte of the playfield can show a part of the shark
CONS_SHARK_LOW_BEFORE       EQU 33   ; empty entries in SharkLow before the slices
CONS_SHARK_LOW_BETWEEN      EQU CONS_SHARK_LEFT_END-CONS_SHARK_SLICES
CONS_SHARK_LOW_AFTER        EQU 37
CONS_SHARK_SLICE_SHIFT      EQU 7
CONS_SHARK_BYTE             EQU %11111111
CONS_SHARK_RANDOM_TURNS     EQU 1    ; for each shark that needs a random number
CONS_SHARK_RANDOM_FRAME     EQU 6    ; and on every frame
CONS_SHARK_RANDOM_TAPS      EQU CONS_EXPLORE_RANDOM_TAPS
CONS_SHARK_SPEED_LIMIT      EQU 255
CONS_SHARK_WAIT_LIMIT       EQU 128
; ---- THE HUNTER
CONS_ENCOUNTER_BANDS        EQU 0    ; the 2 kinds of encounter, bit 7 is the difference
CONS_ENCOUNTER_HUNTED       EQU 255
CONS_HUNT_ROW_STEPS         EQU 3    ; steps for each row of the shark
CONS_HUNT_ROWS_STEPS        EQU CONS_SHARK_ROWS*CONS_HUNT_ROW_STEPS
CONS_HUNT_ROW_BYTES         EQU CONS_SHARK_ROWS*CONS_SHARK_POINTERS
CONS_HUNT_SKIP_STEPS        EQU CONS_SHARK_BAND_STEPS*(CONS_SHARK_BANDS-1) ; the floor counts from the last band
CONS_HUNT_LAST_STEP         EQU CONS_SHARK_BAND_STEPS*CONS_SHARK_BANDS-1 ; above the floor
CONS_HUNT_TOP_FIRST         EQU 1    ; there is open water above it, and below
CONS_HUNT_TOPS              EQU CONS_HUNT_LAST_STEP-CONS_HUNT_ROWS_STEPS-CONS_HUNT_TOP_FIRST ; heights it can swim at
CONS_HUNT_TOP_RANDOM        EQU %00111111
CONS_HUNT_LINE_2_DELAY      EQU 5    ; cycles, so the 2nd line writes the right half late enough
CONS_HUNT_RANDOM_TURNS      EQU 6
CONS_HUNT_SPEED_LIMIT       EQU 4
CONS_HUNT_WAIT_LIMIT        EQU 128
; ---- RANGE CHECKS, no code
    if CONS_SHARK_SPEED_FAST < 1 || CONS_SHARK_SPEED_FAST > CONS_SHARK_SPEED_LIMIT || CONS_SHARK_SPEED_MEDIUM < 1 || CONS_SHARK_SPEED_MEDIUM > CONS_SHARK_SPEED_LIMIT || CONS_SHARK_SPEED_SLOW < 1 || CONS_SHARK_SPEED_SLOW > CONS_SHARK_SPEED_LIMIT
        echo "SHARK ERROR: CONS_SHARK_SPEED_FAST, _MEDIUM and _SLOW must be 1 to 255"
        err
    endif
    if CONS_SHARK_WAIT_MIN < 1 || CONS_SHARK_WAIT_MIN > CONS_SHARK_WAIT_LIMIT
        echo "SHARK ERROR: CONS_SHARK_WAIT_MIN must be 1 to 128"
        err
    endif
    if CONS_SHARK_WAIT_RANDOM < 0 || CONS_SHARK_WAIT_RANDOM >= CONS_SHARK_WAIT_LIMIT || (CONS_SHARK_WAIT_RANDOM & (CONS_SHARK_WAIT_RANDOM+1)) != 0
        echo "SHARK ERROR: CONS_SHARK_WAIT_RANDOM must be 0, 1, 3, 7, 15, 31, 63 or 127"
        err
    endif
    if CONS_SHELL_LAND_Y < 1 || CONS_SHELL_LAND_Y > CONS_SHELL_LAND_LIMIT
        echo "SHARK ERROR: CONS_SHELL_LAND_Y must be 1 to 149"
        err
    endif
    if CONS_SHELL_SPEED < 1 || CONS_SHELL_SPEED > CONS_SHELL_SPEED_LIMIT
        echo "SHARK ERROR: CONS_SHELL_SPEED must be 1 to 255"
        err
    endif
    if CONS_ENCOUNTER_SECONDS < 1 || CONS_ENCOUNTER_SECONDS > CONS_ENCOUNTER_SECONDS_LIMIT
        echo "SHARK ERROR: CONS_ENCOUNTER_SECONDS must be 1 to 255"
        err
    endif
    if CONS_DIVER_START_X < 1 || CONS_DIVER_START_X >= CONS_DIVER_WIDTH_LIMIT || CONS_DIVER_START_Y >= CONS_DIVER_HEIGHT_LIMIT
        echo "SHARK ERROR: CONS_DIVER_START_X must be 1 to 144, and with this CONS_SHELL_LAND_Y CONS_DIVER_START_Y must be 0 to", [CONS_DIVER_HEIGHT_LIMIT-1]d
        err
    endif
    if CONS_DIVER_START_LOOK != CONS_DIRECTION_LEFT && CONS_DIVER_START_LOOK != CONS_DIRECTION_RIGHT
        echo "SHARK ERROR: CONS_DIVER_START_LOOK must be CONS_DIRECTION_LEFT or CONS_DIRECTION_RIGHT"
        err
    endif
    if CONS_DIVER_SPEED < 1 || CONS_DIVER_SPEED > CONS_DIVER_SPEED_LIMIT
        echo "SHARK ERROR: CONS_DIVER_SPEED must be 1 to 255"
        err
    endif
    if CONS_DIVER_KICK_FRAMES < 1 || CONS_DIVER_KICK_FRAMES > CONS_DIVER_SPEED_LIMIT
        echo "SHARK ERROR: CONS_DIVER_KICK_FRAMES must be 1 to 255"
        err
    endif
    if CONS_SHOT_SPEED < 1 || CONS_SHOT_SPEED > CONS_SHOT_SPEED_LIMIT
        echo "SHARK ERROR: CONS_SHOT_SPEED must be 1 to 4"
        err
    endif
    if CONS_SHOT_ROW < 1 || CONS_SHOT_ROW > CONS_DIVER_LAST_ROW
        echo "SHARK ERROR: CONS_SHOT_ROW must be 1 to 6"
        err
    endif
    if CONS_HUNT_SPEED < 1 || CONS_HUNT_SPEED > CONS_HUNT_SPEED_LIMIT
        echo "SHARK ERROR: CONS_HUNT_SPEED must be 1 to 4"
        err
    endif
    if CONS_HUNT_WAIT_MIN < 1 || CONS_HUNT_WAIT_MIN > CONS_HUNT_WAIT_LIMIT
        echo "SHARK ERROR: CONS_HUNT_WAIT_MIN must be 1 to 128"
        err
    endif
    if CONS_HUNT_WAIT_RANDOM < 0 || CONS_HUNT_WAIT_RANDOM >= CONS_HUNT_WAIT_LIMIT || (CONS_HUNT_WAIT_RANDOM & (CONS_HUNT_WAIT_RANDOM+1)) != 0
        echo "SHARK ERROR: CONS_HUNT_WAIT_RANDOM must be 0, 1, 3, 7, 15, 31, 63 or 127"
        err
    endif
    if CONS_FLOOR_ROWS < 1 || CONS_FLOOR_ROWS > CONS_FLOOR_ROWS_LIMIT
        echo "SHARK ERROR: CONS_FLOOR_ROWS must be 1 to 35"
        err
    endif
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
; kernal_announce
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
; ---- THE ANNOUNCEMENTS, numbered from 1 in the order of the words in
; kernal_announce_data.h and the pictures in kernal_announce_pictures.h.
; To add one, up to 8: give it the next number here, raise COUNT, and add
; its words, color and picture at the end of those lists.
CONS_ANNOUNCE_NONE          EQU 0
CONS_ANNOUNCE_TRACKER       EQU 1
CONS_ANNOUNCE_SUBMERSIBLE   EQU 2
CONS_ANNOUNCE_COUNT         EQU 2
; ---- EDIT THESE
CONS_ANNOUNCE_SECONDS       EQU 10   ; until the game goes back to the map, 1 to 255. The fire button does it earlier
CONS_ANNOUNCE_BG            EQU $80  ; dark blue
CONS_ANNOUNCE_TEXT_1_COLOR  EQU CONS_COLOR_WHITE
CONS_ANNOUNCE_TEXT_2_COLOR  EQU $1A  ; yellow
CONS_ANNOUNCE_ROW_LINES     EQU 3    ; lines for each row of the letters, 1 to 8, higher is taller
CONS_ANNOUNCE_BETWEEN_LINES EQU 12   ; lines between the 2 lines of text, 1 to 40
; ---- SCREEN
CONS_ANNOUNCE_SECOND        EQU CONS_FRAMES_PER_SECOND
CONS_ANNOUNCE_PRESCREEN_LINES EQU CONS_PRESCREEN_LINES
CONS_ANNOUNCE_OFFSCREEN_LINES EQU CONS_OFFSCREEN_LINES
CONS_ANNOUNCE_SET_UP_LINES  EQU 200
CONS_ANNOUNCE_SET_UP_REST   EQU CONS_PRESCREEN_LINES+CONS_ONSCREEN_LINES+CONS_OFFSCREEN_LINES-CONS_ANNOUNCE_SET_UP_LINES
CONS_ANNOUNCE_VBLANK_ON     EQU CONS_VBLANK_ON
CONS_ANNOUNCE_VBLANK_OFF    EQU CONS_VBLANK_OFF
CONS_ANNOUNCE_RESET_SWITCH  EQU %00000001  ; bit of SWCHB
CONS_ANNOUNCE_CLEAR         EQU 0
CONS_ANNOUNCE_FIRE_FRAMES   EQU CONS_EXPLORE_FIRE_FRAMES
CONS_ANNOUNCE_FIRE_PRESSED  EQU CONS_EXPLORE_FIRE_PRESSED
; ---- PICTURE
CONS_ANNOUNCE_PICTURE_ROWS  EQU 32
CONS_ANNOUNCE_PICTURE_ROW_LINES EQU 2 ; as drawn by PICTURE_BLOCK
CONS_ANNOUNCE_COUNT_LIMIT   EQU 8    ; so many pictures fit in a page
; ---- TEXT
CONS_ANNOUNCE_TEXT_LETTERS  EQU 12   ; in each line of text
CONS_ANNOUNCE_TEXT_ROWS     EQU 5    ; of the letters
CONS_ANNOUNCE_TEXT_COLUMNS  EQU 6    ; one byte each, 2 letters
CONS_ANNOUNCE_TEXT_BYTES    EQU CONS_ANNOUNCE_TEXT_ROWS*CONS_ANNOUNCE_TEXT_COLUMNS
CONS_ANNOUNCE_TEXT_LINES    EQU CONS_ANNOUNCE_TEXT_ROWS*CONS_ANNOUNCE_ROW_LINES
CONS_ANNOUNCE_TEXT_LAST_LINE EQU CONS_ANNOUNCE_TEXT_LINES-1
CONS_ANNOUNCE_BLOCK_LINES   EQU CONS_ANNOUNCE_TEXT_LINES+1 ; and 1 line to clear the players
CONS_ANNOUNCE_HALF_LINES    EQU CONS_ONSCREEN_LINES/2
CONS_ANNOUNCE_PICTURE_LINES EQU CONS_ANNOUNCE_PICTURE_ROWS*CONS_ANNOUNCE_PICTURE_ROW_LINES+1
CONS_ANNOUNCE_TOP_LINES     EQU (CONS_ANNOUNCE_HALF_LINES-CONS_ANNOUNCE_PICTURE_LINES)/2
CONS_ANNOUNCE_WORDS_LINES   EQU CONS_ANNOUNCE_BLOCK_LINES*2+CONS_ANNOUNCE_BETWEEN_LINES
CONS_ANNOUNCE_BOTTOM_LINES  EQU (CONS_ANNOUNCE_HALF_LINES-CONS_ANNOUNCE_WORDS_LINES)/2
CONS_ANNOUNCE_MIDDLE_LINES  EQU CONS_ONSCREEN_LINES-CONS_ANNOUNCE_TOP_LINES-CONS_ANNOUNCE_PICTURE_LINES-CONS_ANNOUNCE_WORDS_LINES-CONS_ANNOUNCE_BOTTOM_LINES
CONS_ANNOUNCE_NUSIZ         EQU %00000011  ; three copies, 16 pixels apart
CONS_ANNOUNCE_HMP0          EQU %00010000  ; 1 pixel left
CONS_ANNOUNCE_HMP1          EQU %00100000  ; 2 pixels left
CONS_ANNOUNCE_POS_DELAY     EQU 37
CONS_ANNOUNCE_DRAW_DELAY    EQU 3
CONS_ANNOUNCE_FIRST_LETTER  EQU 0
CONS_ANNOUNCE_LETTER_LEFT   EQU %11110000
CONS_ANNOUNCE_LETTER_RIGHT  EQU %00001111
CONS_ANNOUNCE_ASCII_SPACE   EQU 32
CONS_ANNOUNCE_ASCII_NUMBER  EQU 35   ; #, a digit of the missing shells
CONS_ANNOUNCE_ASCII_0       EQU 48
CONS_ANNOUNCE_FLIP          EQU %11111111
CONS_ANNOUNCE_ONE_SHELL     EQU 1    ; has words of its own, SHELL and not SHELLS
CONS_ANNOUNCE_ASCII_GAP     EQU 7
CONS_ANNOUNCE_DIGITS        EQU 10
CONS_ANNOUNCE_LETTERS       EQU 36   ; digits too
CONS_ANNOUNCE_AFTER_SPACE   EQU 1
CONS_ANNOUNCE_SPACE         EQU 0
CONS_ANNOUNCE_SECONDS_LIMIT EQU 255
CONS_ANNOUNCE_ROW_LINES_LIMIT EQU 8
CONS_ANNOUNCE_BETWEEN_LIMIT EQU 40
; ---- RANGE CHECKS, no code
    if CONS_ANNOUNCE_COUNT > CONS_ANNOUNCE_COUNT_LIMIT
        echo "SHARK ERROR: CONS_ANNOUNCE_COUNT must be at most 8"
        err
    endif
    if CONS_ANNOUNCE_BOTTOM_LINES < 1
        echo "SHARK ERROR: the text of kernal_announce is too tall, lower CONS_ANNOUNCE_ROW_LINES or CONS_ANNOUNCE_BETWEEN_LINES"
        err
    endif
    if CONS_ANNOUNCE_SECONDS < 1 || CONS_ANNOUNCE_SECONDS > CONS_ANNOUNCE_SECONDS_LIMIT
        echo "SHARK ERROR: CONS_ANNOUNCE_SECONDS must be 1 to 255"
        err
    endif
    if CONS_ANNOUNCE_ROW_LINES < 1 || CONS_ANNOUNCE_ROW_LINES > CONS_ANNOUNCE_ROW_LINES_LIMIT
        echo "SHARK ERROR: CONS_ANNOUNCE_ROW_LINES must be 1 to 8"
        err
    endif
    if CONS_ANNOUNCE_BETWEEN_LINES < 1 || CONS_ANNOUNCE_BETWEEN_LINES > CONS_ANNOUNCE_BETWEEN_LIMIT
        echo "SHARK ERROR: CONS_ANNOUNCE_BETWEEN_LINES must be 1 to 40"
        err
    endif
