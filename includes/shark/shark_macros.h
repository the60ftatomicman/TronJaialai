;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
; Macros for shark.a
; Needs macro.h and shark_constants.h included first
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
;--------
; BEACH_PLAYFIELD
; Draws one line of a playfield that differs left and right.
; X = beach line. Must start 7 cycles into the line, takes 49 cycles.
; The grass on the left is written between the playfield writes.
    MAC BEACH_PLAYFIELD
    lda Beach_Left_PF0,x    ; (4)
    sta PF0                 ; (3) @14, before 22
    lda Beach_Left_PF1,x    ; (4)
    sta PF1                 ; (3) @21, before 28
    lda Grass_Left,x        ; (4)
    sta GRP0                ; (3) @28
    lda Beach_Left_PF2,x    ; (4)
    sta PF2                 ; (3) @35, before 38
    lda Beach_Right_PF0,x   ; (4)
    sta PF0                 ; (3) @42, 28 to 49
    lda Beach_Right_PF1,x   ; (4)
    sta PF1                 ; (3) @49, 39 to 54
    lda Beach_Right_PF2,x   ; (4)
    sta PF2                 ; (3) @56, 50 to 65
    ENDM
;--------
; PROMPT_LINE
; Draws one line of the 48 pixel wide prompt, after a WSYNC.
; Changes A, X and Y. Written out for each line instead of looping,
; because all three registers hold graphics.
; usage: PROMPT_LINE line, where 0 is the bottom line
    MAC PROMPT_LINE
.LINE   SET {1}
    sta WSYNC               ; (3)
    lda Prompt_0+.LINE      ; (4)
    sta GRP0                ; (3) @7
    lda Prompt_1+.LINE      ; (4)
    sta GRP1                ; (3) @14
    lda Prompt_2+.LINE      ; (4)
    sta GRP0                ; (3) @21
    lda Prompt_3+.LINE      ; (4)
    ldx Prompt_4+.LINE      ; (4)
    ldy Prompt_5+.LINE      ; (4) @33
    SLEEP CONS_PROMPT_DELAY     ; (24) @57
    sta GRP1                ; (3) @60, these four can't move
    stx GRP0                ; (3) @63
    sty GRP1                ; (3) @66
    sta GRP0                ; (3) @69, only pushes out the last one
    ENDM
;--------
; BLANK_LINES
; Waits this many lines, 0 is allowed. Changes X.
; usage: BLANK_LINES lines
    MAC BLANK_LINES
    if {1}
        SKIP_SCANLINES {1}  ; (2) then (8 per line)
    endif
    ENDM
;--------
; BANK_SWITCH
; Goes at the same spot in all banks. Touching a hotspot swaps the
; banks between two instructions, so the next one is read from the other
; bank and has to be the same there.
; Jump to the label in front of it plus one of the CONS_SWITCH_ values.
    MAC BANK_SWITCH
    bit CONS_HOTSPOT_EXPLORE ; (4) CONS_SWITCH_TO_EXPLORE
    jmp kernal_explore_start ; (3)
    bit CONS_HOTSPOT_EXPLORE ; (4) CONS_SWITCH_TO_EXPLORE_RETURN
    jmp kernal_explore_return ; (3)
    bit CONS_HOTSPOT_ENCOUNTER ; (4) CONS_SWITCH_TO_ENCOUNTER
    jmp kernal_encounter_start ; (3)
    bit CONS_HOTSPOT_TITLE  ; (4) CONS_SWITCH_TO_TITLE, also used at power on
    jmp Start               ; (3)
    bit CONS_HOTSPOT_ANNOUNCE   ; (4) CONS_SWITCH_TO_ANNOUNCE
    jmp kernal_announce_start   ; (3)
    ENDM
