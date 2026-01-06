# Hardware Setup Guide

This document describes the hardware setup required for the Pokemon RP2040 Editor.

## Required Components

### Main Components
- **RP2040-Zero** microcontroller board
- **Game Boy Link Cable** (or Game Boy Link Port connector)
- **Level Shifters** (Game Boy uses 5V, RP2040 uses 3.3V)
- **Breadboard** or custom PCB
- **USB Cable** (for RP2040 to computer connection)

### Supporting Components
- 4x 10kΩ resistors (pull-up resistors)
- Jumper wires
- Optional: LED indicator
- Optional: Tactile button for reset

## Game Boy Link Cable Pinout

The Game Boy link cable uses a 6-pin connector:

```
Game Boy Link Port (looking at the port on the device):
  ___________
 /  6  4  2  \
|   5  3  1   |
 \___________/

Pin 1: VCC (+5V)    - Not used in this project
Pin 2: Serial Out   - Data from Game Boy
Pin 3: Serial In    - Data to Game Boy
Pin 4: SD (Detect)  - Optional connection detect
Pin 5: Clock        - Serial clock
Pin 6: GND          - Ground
```

## RP2040-Zero GPIO Assignments

| Function | GPIO Pin | Direction | Notes |
|----------|----------|-----------|-------|
| GB Clock | GPIO2 | Input | External clock from Game Boy |
| GB Data Out | GPIO3 | Output | Data to Game Boy |
| GB Data In | GPIO4 | Input | Data from Game Boy |
| GB Detect | GPIO5 | Input | Optional connection detect |
| Status LED | GPIO16 | Output | Built-in LED on RP2040-Zero |

## Wiring Diagram

### Option 1: With Level Shifter Module

If using a bidirectional level shifter module (like BSS138-based):

```
RP2040-Zero (3.3V)          Level Shifter          Game Boy Link Cable (5V)
═══════════════════         ═════════════          ═════════════════════════

GPIO2 (Clock) ──────────► LV1      HV1 ◄────────── Pin 5 (Clock)
GPIO3 (Data Out) ───────► LV2      HV2 ─────────► Pin 3 (Serial In)
GPIO4 (Data In) ◄────────── LV3      HV3 ◄────────── Pin 2 (Serial Out)
GPIO5 (Detect) ◄─────────── LV4      HV4 ◄────────── Pin 4 (SD)

GND ────────────────────── GND      GND ─────────── Pin 6 (GND)
3.3V ───────────────────── LV
                                    HV ◄─────────── Pin 1 (VCC +5V)
```

### Option 2: With Resistor Dividers (Simple)

For a simple build using voltage dividers for 5V→3.3V signals:

```
Game Boy (5V) → RP2040 (3.3V):
Use a voltage divider with 2kΩ and 3.3kΩ resistors

     5V Signal
        │
       2kΩ
        │
        ├────────► To RP2040 GPIO (≈3.1V)
        │
      3.3kΩ
        │
       GND

RP2040 (3.3V) → Game Boy (5V):
Direct connection is usually safe (3.3V is recognized as HIGH by 5V logic)
```

## Detailed Connection Instructions

### Step 1: Prepare the Link Cable

1. Cut the Game Boy link cable, or use a link port connector
2. Strip the wires and identify each pin using a multimeter
3. Verify pinout against the diagram above

### Step 2: Connect Level Shifters

1. Connect RP2040-Zero 3.3V to level shifter LV
2. Connect Game Boy cable VCC to level shifter HV
3. Connect all grounds together
4. Wire each signal line through the level shifter

### Step 3: Connect to RP2040-Zero

Follow the GPIO assignments table above:

1. **Clock (GPIO2)**: Connect to Game Boy Clock (Pin 5) through level shifter
2. **Data Out (GPIO3)**: Connect to Game Boy Serial In (Pin 3) through level shifter
3. **Data In (GPIO4)**: Connect to Game Boy Serial Out (Pin 2) through level shifter
4. **Detect (GPIO5)**: Connect to Game Boy SD (Pin 4) through level shifter
5. **Ground**: Connect to Game Boy GND (Pin 6)

### Step 4: Add Pull-up Resistors

Add 10kΩ pull-up resistors on the Game Boy side (5V) for:
- Clock line (Pin 5)
- Serial Out (Pin 2)
- Serial In (Pin 3)
- SD line (Pin 4)

These ensure clean signals when the line is idle.

## Testing the Hardware

### Visual Inspection Checklist
- [ ] All connections are secure
- [ ] No shorts between adjacent pins
- [ ] Level shifter correctly oriented
- [ ] Grounds are connected
- [ ] Pull-up resistors in place

### Initial Power-On Test

1. Connect RP2040-Zero to computer via USB
2. Verify the built-in LED lights up
3. Check that no components get hot
4. Use a multimeter to verify:
   - 3.3V on RP2040 power pin
   - Clean ground connections
   - No shorts between signal lines

### Link Cable Test

1. Flash the firmware to RP2040-Zero
2. Connect the link cable to a Game Boy
3. Power on the Game Boy
4. The RP2040 status LED should blink when trade is initiated
5. Check serial output for "Link: Cable connected" message

## Safety Notes

⚠️ **Important Safety Information**

- **Never** connect 5V directly to RP2040 GPIO pins
- Always use level shifters or voltage dividers
- Double-check polarity before connecting
- Game Boy and RP2040 should share a common ground
- Use a current-limited power supply for testing

## Troubleshooting

### No Connection Detected
- Check cable connections
- Verify level shifter is powered correctly
- Test continuity with multimeter

### RP2040 Not Responding
- Re-flash firmware
- Check USB connection
- Try different USB cable/port

### Trade Protocol Errors
- Verify clock signal is clean
- Check pull-up resistors
- Ensure ground connection is solid
- Reduce cable length if possible

## Advanced: Custom PCB

For a permanent solution, consider designing a custom PCB that includes:

- RP2040-Zero socket or direct RP2040 chip
- Integrated level shifters
- Game Boy link port connector
- USB-C connector
- Protection circuits
- Mounting holes

PCB design files may be added to this repository in the future.

## References

- [Game Boy Link Cable Pinout](https://pinouts.ru/Game/GameBoyLinkPort_pinout.shtml)
- [RP2040 Datasheet](https://datasheets.raspberrypi.com/rp2040/rp2040-datasheet.pdf)
- [Game Boy CPU Manual](https://gbdev.io/pandocs/)
- [Bidirectional Level Shifters](https://learn.sparkfun.com/tutorials/bi-directional-logic-level-converter-hookup-guide)
