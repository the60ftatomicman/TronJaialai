;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
; Data for the encounter kernal of shark.a
; Needs shark_constants.h and shark_macros.h included first
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
Diver_Low                   ; 1st half of picture 0 and 1, then the 2nd half
DiverNow SET Diver_Sprites+CONS_DIVER_PAD_FIRST
    REPEAT CONS_DIVER_HALVES
    .byte <DiverNow, <(DiverNow+CONS_ENCOUNTER_STEPS)
DiverNow SET DiverNow+CONS_PAGE_SIZE
    REPEND
Diver_High
DiverNow SET Diver_Sprites+CONS_DIVER_PAD_FIRST
    REPEAT CONS_DIVER_HALVES
    .byte >DiverNow, >(DiverNow+CONS_ENCOUNTER_STEPS)
DiverNow SET DiverNow+CONS_PAGE_SIZE
    REPEND
DiverFlip                   ; left, right
    .byte CONS_DIVER_FLIPPED, CONS_DIVER_NOT_FLIPPED
;;;;;;;;;;;;;;;;;;;;;;;
; SWIMMING, in the order up, down, left, right
SwimBit                     ; in SWCHA
    .byte %00010000, %00100000, %01000000, %10000000
SwimStepX                   ; 255 is one back
    .byte 0, 0, 255, 1
SwimStepY
    .byte 255, 1, 0, 0
;;;;;;;;;;;;;;;;;;;;;;;
; THE SHOT, going left, going right
ShotStart                   ; from the left edge of the diver
    .byte 256-CONS_SHOT_WIDTH, CONS_DIVER_WIDTH
ShotStep
    .byte 256-CONS_SHOT_SPEED, CONS_SHOT_SPEED
;;;;;;;;;;;;;;;;;;;;;;;
; THE DIVER, drawn in kernal_encounter_diver.h. The build reads that file
; once for each half of its rows, and hides the rest of the screen's height
; above and below each sprite. The 2 pictures of a half are in the same page
; at every height, so the drawing only has to change the low bytes.
    align CONS_PAGE_SIZE
Diver_Sprites
DiverHalf SET 0
    REPEAT CONS_DIVER_HALVES
    .DS CONS_DIVER_PAD_FIRST, CONS_DIVER_HIDE
DiverRowCount SET 0
    include "./includes/shark/kernal_encounter_diver.h"
    if DiverRowCount != CONS_DIVER_LINES*CONS_DIVER_FRAMES
        echo "SHARK ERROR: kernal_encounter_diver.h must have 2 divers of 14 rows"
        err
    endif
    .DS CONS_DIVER_PAD_LAST, CONS_DIVER_HIDE
DiverHalf SET DiverHalf+1
    REPEND
;;;;;;;;;;;;;;;;;;;;;;;
; THE SHELL, drawn in kernal_encounter_shell.h, with empty steps around it for
; the rest of the screen's height. The first ones also belong to the diver.
    .DS CONS_SHELL_PAD_BEFORE, CONS_SHELL_HIDE
Shell_Sprite
    include "./includes/shark/kernal_encounter_shell.h"
Shell_Sprite_End
    if Shell_Sprite_End-Shell_Sprite != CONS_SHELL_ROWS
        echo "SHARK ERROR: kernal_encounter_shell.h must have 6 rows"
        err
    endif
    .DS CONS_SHELL_PAD_AFTER, CONS_SHELL_HIDE
;;;;;;;;;;;;;;;;;;;;;;;
; THE SHARKS, drawn in kernal_encounter_shark.h
; Low byte of the slice for each distance between a shark and a byte of the
; playfield, first for sharks that swim to the right and then to the left.
; Index = place of the shark + CONS_SHARK_COLUMN_0 to _5. Slice 0 is empty.
    align CONS_PAGE_SIZE
SharkLow
    .DS CONS_SHARK_LOW_BEFORE, 0
