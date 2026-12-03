# AJAZZ V1.0.0.5 settings and transport evidence

Reference: user-provided AJAZZ AK820 Pro Triple Mode 0.85-inch RGB V1.0.0.5 installer. No installer or vendor executable is redistributed in this source archive.

## Extraction and reliability

Manual LZMA recovery produced the file beginning at offset 0 of the 34,128,851-byte decompressed payload. Its x86 CALL/JMP operands were still transformed by the Inno Setup compressor. Restoring the relative operands using the Inno Setup 5.3.9+ 64 KiB-block filter yields coherent direct calls to the known HID routines. The installer entry checksum was not recovered, so the reconstructed PE has not been independently authenticated against the original uncompressed file. Static evidence below refers to that reconstruction, not a hardware capture.

- Filtered PE SHA-256: `76a53c95cfbca1a54ff1207c88512d7686df870ebdd973c6cbeb04235793fb3a`
- Restored PE SHA-256: `14b6919b59b86f6bd1465e544032b41ca4f12ca35e36bd81d3ab33aca14a605a`
- Instruction filter reference: https://github.com/YenForYang/innounp/blob/master/Extract.pas (TransformCallInstructions5309)
- Independent check recommended: extract the same installer with innoextract, verify file hashes, then run objdump -d -Mintel on the extracted DeviceDriver.exe.

## Wired settings

The following addresses are virtual addresses in the 32-bit PE, image base 0x00400000. The wired settings routine calls `0x44EED0` at `0x4140B5`, `0x4140D7`, `0x414258` and `0x414282`.

| Address | Finding |
|---|---|
| 0x4140A0 | START prefix 04 18 |
| 0x4140BF | settings prefix 04 17 |
| 0x4140C8 / 0x4140CC | sets subcommand 1 and value 1 |
| 0x4140F8 | data header 00 01 |
| 0x414134 / 0x414140 / 0x41414E | writes the three checkbox states at payload offsets 2, 3, 4 |
| 0x413848 / 0x4138A9 | disable_alttab string resolves to UI member +0x678 |
| 0x4138BF / 0x41391F | disable_altf4 string resolves to UI member +0x67C |
| 0x413935 / 0x413990 | disable_win string resolves to UI member +0x680 |
| 0x41419C | Fn switch, payload offset 5 |
| 0x4141EE | sleep, payload offset 6 |
| 0x414240 | response time, payload offset 8 |
| 0x414246 | AA 55 at payload offsets 62–63 |
| 0x41426D | COMMIT prefix 04 02 |
| 0x44EF44–0x44EF72 | zeroes a 65-byte buffer and copies 64 caller bytes starting at wire byte 1 |

The settings routine uses zero-valued START fields and sends the data packet with a no-read flag; the existing Linux generic transaction has START flag 1, reads after data, and sends FINISH. The previous standby fix worked on the user's physical keyboard, so this development version retains the proven Linux transaction rather than changing those details without captures. These are unresolved transport differences, not evidence of byte-for-byte equivalence.

## Wireless settings

At 0x4345AB the dispatcher calls the wired function 0x414060 for connection mode 0. At 0x4345CA it calls 0x4142D0 for mode 2. The latter builds a 65-byte buffer with an initial report ID and a 07 10 prefix. It calls 0x44F5F0 at 0x41447C with length 65.

| Wire offset | Field |
|---:|---|
| 0 | 00 report ID |
| 1–2 | 07 10 |
| 5 | 01 |
| 6–8 | Alt+Tab, Alt+F4, Windows/Super locks |
| 9 | Fn code |
| 10 | sleep code |
| 12 | response code |
| 18–19 | AA 55 |
| 32 | sum of the initialized 65-byte buffer modulo 256 |

Other bytes in this particular buffer are zeroed. At 0x44F660–0x44F66B, the caller-specified byte count is summed and the checksum is stored at buffer offset 0x20 (32). At 0x44F679 and 0x44F69A the first 33 bytes are sent to 0x451220, whose call at 0x45128D resolves through the import table to WriteFile. The reply comparison occurs at 0x44F725–0x44F73F. Separate 0x0F and 0x1F packets have call sites at 0x4351C1 and 0x4346BA. Their complete effects and sequencing are not yet hardware-tested. The experimental CLI writes only the settings packet with an explicit opt-in; it does not automatically send the apply/reset/firmware commands.

`transport-call-sites.tsv` enumerates direct references to the six identified transport functions across the reconstructed .text section. It does not include indirect calls, every function, or proof of command semantics. `command-literal-candidates.tsv` is a heuristic list of stack writes starting with 04, not a list of safe hardware commands. For example, an indexed keymap slot containing 04 2B represents modifier/key bytes, not necessarily a command; such indexed writes were excluded.

## Runtime validation still needed

Capture single-setting changes in official Windows software with USBPcap. Compare each capture to the offline encoder and only then compare the observed Linux HID requests and responses. Test all modes independently. Confirm persistent behavior after disconnect/reconnect. Use no speculative firmware/ISP writes.
