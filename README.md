# Smart Tic-Tac-Toe Board

A 3×3 Tic-Tac-Toe board that senses every piece and answers with LEDs in real time.
Final project, Abra Embedded Linux Bootcamp, Q4 2026 – Atheer Shannan.

- **Sensing:** each X and O piece has a magnet; a reed switch under each square closes when a piece stands on it.
- **Feedback:** a WS2812B LED under each square. A new piece lights dimly in the player's colour (X blue, O yellow) and turns full after 1 s; an illegal action flashes red; a win flashes the winning line; a draw lights all squares white.
- **Hint:** the HINT button lights the best square for the player to move in green (minimax search).
- **Platform:** Raspberry Pi 5, Linux image built with Buildroot, application in C, started at boot.
- **Response time:** about 20.6 ms from placing a piece to the LED update (requirement: under 50 ms).

## Repository layout

| Folder | Content |
| --- | --- |
| [`src/`](src/) | Application source (C), unit tests and the hardware test tool |
| [`buildroot/`](buildroot/) | Patch that adds the package, board files and defconfig to the course Buildroot |
| [`docs/`](docs/) | Design review (PDR) and breadboard wiring |

## Build the image

```
cd rpi-buildroot-2026.08                       # the course Buildroot tree
patch -p1 < ../tictactoe/buildroot/0001-*.patch
make tictactoe_rpi5_defconfig
make
```

The package downloads its source from this repository. The result is `output/images/sdcard.img`.

## Flash and run

```
sudo dd if=output/images/sdcard.img of=/dev/sdX bs=4M status=progress conv=fsync
sudo eject /dev/sdX
```

At boot, `/etc/init.d/S30spi` loads the SPI drivers and `/etc/init.d/S99monit` starts monit, which starts the game and starts it again if it stops (checked every 5 s).
Messages and response-time statistics go to syslog (`/var/log/messages`).

| Command on the Pi | Purpose |
| --- | --- |
| `tictactoe` | The game (started automatically at boot) |
| `tictactoe-hwtest inputs` | Print the reed switches and buttons on every change |
| `tictactoe-hwtest leds` | Colour test on the first 9 LEDs |
| `tictactoe-hwtest loop` | SPI loopback test (wire pin 19 to pin 21) |

## Unit tests (on the PC)

```
cd src
make test
```

## Software tools and why they were chosen

| Tool | Used for | Why |
| --- | --- | --- |
| Buildroot (course tree, `trn_raspberrypi5_defconfig`) | The Linux image | Course platform; the game is a Buildroot package |
| libgpiod v1 (1.6) | Reading 9 reed switches and 2 buttons from `/dev/gpiochip0` | Already in the course image; character-device GPIO with pull-up bias |
| spidev (`/dev/spidev0.0`) | Driving the WS2812B LEDs | On the Pi 5 the GPIO, PWM and PCM blocks sit in the RP1 chip, so the classic `rpi_ws281x` method is only experimental there. The SPI controller produces the LED bit timing: each LED bit is sent as 3 SPI bits at 2.4 MHz |
| POSIX threads, `SCHED_FIFO`, `mlockall` | A 10 ms scan thread and a logic thread | Predictable response time under 50 ms |
| syslog | Messages and response-time statistics | Standard logger instead of writing our own, as the course recommends |
| monit | Starts the game and restarts it if it stops | Ready-made process monitor instead of writing our own watchdog, as the course recommends |
| Own C code | WS2812B encoding, move state machine, minimax hint | Small, testable on the PC without hardware |
