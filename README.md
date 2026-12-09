# Beetle Adventure Racing for 3DS

> **EARLY BETA, version 3.0.** No sound yet: sound doesn't work well, so set Sound: Off on the bottom screen. Expect bugs, slowdowns and crashes.

Play the N64 racing classic on your New 3DS or New 2DS XL. It boots straight into the game, with a touch menu on the bottom screen.

<p><img src="images/cover.png" alt="Box cover" height="260"> <img src="images/icon-spin.gif" alt="App icon" height="260"></p>

## Support

Donations are very much appreciated, but never required: ☕ [ko-fi.com/mercuryuwu](https://ko-fi.com/mercuryuwu)

## Download

- [Download v3.0 (.zip, 2 MB)](downloads/BeetleAdventureRacing-3DS-v3.0.zip)
- [Source code (.zip)](downloads/BeetleAdventureRacing-3DS-source-v3.0.zip)

**No game is included.** You need your own copy of the game, dumped from your own cartridge. Please don't ask for ROMs or share them in issues.

## What's in the download

| File or folder | What it is |
|---|---|
| `cia/BeetleAdventureRacing.cia` | The app to **install** with FBI. After installing, the game has its own icon on the HOME Menu. This is the easiest way. |
| `3ds/BeetleAdventureRacing.3dsx` | The same app for the **Homebrew Launcher**. Only needed if you don't want to install the .cia. |
| `3ds/bar/` | The game's own folder on the SD card. **Put your ROM here.** Saves, settings and the log file also go here. |
| `3ds/bar/PUT_YOUR_ROM_HERE.txt` | Just a reminder note. You can delete it. |
| `README.txt` | Short install notes. |
| `bar.log (made by the app)` | A log file the app writes in `/3ds/bar/`. Attach it when you report a bug. |

You only need one of the two app files: the `.cia` (HOME Menu) or the `.3dsx` (Homebrew Launcher).

## Install

Your 3DS needs custom firmware (Luma3DS). Guide: https://3ds.hacks.guide/

**Option A: .cia (recommended)**
1. Unzip the download on your computer.
2. Copy the `3ds` folder to the **root** of your SD card (say yes to merge it with the folder that is already there).
3. Copy your Beetle Adventure Racing ROM into `/3ds/bar/` on the SD card.
4. Copy `BeetleAdventureRacing.cia` anywhere on the SD card (for example `/cias/`).
5. Put the SD card back, open **FBI**, go to SD, find the .cia and choose *Install and delete CIA*.
6. Go back to the HOME Menu and start **Beetle Adventure Racing**.
7. On the bottom screen, tap **Sound** until it says **Off**.

**Option B: .3dsx**
1. Do steps 1 to 3 from Option A (the `3ds` folder and the ROM).
2. The `BeetleAdventureRacing.3dsx` is already in `/3ds/` after copying the folder.
3. Open the **Homebrew Launcher** (for example from the Homebrew Launcher icon or Download Play) and start **Beetle Adventure Racing**.

## Controls

| 3DS button | Does |
|---|---|
| Circle Pad | Steer |
| A | Gas |
| B | Brake |
| ZL / ZR | Z button (N64) |
| C-Stick | Camera (New 3DS models only) |
| START | Start / pause |
| Bottom screen (touch) | Quick save, quick load and all the settings below |

### Bottom-screen menu

| Option | What it does |
|---|---|
| Quick save / Quick load | Save the exact moment you are at and jump back to it later with one tap. |
| Save slots / Load slots | 5 extra save-state slots. |
| Screen: Wide / Zoom / Stretch | **Wide** (default): real widescreen, you see more of the track and nothing is squashed. **Zoom**: correct shapes, bigger picture, top and bottom cut a little. **Stretch**: the original picture stretched to fill the screen. |
| Speed: Normal / Fast | **Normal** (default): draws every frame. **Fast**: skips drawing a frame when the game falls behind. |
| Render: 2 cores / 1 core | **2 cores** (default): the picture is drawn on the New 3DS's second CPU core while the game runs, which is faster. **1 core**: the old way. Try it if you see graphics problems. |
| Textures: Exact / Balanced / Fast | How often textures are checked for changes. **Balanced** is the default; **Fast** runs a bit quicker. |
| CPU: Safe / Fast | **Safe** (default) keeps the car physics accurate. **Fast** is quicker but cars can glitch through walls. |
| Sound: On / Exact / Off | **Please use Off for now.** Sound is not working well yet in this early beta. |
| All options | Advanced settings. Turbo (no speed limit) is now in here as *Limit Framerate*. |
| Quit game | Closes the game. Unsaved progress is lost. |

## Requirements

- **New 3DS, New 3DS XL or New 2DS XL.** Old 3DS, 3DS XL and 2DS are **not supported** (they are too slow for this game).
- Custom firmware (Luma3DS) and FBI to install the .cia, or the Homebrew Launcher for the .3dsx.
- Your own USA ROM of the game.
- Earlier versions were tested on a **New 2DS XL**. Version 3.0 has only been tested in the Azahar 3DS emulator so far.

## Known issues

- **Sound:** still not good (it can crackle or cut out). For now we recommend **Sound: Off**.
- **Not tested on real hardware yet:** version 3.0 has only been tested in an emulator so far. If it doesn't run well on your 3DS, try **Render: 1 core** or **Speed: Fast**, and please report it.
- **Speed:** races can drop below full speed in busy places.
- **Crashes:** some players may see a crash on start. Try deleting the app with FBI and installing it again from a fresh download. If it still crashes, please report it with a photo and `bar.log`.
- **CPU: Fast** can make cars hit invisible walls or fall through the track. Use Safe.
- Old 3DS models are not supported.

## Report a bug

Open a [bug report](../../issues/new?template=bug_report.yml). Please add your 3DS model, the app version, what happened, and the log file `/3ds/bar/bar.log` or a photo of the screen.

## Project progress

Beetle Adventure Racing is **game 1 of 51** in the plan to bring classic games to the 3DS. PC games come after this list. The order can change, and more games may be added depending on what people ask for. Unreleased games are plans, not promises.

1. Beetle Adventure Racing  ⬅ **this repo** (Early beta)
2. Ogre Battle 64: Person of Lordly Caliber (Beta)
3. Hybrid Heaven
4. Quest 64
5. Super Robot Taisen 64 (English patch)
6. Fire Emblem: The Sacred Stones (GBA)
7. 007: The World Is Not Enough
8. 1080° Snowboarding
9. 40 Winks
10. AeroGauge
11. Automobili Lamborghini
12. BattleTanx: Global Assault
13. Blast Corps
14. Body Harvest
15. Bomberman 64: The Second Attack!
16. Bomberman Hero
17. Chameleon Twist
18. ClayFighter: Sculptor's Cut
19. ClayFighter 63⅓
20. Dr. Mario 64
21. Extreme-G
22. GT 64: Championship Edition
23. Glover
24. Harvest Moon 64
25. International Superstar Soccer 2000
26. Jet Force Gemini
27. Killer Instinct Gold
28. Mario Golf
29. Mario Party 2
30. Mario Tennis
31. Mission: Impossible
32. Mortal Kombat Trilogy
33. Road Rash 64
34. Robotron 64
35. Rocket: Robot on Wheels
36. Rush 2: Extreme Racing USA
37. Sin and Punishment (English patch)
38. Snowboard Kids
39. Snowboard Kids 2
40. Space Station Silicon Valley
41. Star Fox 64
42. Star Wars: Shadows of the Empire
43. StarCraft 64
44. Tetrisphere
45. WWF No Mercy
46. Klonoa: Empire of Dreams (GBA)
47. Metroid Fusion (GBA)
48. Sonic Advance 1, 2 and 3 (GBA)
49. Streets of Rage 2 (Genesis)
50. Driver 2 (PS1)
51. Wipeout (PS1)

## Credits and licenses

- Port and testing: [MercuryUwU](https://github.com/MercuryUwU)
- [DaedalusX64](https://github.com/DaedalusX64/daedalus) by StrmnNrmn and the DaedalusX64 team (GPL version 2)
- [picaGL](https://github.com/masterfeizz/picaGL) by masterfeizz (with small changes, included in the source)
- [devkitPro](https://github.com/devkitPro), libctru and citro3d
- [Dear ImGui](https://github.com/ocornut/imgui) by Omar Cornut (MIT)
- Icon: original 3D-rendered artwork, made for this project (no game art used)

This app is based on DaedalusX64 and is released under the **GNU General Public License version 2**. The full source code for this exact version is in [downloads/BeetleAdventureRacing-3DS-source-v3.0.zip](downloads/BeetleAdventureRacing-3DS-source-v3.0.zip) (license text: `copying.txt` inside, and `LICENSE` in this repo).

Beetle Adventure Racing is a trademark of its owners. This is a free fan project, not made, approved or supported by Nintendo or the game's publishers. No game files are included or shared.
