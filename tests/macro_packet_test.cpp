#include "../common/macro_packet.h"
#include <cassert>
#include <iostream>
using namespace ak820::macro_protocol;
int main() {
    std::vector<uint8_t> p;
    assert(encode({{{50,4,0xB0},{50,4,0x30}}},p));
    assert(p.size()==512 && p[0]==0x90 && p[1]==1 && p[4]==0);
    const std::vector<uint8_t> block={4,0,0,0,0,0,0,0,0,0,4,0xB0,50,0,0,0x50,0,0,4,0x30,50,0,0,0x50};
    assert(std::equal(block.begin(),block.end(),p.begin()+400));
    assert(p[510]==0xAA && p[511]==0x55);
    assert(encode({{},{{0,1,0x90},{0x1234,1,0x10},{0,0,0x50}}},p));
    assert(p[0]==255 && p[3]==255 && p[4]==0x90 && p[5]==1 && p[400]==5);
    assert(p[411]==0x90 && p[412]==10 && p[415]==0x50);
    assert(p[419]==0x10 && p[420]==0x34 && p[421]==0x12 && p[423]==0x50 && p[424]==10 && p[427]==0x50);
    // End at 448, so vendor sends exactly 8 reports including terminator.
    assert(encode({Sequence(5,{50,4,0xB0})},p) && p.size()==512);
    // End at 456: vendor sends 9 reports, not 8.
    assert(encode({Sequence(6,{50,4,0xB0})},p) && p.size()==576);
    assert(p[574]==0xAA && p[575]==0x55);
    assert(encode({},p) && p.size()==512);
    assert(!encode(std::vector<Sequence>(101),p) && p.empty());
    assert(!encode({{{0,0,0xB0}}},p));
    assert(!encode({{{0,4,0xFF}}},p));
    assert(!encode({{{10,3,0x90}}},p));
    assert(!encode({Sequence(400,{50,4,0xB0})},p));
    assert(encode({Sequence(380,{50,4,0xB0})},p));
    assert(p.size()<=capacity && p.size()%64==0 && p[p.size()-2]==0xAA);
    std::cout << "Macro image regression tests passed (headers, actions, delays, padding, terminators, limits).\n";
}
