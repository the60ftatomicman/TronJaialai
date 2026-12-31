;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
; THE SEA FLOOR of the encounter kernal, seen from the side
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
; Change it any way you like. 40 blocks across the screen, 1 = floor, 0 =
; water. The commas only split a row into groups of 10.
; A block is 4 pixels wide and 4 lines tall. The last row is the bottom of
; the screen. The floor is only scenery, the diver and the shell go in front
; of it.
; For a taller or lower floor add or remove rows at the top, and set
; CONS_FLOOR_ROWS in shark_constants.h to match. Don't leave empty rows at
; the top, the sharks swim everywhere above the first row.
; Only FLOOR_ROW lines go in this file, the build reads it many times.
    FLOOR_ROW %1100000000,%0000000000,%0000000000,%0000000000
    FLOOR_ROW %1111000000,%0000000000,%0000000000,%0000000001
    FLOOR_ROW %1111100000,%0000000000,%0000000110,%0000000111
    FLOOR_ROW %1111110000,%0000000000,%0000001111,%0000001111
    FLOOR_ROW %1111111100,%0000000000,%0000001111,%0000111111
    FLOOR_ROW %1111111111,%0000111000,%0000011111,%1001111111
    FLOOR_ROW %1111111111,%1111111111,%0011111111,%1111111111
    FLOOR_ROW %1111111111,%1111111111,%1111111111,%1111111111
    FLOOR_ROW %1111111111,%1111111111,%1111111111,%1111111111
