# Maze Speedworks 1.2.0

**Workshop tuning and armour for GTA VI**

By **maze179**

Adds 14 pages of upgrades, sorted into menus, to the workshop's **Performance** tab in single-player GTA VI: bulletproof parts, brakes, weight, grip, suspension, nitrous and wheels. You buy them with in-game money, like any other upgrade.

## What you can buy

| Menu | Page | Options | What it does |
|---|---|---|---|
| Brakes | Brakes & Calipers | 6 | Bigger calipers behind the rims, and +20% to +70% brake force |
| Brakes | Brake Balance | 8 | 40% to 75% of the braking on the front wheels |
| Suspension | Ride Height | 10 | -20 cm to +20 cm |
| Suspension | Suspension Stiffness | 3 | +15%, +30% or +50% |
| Wheels & Tyres | Tyre Grip | 3 | +8%, +16% or +25% grip |
| Wheels & Tyres | Overall Wheel Size | 7 | -5 cm to +15 cm |
| Wheels & Tyres | Wheel Width | 5 | -3 cm to +12 cm, mostly looks |
| Wheels & Tyres | Wheel Camber | 7 | -18 to +12, mostly looks |
| Wheels & Tyres | Track Width | 6 | -2 cm to +10 cm |
| Protection | Body Armour | 4 stages | Body, chassis and engine take less damage: about 25% less at stage 1, at least 80% less at stage 4 |
| Protection | Bulletproof Tyres | 1 | Bullets can't burst the tyres |
| Protection | Bulletproof Glass | 1 | The game's own bulletproof windows |
| Directly in Performance | Weight Reduction | 5 | 5% to 25% less weight |
| Directly in Performance | Nitrous Tank | 3 | 2, 3 or 4 times the nitrous. The car needs nitrous fitted |

Going back to stock is the first entry on each page. Brakes and Suspension are the game's own menus, so the game's parts for your car can be there too.

Works on most cars: the armour, tyre and glass pages on 206 models, the others on 221 to 230. Motorcycles, boats, aircraft and some vans don't get the pages.

## Requirements

- GTA VI game build **1.0.2.1**. On any other build the mod turns itself off.
- **ViceHook 0.31.0** or newer: https://github.com/0x000NULL/vicehook/releases
- Optional: **VISE** 1.0.1, only if the item names don't show (see INSTALL.txt).

Made and tested with VODKA 0.9.2, ViceHook 0.35.0 and VISE 1.0.1. Other launchers and older ViceHook versions are untested.

See **INSTALL.txt** for how to install, update and remove it.

## Settings

The first start creates `MazeSpeedworks.ini` next to `MazeSpeedworks.asi`. Under `[Shop]`, 1 sells an item and 0 hides it. Under `[Prices]` you set prices in dollars. Under `[Notice]`, `ShowAtStart=0` hides the banner shown after loading. Restart the game after a change.

## Good to know

- Brake force, brake balance, weight and grip work on the car **you** are driving, about a second after you take the wheel.
- Lowering the car by 5 cm or more also makes the suspension about 12% stiffer.
- Strong brakes with much of the force at the rear (40/60) can spin the car.
- The biggest wheels can clip through the arches.
- Bulletproof windows still show bullet marks.
- Another mod that changes the same car's brakes, weight or grip, such as Kerosene's Handling Tuner, will clash with this one. Use one of them per car.
- Works next to Engine n' Drivetrain Swaps.
- Single-player only.

## Something doesn't work

A few seconds after loading, a Maze Speedworks banner should slide in at the top of the screen. If it doesn't, the pages weren't added.

Look at `MazeSpeedworks.log`, next to `MazeSpeedworks.asi`. A good start says `Ready.` and `Workshop menus with the tuning pages: 2.`

The log also writes your stopping distance each time you brake from over 50 km/h to a standstill, so you can compare parts.

Please add this log and the car's name to a bug report.

## Credits

- **Tokochev23**: the way items and pages are added to the workshop comes from Engine n' Drivetrain Swaps (MIT). https://github.com/Tokochev23/engine-n-drivetrain-swaps
- **Ethan Aldrich**: ViceHook and its SDK (MIT). https://github.com/0x000NULL/vicehook

What changed is in CHANGELOG.txt. The source code is in the `source` folder. The licence is in LICENSE.txt.

This is an unofficial fan-made mod, not affiliated with Rockstar Games or Take-Two Interactive. It contains no game files.
