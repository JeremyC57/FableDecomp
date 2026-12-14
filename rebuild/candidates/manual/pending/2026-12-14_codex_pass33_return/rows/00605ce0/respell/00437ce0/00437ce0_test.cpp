#define FABLE_TEST_LINK_SUBJECT
#include <assert.h>
#include <stdio.h>
class CMiniMapDisplay;
class CPlayerGui { public: CMiniMapDisplay& GetMiniMap(); };
int main()
{
    unsigned long gui[0x380/4] = {0};
    unsigned long draws[4][0x160/4] = {0};
    for (unsigned i = 0; i < 8192; ++i) {
        unsigned index = (i ^ (i >> 3)) % 4;
        gui[0x160/4] = reinterpret_cast<unsigned long>(draws[index]);
        gui[0x164/4] = i;
        draws[index][0x28/4] = 0x74800000u + i;
        CMiniMapDisplay& map = reinterpret_cast<CPlayerGui*>(gui)->GetMiniMap();
        assert(&map == reinterpret_cast<CMiniMapDisplay*>(&draws[index][0x28/4]));
        assert(*reinterpret_cast<unsigned long*>(&map) == 0x74800000u + i);
        assert(gui[0x164/4] == i);
    }
    puts("00437ce0_TEST PASS 8192 minimap subobject identity cases");
    return 0;
}
