# Shark RAM map

The 2600 has 128 bytes of RAM, $80 to $FF. The stack shares it and grows down from $FF.
Update this file whenever a variable is added, moved or resized.
The variables are declared in `shark.a`. The build also lists every address in `bin/shark.a.sym`.

## kernal_title

The title screen. Uses 80 bytes for variables and 2 for the stack, 46 are free.

| Address | Bytes | Variable | Use |
|---|---|---|---|
| $80 | 1 | `TempByte_a` | Scratch |
| $81 | 1 | `TempByte_b` | Scratch |
| $82 | 1 | `FrameCount` | Counts frames. Picks odd or even water rows to recolor |
| $83 | 1 | `RippleTimer` | Frames until RipplePhase moves |
| $84 | 1 | `RipplePhase` | Step of the ripples, moves them towards the beach. Only the low 5 bits count |
| $85 | 1 | `ShadeTimer` | Frames until ShadePhase moves |
| $86 | 1 | `ShadePhase` | Step of the dark bands, moves them towards the horizon. Only the low 5 bits count |
| $87 | 1 | `NextRow_Left` | Next water row: left edge of the sun |
| $88 | 1 | `NextRow_Right` | Next water row: right edge of the sun |
| $89 | 1 | `NextRow_Core` | Next water row: middle of the sun, PF2 |
| $8A | 1 | `NextRow_Color` | Next water row: sun color |
| $8B-$B3 | 41 | `WaterColor` | Background color of each water and beach row, horizon first |
| $B4-$C1 | 14 | `BoatRipple_Idx` | Boat line to mirror on each line of its reflection |
| $C2-$CF | 14 | `BoatRipple_Core` | Sun behind each line of the boat's reflection, PF2 |
| $D0-$FD | 46 | free | |
| $FE-$FF | 2 | stack | One return address, the subroutines don't call each other |