;--------
; MAP_POINTER
; Points at the map column for one playfield byte. X = Camera
; usage: MAP_POINTER pointer, CONS_MAP_ of the playfield byte
    MAC MAP_POINTER
    lda MapColumns_Low+{2},x  ; (4)
    sta {1}                 ; (3)
    lda MapColumns_High+{2},x ; (4)
    sta {1}+CONS_POINTER_HIGH ; (3)
    ENDM
;--------
; MAP_ROW
; Stores 1 byte of a map row: the 8 blocks that begin at MapStart, which
; kernal_explore_data.h sets before it goes through the map again for
; each table. MapReversed swaps the order of the bits. No code.
; usage: MAP_ROW %a,%b,%c,%d,%e,%f  6 groups of 10 blocks, left to right as
; they show on the map, 1 = wall
    MAC MAP_ROW
.GROUP  SET MapStart/CONS_MAP_GROUP
.SHIFT  SET CONS_MAP_GROUP_SHIFT-(MapStart%CONS_MAP_GROUP)
.PAIR   SET CONS_MAP_NO_BITS
    if .GROUP == 0
.PAIR   SET {1}
    endif
    if .GROUP == 1
.PAIR   SET {1}*CONS_MAP_GROUP_VALUES+{2}
    endif
    if .GROUP == 2
.PAIR   SET {2}*CONS_MAP_GROUP_VALUES+{3}
    endif
    if .GROUP == 3
.PAIR   SET {3}*CONS_MAP_GROUP_VALUES+{4}
    endif
    if .GROUP == 4
.PAIR   SET {4}*CONS_MAP_GROUP_VALUES+{5}
    endif
    if .GROUP == 5
.PAIR   SET {5}*CONS_MAP_GROUP_VALUES+{6}
    endif
    if .GROUP == 6
.PAIR   SET {6}*CONS_MAP_GROUP_VALUES
    endif
.IN     SET .PAIR>>.SHIFT
.OUT    SET .IN
    if MapReversed
.OUT    SET CONS_MAP_NO_BITS
    if .IN & CONS_BIT_0
.OUT    SET .OUT | CONS_BIT_7
    endif
    if .IN & CONS_BIT_1
.OUT    SET .OUT | CONS_BIT_6
    endif
    if .IN & CONS_BIT_2
.OUT    SET .OUT | CONS_BIT_5
    endif
    if .IN & CONS_BIT_3
.OUT    SET .OUT | CONS_BIT_4
    endif
    if .IN & CONS_BIT_4
.OUT    SET .OUT | CONS_BIT_3
    endif
    if .IN & CONS_BIT_5
.OUT    SET .OUT | CONS_BIT_2
    endif
    if .IN & CONS_BIT_6
.OUT    SET .OUT | CONS_BIT_1
    endif
    if .IN & CONS_BIT_7
.OUT    SET .OUT | CONS_BIT_0
    endif
    endif
    .byte .OUT & CONS_MAP_ALL
MapRowCount SET MapRowCount+1
    ENDM
;--------
; PULSE_GRAPHIC
; A = the pulse, or nothing, for a line X lines from the red line.
; 9 cycles at most
; usage: PULSE_GRAPHIC
    MAC PULSE_GRAPHIC
    lda #CONS_EXPLORE_PULSE_HIDE ; (2)
    cpx PulseReach          ; (3)
    bcs .HIDDEN             ; (2/3)
    lda #CONS_EXPLORE_PULSE_SHOW ; (2)
.HIDDEN
    ENDM
;--------
; PULSE_STEP
; Checks a row of the speed table and sets PulseStep to how far the pulse
; goes in 1 frame, in 1/256 places, rounded up. No code.
; usage: PULSE_STEP frames to cross, frames from one pulse to the next
    MAC PULSE_STEP
    if {1} < CONS_EXPLORE_PULSE_FASTEST || {1} > CONS_EXPLORE_PULSE_SLOWEST || {1} >= {2} || {2} > CONS_EXPLORE_PULSE_LIMIT
        echo "SHARK ERROR: CONS_EXPLORE_PULSE_FRAMES_0 to _5 must be 2 to 120, and less than CONS_EXPLORE_PULSE_EVERY_0 to _5, which must be 255 or less"
        err
    endif
