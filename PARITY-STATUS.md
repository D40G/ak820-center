# AK820 Center — feature parity development snapshot

**This is not a complete Windows clone.** It extends the known working standby source, corrects statically recovered transport details, and documents the missing work. Only the earlier standby fix was confirmed on physical hardware by the user; new functionality has not been verified on a keyboard.

## Implemented in this snapshot

- Shared six-field wired settings encoder; GUI and CLI controls for all six fields.
- Local persistence for chosen settings, with explicit confirmation of full-packet writes. No device readback is claimed.
- Exact reconstructed wireless settings report and checksum builder; separate opt-in CLI experiment that restricts device/interface/report shape and logs the response. Not enabled in GUI.
- Correct remapping dialog stack selection; disabled key uses the documented 05 03 encoding; combined modifiers and additional documented macro triggers are exposed.
- Correct mouse-button and delay selection in the macro editor, including the incorrect display of keyboard releases as mouse actions.
- Reverse-rainbow CLI range correction.
- Offline regression tests and corrected protocol documentation, direct transport-call inventory and installer analysis notes.
- Local Arch package recipe that builds this source instead of downloading upstream.

## Feature coverage against vendor application

| Area | Status / gap |
|---|---|
| Wired USB connection | Existing implementation; transport parity not proven |
| 2.4 GHz connection | Settings-only experimental CLI; other commands and connection lifecycle missing |
| Bluetooth | Configuration support not established |
| Sleep | Previous fix physically verified; retained regression |
| Shortcut locks, Fn switch, response time | New wired controls; static field evidence; hardware and enum checks required |
| RGB onboard effects | Existing; IDs, timing, exact controls not fully validated |
| Real-time lighting / custom schemes | Existing static custom RGB, incomplete live editing, import/export and wireless behavior |
| Music-reactive lighting | Missing; host audio analysis and streaming protocol require tracing |
| Base/Fn keymaps | Existing; some editor fixes added; extended actions, single-key update and all shortcuts need verification |
| Keyboard/mouse macros | Corrected wired encoder and upload sequence, offline tested; hardware testing, full recording, trigger semantics and file compatibility remain |
| Program, file, website and text actions | Vendor UI exposes these labels; implementation/availability on this model and Linux desktop equivalents need tracing |
| Windows profile storage | Vendor SQL strings show profile/config/key/macro tables; exact schema and import/export not mapped |
| Battery, clock | Existing; battery polling manual, device mode behavior not fully verified |
| TFT uploads | Existing 30-frame limit; vendor configuration declares 140; device memory and safe upload limit not established |
| TFT frame editor | Vendor supports drawing, text, frame copying/deletion, per-frame delays, GIF export; Linux only imports/previews/uploads |
| Reset / factory reset | Vendor UI exposes labels; command paths and effects not verified, intentionally not enabled |
| Tray/startup, localization | Partial/missing |
| Driver update / firmware update | Vendor UI exposes labels; supplied model XML firmware fields empty; no automatic updates or ISP access added |

The complete UI label list may include generic vendor software functions that are disabled for this specific hardware. A label alone does not establish that the AK820 Pro firmware supports a command.

## Build and test

On Arch/CachyOS: `sudo pacman -S --needed base-devel cmake qt6-base hidapi`.

Offline test: `bash tests/run-offline.sh`.

GUI: `cmake -S app -B app/build -DCMAKE_BUILD_TYPE=Release` then `cmake --build app/build --clean-first --parallel`, then `./app/build/ak820-center`.

CLI: `gcc -std=gnu11 -O2 -Wall tools/ak820ctl.c -o ak820ctl -lhidapi-hidraw`.

Offline packet dump: `./ak820ctl settings-dump 1 0 1 0 0 0` (sleep, Fn, response, Alt+Tab, Alt+F4, Win). No device access for this command.

Experimental wireless: disconnect the USB cable, select 2.4 GHz mode, close other keyboard utilities, and use only after reviewing the evidence: `./ak820ctl settings-wireless --experimental 1 0 1 0 0 0`. This writes all six settings. A matching reply is not proof of success. Do not run with sudo. If the device is incompatible or responds unexpectedly, stop rather than attempting arbitrary packets.

Local Arch package: `cd packaging/local && makepkg -si` (package version 1.0.1-3). This installs a development snapshot replacing the existing package. Test the GUI without installing first, and keep your previously working package available to roll back. Original upstream PKGBUILD is untouched. Do not add the input group or change udev permissions for these new features.

## Validation in the analysis environment

The shared C and C++ encoders compile and the offline tests cover all 384 combinations of supported input codes, wire alignment, wireless checksum and matching reply format, invalid values and the earlier standby packet. These tests establish agreement with the reconstructed packet model, not firmware acceptance. The full Qt/HID application and CLI require dependencies absent from this environment. No device or Windows VM is attached. The complete native application is not certified or tested.

See docs/reverse-engineering/settings.md for evidence, uncertainty and next tests. Do not submit the entire development snapshot as a production fix to the upstream repository without testing.
