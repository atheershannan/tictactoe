# buildroot – patch for the course Buildroot

## Source of the patch

The patch applies to the Buildroot tree we received in the course: `rpi-buildroot-2026.08`
(Buildroot 2026.08 with `configs/trn_raspberrypi5_defconfig` and `board/raspberrypi5/logtel-overlay`).
It was created with `git format-patch` against that tree as received.

It adds only build instructions – no `output/` or `dl/`:

| File | Change |
| --- | --- |
| `package/Config.in` | One line: the package in the *Games* menu |
| `package/tictactoe/Config.in` | Package option; selects libgpiod |
| `package/tictactoe/tictactoe.mk` | Generic package: source from this GitHub repository, builds `src/` |
| `board/tictactoe/config_5.txt` | The course `config_5.txt` plus `dtparam=spi=on` |
| `board/tictactoe/rootfs-overlay/etc/init.d/S30spi` | Loads `spi-dw-mmio` and `spidev` at boot |
| `board/tictactoe/rootfs-overlay/etc/init.d/S99monit` | Starts monit at boot |
| `board/tictactoe/rootfs-overlay/etc/monitrc` | monit starts the game and restarts it if it stops |
| `configs/tictactoe_rpi5_defconfig` | `trn_raspberrypi5_defconfig` + our overlay, `config_5.txt`, the package and monit |

## Apply and build

```
cd rpi-buildroot-2026.08
patch -p1 < /path/to/0001-tictactoe-add-Smart-Tic-Tac-Toe-package-board-files-.patch
make tictactoe_rpi5_defconfig
make
```

(`git am` works too if the tree is a git repository.)

## Development without pushing to GitHub

Put this line in `local.mk` at the top of the Buildroot tree, then `make tictactoe-rebuild`:

```
TICTACTOE_OVERRIDE_SRCDIR = /path/to/tictactoe
```

## Verified

Checked against the original course archive `rpi-buildroot-2026.08.tar.gz`:
`patch -p1 --dry-run` applies all 8 files, and `configs/trn_raspberrypi5_defconfig`
and `board/raspberrypi5/` are unchanged (only a local Wi-Fi setting differs, which is not part of the patch).
