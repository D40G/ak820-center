#include "../common/settings_packet.h"
#include "../common/sleep_packet.h"
#include <assert.h>
#include <stdio.h>
int main(void) {
    unsigned int count=0;
    for (int flags=0; flags<8; ++flags)
    for (int fn=0; fn<2; ++fn)
    for (int sleep=0; sleep<4; ++sleep)
    for (int response=0; response<=5; ++response) {
        ak820_settings s={flags&1,(flags>>1)&1,(flags>>2)&1,fn,sleep,response};
        uint8_t p[64], w[65], wire[65], wireless_wire[33];
        assert(ak820_build_settings_packet(p,&s));
        assert(ak820_build_wireless_settings_draft(w,&s));
        const uint8_t expected[64]={0,1,s.disable_alt_tab,s.disable_alt_f4,s.disable_win,fn,sleep,0,response,[62]=0xaa,[63]=0x55};
        const uint8_t draft[65]={0,7,0x10,0,0,1,s.disable_alt_tab,s.disable_alt_f4,s.disable_win,fn,sleep,0,response,[18]=0xaa,[19]=0x55};
        assert(memcmp(p,expected,64)==0 && memcmp(w,draft,65)==0);
        assert(ak820_build_wireless_settings_report(wireless_wire,&s));
        assert(memcmp(wireless_wire,draft,32)==0);
        assert(wireless_wire[32]==(uint8_t)(7+0x10+1+s.disable_alt_tab+s.disable_alt_f4+s.disable_win+fn+sleep+response+0xaa+0x55));
        assert(ak820_wireless_reply_matches(wireless_wire,wireless_wire+1,32));
        assert(ak820_wireless_reply_matches(wireless_wire,wireless_wire,33));
        assert(!ak820_wireless_reply_matches(wireless_wire,wireless_wire+1,31));
        uint8_t invalid[32]={0x0f,1,1,0x11};
        assert(!ak820_wireless_reply_matches(wireless_wire,invalid,32));
        wire[0]=0; memcpy(wire+1,p,64);
        assert(wire[7]==sleep && wire[63]==0xaa && wire[64]==0x55);
        if (!flags && !fn && response==1) {
            uint8_t old[64]; assert(ak820_build_sleep_packet(old,sleep));
            assert(memcmp(old,p,64)==0);
        }
        ++count;
    }
    ak820_settings bad={0,0,0,0,4,1};
    uint8_t p[65]; memset(p,0xaa,65);
    assert(!ak820_build_settings_packet(p,&bad));
    assert(!ak820_build_wireless_settings_draft(p,&bad));
    for (int i=0;i<65;++i) assert(p[i]==0xaa);
    bad.sleep=1; bad.response=6; assert(!ak820_build_settings_packet(p,&bad));
    bad.response=1; bad.disable_win=2; assert(!ak820_build_settings_packet(p,&bad));
    assert(!ak820_build_settings_packet(p,NULL));
    printf("%u combinations checked, including legacy standby regression; invalid input rejected.\n",count);
}
