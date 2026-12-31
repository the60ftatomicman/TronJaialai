# Shark RAM map

The 2600 has 128 bytes of RAM, $80 to $FF. The stack shares it and grows down from $FF.
Update this file whenever a variable is added, moved or resized.
The variables are declared in `shark.a`. The build also lists every address in `bin/shark.a.sym`.

The kernals share the same RAM and only one runs at a time, so each one can use all of it. Nothing carries over from one kernal to the next yet: going back to the title clears RAM.

| Kernal | Bank | Data file |
|---|---|---|
| `kernal_title` | 0 | `kernal_title_data.h` |
| `kernal_explore` | 1 | `kernal_explore_data.h` (sprites and tables), `kernal_explore_map.h` (the map) |

## kernal_title

The title screen. Uses 103 bytes for variables and 4 for the stack, 21 are free.

| Address | Bytes | Variable | Use |
|---|---|---|---|
| $80 | 1 | `TempByte_a` | Scratch |
| $81 | 1 | `TempByte_b` | Scratch |
| $82 | 1 | `FrameCount` | Counts frames. Picks odd or even water rows to recolor |
| $83 | 1 | `RippleTimer` | Frames until RipplePhase moves |
| $84 | 1 | `RipplePhase` | Step of the ripples, moves them towards the beach. Only the low 5 bits count |
| $85 | 1 | `ShadeTimer` | Frames until ShadePhase moves |
| $86 | 1 | `ShadePhase` | Step of the dark bands, moves them towards the horizon. Only the low 5 bits count |
| $87 | 1 | `SunShift` | Height of the sun: 0 fully up, 26 half set, 42 under the horizon |
| $88 | 1 | `SunTimer` | Frames until a held up or down moves the sun again |
| $89 | 1 | `BoatX` | Left edge of the boat, 0 to 159 |
| $8A | 1 | `BoatTimer` | Frames until a held left or right moves the boat again |
| $8B | 1 | `BoatFacing` | Value for REFP0 and REFP1: 0 facing left, 8 facing right |
| $8C | 1 | `BoatDelay_P0` | Coarse position of the boat half drawn by player 0, in delay loop passes |
| $8D | 1 | `BoatDelay_P1` | Same for player 1 |
| $8E-$8F | 2 | `SkyPointer` | Address of the sky colors for this height of the sun |
| $90 | 1 | `SunColor` | Color of the sun |
| $91 | 1 | `SunReflectColor` | Color of the sun's reflection |
| $92 | 1 | `BoatReflectColor` | Color of the boat's reflection |
| $93-$99 | 7 | `SunBand` | Sun behind the boat, PF2 for each row |
| $9A | 1 | `NextRow_Left` | Next water row: left edge of the sun |
| $9B | 1 | `NextRow_Right` | Next water row: right edge of the sun |
| $9C | 1 | `NextRow_Core` | Next water row: middle of the sun, PF2 |
| $9D | 1 | `NextRow_Color` | Next background color behind the boat's reflection |
| $9E-$C6 | 41 | `WaterColor` | Background color of each water and beach row, horizon first |
| $C7-$D6 | 16 | `BoatRipple_Idx` | Boat line to mirror on each line of water rows 0 to 7 |
| $D7-$E6 | 16 | `BoatRipple_Core` | Sun on each line of water rows 0 to 7, PF2 |
| $E7-$FB | 21 | free | |
| $FC-$FF | 4 | stack | Two return addresses, for `kernal_title_setup_boat_position` calling `kernal_title_aim_player` |

## kernal_explore

A map of 60 by 21 blocks, seen from above, 168 lines tall. Under it are a gap, a red line and free space, 24 lines together. The last 5 of them hold SHELLS and 2 digits, drawn with both players. A pulse, drawn with the ball, crosses the red line and beeps in the middle. It tracks a hidden target, placed on a random open spot when the screen loads: the nearer the player, the faster it goes and the more often it comes. The ranges and speeds are in `shark_constants.h`. The screen shows 40 blocks at a time and pans 2 blocks at a time.

