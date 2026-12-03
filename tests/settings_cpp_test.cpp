#include "../common/settings_packet.h"
#include <array>
#include <cassert>
int main() {
    const ak820_settings s{1,0,1,1,3,5};
    std::array<uint8_t,64> p{};
    assert(ak820_build_settings_packet(p.data(), &s));
    assert(p[2]==1 && p[3]==0 && p[4]==1 && p[5]==1 && p[6]==3 && p[8]==5);
}
