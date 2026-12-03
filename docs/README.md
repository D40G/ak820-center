# AK820 Center Experimental — Documentation

Central documentation for the native Linux implementation of the AJAZZ AK820 Pro configuration software.

## Development

- [Application development and architecture](development/app.md)
- [Application source code](../app/)
- [Shared protocol implementations](../common/)
- [Command-line tools](../tools/)
- [Regression tests](../tests/)

## Reverse Engineering

- [HID protocol documentation](reverse-engineering/PROTOCOL.md)
- [Windows feature parity status](reverse-engineering/PARITY-STATUS.md)
- [Macro protocol](reverse-engineering/macros.md)
- [Advanced keyboard settings](reverse-engineering/settings.md)
- [Command literal candidates](reverse-engineering/command-literal-candidates.tsv)
- [Transport call sites](reverse-engineering/transport-call-sites.tsv)

## Fixes and Investigations

- [Automatic standby and sleep timeout fix](fixes/SLEEP-FIX.md)

## Packaging and Distribution

- [Linux packaging and release workflow](packaging/linux-releases.md)
- [Release packaging source](../packaging/release/)
- [Local Arch Linux packaging](../packaging/local/)
- [GitHub Actions](https://github.com/D40G/ak820-center/actions)

## Releases

- [Release notes](releases/)
- [Download published releases](https://github.com/D40G/ak820-center/releases)

## Testing

Run the offline protocol regression tests from the repository root:

```bash
bash tests/run-offline.sh
```

Offline tests do not require a connected keyboard. Physical hardware validation is required for reconstructed device commands.

## Project Status

AK820 Center Experimental is an independent fork focused on improving reliability, expanding hardware support and achieving feature parity with the official Windows configuration software.

Reverse-engineered functionality may remain experimental until verified on physical hardware.

## Credits

- Original developer: [Twyx22](https://github.com/Twyx22)
- Experimental fork maintainer: [D40G](https://github.com/D40G)

See the [project README](../README.md) and [MIT license](../LICENSE) for additional information.
