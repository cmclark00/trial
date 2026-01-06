# Game Boy Trade Protocol

This document describes the Pokemon trade protocol used by Generation 1 and 2 games.

## Overview

The Game Boy uses a custom serial communication protocol for the link cable:
- **Clock**: External clock, approximately 8 KHz (Game Boy) or 128 KHz (Game Boy Color)
- **Data Format**: 8-bit, MSB first
- **Mode**: Half-duplex synchronous serial

## Physical Layer

### Timing Characteristics

**Original Game Boy (DMG)**:
- Clock Frequency: ~8 KHz
- Bit Period: ~120 μs
- Data latched on rising clock edge

**Game Boy Color (GBC)**:
- Clock Frequency: 128 KHz (fast mode) or 8 KHz (compatible mode)
- Bit Period: ~8 μs (fast) or ~120 μs (slow)

### Signal Levels
- Logic HIGH: ~5V
- Logic LOW: ~0V
- Idle state: All lines HIGH

## Trade Protocol Overview

The Pokemon trade protocol is complex and involves multiple stages:

1. **Connection Handshake**
2. **Random Number Exchange**
3. **Trainer Data Exchange**
4. **Pokemon Data Exchange**
5. **Confirmation**
6. **Disconnection**

## Protocol Details

### Stage 1: Connection Handshake

Both Game Boys send preamble bytes to establish connection:

```
Master sends: 0x01
Slave sends:  0x01

Both receive the other's 0x01 byte
```

If both sides receive 0x01, they proceed to the next stage.

### Stage 2: Random Number Exchange

Used for trade confirmation and determining who is "master":

```
Both sides generate random numbers
Exchange happens over several bytes
```

### Stage 3: Trainer Data

Exchange trainer names, IDs, and other metadata:

```
Byte sequence:
- Trainer name (10 bytes + terminator)
- Trainer ID (2 bytes)
- Gender (Gen 2 only)
```

### Stage 4: Pokemon Data Exchange

The actual Pokemon data is sent:

**Generation 1 Format** (44 bytes for party Pokemon):
```
Offset  Size  Description
------  ----  -----------
0x00    1     Species
0x01    2     Current HP
0x03    1     Level
0x04    1     Status condition
0x05    2     Type
0x07    1     Catch rate / Held item
0x08    4     Moves
0x0C    2     Original Trainer ID
0x0E    3     Experience points
0x11    2     HP EV
0x13    2     Attack EV
0x15    2     Defense EV
0x17    2     Speed EV
0x19    2     Special EV
0x1B    2     IV data
0x1D    4     Move PP
0x21    1     Level
0x22    2     Max HP
0x24    2     Attack
0x26    2     Defense
0x28    2     Speed
0x2A    2     Special
```

**Generation 2 Format** (48 bytes for party Pokemon):
```
Offset  Size  Description
------  ----  -----------
0x00    1     Species
0x01    1     Held item
0x02    4     Moves
0x06    2     Trainer ID
0x08    3     Experience
0x0B    2     HP EV
0x0D    2     Attack EV
0x0F    2     Defense EV
0x11    2     Speed EV
0x13    2     Special EV
0x15    2     IV data
0x17    4     Move PP
0x1B    1     Happiness
0x1C    1     Pokerus
0x1D    2     Caught data
0x1F    1     Level
0x20    1     Status condition
0x22    2     Current HP
0x24    2     Max HP
0x26    2     Attack
0x28    2     Defense
0x2A    2     Speed
0x2C    2     Special Attack
0x2E    2     Special Defense
```

### Stage 5: Confirmation

Both sides send confirmation:

```
Send: 0x62
Expect: 0x62
```

If confirmed, trade is complete. Otherwise, trade is cancelled.

### Stage 6: Disconnection

Clean disconnection sequence to return to normal operation.

## Implementation Notes

### Simplified Protocol

For this project, we implement a simplified version:

1. Detect cable connection (SD pin goes low)
2. Send ready signal (0x00)
3. Receive Pokemon data block
4. Acknowledge receipt
5. Wait for user to edit
6. Send Pokemon data back
7. Receive confirmation

### Checksums

**Gen 2** uses a checksum for data integrity:

```c
uint8_t checksum = 0;
for (int i = 0; i < pokemon_data_length; i++) {
    checksum += pokemon_data[i];
}
```

The checksum is validated and must be recalculated after edits.

### Special Bytes

Common control bytes in the protocol:

| Byte | Meaning |
|------|---------|
| 0x00 | Ready / No data |
| 0x01 | Connected / Master |
| 0x02 | Slave |
| 0x60 | Waiting |
| 0x61 | Sending data |
| 0x62 | Confirmation |
| 0xFD | Cancel |
| 0xFE | Preamble |
| 0xFF | No connection / Error |

## Timing Requirements

### Timeouts

Implement timeouts to handle errors:

- **Connection timeout**: 10 seconds
- **Byte timeout**: 5 seconds
- **Trade timeout**: 30 seconds

If no data is received within timeout, reset the connection.

### Clock Handling

The clock is controlled by the Game Boy (master):

1. RP2040 waits for clock signal
2. When clock goes low, prepare data
3. When clock goes high, latch data
4. Read incoming data bit
5. Repeat for all 8 bits

## Testing Protocol Implementation

### Test Cases

1. **Loopback Test**: Connect Serial In to Serial Out, verify echo
2. **Byte Transfer Test**: Send known bytes, verify reception
3. **Trade Simulation**: Simulate full trade with test data
4. **Timeout Test**: Verify timeouts work correctly
5. **Error Recovery**: Test cancellation and retries

### Debugging Tips

- Use logic analyzer to capture signals
- Log all bytes sent/received
- Compare with known-good captures from real Game Boy trades
- Test with actual Game Boy hardware early

## References

- [Pokemon Data Structure (Gen 1)](https://bulbapedia.bulbagarden.net/wiki/Pok%C3%A9mon_data_structure_in_Generation_I)
- [Pokemon Data Structure (Gen 2)](https://bulbapedia.bulbagarden.net/wiki/Pok%C3%A9mon_data_structure_in_Generation_II)
- [Game Boy Serial Communication](https://gbdev.io/pandocs/Serial_Data_Transfer_(Link_Cable).html)
- [Pokemon Save File Research](https://projectpokemon.org/home/docs/)
- [GBDev Community](https://gbdev.io/)

## Future Enhancements

Potential improvements to the protocol implementation:

- Full support for Box Pokemon (not just Party)
- Support for trading items
- Multi-Pokemon trade support
- Trade between two RP2040 devices
- Capture and replay trade sequences
- Protocol fuzzing for robustness
