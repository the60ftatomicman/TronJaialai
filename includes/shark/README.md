# Shark RAM map

The 2600 has 128 bytes of RAM, $80 to $FF. The stack shares it and grows down from $FF.
Update this file whenever a variable is added, moved or resized.
The variables are declared in `shark.a`. The build also lists every address in `bin/shark.a.sym`.

The kernals share the same RAM and only one runs at a time, so each one can use all of it. The gameplay kernals keep the first 10 bytes for what has to stay when the game goes from one to the other. Going back to the title clears all RAM.

| Kernal | Bank | Data file |
|---|---|---|
| `kernal_title` | 0 | `kernal_title_data.h` |
| `kernal_explore` | 1 | `kernal_explore_data.h` (sprites and tables), `kernal_explore_map.h` (the map) |
| `kernal_encounter` | 2 | `kernal_encounter_diver.h` (the diver), `kernal_encounter_shark.h` (the shark), `kernal_encounter_shell.h` (the shell), `kernal_encounter_data.h` (tables), `kernal_encounter_map.h` (the sea floor) |
| `kernal_announce` | 3 | `kernal_announce_data.h` (words, colors, letters), `kernal_announce_pictures.h` (the pictures) |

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

## Kept by all gameplay kernals

| Address | Bytes | Variable | Use |
|---|---|---|---|
| $80-$81 | 2 | `RandomLow`, `RandomHigh` | Random number, started from the title's counters |
| $82 | 1 | `PlayerX` | Left edge of the player on the screen in pixels, 0-152 |
| $83 | 1 | `PlayerY` | Top edge of the player in steps of 2 lines, 0-77 |
| $84 | 1 | `PlayerDirection` | 0 up, 1 down, 2 left, 3 right |
| $85 | 1 | `Camera` | How far the view is panned, 0-10, 2 blocks each |
| $86 | 1 | `ShellsTens` | Left digit next to SHELLS, 0-9 |
| $87 | 1 | `ShellsOnes` | Right digit next to SHELLS, 0-9 |
| $88 | 1 | `PlayerLook` | 2 left, 3 right, picks the sprite. Up and down leave it as it is |
| $89 | 1 | `Gear` | What the player owns, one bit each. Bit 0 = tracker, bit 1 = submersible, bits 2 to 7 are free |

## kernal_explore

A map of 60 by 21 blocks, seen from above, 168 lines tall. Under it are a gap, a red line and free space, 24 lines together. The last 5 of them hold SHELLS and 2 digits, drawn with both players. A pulse, drawn with the ball, crosses the red line and beeps in the middle. The red line and the pulse only show when the player owns the tracker, bit 0 of `Gear`. It tracks a hidden target, placed on a random open spot when the screen loads: the nearer the player, the faster it goes and the more often it comes. The ranges and speeds are in `shark_constants.h`. The screen shows 40 blocks at a time and pans 2 blocks at a time. One shop from the list `Shops` in `kernal_explore_data.h` is open: the first one with gear the player does not own. Pressing the button right next to it buys the gear for its price, taken from `ShellsTens` and `ShellsOnes`. With too few shells `kernal_announce` says how many are missing. It is drawn with player 1, and is gone while the hunter is out.

Edit the map in `kernal_explore_map.h` and the four player sprites in `kernal_explore_data.h`. The colors, speed, starting spot and panning are under `kernal_explore` in `shark_constants.h`. Keep the starting spot clear of walls.

After a random time it goes to `kernal_encounter`, on the first frame where the player moves. While the tracker is at the critical speed or the hunter is out, the clock stands still and the switch waits.

When the player has been in the closest range for `CONS_EXPLORE_HUNTER_WAIT` seconds without a break, the hunter comes from the edge of the screen behind the player and goes straight for it, over walls. The switch to `kernal_encounter` comes when they touch. Before every switch the map stands still for `CONS_EXPLORE_FREEZE_SECONDS` seconds. The hunter is player 1, which also draws half of SHELLS further down. Its four sprites are in `kernal_explore_data.h`. The game comes back through `kernal_explore_return`, which starts everything over except the kept variables.

