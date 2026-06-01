# CLAUDE.md

This file provides guidance to Claude Code (claude.ai/code) when working with code in this repository.

## Project Overview

This is the DSC Keybus Interface library, which directly interfaces Arduino, ESP8266, ESP32, and ESP32-S2 microcontrollers to DSC PowerSeries and Classic series security systems. The library enables integration with home automation, remote control as a virtual keypad, notifications on alarm events, and emulating DSC panels to connect DSC keypads.

## Architecture

The library uses a multi-class architecture with specialized interfaces for different DSC system types:

### Core Classes
- **`dscKeybusInterface`** (declared in `src/dscKeybus.h`, implemented in `src/dscKeybusInterface.cpp`): Main class for DSC PowerSeries panels, handles Keybus protocol communication
- **`dscClassicInterface`** (`src/dscClassic.h/.cpp`): Interface for DSC Classic series (PC1500/PC1550/PC2550)
- **`dscKeypadInterface`** (`src/dscKeypad.h/.cpp`): Emulates DSC panel to connect keypads as input devices
- **`dscClassicKeypadInterface`** (`src/dscClassicKeypad.h/.cpp`): Classic series keypad interface

**`src/dscKeybusInterface.h`** is the umbrella header every sketch includes (`#include <dscKeybusInterface.h>`). It reads the compilation flags below, conditionally includes the matching class header, and defines the classes' static members.

### Compilation Configuration
The library uses preprocessor directives to select the appropriate interface:
- Default: DSC PowerSeries support
- `#define dscClassicSeries`: Enables DSC Classic series support
- `#define dscKeypad`: Enables keypad interface mode
- `#define dscClassicKeypad`: Enables Classic keypad interface mode

These `#define` directives must be placed **before** `#include <dscKeybusInterface.h>` in the sketch to take effect (examples ship them commented-out above the include).

### Key Components
- **Protocol Processing** (`dscKeybusProcessData.cpp`): Decodes and processes Keybus data
- **Data Printing** (`dscKeybusPrintData.cpp`): Formats and displays decoded messages
- **Interrupt Handling**: Uses hardware interrupts and timers for precise Keybus timing

## Memory Configuration

Memory usage is configurable via constants in header files:
- **Arduino**: 4 partitions, 32 zones, 10 buffered commands
- **ESP8266/ESP32**: 8 partitions, 64 zones, 50 buffered commands

Adjust `dscPartitions`, `dscZones`, and `dscBufferSize` in `src/dscKeybus.h` or `src/dscClassic.h` to customize memory usage.

## Development Commands

This is an Arduino/PlatformIO library project without traditional build commands. Development workflow:

### Arduino IDE
1. Install library: `Sketch > Include Library > Manage Libraries` → Search "DSC"
2. Select example: `File > Examples > dscKeybusInterface`
3. Configure pins and options in sketch
4. Upload to microcontroller

### PlatformIO
```bash
# Install library
platformio lib install "dscKeybusInterface"

# Build specific example
cd examples/esp32/Status/
pio run

# Upload to device
pio run -t upload
```

## Testing and Verification

### Basic Testing
1. Use `KeybusReader` example to verify data capture without CRC errors
2. Use `Status` example to verify system state tracking
3. For virtual keypad: test key transmission in `KeybusReader`

### Hardware Requirements
- Proper resistor voltage dividers (15kΩ/10kΩ for Arduino, 33kΩ/10kΩ for ESP)
- NPN transistor for virtual keypad writes
- Soldered connections (breadboards cause timing issues)

## Example Sketches Structure

The library includes 51+ example sketches organized by platform:
- `examples/Arduino/`: ATmega328P/2560 examples
- `examples/esp8266/`: ESP8266 examples  
- `examples/esp32/`: ESP32 examples

### Key Examples
- **Status**: Basic system monitoring and virtual keypad
- **HomeAssistant-MQTT**: Home Assistant integration
- **Homebridge-MQTT**: Apple HomeKit integration
- **VirtualKeypad-Web**: Web-based keypad interface
- **Unlocker**: Finds unknown installer codes
- **KeypadInterface**: Use DSC keypads without panel

## Configuration Notes

### DSC Panel Configuration
Access via `*8 + installer code`:
- **Swinger shutdown**: Set to `000` to disable 3-alert limit
- **AC power delay**: Set to `000` for immediate power failure reporting
- **Classic series**: Enable Communicator (section 12) and PC16-OUT (section 13)

### Pin Configuration
- **Arduino**: Clock pin must be hardware interrupt capable (2 or 3 on Uno)
- **ESP8266**: Use normally-low GPIO pins (D1, D2, D8) 
- **ESP32**: Use non-boot signal pins (4, 13, 16-39)

## Protocol Details

The Keybus operates at ~12.6V (PowerSeries) or ~13.75V (Classic). Data capture uses:
- Hardware pin-change interrupts for clock detection
- Timer interrupts 250μs after clock changes for data reading
- Non-blocking design for real-time performance

## Integration Patterns

When creating new integrations:
1. Extend existing examples rather than starting from scratch
2. Use the status change flags (`statusChanged`, `armedChanged`, etc.)
3. Check `keybusConnected` for communication health
4. Handle multiple partitions using arrays indexed by partition number
5. Use `resetStatus()` after initialization or network reconnection