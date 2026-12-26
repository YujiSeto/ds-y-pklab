# DS Y PKLab

[![Latest Release](https://img.shields.io/github/v/release/YujiSeto/ds-y-pklab?style=for-the-badge&color=eb5c6e)](https://github.com/YujiSeto/ds-y-pklab/releases/latest)
[![License: GPLv3](https://img.shields.io/badge/License-GPLv3-blue?style=for-the-badge)](LICENSE)
[![GitHub Sponsors](https://img.shields.io/badge/Sponsor-GitHub-ea4aaa?style=for-the-badge&logo=githubsponsors&logoColor=white)](https://github.com/sponsors/YujiSeto)
[![Buy Me a Coffee](https://img.shields.io/badge/Buy%20Me%20a%20Coffee-yujiseto-FFDD00?style=for-the-badge&logo=buymeacoffee&logoColor=black)](https://buymeacoffee.com/yujiseto)

**DS Y PKLab** is the **DS Y Ecosystem** edition of **[PKTool](https://github.com/pioacosta/PKTool)** — an offline **Gen I–V Save Editor, Legality Checker, Showdown Importer, Mystery Gift Album & SD Card Box Bank** running natively on Nintendo DS, DSi, and 3DS flashcards (**DSpico**).

Built to match **[DS Y Launcher](https://yujiseto.github.io/ds-y-launcher/)**, **[DS Y Checkpoint](https://github.com/YujiSeto/ds-y-checkpoint)**, and **[DS Y Updater](https://github.com/YujiSeto/ds-y-updater)** with a cohesive **DS Dark / DS Light** interface and zero microSD root clutter.

---

## What's Different in DS Y PKLab

- **Cohesive DS Dark & DS Light Themes:** Replaces the default blue UI with the minimalist graphite **DS Dark** and crisp **DS Light** palettes from the DS Y suite. Automatically inherits your theme from `/_pico/config.json`, switchable anytime via **Settings → Appearance** or **`SELECT`** on the Home screen.
- **Instant `/roms` Save Discovery on DSpico:** Automatically detects your DSpico flashcart drive (`fat:/`) and scans `/roms` (or `gamesFolder` from `/_pico/config.json`) first for instant startup, with automatic fallback to `/` if your saves live elsewhere.
- **Clean microSD Storage (`/_pico/pklab`):** Stores backups, SD Bank, and settings cleanly inside `/_pico/pklab/` so your microSD root stays spotless *(and automatically keeps using `/PKTOOL/` if you already have an existing PKTool Bank or settings there!)*.
- **Custom DS Y 32×32 Icon & Banner:** Designed as a visual sibling to DS Y Checkpoint and DS Y Updater for the DS Y Launcher Tools Hub and DS Y Updater 3×2 Hub.
- **Full Upstream PKTool v1.2.0 Engine Included:**
  - Gen I–V support (Red/Blue/Yellow → Black 2/White 2)
  - Edit species, level, nature, IVs/EVs, moves, abilities, held items, shiny, ribbons, OT/TID/SID, Trainer Card & Bag
  - Built-in legality checker & legalizer, Showdown set import/export, Wonder Cards / Mystery Gifts
  - Offline SD Card Bank with cross-generation Pal Park & Poké Transfer
  - Safe atomic writes with automatic timestamped backups before every save

---

## Installation (DSpico / DS Y Launcher)

1. Download **`DSYPKLab.nds`** from the [Latest Release](https://github.com/YujiSeto/ds-y-pklab/releases/latest) — or install/update directly over Wi-Fi using **[DS Y Updater](https://github.com/YujiSeto/ds-y-updater)**!
2. Place `DSYPKLab.nds` inside **`/_pico/tools/`** on your microSD card.
3. Open **DS Y Launcher** → tap **Tools (`🔧`)** → launch **DS Y PKLab**!

---

## Building from Source

```bash
# Build DSYPKLab.nds using official devkitARM Docker container
docker run --rm -v "$PWD":/work -w /work devkitpro/devkitarm:latest make -j4

# Build & run host C++ test suite
cmake -S . -B build && cmake --build build -j4 && ctest --test-dir build --output-on-failure
```

---

## Credits & License

**DS Y PKLab** is a fork of **[pioacosta/PKTool](https://github.com/pioacosta/PKTool)** (v1.2.0) and is free software licensed under the **GNU General Public License v3.0 (GPLv3)** — see [LICENSE](LICENSE).

- **Original PKTool Engine & DS Architecture:** [@pioacosta](https://github.com/pioacosta/PKTool)
- **DS Y PKLab Fork & DS Y Ecosystem Integration:** [@YujiSeto](https://github.com/YujiSeto)
- Save formats and legality references based on **PKHeX** *(GPLv3)*. Not affiliated with Nintendo, Game Freak, or The Pokémon Company.

---

## Support the DS Y Ecosystem

- 💖 **[GitHub Sponsors — @YujiSeto](https://github.com/sponsors/YujiSeto)**
- ☕ **[Buy Me a Coffee — buymeacoffee.com/yujiseto](https://buymeacoffee.com/yujiseto)**
