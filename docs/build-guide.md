# Build Guide

Complete guide to building and deploying the Pokemon RP2040 Editor.

## Prerequisites

### Software Requirements

- **Raspberry Pi Pico SDK** (version 1.5.0 or later)
- **CMake** (version 3.13 or later)
- **GCC ARM Embedded Toolchain** (arm-none-eabi-gcc)
- **Git**
- **Python 3.x** (for build scripts)

### Development Environment Options

Choose one:

1. **Linux/macOS**: Native toolchain installation
2. **Windows**: WSL2 or native with ARM GCC
3. **VS Code**: With CMake and Cortex-Debug extensions
4. **Docker**: Pre-configured development container

## Setting Up the Pico SDK

### Linux/macOS

```bash
# Install dependencies
sudo apt-get update
sudo apt-get install cmake gcc-arm-none-eabi libnewlib-arm-none-eabi \
    libstdc++-arm-none-eabi-newlib git python3

# Clone Pico SDK
cd ~
git clone https://github.com/raspberrypi/pico-sdk.git
cd pico-sdk
git submodule update --init

# Set environment variable
echo 'export PICO_SDK_PATH=$HOME/pico-sdk' >> ~/.bashrc
source ~/.bashrc
```

### Windows (WSL2)

Follow the Linux instructions above in WSL2.

### Windows (Native)

