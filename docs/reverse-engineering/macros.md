# Wired macro repair, local package 1.0.1-4

Reconstructed the user-supplied V1.0.0.5 executable from the Inno Setup LZMA
payload and reversed the CALL/JMP filter. Reconstructed SHA-256 matches the
previous settings investigation: 14b6919b59b86f6bd1465e544032b41ca4f12ca35e36bd81d3ab33aca14a605a.
The installer entry checksum has not been independently verified. No vendor
binaries are included or executed. No device was connected to the analysis host.

| Address | Evidence |
|---|---|
| 42D75B–42D770 | Macro OPEN command 04 19 |
| 42D775–42D795 | Zero 0xE00 bytes, first block offset 0x190 |
| 42D8AA–42D8B4 | Store two-byte offset at slot * 4 |
| 42D8D1–42D907 | First event starts at block offset 8 |
| 42D969, 42D9A1 | Keyboard press B0, release 30 |
| 42D9B5–42DA16 | Mouse press/release |
| 42DA29–42DA5A | Separate delay event, clamp to minimum 10 ms |
| 42DABB–42DAD7 | Event count in header, advance by 8 + count * 4 |
| 42DAF0 | Explicit empty macro gets FFFFFFFF index |
| 42DBA3–42DBD9 | Compute floor(end/64)+1 or +2 for remainder; write AA55 at end |
| 42DBEA–42DC38 | 04 15, wait, raw image transfer, wait, 04 02 |
| 44EFD5–44F08E | Multi-report transport sends feature reports without reading replies |

Previous Linux upload advertised N reports but transmitted N-1: sendMulti used
integer division and the 2-byte trailer was outside all transmitted reports.
It also used a 4-byte block header and folded action and delay into a single
record, while the vendor uses an 8-byte header and separate delay records.
The new encoder uses the vendor framing and validates bounds before any write.
Macro upload uses the vendor sequence, not the generic START/FINISH sequence.
The ACK check retains the Linux project's stricter command echo check; this
may need adjustment based on actual hardware replies. A rejected or failed
transfer is not committed. There is no automatic retry of an entire transaction.

The UI now shows approximate wired response times 2-3, 5-6, 8-9, 13-14 and
17-18 ms; codes 1–5 are unchanged and raw code 0 remains explicit. These ranges
are corroborated by https://gist.github.com/TheJenos/9d5116a1dd6896388b4fb6f5fbf66ce7
(static analysis of a different driver version; not measurements of this device).
That reference also independently describes the macro header, delays and packet
count. Its illustrative encoder fills all unused index slots with FF, whereas
this V1.0.0.5 disassembly zeroes the image and marks only explicit empty records FF.

Existing local macro actions now interpret the stored delay as time AFTER each
key/mouse action, as the vendor routine does. Standalone pauses retain duration.
Deleting a macro adjusts both local keymap layers; rewrite both layers and the
macro image after deletion. Applying a layer with macro bindings uploads macros
first. Trigger code mapping remains unverified; try Play N times, count 1 first.
A default repeat byte of 1 is used for newly assigned non-N-times macros rather
than 0; this is a candidate compatibility change, not hardware-verified.

Offline tests cover the known byte layout, empty and occupied indexes, two
keyboard events, mouse events, pauses, long delays, packet alignment, final
terminator, invalid flags, and image capacity. Prior standby and settings tests
are unchanged and pass. Full Qt application build is blocked in the analysis
container because Qt6 development files are missing. No claim of successful
physical macro playback is made until tested on the user's keyboard.
