// Links the row object: CTCMapwho::IsToBePlacedInMapwho: true inside the world map, else the answer of the thing-map manager at +0x10 of the world map.
#include <stdio.h>
#include <string.h>
class C3DVector;
class CWorldMap { public: bool IsPosInMap(const C3DVector& pos) const; };
class CTCBase { protected: const CWorldMap& PeekWorldMap() const; };
class CTCMapwho { public: bool IsToBePlacedInMapwho(const C3DVector& pos) const; };
namespace NThingMap { class CThingMapManager { public: bool IsToBePlacedInMapwho(const CTCMapwho& mapwho, const C3DVector& pos) const; }; }
static unsigned long g_map[8], g_self[4]; static float g_pos[3];
static bool g_inside, g_touches; static int g_peeks, g_asked, g_wrong;
const CWorldMap& CTCBase::PeekWorldMap() const { ++g_peeks; if (this != (const void*)g_self) ++g_wrong; return *(const CWorldMap*)g_map; }
bool CWorldMap::IsPosInMap(const C3DVector& pos) const { if (this != (const void*)g_map || &pos != (const void*)g_pos) ++g_wrong; return g_inside; }
bool NThingMap::CThingMapManager::IsToBePlacedInMapwho(const CTCMapwho& mapwho, const C3DVector& pos) const
{
    ++g_asked; if (this != (const void*)0x01234560 || &mapwho != (const void*)g_self || &pos != (const void*)g_pos) ++g_wrong; return g_touches;
}
#define CHECK(x) if (!(x)) { printf("0071a6d0_TEST FAIL line %d\n", __LINE__); return 1; }
int main()
{
    g_map[4] = 0x01234560;
    const CTCMapwho* mapwho = (const CTCMapwho*)g_self; const C3DVector& pos = *(const C3DVector*)g_pos;
    g_inside = true;  g_touches = false; CHECK(mapwho->IsToBePlacedInMapwho(pos) && g_peeks == 1 && g_asked == 0)
    g_inside = false; g_touches = false; CHECK(!mapwho->IsToBePlacedInMapwho(pos) && g_peeks == 3 && g_asked == 1)
    g_inside = false; g_touches = true;  CHECK(mapwho->IsToBePlacedInMapwho(pos) && g_peeks == 5 && g_asked == 2)
    CHECK(g_wrong == 0)
    printf("0071a6d0_TEST PASS\n");
    return 0;
}
