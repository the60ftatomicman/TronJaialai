;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
; Data for the announce kernal of shark.a
; Needs shark_constants.h and shark_macros.h included first
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
; THE WORDS, 2 lines for each announcement, up to 12 letters each: A to Z,
; 0 to 9 and spaces. Put spaces in front to move a word to the middle. Keep
; the TEXT_END lines. The pictures are in kernal_announce_pictures.h.
Announce_1_Line_1
    .byte "YOU ACQUIRED"
    TEXT_END Announce_1_Line_1
Announce_1_Line_2
    .byte "  TRACKER"
    TEXT_END Announce_1_Line_2
Announce_2_Line_1
    .byte "YOU ACQUIRED"
    TEXT_END Announce_2_Line_1
Announce_2_Line_2
    .byte "SUBMERSIBLE"
    TEXT_END Announce_2_Line_2
;;;;;;;;;;;;;;;;;;;;;;;
; THE WORDS when the player has too few shells for the item. They come with
; the picture of the item. The ## show how many shells are missing.
Announce_Short_Line_1
    .byte "YOU NEED ##"
    TEXT_END Announce_Short_Line_1
Announce_Short_Line_2
    .byte "MORE SHELLS"
    TEXT_END Announce_Short_Line_2
; The same when only 1 is missing
Announce_Short_1_Line_1
    .byte "YOU NEED ##"
    TEXT_END Announce_Short_1_Line_1
Announce_Short_1_Line_2
    .byte "MORE SHELL"
    TEXT_END Announce_Short_1_Line_2
;;;;;;;;;;;;;;;;;;;;;;;
; THE COLORS of the pictures, one for each announcement
Announce_Color
    .byte $C8               ; the tracker, green
    .byte $1A               ; the submersible, yellow
Announce_Color_End
;;;;;;;;;;;;;;;;;;;;;;;
; THE LETTERS, 3 pixels wide and 5 rows tall. Each one is there twice, for
; the left and the right half of a byte.
Font
    ; space
    .byte %00000000
    .byte %00000000
    .byte %00000000
    .byte %00000000
    .byte %00000000
    ; 0
    .byte %11101110
    .byte %10101010
    .byte %10101010
    .byte %10101010
    .byte %11101110
    ; 1
    .byte %01000100
    .byte %11001100
    .byte %01000100
    .byte %01000100
    .byte %11101110
    ; 2
    .byte %11101110
    .byte %00100010
    .byte %11101110
    .byte %10001000
    .byte %11101110
    ; 3
    .byte %11101110
    .byte %00100010
    .byte %01100110
    .byte %00100010
    .byte %11101110
    ; 4
    .byte %10101010
    .byte %10101010
    .byte %11101110
    .byte %00100010
    .byte %00100010
    ; 5
    .byte %11101110
    .byte %10001000
    .byte %11101110
    .byte %00100010
    .byte %11101110
    ; 6
    .byte %11101110
    .byte %10001000
    .byte %11101110
    .byte %10101010
    .byte %11101110
    ; 7
    .byte %11101110
    .byte %00100010
    .byte %00100010
    .byte %01000100
    .byte %01000100
    ; 8
    .byte %11101110
    .byte %10101010
    .byte %11101110
    .byte %10101010
    .byte %11101110
    ; 9
    .byte %11101110
    .byte %10101010
    .byte %11101110
    .byte %00100010
    .byte %11101110
    ; A
    .byte %01000100
    .byte %10101010
    .byte %11101110
    .byte %10101010
    .byte %10101010
    ; B
    .byte %11001100
    .byte %10101010
    .byte %11001100
    .byte %10101010
    .byte %11001100
    ; C
    .byte %01100110
    .byte %10001000
    .byte %10001000
    .byte %10001000
    .byte %01100110
    ; D
    .byte %11001100
    .byte %10101010
    .byte %10101010
    .byte %10101010
    .byte %11001100
    ; E
    .byte %11101110
    .byte %10001000
    .byte %11001100
    .byte %10001000
    .byte %11101110
    ; F
    .byte %11101110
    .byte %10001000
    .byte %11001100
    .byte %10001000
    .byte %10001000
    ; G
    .byte %01100110
    .byte %10001000
    .byte %10101010
    .byte %10101010
    .byte %01100110
    ; H
    .byte %10101010
    .byte %10101010
    .byte %11101110
    .byte %10101010
    .byte %10101010
    ; I
    .byte %11101110
    .byte %01000100
    .byte %01000100
    .byte %01000100
    .byte %11101110
    ; J
    .byte %00100010
    .byte %00100010
    .byte %00100010
    .byte %10101010
    .byte %01000100
    ; K
    .byte %10101010
    .byte %10101010
    .byte %11001100
    .byte %10101010
    .byte %10101010
    ; L
    .byte %10001000
    .byte %10001000
    .byte %10001000
    .byte %10001000
    .byte %11101110
    ; M
    .byte %10101010
    .byte %11101110
    .byte %11101110
    .byte %10101010
    .byte %10101010
    ; N
    .byte %11001100
    .byte %10101010
    .byte %10101010
    .byte %10101010
    .byte %10101010
    ; O
    .byte %01000100
    .byte %10101010
    .byte %10101010
    .byte %10101010
    .byte %01000100
    ; P
    .byte %11001100
    .byte %10101010
    .byte %11001100
    .byte %10001000
    .byte %10001000
    ; Q
    .byte %01000100
    .byte %10101010
    .byte %10101010
    .byte %11001100
    .byte %01100110
    ; R
    .byte %11001100
    .byte %10101010
    .byte %11001100
    .byte %10101010
    .byte %10101010
    ; S
    .byte %01100110
    .byte %10001000
    .byte %01000100
    .byte %00100010
    .byte %11001100
    ; T
    .byte %11101110
    .byte %01000100
    .byte %01000100
    .byte %01000100
    .byte %01000100
    ; U
    .byte %10101010
    .byte %10101010
    .byte %10101010
    .byte %10101010
    .byte %11101110
    ; V
    .byte %10101010
    .byte %10101010
    .byte %10101010
    .byte %10101010
    .byte %01000100
    ; W
    .byte %10101010
    .byte %10101010
    .byte %11101110
    .byte %11101110
    .byte %10101010
    ; X
    .byte %10101010
    .byte %10101010
    .byte %01000100
    .byte %10101010
    .byte %10101010
    ; Y
    .byte %10101010
    .byte %10101010
    .byte %01000100
    .byte %01000100
    .byte %01000100
    ; Z
    .byte %11101110
    .byte %00100010
    .byte %01000100
    .byte %10001000
    .byte %11101110
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
; The tables below make the kernal work. No need to change them.
;;;;;;;;;;;;;;;;;;;;;;;
AnnounceText_Low            ; the 1st letter of each announcement
AnnounceNow SET 0
    REPEAT CONS_ANNOUNCE_COUNT
    .byte <(Announce_1_Line_1+AnnounceNow*CONS_ANNOUNCE_TEXT_LETTERS*2)