Uses 100 bytes for variables, 10 of them the kept ones above, and 6 for the stack, 22 are free.

| Address | Bytes | Variable | Use |
|---|---|---|---|
| $8A | 1 | `ShopAnnounce` | What to announce about the shop, 0 = nothing. `kernal_announce` reads it as `AnnounceNew` |
| $8B | 1 | `ShopShortTens` | Shells left after buying. Below 0 when the player is short. `kernal_announce` reads it as `AnnounceShortTens` |
| $8C | 1 | `ShopShortOnes` | The ones of it, 0-9. Read as `AnnounceShortOnes` |
| $8D | 1 | `FireHistory` | The fire button, bit 0 = now, bit 1 = the frame before, 0 = pressed |
| $8E | 1 | `PlayerHeld` | Joystick directions held on the last frame |
| $8F | 1 | `PlayerTimer` | Frames until the next step |
| $90 | 1 | `TryX` | Where the player wants to go |
| $91 | 1 | `TryY` | Where the player wants to go |
| $92 | 1 | `ChecksLeft` | Points still to compare with the map |
| $93 | 1 | `ColumnBit` | Bit of the map byte to look at |
| $94 | 1 | `NextGraphic` | Next line of the player. Holds X while the map is being read |
| $95-$96 | 2 | `SpritePointer` | Sprite for the direction, moved to the player's height |
| $97-$98 | 2 | `MaskPointer` | Hides the lines above and below the player |
| $99-$9A | 2 | `LeftPF0` | Map column for the left PF0. Also used to look for walls |
| $9B-$9C | 2 | `LeftPF1` | Map column for the left PF1 |
| $9D-$9E | 2 | `LeftPF2` | Map column for the left PF2 |
| $9F-$A0 | 2 | `RightPF0` | Map column for the right PF0 |
| $A1-$A2 | 2 | `RightPF1` | Map column for the right PF1 |
| $A3-$A4 | 2 | `RightPF2` | Map column for the right PF2 |
| $A5 | 1 | `PulseTimer` | Frames since the last pulse started |
| $A6 | 1 | `PulseX` | Pixel the pulse is at, 0-159 |
| $A7 | 1 | `PulseReach` | Lines the pulse reaches from the red line plus 1, 0 = no pulse |
| $A8 | 1 | `PulseSpeed` | Row of the speed table, 0-5. Set from the distance to the target |
| $A9 | 1 | `PulsePath` | How far across the pulse is, 0-59, 60 or more = done |
| $AA | 1 | `PulseFraction` | 1/256 parts of `PulsePath` |
| $AB | 1 | `BeepTimer` | Frames of beep left |
| $AC | 1 | `TargetX` | Left edge of the target in pixels from the left of the map, 0-232 |
| $AD | 1 | `TargetY` | Top edge of the target in steps of 2 lines, 255 = not picked yet |
| $AE | 1 | `TargetDistance` | From the player to the target in pixels, 255 = that far or more |
| $AF-$B3 | 5 | `ShellsRow` | Both digits put together, 5 rows. Built again on each frame |
| $B4 | 1 | `WaterTimer` | Frames until the next band of water changes |
| $B5-$C9 | 21 | `OceanColor` | Background color behind each map row |
| $CA | 1 | `ExploreSeconds` | Seconds until `kernal_encounter`, 0 = go there at the next move |
| $CB | 1 | `ExploreFrames` | Frames left of this second |
| $CC | 1 | `PlayerMoved` | Not 0 when the player or the view moved on this frame |
| $CD | 1 | `HunterSeconds` | Seconds in the closest range until the hunter comes, 0 = it is out |
| $CE | 1 | `HunterFrames` | Frames left of this second |
| $CF | 1 | `HunterX` | Left edge of the hunter on the screen in pixels, 0-152. The open shop uses this and the next 2 until the hunter comes |
| $D0 | 1 | `HunterY` | Top edge of the hunter in steps of 2 lines, 84 = below the map, out of sight |
| $D1 | 1 | `HunterDirection` | 0 up, 1 down, 2 left, 3 right, picks its sprite, 4 = it is the shop |
| $D2-$D3 | 2 | `HunterPointer` | Sprite for the direction, moved to the hunter's height |
| $D4-$D5 | 2 | `HunterMask` | Hides the lines above and below the hunter |
| $D6 | 1 | `DrawRow` | Map row being drawn |
| $D7 | 1 | `DrawStep` | Step from the top being drawn, 2 lines each |
| $D8-$DD | 6 | `RowPF` | The 6 playfield bytes of that row, left to right |
| $DE | 1 | `FreezeSeconds` | Seconds until the encounter with everything standing still, 0 = not frozen |
| $DF | 1 | `FreezeFrames` | Frames left of this second |
| $E0 | 1 | `PlayerShowY` | Where the player is drawn: `PlayerY`, or 1 step higher while the boat bobs up |
| $E1 | 1 | `BobTimer` | Frames until it bobs the other way |
| $E2 | 1 | `BobUp` | 1 = up, 0 = down |
| $E3 | 1 | `LineColor` | Color of the red line. Without the tracker it is the color of the space below |
| $E4-$F9 | 22 | free | |
| $FA-$FF | 6 | stack | Three return addresses, for `kernal_explore_read_joystick`, `kernal_explore_check_walls` and `kernal_explore_read_map` |

