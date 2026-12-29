// Links the row object: CThingMapManager::Init: layer table, world, Clear, then a grid of 128-unit cells from the box that slot 13 of the world map gives.
#include <stdio.h>
#include <string.h>
class CWorld;
static int g_order, g_wrong; static const void *g_clear, *g_vector; static unsigned int g_size;
namespace std { template<class T> class allocator; template<class T, class A> class vector { public: void resize(unsigned int size); }; }
namespace NThingMap {
void __fastcall InitLayerInfo();
class CThingMapManager { public: class CThingMapInfo; void Init(CWorld* world, long); protected: void Clear(); };
}
void __fastcall NThingMap::InitLayerInfo() { g_order = g_order * 10 + 1; }
void NThingMap::CThingMapManager::Clear() { g_order = g_order * 10 + 2; g_clear = this; ((unsigned long*)this)[12] = ((unsigned long*)this)[13] = 0; }
typedef std::vector<NThingMap::CThingMapManager::CThingMapInfo, std::allocator<NThingMap::CThingMapManager::CThingMapInfo> > TInfos;
template<> void TInfos::resize(unsigned int size) { g_order = g_order * 10 + 3; g_vector = this; g_size = size; }
#define W(n) virtual long n() { ++g_wrong; return 0; }
struct WorldMap {
    W(a0) W(a1) W(a2) W(a3) W(a4) W(a5) W(a6) W(a7) W(a8) W(a9) W(b0) W(b1) W(b2)
    virtual const long* Box() { return box; }
    W(c0) long box[4];
};
struct World {
    W(a0) W(a1) W(a2) W(a3) W(a4) W(a5) W(a6) W(a7) W(a8) W(a9) W(b0) W(b1)
    virtual WorldMap* Map() { return map; }
    W(c0) WorldMap* map;
};
#define CHECK(x) if (!(x)) { printf("00638540_TEST FAIL line %d\n", __LINE__); return 1; }
int main()
{
    WorldMap map; World world; world.map = &map;
    map.box[0] = -256; map.box[1] = 64; map.box[2] = 640; map.box[3] = 463;    // 896 / 128 = 7, 399 / 128 = 3
    unsigned long manager[15];
    for (int i = 0; i < 15; ++i) manager[i] = 0x100 + i;
    ((NThingMap::CThingMapManager*)manager)->Init((CWorld*)&world, 99);
    CHECK(g_order == 123 && g_wrong == 0 && g_clear == manager && g_vector == &manager[2] && g_size == 21)
    CHECK(manager[1] == (unsigned long)&world && manager[12] == 7 && manager[13] == 3 && manager[11] == 0x10b && manager[14] == 0x10e)
    printf("00638540_TEST PASS\n");
    return 0;
}
