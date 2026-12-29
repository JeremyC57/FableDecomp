// Links the row object: CThingMapManager::IsToBePlacedInMapwho: the layer from the radius of the thing, the four corners of that layer, true when one of them has a map.
#include <stdio.h>
#include <string.h>
class CTCMapwho;
class C3DVector;
class C2DVector { public: float X, Y; };
namespace NThingMap {
class CMapCellPosInfoGroup { public: long words[17]; };
class CThingMapManager {
public:
    bool IsToBePlacedInMapwho(const CTCMapwho& mapwho, const C3DVector& pos) const;
protected:
    unsigned char GetThingMapwhoLevel(float radius) const;
    void GetThingLayerCellPositions(float radius, const C2DVector& pos, long layer, CMapCellPosInfoGroup& group) const;
};
}
static const void* g_manager = (const void*)0x01230000;
static int g_corner, g_levels, g_cells, g_wrong;
unsigned char NThingMap::CThingMapManager::GetThingMapwhoLevel(float radius) const { ++g_levels; if (this != g_manager || radius != 2.5f) ++g_wrong; return 0xC3; }
void NThingMap::CThingMapManager::GetThingLayerCellPositions(float radius, const C2DVector& pos, long layer, CMapCellPosInfoGroup& group) const
{
    ++g_cells;
    if (this != g_manager || radius != 2.5f || pos.X != 10.0f || pos.Y != -20.0f || layer != 0xC3) ++g_wrong;
    for (int i = 0; i < 17; ++i) group.words[i] = 0x55;                       // everything but the four maps
    for (int k = 0; k < 4; ++k) group.words[1 + 4 * k] = k == g_corner ? 0x77 : 0;
}
#define CHECK(x) if (!(x)) { printf("00637f40_TEST FAIL line %d\n", __LINE__); return 1; }
int main()
{
    unsigned long physics[20], thing[40], mapwho[4]; float pos[3] = { 10.0f, -20.0f, 30.0f };
    memset(physics, 0, sizeof physics); memset(thing, 0, sizeof thing); memset(mapwho, 0, sizeof mapwho);
    *(float*)&physics[13] = 2.5f; thing[24] = (unsigned long)physics; mapwho[1] = (unsigned long)thing;
    const NThingMap::CThingMapManager* manager = (const NThingMap::CThingMapManager*)g_manager;
    for (g_corner = 0; g_corner < 4; ++g_corner) CHECK(manager->IsToBePlacedInMapwho(*(const CTCMapwho*)mapwho, *(const C3DVector*)pos))
    CHECK(!manager->IsToBePlacedInMapwho(*(const CTCMapwho*)mapwho, *(const C3DVector*)pos))
    CHECK(g_levels == 5 && g_cells == 5 && g_wrong == 0)
    printf("00637f40_TEST PASS\n");
    return 0;
}
