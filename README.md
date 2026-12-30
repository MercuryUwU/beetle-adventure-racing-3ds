# Beetle Adventure Racing! for 3DS

> **Stable, version 1.1 (native).** The game's code is recompiled to run directly on the 3DS: around 56 fps on a New 2DS XL, with sound and save states.

![cover](images/cover.png)

## Support

Donations are very much appreciated, but never required: ☕ [ko-fi.com/mercuryuwu](https://ko-fi.com/mercuryuwu)

## Download

- [Download 1.1 (.zip, 7.2 MB)](https://github.com/MercuryUwU/beetle-adventure-racing-3ds/raw/main/downloads/BeetleAdventureRacing-3DS-1.1.zip): `.cia` for FBI and `.3dsx` for the Homebrew Launcher. Also on the [Releases page](../../releases/latest).
- [Download only the .cia (4.3 MB)](https://github.com/MercuryUwU/beetle-adventure-racing-3ds/raw/main/downloads/BeetleRecomp3DS.cia): a direct link, so it also works with FBI's *Remote Install* (scan a QR code of this link).

**No game is included.** You need your own Beetle Adventure Racing! (USA) ROM, dumped from your own cartridge (sha1 `e5ab4d226c08d22f68a2edcc48870203e67454b8`).

This replaces the old emulator-based build (3.0). The game's code is now recompiled to run directly on the 3DS (BeetleRecomp + rt64-3ds): around 56 fps on a New 2DS XL, with sound. No game files included: you need your own USA ROM.

## Install
Your 3DS needs custom firmware (Luma3DS).
1. Copy the `3ds` folder to the root of your SD card.
2. Put your Beetle Adventure Racing (USA) ROM at `/3ds/bar-recomp/bar.n64.us.z64`.
3. Install `BeetleRecomp3DS.cia` with FBI, or start the .3dsx from the Homebrew Launcher.

## New in 1.1
- Save states are now written safely to the SD card, so they survive turning the console off (before, a state could disappear after a power-off).

## New in 1.0
- Native build: much smoother than the old emulator build, sound on by default.
- **Save states**: press SELECT, Game page, top rows: State slot (1-3), Save state, Load state. States are kept in `/3ds/bar-recomp/states/` and still work after you restart the game.

## Fixed
- Car colours: every car keeps its real paint in every frame (no more pink/grey flicker).
- Sky: blue sky with clouds; the white streaks are gone.
- Washed-out colours on the track.

## Controls

| 3DS | N64 |
|---|---|
| Circle Pad | Analog stick |
| D-Pad | D-Pad |
| A / B | A / B |
| L / R | Z / R |
| START | Start |
| X / Y / ZL / ZR | C-Up / C-Left / C-Down / C-Right |
| SELECT | Settings menu on the bottom screen (Game page first: save states) |

## Build it yourself

On Ubuntu 24.04 with devkitARM r66: `./build.sh /path/to/your-rom.z64`. The `.cia` and `.3dsx` land in `work/BeetleRecomp/build3ds/`.

The old emulator-based builds (up to 3.0) are still in this repo's history.

## Report a bug

Open a [bug report](../../issues/new?template=bug_report.yml) with your 3DS model, the app version and a photo of the screen.

## More 3DS ports

- **Beetle Adventure Racing! (N64)** ⬅ this repo
- [Quest 64 (N64)](https://github.com/MercuryUwU/quest-64-3ds)
- [Blast Corps (N64)](https://github.com/MercuryUwU/blast-corps-3ds)
- [Hybrid Heaven (N64)](https://github.com/MercuryUwU/hybrid-heaven-3ds)
- [Chase H.Q. II (Genesis)](https://github.com/MercuryUwU/chase-hq-2-3ds)
- [007 The World Is Not Enough (N64)](https://github.com/MercuryUwU/007-the-world-is-not-enough-3ds)
- [1080 Snowboarding (N64)](https://github.com/MercuryUwU/1080-snowboarding-3ds)
- [Super Robot Taisen 64 (N64)](https://github.com/MercuryUwU/super-robot-taisen-64-3ds)
- [Final Fantasy (NES)](https://github.com/MercuryUwU/final-fantasy-3ds)
- [Sonic The Hedgehog (Genesis)](https://github.com/MercuryUwU/sonic-the-hedgehog-3ds)
- [Sonic The Hedgehog 2 (Genesis)](https://github.com/MercuryUwU/sonic-the-hedgehog-2-3ds)
- [Digimon Rumble Arena (PS1)](https://github.com/MercuryUwU/digimon-rumble-arena-3ds)

## Credits and licenses

- 3DS port and testing: [MercuryUwU](https://github.com/MercuryUwU)
- [BeetleRecomp](https://github.com/bryankruman/BeetleRecomp) by bryankruman (AGPL-3.0) and the bar-decomp project
- [N64Recomp](https://github.com/N64Recomp/N64Recomp) and N64ModernRuntime by Wiseguy and contributors
- [rt64-3ds](https://github.com/oneup03/rt64-3ds) by oneup03, based on [RT64](https://github.com/rt64/rt64)
- [devkitPro](https://github.com/devkitPro), libctru and citro3d

This project is AGPL-3.0 (see LICENSE), following BeetleRecomp. Volkswagen trademarks belong to their owner.

Beetle Adventure Racing! is a trademark of its owners. This is a free fan project, not made, approved or supported by Nintendo or the game's publishers. **No ROMs or game files are included or shared here.** Please don't ask for ROMs or post them in issues.