Edit the map in `kernal_explore_map.h` and the four player sprites in `kernal_explore_data.h`. The colors, speed, starting spot and panning are under `kernal_explore` in `shark_constants.h`. Keep the starting spot clear of walls.

Uses 68 bytes for variables and 6 for the stack, 54 are free.

| Address | Bytes | Variable | Use |
|---|---|---|---|
| $80 | 1 | `PlayerX` | Left edge of the player on the screen in pixels, 0-152 |
| $81 | 1 | `PlayerY` | Top edge of the player in steps of 2 lines, 0-77 |
| $82 | 1 | `PlayerDirection` | 0 up, 1 down, 2 left, 3 right, also picks the sprite |
| $83 | 1 | `PlayerHeld` | Joystick directions held on the last frame |
| $84 | 1 | `PlayerTimer` | Frames until the next step |
| $85 | 1 | `Camera` | How far the view is panned, 0-10, 2 blocks each |
| $86 | 1 | `TryX` | Where the player wants to go |
| $87 | 1 | `TryY` | Where the player wants to go |
| $88 | 1 | `ChecksLeft` | Points still to compare with the map |
| $89 | 1 | `ColumnBit` | Bit of the map byte to look at |
| $8A | 1 | `NextGraphic` | Next line of the player. Holds X while the map is being read |
| $8B-$8C | 2 | `SpritePointer` | Sprite for the direction, moved to the player's height |
| $8D-$8E | 2 | `MaskPointer` | Hides the lines above and below the player |
| $8F-$90 | 2 | `LeftPF0` | Map column for the left PF0. Also used to look for walls |
| $91-$92 | 2 | `LeftPF1` | Map column for the left PF1 |
| $93-$94 | 2 | `LeftPF2` | Map column for the left PF2 |
| $95-$96 | 2 | `RightPF0` | Map column for the right PF0 |
| $97-$98 | 2 | `RightPF1` | Map column for the right PF1 |
| $99-$9A | 2 | `RightPF2` | Map column for the right PF2 |
| $9B | 1 | `PulseTimer` | Frames since the last pulse started |
| $9C | 1 | `PulseX` | Pixel the pulse is at, 0-159 |
| $9D | 1 | `PulseReach` | Lines the pulse reaches from the red line plus 1, 0 = no pulse |
| $9E | 1 | `PulseSpeed` | Row of the speed table, 0-5. Set from the distance to the target |
| $9F | 1 | `PulsePath` | How far across the pulse is, 0-59, 60 or more = done |
| $A0 | 1 | `PulseFraction` | 1/256 parts of `PulsePath` |
| $A1 | 1 | `BeepTimer` | Frames of beep left |
| $A2-$A3 | 2 | `RandomLow`, `RandomHigh` | Random number, started from the title's counters |
| $A4 | 1 | `TargetX` | Left edge of the target in pixels from the left of the map, 0-232 |
| $A5 | 1 | `TargetY` | Top edge of the target in steps of 2 lines, 255 = not picked yet |
| $A6 | 1 | `TargetDistance` | From the player to the target in pixels, 255 = that far or more |
| $A7 | 1 | `ShellsTens` | Left digit next to SHELLS, 0-9 |
| $A8 | 1 | `ShellsOnes` | Right digit next to SHELLS, 0-9 |
| $A9-$AD | 5 | `ShellsRow` | Both digits put together, 5 rows. Built again on each frame |
| $AE | 1 | `WaterTimer` | Frames until the next band of water changes |
| $AF-$C3 | 21 | `OceanColor` | Background color behind each map row |
| $C4-$F9 | 54 | free | |
| $FA-$FF | 6 | stack | Three return addresses, for `kernal_explore_read_joystick`, `kernal_explore_check_walls` and `kernal_explore_read_map` |