1. Install [ARM GCC Toolchain](https://developer.arm.com/tools-and-software/open-source-software/developer-tools/gnu-toolchain/gnu-rm/downloads)
2. Install [CMake](https://cmake.org/download/)
3. Install [Git](https://git-scm.com/download/win)
4. Clone Pico SDK and set `PICO_SDK_PATH` environment variable

## Building the Firmware

### Clone the Repository

```bash
git clone <repository-url>
cd pokemon-rp2040-editor
```

### Configure and Build

```bash
cd firmware
mkdir build
cd build

# Configure with CMake
cmake ..

# Build
make -j4
```

This will generate `pokemon_editor.uf2` in the build directory.

### Build Output Files

After building, you'll have:

- `pokemon_editor.elf` - ELF executable (for debugging)
- `pokemon_editor.uf2` - UF2 bootloader file (for flashing)
- `pokemon_editor.bin` - Raw binary
- `pokemon_editor.hex` - Intel HEX format
- `pokemon_editor.map` - Memory map file

## Flashing the Firmware

### Method 1: UF2 Bootloader (Easiest)

1. Hold the BOOT button on RP2040-Zero
2. Connect USB cable to computer (while holding BOOT)
3. Release BOOT button
4. RP2040-Zero appears as USB drive named "RPI-RP2"
5. Copy `pokemon_editor.uf2` to the drive
6. Device automatically reboots with new firmware

```bash
# Linux
cp pokemon_editor.uf2 /media/$USER/RPI-RP2/

# macOS
cp pokemon_editor.uf2 /Volumes/RPI-RP2/

# Windows
# Use File Explorer to copy the file
```

### Method 2: Debug Probe (Advanced)

Using a Picoprobe or another RP2040 as debug probe:

```bash
# Install OpenOCD (Raspberry Pi version)
sudo apt-get install openocd

# Flash using OpenOCD
openocd -f interface/picoprobe.cfg -f target/rp2040.cfg \
    -c "program pokemon_editor.elf verify reset exit"
```

## Testing the Firmware

### Serial Monitor

After flashing, connect to the serial port to view debug output:

```bash
# Linux
sudo screen /dev/ttyACM0 115200

# macOS
screen /dev/tty.usbmodem* 115200

# Alternative: minicom
sudo minicom -D /dev/ttyACM0 -b 115200
```

You should see:
```
Pokemon RP2040 Editor Starting...
Game Boy Link initialized
USB Communication initialized
Waiting for USB connection...
```

### LED Indicators

The built-in LED provides status:

- **Steady ON**: Trading in progress
- **OFF**: Waiting or editing
- **Single blink**: State change
- **Fast blinks**: Error

## Deploying the Web Application

### Option 1: Local File (Simplest)

1. Open `webapp/index.html` directly in Chrome/Edge
2. File protocol has limitations with Web Serial API
3. Works for basic testing

### Option 2: Local Web Server (Recommended)

```bash
cd webapp

# Python 3
python3 -m http.server 8000

# Python 2
python -m SimpleHTTPServer 8000

# Node.js (if you have npx)
npx http-server -p 8000

# PHP
php -S localhost:8000
```

Then open: `http://localhost:8000`

### Option 3: Deploy to Web Host

Upload the `webapp` directory to any web host:

- GitHub Pages
- Netlify
- Vercel
- Your own server

The web app is entirely static - no backend required!

## Using the System

### Complete Workflow

1. **Flash firmware** to RP2040-Zero
2. **Connect hardware** (Link cable to Game Boy)
3. **Power on** RP2040 via USB
4. **Open web app** in Chrome/Edge
5. **Click "Connect"** and select RP2040 serial port
6. **Initiate trade** from Game Boy game
7. **Edit Pokemon** in web interface
8. **Click "Update Pokemon"** to save changes
9. **Click "Trade Back"** to send to Game Boy
10. **Complete trade** in game

### Troubleshooting Build Issues

#### CMake Can't Find Pico SDK

```bash
# Ensure environment variable is set
echo $PICO_SDK_PATH

# Should output path to pico-sdk
# If not, set it:
export PICO_SDK_PATH=/path/to/pico-sdk
```

#### Compiler Errors

```bash
# Verify ARM toolchain is installed
arm-none-eabi-gcc --version

# Should show GCC version
# If not found, install:
sudo apt-get install gcc-arm-none-eabi
```

#### USB Device Not Recognized

- Try a different USB cable (must be data cable, not charge-only)
- Try a different USB port
- Check Windows Device Manager / Linux dmesg for errors
- Reinstall USB drivers

#### Web Serial Not Working

- Use Chrome, Edge, or Opera (Firefox doesn't support Web Serial)
- Ensure HTTPS or localhost (Web Serial requires secure context)
- Check browser console for errors (F12)
- Grant serial port permissions when prompted

## Advanced: Custom Modifications

### Changing GPIO Pins

Edit `firmware/include/gameboy_link.h`:

```c
#define GB_PIN_CLOCK  2  // Change to your preferred GPIO
#define GB_PIN_DATA   3
#define GB_PIN_MISO   4
#define GB_PIN_SD     5
```

Then rebuild the firmware.

### Adding More Pokemon Species Names

Edit `webapp/js/pokemon-editor.js`:

```javascript
getSpeciesName(id, gen) {
    const gen1Species = {
        // Add more entries here
        1: 'Bulbasaur',
        // ... etc
    };
}
```

### Customizing Web App Appearance

Edit `webapp/css/style.css` to change colors, layout, etc.

## Development Tips

### Debugging Firmware

1. Use `printf()` statements - they output to USB serial
2. Use LED for quick visual feedback
3. Use a logic analyzer to capture link cable signals
4. OpenOCD + GDB for step debugging

### Iterative Development

```bash
# Quick rebuild and flash script
cd firmware/build
make -j4 && cp pokemon_editor.uf2 /media/$USER/RPI-RP2/
```

### Version Control

```bash
# Create a new branch for your changes
git checkout -b my-feature

# Make changes, then commit
git add .
git commit -m "Description of changes"

# Push to remote
git push origin my-feature
```

## Performance Optimization

### Reduce Firmware Size

```cmake
# Add to CMakeLists.txt
set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -Os")  # Optimize for size
```

### Improve Link Cable Speed

For Game Boy Color, you can increase the clock speed in the protocol implementation. However, Gen 1 games require the slower 8 KHz clock.

## Next Steps

After successful build and deployment:

1. Read `docs/protocol.md` to understand the trade protocol
2. Review `docs/hardware.md` for hardware optimization
3. Test with actual Pokemon cartridges
4. Contribute improvements back to the project!

## Getting Help

If you encounter issues:

1. Check existing GitHub issues
2. Review debug output from serial monitor
3. Test hardware connections with multimeter
4. Join the community Discord/forum
5. Create a new GitHub issue with details

## Additional Resources

- [RP2040 Getting Started Guide](https://datasheets.raspberrypi.com/pico/getting-started-with-pico.pdf)
- [Pico SDK Documentation](https://raspberrypi.github.io/pico-sdk-doxygen/)
- [Web Serial API Documentation](https://developer.mozilla.org/en-US/docs/Web/API/Serial)
- [Game Boy Development Resources](https://gbdev.io/)