PulseStep SET (CONS_EXPLORE_PULSE_PATH*CONS_EXPLORE_PULSE_ONE+{1}-1)/{1}
    ENDM
;;;;;;;;;;;;;;;;;;;;;;;
; MAP_LINE_LOOK
; A line of the map that also looks up the next 2 lines of both sprites.
; Y = step. The player goes to GRP0, which waits for the write to GRP1, and
; the hunter to X. Takes 65 cycles after the WSYNC at most.
    MAC MAP_LINE_LOOK
    sta WSYNC
    lda RowPF+CONS_EXPLORE_ROW_LEFT_PF0
    sta PF0                 ; @6, before 22
    lda RowPF+CONS_EXPLORE_ROW_LEFT_PF1
    sta PF1                 ; @12, before 28
    lda RowPF+CONS_EXPLORE_ROW_LEFT_PF2
    sta PF2                 ; @18, before 38
    lda (SpritePointer),y
    and (MaskPointer),y
    sta GRP0                ; @31 to 33
    lda RowPF+CONS_EXPLORE_ROW_RIGHT_PF0
    sta PF0                 ; @37 to 39, 28 to 49
    lda RowPF+CONS_EXPLORE_ROW_RIGHT_PF1
    sta PF1                 ; @43 to 45, 39 to 54
    lda (HunterPointer),y
    and (HunterMask),y
    ldx RowPF+CONS_EXPLORE_ROW_RIGHT_PF2
    stx PF2                 ; @59 to 63, 50 to 64
    tax
    ENDM
;;;;;;;;;;;;;;;;;;;;;;;
; MAP_LINE_SHOW
; A line of the map that shows what MAP_LINE_LOOK found, and goes to the
; next step. Takes 58 cycles after the WSYNC.
    MAC MAP_LINE_SHOW
    sta WSYNC
    stx GRP1                ; @3, the player changes too
    lda RowPF+CONS_EXPLORE_ROW_LEFT_PF0
    sta PF0                 ; @9
    lda RowPF+CONS_EXPLORE_ROW_LEFT_PF1
    sta PF1                 ; @15
    lda RowPF+CONS_EXPLORE_ROW_LEFT_PF2
    sta PF2                 ; @21
    SLEEP CONS_EXPLORE_SHOW_DELAY_1
    lda RowPF+CONS_EXPLORE_ROW_RIGHT_PF0
    sta PF0                 ; @34
    SLEEP CONS_EXPLORE_SHOW_DELAY_2
    lda RowPF+CONS_EXPLORE_ROW_RIGHT_PF1
    sta PF1                 ; @45
    SLEEP CONS_EXPLORE_SHOW_DELAY_3
    lda RowPF+CONS_EXPLORE_ROW_RIGHT_PF2
    sta PF2                 ; @56
    iny
    ENDM
;;;;;;;;;;;;;;;;;;;;;;;
; SPRITE_END sprite
; Goes after the last row of a sprite of the explore kernal, and fills it
; up to 7 rows with empty ones.
    MAC SPRITE_END
    if . - {1} > CONS_PLAYER_ROWS
        echo "SHARK ERROR: a sprite in kernal_explore_data.h has more than 7 rows"
        err
    endif
    .DS CONS_PLAYER_ROWS-(. - {1}), CONS_PLAYER_HIDE
    ENDM
;;;;;;;;;;;;;;;;;;;;;;;
; SHOP column, row, gear, announcement, price
; One shop of the list in kernal_explore_data.h
    MAC SHOP
    if {1} > CONS_SHOP_LAST_COLUMN || {2} > CONS_SHOP_LAST_ROW
        echo "SHARK ERROR: a SHOP must be at column 0 to 58 and row 0 to 19"
        err
    endif
    if {5} < 0 || {5} > CONS_SHOP_PRICE_MOST
        echo "SHARK ERROR: a shop price must be 0 to 99"
        err
    endif
    .byte {1}, {2}, {3}, {4}, {5}/CONS_SHOP_PRICE_DIGIT, {5}%CONS_SHOP_PRICE_DIGIT
    ENDM
