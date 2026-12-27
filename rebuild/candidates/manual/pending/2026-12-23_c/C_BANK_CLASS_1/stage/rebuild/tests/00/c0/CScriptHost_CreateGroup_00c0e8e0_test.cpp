#include <cstdio>
class CStreamSoundBank;
static CStreamSoundBank* g_owner = 0; static unsigned long g_group = 0;
struct CDriverGroup { unsigned char _body[0x20]; CDriverGroup(CStreamSoundBank* owner, unsigned long group) { g_owner = owner; g_group = group; } };
class CStreamSoundBank { public: CDriverGroup* CreateGroup(unsigned long group) { return new CDriverGroup(this, group); } };
int main()
{
    CStreamSoundBank host;
    CDriverGroup* g = host.CreateGroup(7);
    bool ok = g != 0 && g_owner == &host && g_group == 7;
    delete g;
    if (!ok) { std::printf("00c0e8e0_TEST FAIL\n"); return 1; }
    std::printf("00c0e8e0_TEST PASS\n");
    return 0;
}