SharkNow SET CONS_SHARK_SLICES
    REPEAT CONS_SHARK_SLICES
    .byte SharkNow*CONS_SHARK_ROWS
SharkNow SET SharkNow-1
    REPEND
    .DS CONS_SHARK_LOW_BETWEEN, 0
SharkNow SET CONS_SHARK_SLICES*2
    REPEAT CONS_SHARK_SLICES
    .byte SharkNow*CONS_SHARK_ROWS
SharkNow SET SharkNow-1
    REPEND
    .DS CONS_SHARK_LOW_AFTER-1, 0
SharkLow_Last
    .byte 0
    if >SharkLow != >SharkLow_Last
        echo "SHARK ERROR: SharkLow crosses a page, which may break the timing of kernal_encounter"
        err
    endif
Shark_Speeds                ; of each band, from the lowest one up
SharkNow SET 0
    REPEAT CONS_SHARK_BANDS
    if SharkNow%CONS_SHARK_SPEEDS == 0
    .byte CONS_SHARK_SPEED_MEDIUM
    endif
    if SharkNow%CONS_SHARK_SPEEDS == 1
    .byte CONS_SHARK_SPEED_FAST
    endif
    if SharkNow%CONS_SHARK_SPEEDS == 2
    .byte CONS_SHARK_SPEED_SLOW
    endif
SharkNow SET SharkNow+1
    REPEND
; For the hunter, the 6 bytes of the playfield from left to right
Hunt_Columns                ; in SharkLow
    .byte CONS_SHARK_COLUMN_0, CONS_SHARK_COLUMN_1, CONS_SHARK_COLUMN_2
    .byte CONS_SHARK_COLUMN_3, CONS_SHARK_COLUMN_4, CONS_SHARK_COLUMN_5
Hunt_High
    .byte >Shark_PF2, >Shark_PF1, >Shark_PF2, >Shark_PF2, >Shark_PF1, >Shark_PF2
; The slices, 7 rows each. Slice 0 is empty, then the shark facing right and
; the shark facing left. The rows of a shark are steps 1 to 7 of its band, so
; there is 1 byte extra in front.
SharkRowCount SET 0
    include "./includes/shark/kernal_encounter_shark.h"
    if SharkRowCount != CONS_SHARK_ROWS
        echo "SHARK ERROR: kernal_encounter_shark.h must have 7 rows"
        err
    endif
    align CONS_PAGE_SIZE
Shark_PF1
    .DS CONS_SHARK_FIRST_ROW+CONS_SHARK_ROWS, CONS_SHARK_HIDE
    SHARK_SLICES SharkArt
    SHARK_SLICES SharkFlip
    align CONS_PAGE_SIZE
Shark_PF2                   ; for PF0 too
    .DS CONS_SHARK_FIRST_ROW+CONS_SHARK_ROWS, CONS_SHARK_HIDE
    SHARK_SLICES_BACK SharkFlip
    SHARK_SLICES_BACK SharkArt
;;;;;;;;;;;;;;;;;;;;;;;
; THE SEA FLOOR, drawn in kernal_encounter_map.h. The build reads that file
; once for each table.
; The playfield for each step from the last band of sharks on, 6 tables, as
; many in a page as fit
    align CONS_PAGE_SIZE
FloorTables
FloorTable SET 0
    REPEAT CONS_FLOOR_TABLES
    if FloorTable%CONS_FLOOR_TABLES_PER_PAGE == 0
    align CONS_PAGE_SIZE
    endif
    .DS CONS_FLOOR_TABLE_OPEN, CONS_FLOOR_OPEN
FloorRowCount SET 0
    list off
    include "./includes/shark/kernal_encounter_map.h"
    list on
    if FloorRowCount != CONS_FLOOR_ROWS
        echo "SHARK ERROR: kernal_encounter_map.h must have CONS_FLOOR_ROWS rows, that is", [CONS_FLOOR_ROWS]d
        err
    endif
FloorTable SET FloorTable+1
    REPEND
