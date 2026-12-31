;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
; THE SHARK of the encounter kernal, swimming to the right
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
; Change it any way you like. 7 rows of 10 blocks, 1 = shark, 0 = water. The
; game flips it to swim left.
; It is drawn with the playfield, so a block is 4 pixels wide and 2 lines
; tall. The top row comes first.
; Only SHARK_ROW lines go in this file.
    SHARK_ROW %0001100000
    SHARK_ROW %1000111000
    SHARK_ROW %1101111110
    SHARK_ROW %0111111111
    SHARK_ROW %1101111100
    SHARK_ROW %1000111110
    SHARK_ROW %0001100000
