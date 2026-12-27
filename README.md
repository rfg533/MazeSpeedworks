<div align="center">

![Maze Speedworks](cover.png)

# 🌴 Maze Speedworks 🏁

**Workshop tuning and armour for GTA VI**

![Version](https://img.shields.io/badge/version-1.3.0-ff4fb4)
![Game build](https://img.shields.io/badge/game_build-1.0.2.1-12bdbb)
![ViceHook](https://img.shields.io/badge/ViceHook-0.31.0%2B-7c3a9c)
![Licence](https://img.shields.io/badge/licence-MIT-ffb84d)

[📥 Download](../../releases/latest) · [🔧 Installation](#-installation) · [🔄 Updates](#-updates) · [⚙️ Settings](#%EF%B8%8F-settings) · [🐞 Report a bug](../../issues)

</div>

---

Build the car you want in the workshop you already use. Maze Speedworks adds **20 new pages** with **87 upgrades** to the **Performance** tab, sorted into menus. The camera shows the part you're changing. Drive in, pay with in-game money and drive out with a different car. 🌅

## 🆕 New in 1.3.0

- Six new pages with 18 upgrades: Engine Map, Gearing, Launch Control, Grip Balance, Handbrake and Steering Lock.
- A new Drivetrain menu with Gearing, Launch Control and Grip Balance.
- The mod checks GitHub for a new version when the game starts. If there is one, it asks you first, then downloads and installs it. The new version starts with the next game. To turn this off, set CheckAtStart=0 under [Updates] in MazeSpeedworks.ini.
- MazeSpeedworks.log also records your 0 to 50 and 0 to 100 km/h times.

Older changes are in [CHANGELOG.txt](CHANGELOG.txt).

## ✨ What you can buy

### 🛑 Brakes

| Page | Options | What it does |
|---|:---:|---|
| **Brakes & Calipers** | 6 | Bigger calipers behind the rims and 20% to 70% more brake force |
| **Brake Balance** | 8 | 40% to 75% of the braking on the front wheels |
| **Handbrake** | 3 | +50%, +100% or +200% force |

### 🏎️ Suspension

| Page | Options | What it does |
|---|:---:|---|
| **Ride Height** | 10 | From 20 cm lower to 20 cm higher |
| **Suspension Stiffness** | 3 | 15%, 30% or 50% stiffer |
| **Steering Lock** | 3 | +15%, +30% or +45% steering angle |

### 🛞 Wheels & Tyres

| Page | Options | What it does |
|---|:---:|---|
| **Tyre Grip** | 3 | Sport, semi-slick or race compound |
| **Overall Wheel Size** | 7 | -5 cm to +15 cm |
| **Wheel Width** | 5 | -3 cm to +12 cm |
| **Wheel Camber** | 7 | -18 to +12 |
| **Track Width** | 6 | -2 cm to +10 cm |

### ⚙️ Drivetrain

| Page | Options | What it does |
|---|:---:|---|
| **Gearing** | 3 | 10% longer, or 10% or 20% shorter gears |
| **Launch Control** | 3 | 25%, 50% or 75% less wheelspin when pulling away |
| **Grip Balance** | 3 | 4% more grip at the front, or 3% or 6% more at the rear |

### 🛡️ Protection

| Page | Options | What it does |
|---|:---:|---|
| **Body Armour** | 4 | About 25% less damage at stage 1, at least 80% less at stage 4 |
| **Bulletproof Tyres** | 1 | Bullets can't burst the tyres |
| **Bulletproof Glass** | 1 | The game's own bulletproof windows |

### ⚡ Directly in the Performance tab

| Page | Options | What it does |
|---|:---:|---|
| **Engine Map** | 3 | Three stages of extra engine power |
| **Weight Reduction** | 5 | 5% to 25% less weight |
| **Nitrous Tank** | 3 | 2, 3 or 4 times the nitrous. The car needs nitrous fitted |

↩️ Changed your mind? Stock is the first entry on every page.

🚗 Works on more than 200 car models. Motorcycles, boats, aircraft and some vans are not supported.

## 📋 Requirements

- 🎮 Game build **1.0.2.1**. On any other build the mod turns itself off.
- 🪝 [**ViceHook**](https://github.com/0x000NULL/vicehook/releases) 0.31.0 or newer
- 🔤 **VISE** 1.0.1, optional and only needed if the item names don't show

Made with VODKA 0.9.2 and ViceHook 0.35.0. Other launchers and older ViceHook versions are untested, so reports are welcome.

## 🔧 Installation

1. 💾 Back up your save and close the game.
2. 📥 Download the ZIP from [Releases](../../releases/latest).
3. 📂 Copy `MazeSpeedworks.asi` and `MazeSpeedworks.png` from the `mods` folder into the folder that contains `ViceHook.dll`. This is your launcher's mods folder, not the game folder.
4. 🏁 Start the game, drive into a workshop and open the **Performance** tab. The new pages are in its menus.

Names missing? Updating or removing the mod? See [INSTALL.txt](INSTALL.txt).

## 🔄 Updates

When the game starts, the mod asks GitHub for the newest release. It sends no information about you or your game, but GitHub sees your IP address, as with any website. If there is a newer version, a window asks what to do. Hold the button for a moment:

| Answer | Gamepad | Keyboard |
|---|---|---|
| Download | A | Enter |
| Not now | B | Backspace |
| Skip this version | X | Delete |

Nothing is downloaded without your yes. Each file is checked against the SHA-256 that GitHub lists before it replaces the old one. Your settings are kept, and the old files stay next to the new ones as `.old`. The new version starts with the next game.

To turn the check off, set `CheckAtStart=0` under `[Updates]` in `MazeSpeedworks.ini`. The mod then never goes online.

Version 1.2.0 and older can't do this yet, so install 1.3.0 by hand once.

## ⚙️ Settings

The first start creates `MazeSpeedworks.ini` next to the mod:

- `[Shop]`: `1` sells an item, `0` hides it
- `[Prices]`: your own prices in dollars
- `[Notice]`: `ShowAtStart=0` hides the banner shown after loading
- `[Updates]`: `CheckAtStart=0` turns off the check for new versions

Restart the game after a change.

## 💡 Good to know

- Brake force, brake balance, handbrake, steering, gearing, launch control, weight and grip work on the car **you** are driving, about a second after you take the wheel.
- Lowering the car by 5 cm or more also makes the suspension stiffer.
- Strong brakes with a 40/60 balance can spin the car. 🌀
- The biggest wheels can clip through the arches.
- The game keeps resetting tyre grip and the mod keeps setting it again, so the real gain from Tyre Grip can be smaller than the shop says.
- Bulletproof windows still show bullet marks.
- Don't use it together with another handling mod on the same car.
- Single-player only.

## 🐞 Something doesn't work?

A few seconds after loading, a banner should slide in at the top of the screen. If it doesn't, the pages weren't added.

[Open an issue](../../issues) with the car's name and your `MazeSpeedworks.log`, which is next to the mod. The log also records your 0 to 100 km/h time and stopping distance, so you can compare parts.

## 🛠️ Building from source

You need Visual Studio with C++ and the ViceHook SDK. In the x64 Native Tools prompt, run:

```bat
source\build.cmd C:\path\to\ViceHook\SDK
```

## ❤️ Credits

- 👤 **maze179**: author
- 🔩 **Tokochev23**: the way items are added to the workshop comes from [Engine n' Drivetrain Swaps](https://github.com/Tokochev23/engine-n-drivetrain-swaps) (MIT)
- 🪝 **Ethan Aldrich**: [ViceHook](https://github.com/0x000NULL/vicehook) and its SDK (MIT)
- 🤖 The code and cover image were made with AI (Claude)

Released under the [MIT licence](LICENSE.txt).

---

<div align="center">
<sub>Unofficial fan-made mod, not affiliated with Rockstar Games or Take-Two Interactive. Contains no game files.</sub>
</div>
