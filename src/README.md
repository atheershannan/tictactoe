# src – application source

One module per `.c` / `.h` pair. The game logic (`game_fsm`, `rules`, `ai`, `leds`, `debounce`) has no hardware calls and is unit-tested on the PC.

| Module | Responsibility |
| --- | --- |
| `main` | Start-up, syslog, memory locking, the two threads, clean shutdown |
| `game` | Logic thread (SCHED_FIFO 60): events → state machine → LEDs → latency |
| `scanner` | Scan thread (SCHED_FIFO 80): reads the inputs every 10 ms, debounces, pushes events |
| `debounce` | Accepts a change after 3 identical readings |
| `evq` | Event queue between the threads (mutex + condition variable) |
| `rt` | Creating SCHED_FIFO threads |
| `game_fsm` | Move state machine: pending, confirm, cancel, error, game over |
| `rules` | Win and draw detection |
| `ai` | Hint: minimax with alpha-beta pruning |
| `leds` | Colours, 25 % brightness limit, square → LED chain mapping |
| `board_io` | Reed switches and buttons via libgpiod v1 |
| `ws2812_spi` | WS2812B encoding (GRB, 3 SPI bits per LED bit) and SPI write |
| `latency` | Response-time statistics to syslog |
| `timeutil.h` | CLOCK_MONOTONIC helpers |
| `tools/hwtest.c` | `tictactoe-hwtest`: inputs, leds, loop |
| `tests/` | Unit tests: T-1 (state machine), T-2 (rules and hint), T-3 (LED encoder), LED colours, debounce |

## Build

Built by Buildroot (`make tictactoe-rebuild` in the Buildroot tree). The Makefile target `all` builds `tictactoe` and `tictactoe-hwtest`.

## Unit tests on the PC

```
make test
```

Test binaries are written to `/tmp/tictactoe-tests`, so this folder stays clean.

## Pin map

Squares 1–9: GPIO 4, 5, 6, 12, 13, 16, 17, 22, 27. HINT: GPIO 23. NEW GAME: GPIO 24.
LED data: GPIO 10 (SPI0 MOSI). All inputs use the internal pull-up and a 1 kΩ series resistor; a closed switch reads LOW.
