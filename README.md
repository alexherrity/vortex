# VORTEX

**Seven seconds till sundown.** Catch the sun twice. Keep it moving through the gold beacons to buy more time. When the road folds into a planet, turn one hemisphere with the shoulder buttons and send a second sun back along your path.

[Play now](https://vortex.alexherrity.com/player) · [Download the SNES ROM](https://vortex.alexherrity.com/data/worlds.sfc) · [Watch the TV spot](https://vortex.alexherrity.com/teaser.mp4) · [Magazine ad](VORTEX.pdf)

![Three views of the Mode 7 playfield](data/0.png) ![Bent surface](data/2.png) ![Divided planet](data/5.png)

**Super NES · NTSC · One player · 60 stages · Five worlds · 8 KiB battery save**

## First flight

Press **Start** for Sun Run, then hold **A** and steer the white ring into the sun. Keep holding as it swings back. Carry it through the hollow gold frames. A small blue diamond marks a beacon you already lit. Release **A** to throw. Press down then Start at the title for untimed Free Dive.

| SNES | Keyboard | Action |
| --- | --- | --- |
| D-pad | Arrows | Steer and aim |
| A | Z | Launch, pull, carry and release |
| B | X | Flip from Chapter 3 |
| L / R | Q / E | Bend the road or turn a hemisphere |
| Y | S | Opening at the title, echo on a planet, retry after a clear |
| X | A | Toggle music |
| Start | Enter | Confirm, pause and resume |
| Select | V | Help at the title or return to title |

On a phone, tap the picture to start. Slide one thumb around the D-pad while holding A with the other. Rotate the phone to move the buttons beside the picture. **How to play** pauses the emulator.

## Build from source

The [cartridge source](source/worlds) includes the 65816 program, original graphics and music generators, SPC700 driver, and level data. The [browser player](source/web) runs the same 4 MiB LoROM through Snes9x. The cartridge handles all gameplay and rendering.

From a fresh clone on macOS with Python 3.12, Make, a C compiler, curl, tar and shasum, run

```sh
make -C source tools
make -C source verify
```

The first command downloads the checksum-pinned cc65 V2.19 source and builds ca65 and ld65 locally. The second builds `source/dist/worlds.sfc`, compares every byte to [the release cartridge](data/worlds.sfc), checks the digest and reconstructs the two HTML pages in `source/build/site/` using the existing media manifest. For a modified ROM, use `make -C source` by itself. Verification deliberately fails when a build differs from the release.

Edition 3.2.2 SHA-256 is `ea70b7b954df8a6bf37fdb9180d47d4b17b4f00e391f85c859e9058ae9e0006c`.

## How the world bends

* [forge.py](source/worlds/forge.py) samples inverse transforms across a strip 384 lines high. The game moves a 224-line viewport through it. The spiral uses three coefficient streams, with the fourth sharing the first. The player can move the focal point while changing the spin.
* [planets.py](source/worlds/planets.py) and [sky.inc](source/worlds/sky.inc) split a single Mode 7 background at row 112. A different pose can feed each half. The echo takes the last 128 samples of motion and plays them backward while the rest of the world moves forward.
* [main.s](source/worlds/main.s) publishes raster tables and sprites. [budget.inc](source/worlds/budget.inc) protects important markers when too many objects would land on one scanline.
* [map.py](source/worlds/map.py) and [script.py](source/worlds/script.py) compile the campaign. [score.py](source/worlds/score.py), [sound.py](source/worlds/sound.py) and [brr.py](source/depth/brr.py) generate the music, sample bank and audio program.

## Replay and local play

With a Snes9x libretro library matching your Python architecture, run the optional [80,948-frame controller recording](source/tests/replay.json). The harness checks the ending and campaign counters through read-only observations. It supplies only joypad input.

```sh
make -C source replay CORE=/absolute/path/to/snes9x_libretro.dylib
```

For the web edition run `python3.12 -m http.server 8080 --bind 127.0.0.1` at the repository root and open [the local player](http://127.0.0.1:8080/player.html). The web player uses [EmulatorJS and Snes9x](data/SOURCES.txt). Their [EmulatorJS](data/LICENSE) and [Snes9x](data/SNES9X-LICENSE.txt) license notices are included.
