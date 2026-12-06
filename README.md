# Orbit
ORBIT is a decentralized smart wristband network for real-time location tracking, group coordination, and SOS alerts without internet connectivity.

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
