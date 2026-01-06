# Pokemon RP2040 Editor

A tool to transfer Generation 1 or 2 Pokemon from Game Boy cartridges to an RP2040-Zero microcontroller, edit stats via a web interface, and trade back to the game.

## Overview

This project consists of three main components:

1. **RP2040 Firmware**: Interfaces with Game Boy Link Cable and provides USB connectivity
2. **Web Application**: Browser-based Pokemon editor with USB communication
3. **Hardware Interface**: Connects RP2040-Zero to Game Boy Link Port

## Features

- Transfer Pokemon from Gen 1 (Red/Blue/Yellow) and Gen 2 (Gold/Silver/Crystal)
- Edit Pokemon stats through a web interface
- Trade modified Pokemon back to your game
- USB-based communication (no external software required)

## Hardware Requirements

- RP2040-Zero board
- Game Boy Link Cable or compatible connector
- Level shifters (Game Boy uses 5V logic, RP2040 uses 3.3V)
- Resistors and supporting components

## Project Structure

```
├── firmware/          # RP2040 firmware (C/C++ with Pico SDK)
│   ├── src/
│   ├── include/
│   └── CMakeLists.txt
├── webapp/            # Web-based Pokemon editor
│   ├── index.html
│   ├── js/
│   └── css/
└── docs/              # Documentation and schematics
    ├── hardware.md
    └── protocol.md
```

## Quick Start

### 1. Build the Firmware

See detailed instructions in [docs/build-guide.md](docs/build-guide.md)

```bash
# Install Pico SDK and dependencies first
cd firmware
mkdir build && cd build
cmake ..
make -j4
```

This creates `pokemon_editor.uf2`

### 2. Flash to RP2040-Zero

1. Hold BOOT button on RP2040-Zero
2. Connect USB cable
3. Copy `pokemon_editor.uf2` to the RPI-RP2 drive
4. Device reboots automatically

### 3. Connect Hardware

Follow the wiring guide in [docs/hardware.md](docs/hardware.md):

- Connect Game Boy link cable to RP2040 via level shifters
- Wire according to GPIO pin assignments
- Add pull-up resistors for signal integrity

### 4. Use the Web App

```bash
cd webapp
python3 -m http.server 8000
```

Open http://localhost:8000 in Chrome or Edge

1. Click "Connect to RP2040" and select your device
2. Initiate a trade from your Game Boy game
3. Edit Pokemon stats in the web interface
4. Click "Update Pokemon" to save changes
5. Click "Trade Back" to send Pokemon back to your game

## Features

### Current Features

✅ Gen 1 and Gen 2 Pokemon support
✅ Full stat editing (HP, Attack, Defense, Speed, Special)
✅ Move and PP editing
✅ Experience and EV modification
✅ Web-based interface (no software installation needed)
✅ USB Serial communication
✅ Real-time status updates

### Planned Features

🔲 Complete Pokemon species database
🔲 Move name lookup
🔲 Nickname and OT editing
🔲 IV/DV calculator
🔲 Shiny Pokemon toggle
🔲 Import/Export Pokemon data
🔲 Multiple Pokemon batch editing

## Documentation

- **[Build Guide](docs/build-guide.md)** - Complete build and deployment instructions
- **[Hardware Setup](docs/hardware.md)** - Wiring diagrams and component info
- **[Protocol Details](docs/protocol.md)** - Game Boy link cable protocol documentation

## Status

✅ **Core functionality implemented and ready for testing!**

## License

MIT License (or specify your preferred license)
