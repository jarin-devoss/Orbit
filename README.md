# Orbit
ORBIT is a decentralized smart wristband network for real-time location tracking, group coordination, and SOS alerts without internet connectivity.

## Radar screen firmware

The watch's radar screen runs on an **ESP32 DevKitC (30 pins)** with a **1.28" round GC9A01 display** (240x240, SPI), built with PlatformIO and Arduino. This is development hardware, not the ESP32-S3 target. The data is simulated for now (four group members moving around and a turning heading).

### Wiring

| GC9A01 display | ESP32 DevKit |
|---|---|
| VCC | 3V3 (not 5V) |
| GND | GND |
| SCL | GPIO18 |
| SDA | GPIO23 |
| CS | GPIO4 |
| DC | GPIO27 |
| RST | GPIO26 |
| BLK (if present) | 3V3 |

The pins avoid the strapping pins (0, 2, 5, 12, 15), the flash pins (6-11) and the input-only pins (34-39). GPIO21 and 22 are free for I2C.

### Build and flash

Install the **PlatformIO IDE** extension in VS Code, open the repository root, connect the board over USB, then use **Build**, **Upload** and **Monitor** (115200 baud) in the bottom bar. At startup the screen shows red, green, blue and "ORBIT" to check wiring and colors, then the radar.

| Symptom | Fix |
|---|---|
| White or black screen | Check wiring, especially that DC and CS aren't swapped |
| Inverted colors | Add `-DTFT_INVERSION_ON` (or `-DTFT_INVERSION_OFF`) to `platformio.ini` |
| Red and blue swapped | Add `-DTFT_RGB_ORDER=TFT_BGR` |
| Unstable image | Lower `SPI_FREQUENCY` to 27000000 |

The platform is pinned to `espressif32 @ 6.10.0` (Arduino core 2.x) because TFT_eSPI is unreliable on core 3.x.

### Code layout

| Path | Contents |
|---|---|
| `include/config.h` | Palette and radar geometry |
| `src/peers.h` | What the screen shows |
| `src/radar_scene.h` | All drawing, no hardware code |
| `src/tft_canvas.h` | Drawing surface for the real display (TFT_eSPI) |
| `src/sim_source.h` | Simulated data (`kAnimate` in `config.h` freezes it) |
| `src/main.cpp` | Self-test, then data source, drawing and display in a loop |

Each frame is drawn in horizontal bands (120 rows, or fewer if memory is short) and sent to the display band by band, because a full 16-bit frame (115 KB) does not fit in RAM on this ESP32.

## Developing with Claude Code

This project uses [Claude Code](https://claude.com/claude-code) (VS Code extension) with the third-party skills and plugin below. The `.claude/` folder is local and listed in `.gitignore`, so each developer installs them after cloning (see [Setup](#setup)).

### Skills (`.claude/skills/`)

| Skill | Source (pinned commit) | License | Used for |
|---|---|---|---|
| `esp32` | [ezrover/ESP32-AI-Agent-Skill](https://github.com/ezrover/ESP32-AI-Agent-Skill) (`124d298`) | MIT | Pin validation, ESP32 and LVGL references |
| `kicad`, `emc`, `spice`, `datasheets`, `bom`, `digikey`, `mouser`, `lcsc`, `element14`, `jlcpcb`, `pcbway` | [aklofas/kicad-happy](https://github.com/aklofas/kicad-happy) (`6b9767e`) | MIT | Schematic and PCB review, EMC, simulation, BOM, fabrication |

### Plugin

| Plugin | Source | Used for |
|---|---|---|
| `wokwi@wokwi-skills` | [wokwi/skills](https://github.com/wokwi/skills) | Simulation, LVGL UI tests, memory leak and crash debugging |

The plugin is not pinned to a commit.

### Setup

You need Git, and Node.js for step 3.

**1. Install the pinned skills.** Run this in Git Bash (on Windows) or any POSIX shell, from the repository root:

```bash
dest=.claude/skills
tmp=$(mktemp -d)
mkdir -p "$dest/esp32"

git clone https://github.com/ezrover/ESP32-AI-Agent-Skill "$tmp/esp32"
git -C "$tmp/esp32" checkout 124d298
# This repo keeps references/ and scripts/ at its root, not next to SKILL.md
cp -r "$tmp/esp32/skills/esp32/SKILL.md" "$tmp/esp32/references" "$tmp/esp32/scripts" "$tmp/esp32/LICENSE" "$dest/esp32/"

git clone https://github.com/aklofas/kicad-happy "$tmp/kicad-happy"
git -C "$tmp/kicad-happy" checkout 6b9767e
for s in kicad emc spice datasheets bom digikey mouser lcsc element14 jlcpcb pcbway; do
  cp -r "$tmp/kicad-happy/skills/$s" "$dest/"
done
cp "$tmp/kicad-happy/LICENSE" "$dest/kicad/"

rm -rf "$tmp"
```

**2. Install the plugin.** Open the repository in VS Code with the Claude Code extension and trust the folder. In the Claude Code panel, type `/plugins`. Add the marketplace `wokwi/skills`, then install `wokwi` with **Install for this project**.

**3. Install the firmware skill.** [adamlipecz/esp32-firmware-engineer-skill](https://github.com/adamlipecz/esp32-firmware-engineer-skill) (ESP-IDF firmware writing, review and debugging; reviewed at `2d5737f`) has no license. From the repository root, run:

```bash
npx skills add adamlipecz/esp32-firmware-engineer-skill --skill esp32-firmware-engineer --agent claude-code
```

This fetches the latest version, so read its `SKILL.md` and scripts before use.

**4. Check.** In the Claude Code panel, type `/skills` and confirm that everything is loaded.

Some features need extra tools:

- KiCad and pin-validation scripts: Python 3.
- SPICE simulation: ngspice, LTspice or Xyce.
- Wokwi: `wokwi-cli` and a `WOKWI_CLI_TOKEN`.
- DigiKey, Mouser and element14 search: API keys in environment variables. Never commit them.

### Updating a skill

Review the upstream changes between the old and new commit (including scripts). Then update the commit hash in both the table and the setup commands, commit the README, delete the old skill folder and run the setup commands again.
