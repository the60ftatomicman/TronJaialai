;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
; THE DIVER of the encounter kernal, swimming to the right
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
; Change it any way you like. 2 pictures of 14 rows, shown in turn while the
; diver swims. The game flips them to swim left.
; A dot is 2 pixels wide and 1 line tall, which makes it about 3 times as
; wide as it is tall. The top row comes first.
; Only DIVER_ROW lines go in this file, the build reads it more than once.
; The shot leaves from the 2 rows that CONS_SHOT_ROW picks.

; Picture 1, legs apart. The diver floats with this one
    DIVER_ROW %00111100
    DIVER_ROW %01111100
    DIVER_ROW %00111100
    DIVER_ROW %00000010
    DIVER_ROW %00000111
    DIVER_ROW %10011111
    DIVER_ROW %11011101
    DIVER_ROW %11111101
    DIVER_ROW %01111111
    DIVER_ROW %01111100
    DIVER_ROW %11111100
    DIVER_ROW %11001100
    DIVER_ROW %10001111
    DIVER_ROW %00000111

; Picture 2, legs together
    DIVER_ROW %00111100
    DIVER_ROW %01111100
    DIVER_ROW %00111100
    DIVER_ROW %00000010
    DIVER_ROW %00000111
    DIVER_ROW %00011111
    DIVER_ROW %00111101
    DIVER_ROW %11111101
    DIVER_ROW %11111111
    DIVER_ROW %01111100
    DIVER_ROW %00111100
    DIVER_ROW %11101100
    DIVER_ROW %10001111
    DIVER_ROW %00000111