## kernal_encounter

A pool of water seen from the side, 192 lines. The sea floor and the sharks are drawn with the playfield, 1 shark in each band of 16 lines, 9 bands. The diver is drawn with player 0 at double width, the shot with missile 0 and the shell with player 1. Missile 1 and the ball are free. Touching the shell adds 1 to SHELLS. There are 2 kinds: when the time on the map ran out it has the bands of sharks, and when the hunter caught the player it has only 1 shark, 3 times as tall and at any height. The kind comes from `HunterSeconds` of the map. Touching a shark sets SHELLS to 00 and ends the encounter. It goes back to the map after `CONS_ENCOUNTER_SECONDS`, 60 now. The colors, speeds and time are under `kernal_encounter` in `shark_constants.h`.

Uses 86 bytes for variables, 10 of them the kept ones above, and 6 for the stack, 36 are free.

| Address | Bytes | Variable | Use |
|---|---|---|---|
| $8A | 1 | `EncounterSeconds` | Seconds until the game goes back to the map |
| $8B | 1 | `EncounterFrames` | Frames left of this second |
| $8C | 1 | `DiverX` | Left edge of the diver in pixels, 1-144 |
| $8D | 1 | `DiverY` | Top edge in steps of 2 lines, 0-86 |
| $8E | 1 | `DiverDirection` | 0 up, 1 down, 2 left, 3 right |
| $8F | 1 | `DiverLook` | 2 left, 3 right, flips its sprite. Up and down leave it as it is |
| $90 | 1 | `DiverHeld` | Joystick directions held on the last frame |
| $91 | 1 | `DiverTimer` | Frames until the next step |
| $92 | 1 | `DiverFire` | The fire button, bit 0 = now, bit 1 = the frame before, 0 = pressed |
| $93 | 1 | `DiverFrame` | 0 or 1, which of the 2 swimming pictures |
| $94 | 1 | `DiverKick` | Frames until the other picture |
| $95-$96 | 2 | `DiverPointer` | Sprite, moved to the diver's height. Its 1st, 3rd, 5th line and so on |
| $97-$98 | 2 | `DiverPointer2` | The lines between them |
| $99 | 1 | `ShotX` | Left edge of the shot in pixels, 0-156 |
| $9A | 1 | `ShotAbove` | The step above the shot, 255 = there is no shot |
| $9B | 1 | `ShotLook` | 2 left, 3 right, the way it goes |
| $9C | 1 | `ShotRow` | `ShotAbove`, counted from the band that is drawn |
| $9D | 1 | `SharkBand` | The band that is drawn, 8 = the top one |
| $9E-$9F | 2 | `ShellPointer` | Sprite, moved to the shell's height |
| $A0 | 1 | `ShellX` | Left edge of the shell in pixels, 0-152 |
| $A1 | 1 | `ShellY` | Top edge in steps of 2 lines, 96 = there is no shell |
| $A2 | 1 | `ShellTimer` | Frames until it sinks 1 step |
| $A3 | 1 | `SharkTouch` | bit 7 = a shark touched the diver on the last screen |
| $A4 | 1 | `EncounterKind` | 0 = the bands of sharks, 255 = the hunter. The rows below depend on it |
| $A5-$B0 | 12 | `SharkPointers` | Bands: The shark of the band in PF0, PF1 and PF2, left half and then right half |
| $B1-$B9 | 9 | `SharkPlaces` | Bands: Where each shark is, 0-50 swimming right, 54-104 swimming left. A taller floor has fewer bands, so this and the next one get shorter |
| $BA-$C2 | 9 | `SharkTimers` | Bands: Frames until each shark moves on |
| $A5-$CE | 42 | `HuntRows` | Hunter: the shark in PF0, PF1 and PF2, left half and then right half, each from its last row up |
| $CF | 1 | `HuntPlace` | Hunter: where it is, the same numbers as `SharkPlaces` |
| $D0 | 1 | `HuntTimer` | Hunter: frames until it comes, 0 = it is swimming |
| $D1 | 1 | `HuntTop` | Hunter: its top edge in steps of 2 lines, 1-49 |
| $D2 | 1 | `HuntRow` | Hunter: the row that is drawn, the last one is 0 |
| $D3 | 1 | `HuntLimit` | Hunter: the step where the shark begins |
| $D4-$D5 | 2 | `HuntPointer` | Hunter: what goes to `HuntRows` |
| $D6-$F9 | 36 | free | |
| $FA-$FF | 6 | stack | Return addresses, such as for `kernal_encounter_move_sharks`, `kernal_encounter_wait_shark` and `kernal_encounter_turn_random` |

