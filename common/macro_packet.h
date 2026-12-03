#pragma once
#include <array>
#include <algorithm>
#include <cstdint>
#include <cstddef>
#include <vector>

namespace ak820::macro_protocol {
struct Action { uint16_t delay; uint8_t key, flags; };
using Sequence = std::vector<Action>;
constexpr size_t macroSlotCount = 100, capacity = 0xE00, tableSize = 400, packetSize = 64;

// Wired V1.0.0.5 image, reconstructed from 0x42D6F0. The vendor zeroes
// the image, marks explicitly empty records FF, and leaves unused macroSlotCount zero.
inline bool encode(const std::vector<Sequence>& macros, std::vector<uint8_t>& out) {
    out.clear();
    if (macros.size() > macroSlotCount) return false;
    std::array<uint8_t, capacity> image{};
    size_t off = tableSize;
    auto put16 = [&](size_t p, size_t value) {
        image[p] = uint8_t(value); image[p+1] = uint8_t(value >> 8);
    };
    auto packetCount = [](size_t end) { return end / packetSize + (end % packetSize ? 2 : 1); };
    for (size_t i = 0; i < macros.size(); ++i) {
        const auto& seq = macros[i];
        if (seq.empty()) { std::fill_n(image.begin()+i*4,4,0xFF); continue; }
        if (seq.size() > capacity / 4) return false;
        size_t events = 0;
        for (const auto& a : seq) {
            switch (a.flags) {
                case 0xB0: case 0x30:
                    if (!((a.key >= 4 && a.key <= 0x73) || (a.key >= 0xE0 && a.key <= 0xE7))) return false;
                    events += 2; break;
                case 0x90: case 0x10:
                    if (a.key != 1 && a.key != 2 && a.key != 4) return false;
                    events += 2; break;
                case 0x50: ++events; break;
                default: return false;
            }
        }
        const size_t end = off + 8 + events*4;
        if (packetCount(end)*packetSize > capacity) return false;
        put16(i*4,off); put16(off,events);
        size_t pos = off + 8;
        for (const auto& a : seq) {
            if (a.flags != 0x50) {
                image[pos+2] = a.key; image[pos+3] = a.flags; pos += 4;
            }
            put16(pos,std::max<uint16_t>(10,a.delay)); image[pos+3] = 0x50; pos += 4;
        }
        off = end;
    }
    const size_t len = packetCount(off)*packetSize;
    image[len-2]=0xAA; image[len-1]=0x55;
    out.assign(image.begin(),image.begin()+len);
    return true;
}
}
