# NMEA2000_WindowsCAN

A Windows-specific implementation of the NMEA2000 CAN interface for Timo Lappalainen's NMEA2000 library. This module enables NMEA2000 communication on Windows using CANalyst-II compatible adapters (e.g., Innomaker USB-CAN, Geschwister Schneider CAN adapters).

## Overview

This library provides a drop-in replacement for `NMEA2000_SocketCAN` on Windows platforms. It uses the CANalyst-II DLL to interface with USB-CAN adapters, allowing NMEA2000 data transmission and reception at 250 kbps.

### Key Features
- Compatible with CANalyst-II software and adapters.
- Supports NMEA2000 protocol decoding and transmission.
- Integrates seamlessly with the NMEA2000 library's base class `tNMEA2000`.
- Configurable device type, index, and channel.

## Dependencies

- **Qt**: For building the parent application (n2kstudio).
- **CANalyst-II**: Windows CAN analysis software (includes ControlCAN.dll). Download from [ZLG's website](https://www.zlg.cn/).
- **Windows**: 7/8/10/11 (32/64-bit).
- **Compiler**: MSVC (via Visual Studio) or MinGW.

## Installation

1. Install Qt for Windows (with MSVC support).
2. Install CANalyst-II and ensure `ControlCAN.dll` is in your system's PATH or the application's directory.
3. Clone or submodule this repo into your project.

## Usage

### Integration with NMEA2000 Library

Include the header and use the class similarly to `NMEA2000_SocketCAN`:

```cpp
#include "NMEA2000_WindowsCAN.h"

// Create instance (defaults: device type 4, index 0, channel 0)
tNMEA2000_WindowsCAN* nmea2000 = new tNMEA2000_WindowsCAN();

// Or specify custom parameters
tNMEA2000_WindowsCAN* nmea2000 = new tNMEA2000_WindowsCAN(4, 0, 0);  // devType, devIdx, canIdx

// Use as normal tNMEA2000 object
nmea2000->Open();
```

### Configuration

- **Device Type**: Typically 4 for USBCAN adapters.
- **Device Index**: 0 for the first adapter.
- **CAN Channel**: 0 for the primary channel.
- **Bitrate**: Fixed at 250 kbps (NMEA2000 standard).

Modify the constructor parameters as needed for your hardware.

## Building

This is typically built as part of a larger Qt project (e.g., n2kstudio). Ensure your `.pro` file includes:

```
win32 {
    SOURCES += path/to/NMEA2000_WindowsCAN.cpp
    DEFINES += WINDOWS_CAN
}
```

Compile with qmake and make (or your preferred Qt build system).

## Testing

1. Connect a compatible USB-CAN adapter.
2. Run CANalyst-II to verify the adapter is detected.
3. Build and run your application.
4. Monitor CAN traffic using CANalyst-II's tools.

## Troubleshooting

- **DLL Not Found**: Ensure `ControlCAN.dll` is accessible. Copy it to your build output directory.
- **Adapter Not Detected**: Check device manager for the adapter. Reinstall CANalyst-II drivers.
- **Build Errors**: Verify Qt and MSVC setup. Ensure no conflicts with other CAN libraries.
- **Performance**: USB latency may be higher than native CAN; test in real-time scenarios.

## License

This project is licensed under the MIT License - see the [LICENSE](LICENSE) file for details. Based on the NMEA2000 library by Timo Lappalainen.

## Contributing

Contributions are welcome! Please submit issues or pull requests on GitHub.

## Related Projects

- [NMEA2000 Library](https://github.com/ttlappalainen/NMEA2000) - Core NMEA2000 implementation.
- [n2kstudio](https://github.com/davidhoy/n2kstudio) - Qt application using this module.
- [CANalyst-II](https://www.zlg.cn/) - Windows CAN software ecosystem.