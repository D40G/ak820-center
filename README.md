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
- Automated multi-distribution release candidate workflow (AppImage, DEB, RPM and Arch).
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

### Prebuilt Linux packages (release candidates)

Check [GitHub Releases](https://github.com/D40G/ak820-center/releases) for published downloads. The multi-distribution build workflow is being introduced; the formats below are **build targets, not a guarantee that binaries are available or tested yet**. If no suitable package has been published, build from source using the instructions below.

All current targets are **x86_64 (64-bit Intel/AMD)**. ARM builds are not provided.

| Distribution / platform | Package | Target versions |
|---|---|---|
| Portable Linux (preferred) | `.AppImage` | Ubuntu 22.04 build baseline; compatibility varies |
| Ubuntu | `.deb` | 22.04, 24.04, 26.04 |
| Debian | `.deb` | 12, 13 |
| Fedora | `.rpm` | 44, 45 |
| Arch Linux | `.pkg.tar.zst` | Rolling release |
| CachyOS / EndeavourOS | `.pkg.tar.zst` | Arch-compatible candidates |
| Mint, Pop!_OS, Nobara, openSUSE and other distros | AppImage or matching native package | Depends on system compatibility; not independently verified |

Choose a native package matching your distribution and release, or try the AppImage. Package builds using HIDAPI older than 0.14 include the GUI only, since `ak820ctl` requires the newer descriptor API. Check the release notes for the actual package contents.

### AppImage (portable Linux)

Download the `.AppImage` from a published release. Open a terminal in the download directory and replace `PACKAGE.AppImage` with the downloaded filename:

```bash
chmod +x ./PACKAGE.AppImage
./PACKAGE.AppImage
```

If your system lacks FUSE support, try the AppImage extraction fallback:

```bash
./PACKAGE.AppImage --appimage-extract-and-run
```

AppImage bundles application libraries but still depends on compatible host system libraries and drivers. It does not install device permissions automatically.

### USB device permissions

Connect the AK820 Pro via USB for supported configuration. If the keyboard cannot be detected or accessed, review the supplied `70-ak820-center-wired.rules` file (available separately with AppImage build artifacts or in [packaging/release](packaging/release)). On a typical systemd/udev desktop, run these commands from the directory containing that rule:

```bash
sudo install -Dm644 70-ak820-center-wired.rules /etc/udev/rules.d/70-ak820-center-wired.rules
sudo udevadm control --reload-rules
```

Unplug and reconnect the keyboard. The new native package candidates install the rule themselves. This candidate rule grants active local-seat access to the two supported wired device IDs; it is not yet hardware verified and does not grant wireless access. It still covers all hidraw interfaces for those IDs. Review any older manually installed rules for conflicts before changing them. Do not run the application as root or join the `input` group to bypass permissions.

### Arch Linux / CachyOS / EndeavourOS

Download the matching Arch package from a published release, if available:

```bash
sudo pacman -U ./PACKAGE.pkg.tar.zst
ak820-center
```

To build and install from source instead:

```bash
sudo pacman -S --needed base-devel git cmake gcc qt6-base hidapi
git clone -b experimental https://github.com/D40G/ak820-center.git
cd ak820-center
bash tests/run-offline.sh
cd packaging/local
makepkg -si
```

Run `makepkg` as a regular user; it requests elevated permissions for installation. Launch with `ak820-center`. The existing local package recipe is separate from the new CI release packaging and retains its original device rule and package version.

### Ubuntu / Debian

Download the DEB built for your exact distribution version, if available, then install it:

```bash
sudo apt install ./PACKAGE.deb
ak820-center
```

For a manual source build, install the development dependencies first:

```bash
sudo apt update
sudo apt install git build-essential cmake pkg-config qt6-base-dev libhidapi-dev
```

### Fedora

Download the RPM built for your Fedora release, if available:

```bash
sudo dnf install ./PACKAGE.rpm
ak820-center
```

For a manual source build:

```bash
sudo dnf install git gcc gcc-c++ make cmake pkgconf-pkg-config qt6-qtbase-devel hidapi-devel
```

### Other Linux distributions / building manually

Install Git, a C++17 compiler, CMake, Qt6 development libraries and HIDAPI development libraries using your distribution's package manager. Then clone and build:

```bash
git clone -b experimental https://github.com/D40G/ak820-center.git
cd ak820-center
bash tests/run-offline.sh
cmake -S packaging/release -B app/build-release -DCMAKE_BUILD_TYPE=Release
cmake --build app/build-release --parallel
./app/build-release/app/ak820-center
```

The release CMake wrapper includes a pkg-config fallback for HIDAPI on distributions that do not provide its CMake package. Alternatively, on systems with the upstream HIDAPI CMake configuration available (such as Arch), build the GUI directly using `cmake -S app -B app/build -DCMAKE_BUILD_TYPE=Release`, followed by `cmake --build app/build --parallel` and `./app/build/ak820-center`.

### Download integrity

When a release provides `SHA256SUMS`, download it alongside the package and compare the package's SHA-256 hash against the corresponding entry. If you have all files listed in the manifest, run:

```bash
sha256sum -c SHA256SUMS
```

A matching checksum verifies file integrity against the manifest, not independent proof of trust.

## Automated Linux builds

[GitHub Actions](https://github.com/D40G/ak820-center/actions) contains the **Linux release candidates** workflow. It can be run manually or triggered by an experimental tag such as `v1.1.0-experimental.2`. It builds version-specific DEB and RPM candidates, an Arch package and an AppImage. The workflow uploads Actions artifacts for inspection; it does **not** automatically publish public releases.

Maintainer setup, approved linuxdeploy checksums, build targets, package verification and the release checklist are documented in [docs/packaging/linux-releases.md](docs/packaging/linux-releases.md).

The initial packaging layer and workflow are candidates: syntax and offline protocol tests have passed during preparation, but actual multi-distribution builds, portable launch, package installation and the new device rule still require validation. Publish only tested assets, with checksums and applicable bundled-library license notices/source availability.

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

## Documentation

Full project documentation is available in the [Documentation Center](docs/README.md).

| Documentation | Description |
|---|---|
| [Development](docs/development/) | Application architecture and development |
| [Reverse Engineering](docs/reverse-engineering/) | HID protocols, commands, macros and feature parity |
| [Fixes](docs/fixes/) | Bug investigations and technical corrections |
| [Packaging](docs/packaging/) | Linux packaging and automated builds |
| [Release Notes](docs/releases/) | Version history and changes |

This fork uses the official AJAZZ AK820 Pro Windows software V1.0.0.5 as a reference for reconstructing keyboard communication protocols.

The long-term objective is to reproduce the functionality of the official Windows software through a native Linux implementation without requiring Wine or a Windows installation.

## Roadmap

- [x] Fix automatic standby.
- [x] Rebuild macro encoding and upload functionality.
- [x] Verify physical macro playback.
- [x] Add advanced keyboard settings.
- [x] Add response-time configuration.
- [x] Add regression tests.
- [x] Add local Arch Linux packaging.
- [x] Add multi-distribution build workflow.
- [ ] Validate and publish AppImage, DEB, RPM and Arch release assets.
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