;;;;;;;;;;;;;;;;;;;;;;;
; TEXT_END text
; Goes after a line of text in kernal_announce_data.h, and fills it up to 12
; letters with spaces.
    MAC TEXT_END
    if . - {1} > CONS_ANNOUNCE_TEXT_LETTERS
        echo "SHARK ERROR: a text in kernal_announce_data.h has more than 12 letters"
        err
    endif
    .DS CONS_ANNOUNCE_TEXT_LETTERS-(. - {1}), CONS_ANNOUNCE_ASCII_SPACE
    ENDM
;;;;;;;;;;;;;;;;;;;;;;;
; PICTURE_ROW 6 bytes
; One row of kernal_announce_pictures.h, from left to right. The build reads
; that file 6 times, once for each column, and takes byte PictureColumn.
    MAC PICTURE_ROW
    if PictureColumn == 0
    .byte {1}
    endif
    if PictureColumn == 1
    .byte {2}
    endif
    if PictureColumn == 2
    .byte {3}
    endif
    if PictureColumn == 3
    .byte {4}
    endif
    if PictureColumn == 4
    .byte {5}
    endif
    if PictureColumn == 5
    .byte {6}
    endif
    ENDM
;;;;;;;;;;;;;;;;;;;;;;;
; COLUMNS_LINE graphics, bytes from one column to the next, delay
; Draws row X of 6 columns on one line, with 3 copies of both players. The
; last 3 bytes have to land while the first 3 are drawn. Ends @54.
    MAC COLUMNS_LINE
    sta WSYNC
    SLEEP CONS_ANNOUNCE_DRAW_DELAY ; (3)
    lda {1},x
    sta GRP0                ; @10
    lda {1}+{2},x
    sta GRP1                ; @17
    lda {1}+{2}*2,x
    sta GRP0                ; @24
    ldy {1}+{2}*5,x
    lda {1}+{2}*4,x
    sta TextSpare
    lda {1}+{2}*3,x
    ldx TextSpare           ; @42
    sta GRP1                ; @45, 45 or 46
    stx GRP0                ; @48
    sty GRP1                ; @51
    sta GRP0                ; @54, only to show the last byte
    ENDM
;;;;;;;;;;;;;;;;;;;;;;;
; PLAYERS_OFF
; The line under a picture or a text
    MAC PLAYERS_OFF
    sta WSYNC
    lda #CONS_ANNOUNCE_CLEAR
    sta GRP0
    sta GRP1
    sta GRP0
    ENDM
;;;;;;;;;;;;;;;;;;;;;;;
; PICTURE_BLOCK
; Draws the rows from PictureRow up to PictureEnd, 2 lines each
    MAC PICTURE_BLOCK
    ldx PictureRow
.ROW
    COLUMNS_LINE Picture_0, CONS_PAGE_SIZE
    ldx PictureRow
    COLUMNS_LINE Picture_0, CONS_PAGE_SIZE
    inc PictureRow
    ldx PictureRow
    cpx PictureEnd
    bne .ROW                ; @68
    PLAYERS_OFF
    ENDM
;;;;;;;;;;;;;;;;;;;;;;;
; TEXT_BLOCK graphics
; Draws the 6 columns of a line of text
    MAC TEXT_BLOCK
    ldy #CONS_ANNOUNCE_TEXT_LAST_LINE
    sty TextLine
    ldx TextRow,y
.LINE
    COLUMNS_LINE {1}, CONS_ANNOUNCE_TEXT_ROWS
    dec TextLine
    bmi .DONE
    ldy TextLine
    ldx TextRow,y
    bpl .LINE               ; @71, always
.DONE
    PLAYERS_OFF
    ENDM
