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
; ---- COLORS
CONS_LABEL_COLOR            EQU CONS_COLOR_WHITE
CONS_CAPTION_BG             EQU CONS_COLOR_BLACK
CONS_SUN_TOP_COLOR          EQU $1E
CONS_SUN_REFLECTION         EQU $1A  ; behind the boat's reflection
CONS_SUN_REFLECT_DIM        EQU $02  ; how much darker the rest of the reflection is
CONS_BOAT_REFLECTION        EQU $12
; ---- MEMORY
CONS_RAM_START              EQU $80
CONS_ROM_START              EQU $F000
CONS_VECTORS_START          EQU $FFFC
CONS_PAGE_SIZE              EQU 256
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
CONS_SUN_RIGHT_X            EQU 95   ; lands on 86
CONS_SUN_NUSIZ              EQU %00000101  ; double width
CONS_SUN_RIGHT_REFP         EQU %00001000  ; flipped
CONS_SUN_WIDE_ROWS          EQU 9    ; rows by the horizon where the playfield alone draws the sun
CONS_SUN_WIDE_PF2           EQU %11111100
CONS_SKY_LOOP_END           EQU CONS_SUN_WIDE_ROWS-1
CONS_SUN_EDGE_CLEAR         EQU 0
CONS_EDGE_BIAS              EQU 3    ; EdgePattern starts 3 early so a ripple can go negative
CONS_SUN_COLOR_PAD          EQU 30   ; rows above the sun in SunColors
CONS_SKY_ONLY_ROWS          EQU CONS_SUN_COLOR_PAD  ; same rows in SunWidth and SunCore
CONS_NO_SUN                 EQU 0
; ---- SUN REFLECTION
CONS_SUN_REFLECT_NUSIZ      EQU CONS_SUN_NUSIZ
CONS_SUN_REFLECT_REFP       EQU CONS_SUN_RIGHT_REFP
CONS_SUN_REFLECT_WIDE_PF2   EQU CONS_SUN_WIDE_PF2
CONS_WATER_SWAP_ROW         EQU CONS_SUN_WIDE_ROWS-2  ; players change from boat to sun here
CONS_SUN_REFLECT_END        EQU 24   ; first water row with no sun in it
CONS_SUN_REFLECT_LAST_ROW   EQU CONS_SUN_REFLECT_END-1
; ---- BOAT
CONS_BOAT_LINES             EQU 14
CONS_BOAT_TOP_LINE          EQU CONS_BOAT_LINES-1
CONS_BOAT_SETUP             EQU 0    ; normal width, not flipped, black
CONS_BOAT_CENTER_COPY       EQU 16   ; the middle one of the 3 copies in the data
CONS_BOAT_PAD               EQU CONS_BOAT_CENTER_COPY-CONS_BOAT_LINES
CONS_BOAT_PAD_FILL          EQU 0
; ---- BOAT REFLECTION
CONS_BOAT_REFLECT_FIRST     EQU 0
CONS_BOAT_REFLECT_LINES     EQU CONS_BOAT_LINES
CONS_BOAT_REFLECT_CLEAR     EQU 0
CONS_BOAT_RIPPLE_LINES      EQU CONS_BOAT_LINES
CONS_BOAT_RIPPLE_LAST_LINE  EQU CONS_BOAT_RIPPLE_LINES-1
; ---- RIPPLES, the ripple tables have 32 steps
CONS_RIPPLE_SUN_MASK        EQU 31
CONS_RIPPLE_SHADE_MASK      EQU CONS_RIPPLE_SUN_MASK
CONS_RIPPLE_COLOR_MASK      EQU CONS_RIPPLE_SUN_MASK
CONS_RIPPLE_BOAT_MASK       EQU CONS_RIPPLE_SUN_MASK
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
CONS_BOAT_POS_DELAY         EQU 27
CONS_SUN_POS_DELAY          EQU 23
CONS_GRASS_LEFT_DELAY       EQU 26
CONS_GRASS_RIGHT_DELAY      EQU 32
CONS_TITLE_POS_DELAY        EQU 34
CONS_TITLE_ENTRY_DELAY      EQU 3
CONS_TITLE_COPY_DELAY       EQU 37
CONS_PROMPT_POS_DELAY       EQU 15
CONS_PROMPT_DELAY           EQU 24
CONS_HPOS_DELAY             EQU 24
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
