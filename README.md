# AK820 Center Experimental

**An enhanced native Linux configuration utility for the AJAZZ AK820 Pro.**

![Platform](https://img.shields.io/badge/Platform-Linux-blue)
![Language](https://img.shields.io/badge/Language-C%2B%2B17-blue)
![Framework](https://img.shields.io/badge/Framework-Qt6-green)
![License](https://img.shields.io/badge/License-MIT-yellow)
![Status](https://img.shields.io/badge/Status-Experimental-orange)

## About

Original AK820 Center by [Twyx22](https://github.com/Twyx22/ak820-center).

This Experimental fork focuses on correcting HID protocol implementations, expanding keyboard configuration capabilities, improving reliability, and achieving feature parity with the official AJAZZ Windows software through reverse engineering.

## What's new in this fork

### Power Management

- Fixed broken automatic standby functionality.
- Corrected sleep timeout packet offsets.
- Restored the missing HID configuration header.
- Added sleep timeout validation.
- Replaced continuous battery polling with manual refresh.

### Advanced Keyboard Settings

- Alt+Tab lock.
- Alt+F4 lock.
- Windows key lock.
- Fn switch configuration.
- Five keyboard response-time settings.
- Response-time labels displayed in approximate milliseconds:
  - 2–3 ms
  - 5–6 ms
  - 8–9 ms
  - 13–14 ms
  - 17–18 ms

### Rebuilt Macro System

The original macro implementation has been substantially rewritten using the official Windows software as a protocol reference.

- Corrected macro memory layout.
- Corrected macro block headers.
- Keyboard press and release actions.
- Mouse press and release actions.
- Separate delay events.
- Configurable macro repeat counts.
- Corrected packet counts and padding.
- Restored missing packet terminators.
- Dedicated macro upload transaction.
- Automatic macro uploading when writing assigned key layers.
- Improved macro deletion and assignment handling.
- Macro memory bounds validation.

### Key Remapping

- Improved key assignment handling.
- Corrected disabled-key encoding.
- Improved modifier combinations.
- Keyboard and mouse action assignments.
- Base and Fn layer configuration.

### Wireless Protocol Research

- Reconstructed wireless configuration packet layouts.
- Corrected wireless checksum placement.
- Added experimental wireless packet encoding.
- Added wireless response validation.
- Added experimental wireless CLI functionality.

Wireless configuration is still under development.

### Additional Improvements

- Shared HID protocol encoders.
- Improved CLI argument validation.
- Improved error handling.
- Fixed Qt keyword collision in the macro encoder.
- Local Arch Linux package building.
- Expanded protocol documentation.
- Automated regression tests.

## Feature Status

| Feature | Status |
|---|---|
| Wired USB configuration | Supported |
| RGB lighting | Inherited from upstream |
| Per-key RGB | Inherited from upstream |
| TFT image and GIF uploads | Inherited from upstream |
| Automatic standby | Hardware verified |
| Macro playback | Hardware verified |
| Advanced keyboard settings | Implemented, testing ongoing |
| Response-time adjustment | Implemented, testing ongoing |
| Improved key remapping | Implemented, testing ongoing |
| Battery monitoring | Manual refresh |
| 2.4 GHz wireless configuration | Experimental |
| Bluetooth configuration | Planned |
| Music-reactive lighting | Planned |
| Automatic macro recording | Planned |
| Windows profile compatibility | Planned |
| Advanced TFT editor | Planned |
| Complete Windows feature parity | In development |

## Installation

### Arch Linux / CachyOS

Install the required dependencies:

```bash
sudo pacman -S --needed base-devel git cmake gcc qt6-base hidapi
```

Clone the experimental branch:

```bash
git clone -b experimental https://github.com/D40G/ak820-center.git
cd ak820-center
```

Run the regression tests:

```bash
bash tests/run-offline.sh
```

Build and install the local package:

```bash
cd packaging/local
makepkg -si
```

Launch the application:

```bash
ak820-center
```

### Building manually

From the project root:

```bash
cmake -S app -B app/build -DCMAKE_BUILD_TYPE=Release
cmake --build app/build --parallel
```

Run the compiled application:

```bash
./app/build/ak820-center
```

Device access may require the included udev rules. Review the device permissions before installing them. Running the graphical application as root is not recommended.

## Testing

Automated regression tests cover:

- All four standby timeout values.
- HID report-ID alignment.
- 384 keyboard settings combinations.
- Wireless checksum construction.
- Invalid input rejection.
- C++ protocol encoding.
- Macro block headers.
- Macro keyboard and mouse actions.
- Macro delays.
- Packet alignment and padding.
- Macro packet terminators.
- Memory limits.

Run all offline tests with:

```bash
bash tests/run-offline.sh
```

Offline tests do not require a connected keyboard.

Standby and macro playback have been successfully tested on physical AJAZZ AK820 Pro hardware running CachyOS.

## Reverse Engineering

This fork uses the official AJAZZ AK820 Pro Windows software V1.0.0.5 as a reference for reconstructing keyboard communication protocols.

Additional reverse-engineering documentation is available in:

- `PROTOCOL.md`
- `PARITY-STATUS.md`
- `SLEEP-FIX.md`
- `docs/reverse-engineering/`

The long-term objective is to reproduce the functionality of the official Windows software through a native Linux implementation without requiring Wine or a Windows installation.

## Roadmap

- [x] Fix automatic standby.
- [x] Rebuild macro encoding and upload functionality.
- [x] Verify physical macro playback.
- [x] Add advanced keyboard settings.
- [x] Add response-time configuration.
- [x] Add regression tests.
- [x] Add local Arch Linux packaging.
- [ ] Complete wireless configuration support.
- [ ] Investigate Bluetooth configuration.
- [ ] Implement automatic macro recording.
- [ ] Implement music-reactive RGB lighting.
- [ ] Implement Windows profile compatibility.
- [ ] Expand TFT editing capabilities.
- [ ] Implement comprehensive configuration readback.
- [ ] Verify compatibility across firmware revisions.
- [ ] Achieve complete Windows software feature parity wherever technically possible.

## Disclaimer

This project is experimental. Some reconstructed HID commands and configuration fields require further hardware validation.

Back up important keyboard profiles before testing experimental features.

This is an independent community-developed project and is not affiliated with or endorsed by AJAZZ.

## Credits

**Original developer:** [Twyx22](https://github.com/Twyx22)

**Original repository:** https://github.com/Twyx22/ak820-center

**Experimental fork maintainer:** [D40G](https://github.com/D40G)

The original developer's work established the foundation for native Linux configuration of the AJAZZ AK820 Pro. This fork builds upon that work through additional reverse engineering, protocol corrections, new functionality, and regression testing.

## License

MIT License.

Original copyright and license notices are retained. See [LICENSE](LICENSE) for details.
