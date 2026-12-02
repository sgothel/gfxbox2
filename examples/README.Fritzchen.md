# Fritzchen
Fritzchen is a labyrinth game.

## Objective
Score more points than your opponent. That is:
- Tick the other player, or hit them with the ball
- Don't get ticked, or hit by the ball
- In single-player mode, outsmart Erna and get her to walk back into the house.

## Keyboard Layout

For controlling Erna in two-player mode, and Fritzchen, the following keyboard layout applies.

 Fritzchen       | Erna            | Function               |
 :---------------|:----------------|:-----------------------|
 Cursor-Up       | W               | Up                     |
 Cursor-Down     | S               | Down                   |
 Cursor-Left     | A               | Left                   |
 Cursor-Right    | D               | Right                  |
 R-Shift         | L-Shift         | Run                    |
 R-Ctrl          | L-Ctrl          | Throw ball             |

## Erna Modes

Erna has several modes. In two-player mode, the ticker role switches every 30 seconds.

In single-player mode, the automation takes over for Erna, and Erna has two additional modes.

 Mode                 | Color  | Note          | Erna behavior in 1-player mode | Duration |
 :---------------------|:--------|:--------------|:------------------------------ | -------:|
 Fritzchen ticker      | Pink    | 1 + 2 players | Moves away from Fritzchen      | 30s     |
 Erna ticker           | Red     | 1 + 2 players | Chases Fritzchen               | 30s     |
 Erna random movement  | Black   | 1 player      | Random direction change        | 15s     |
 Erna random target    | Black   | 1 player      | Walks to a random target       | 10s     |

## Rules

### General
Both players can score points when they
- hit the other player with a ball
- tick the other player while being the ticker.

 Event            | Points |
 :---------------|-------:|
 Ball hit         |     10 |
 Ticked           |    400 |

### Single-player

In single-player mode, the automation takes over for Erna.

Fritzchen can earn additional points by driving Erna into the house area.

 Event             | Points |
 :-----------------|-------:|
 Erna ticker       |    100 |
 Random mode       |   1000 |
 Fritzchen ticker  |  10000 |

Only Erna is allowed to enter the house area.