## kernal_announce

Shows one announcement for 10 seconds, a picture and 2 lines of text, and goes back to the map, or earlier when the fire button is pressed. Any gameplay kernal can use it: put a `CONS_ANNOUNCE_` number in `AnnounceNew` and 0 in `AnnounceShortTens`, and jump to `CONS_SWITCH_TO_ANNOUNCE`. How to add one is under `kernal_announce` in `shark_constants.h`.

Uses 87 bytes for variables, 10 of them the kept ones above, and 4 for the stack, 37 are free.

| Address | Bytes | Variable | Use |
|---|---|---|---|
| $8A | 1 | `AnnounceNew` | Which announcement to show, from 1. The kernal before sets it |
| $8B | 1 | `AnnounceShortTens` | 0 or more = a normal announcement, below 0 = the player is short of shells. The kernal before sets it. Then a letter of the number |
| $8C | 1 | `AnnounceShortOnes` | The ones of it, and then a letter of the number |
| $8D | 1 | `AnnounceFire` | The fire button, bit 0 = now, bit 1 = the frame before, 0 = pressed |
| $8E | 1 | `AnnounceSeconds` | Seconds until the game goes back to the map |
| $8F | 1 | `AnnounceFrames` | Frames left of this second |
| $90-$91 | 2 | `TextPointer` | The letters to turn into graphics |
| $92 | 1 | `TextIndex` | The letter after this pair |
| $93 | 1 | `TextEnd` | The letter after the last |
| $94 | 1 | `TextLeft` | Row in `Font` of the left letter of a pair |
| $95 | 1 | `TextRight` | Row in `Font` of the right letter |
| $96 | 1 | `TextRowsLeft` | Rows of the pair left to do |
| $97 | 1 | `TextLine` | Lines left to draw |
| $98 | 1 | `PictureRow` | Picture row being drawn |
| $99 | 1 | `PictureEnd` | The row after the last |
| $9A | 1 | `TextSpare` | Holds a byte for a moment |
| $9B-$B8 | 30 | `TextFirst` | Graphics of the 1st line of text, 6 columns of 5 rows |
| $B9-$D6 | 30 | `TextSecond` | Graphics of the 2nd line |
| $D7-$FB | 37 | free | |
| $FC-$FF | 4 | stack | Two return addresses, for `kernal_announce_build_text` and `kernal_announce_find_letter` |