AnnounceNow SET AnnounceNow+1
    REPEND
AnnounceText_High
AnnounceNow SET 0
    REPEAT CONS_ANNOUNCE_COUNT
    .byte >(Announce_1_Line_1+AnnounceNow*CONS_ANNOUNCE_TEXT_LETTERS*2)
AnnounceNow SET AnnounceNow+1
    REPEND
AnnouncePicture             ; the 1st row of each picture
AnnounceNow SET 0
    REPEAT CONS_ANNOUNCE_COUNT
    .byte AnnounceNow*CONS_ANNOUNCE_PICTURE_ROWS
AnnounceNow SET AnnounceNow+1
    REPEND
; Row of the letters on each line, bottom line first
TextRow
TextRowNow SET CONS_ANNOUNCE_TEXT_ROWS-1
    REPEAT CONS_ANNOUNCE_TEXT_ROWS
    .DS CONS_ANNOUNCE_ROW_LINES, TextRowNow
TextRowNow SET TextRowNow-1
    REPEND
TextRow_End
    if >TextRow != >(TextRow_End-1)
        echo "SHARK ERROR: TextRow crosses a page, which disturbs the text"
        err
    endif
; The pictures, a page for each column
    align CONS_PAGE_SIZE
Picture_0
PictureColumn SET 0
    include "./includes/shark/kernal_announce_pictures.h"
    align CONS_PAGE_SIZE
Picture_1
PictureColumn SET 1
    include "./includes/shark/kernal_announce_pictures.h"
    align CONS_PAGE_SIZE
Picture_2
PictureColumn SET 2
    include "./includes/shark/kernal_announce_pictures.h"
    align CONS_PAGE_SIZE
Picture_3
PictureColumn SET 3
    include "./includes/shark/kernal_announce_pictures.h"
    align CONS_PAGE_SIZE
Picture_4
PictureColumn SET 4
    include "./includes/shark/kernal_announce_pictures.h"
    align CONS_PAGE_SIZE
Picture_5
PictureColumn SET 5
    include "./includes/shark/kernal_announce_pictures.h"
Picture_End
    if Picture_End-Picture_5 != CONS_ANNOUNCE_COUNT*CONS_ANNOUNCE_PICTURE_ROWS
        echo "SHARK ERROR: kernal_announce_pictures.h must have 32 PICTURE_ROW lines for each announcement"
        err
    endif
    if Announce_Color_End-Announce_Color != CONS_ANNOUNCE_COUNT || Announce_Short_Line_1-Announce_1_Line_1 != CONS_ANNOUNCE_COUNT*CONS_ANNOUNCE_TEXT_LETTERS*2
        echo "SHARK ERROR: kernal_announce_data.h must have 2 lines of text and 1 color for each announcement"
        err
    endif
