// Test for 0x006C20B0 CLevelLoader::CObject::OnAdd(const CLevelLoader&): remembers the loader and marks every region
// level's map as loading (CWorldMap::SetMapAsLoading(level, true)), in order, on the loader's world map.
// The loader / object are a byte-layout model of the retail CLevelLoader (WorldMap +0x1c) and CLevelLoader::CObject
// (PLevelLoader +0xc, RegionLevelFiles STLport start / finish / end +0x10); the world map is the shared CWorldMap, whose
// SetMapAsLoading body here records its calls.
#define FABLE_RETAIL_CWORLDMAP
#define FABLE_RETAIL_LEVEL_LOADER_OBJECT_LOAD_PASS29
#define FABLE_RETAIL_CCHARSTRING
#include <stdio.h>
#include <string.h>
#include "fable_string.h"
#include "engine/CWorldMap.h"
class CLevelLoader {
public:
    class CObject {
    public:
        class CLevelFiles {                                  // 28 bytes
        public:
            long          LevelID;                           // +0x00
            unsigned char _files04[0x18];                    // +0x04 three CCountedPointer<CAFile>
        };
        unsigned char                  LoadableSections[0x0c];   // +0x00 set<CCharString> (STLport, 12 bytes)
        CLevelLoader*                  PLevelLoader;             // +0x0c
        CLevelFiles*                   RegionLevelFiles[3];      // +0x10 vector<CLevelFiles>: start, finish, end of storage
        void OnAdd(const CLevelLoader& loader);
    };
    unsigned char  _pad00[0x1c];
    CWorldMap*     WorldMap;                                     // +0x1c
};

static long g_changed[8]; static int g_n; static const CWorldMap* g_map; static bool g_flag = true;
void CWorldMap::SetMapAsLoading(long mapIndex, bool loading) { g_map = this; g_changed[g_n++] = mapIndex; g_flag = g_flag && loading; }
static double g_mapStorage[64];
int main()
{
    CWorldMap* map = reinterpret_cast<CWorldMap*>(g_mapStorage);
    CLevelLoader loader; memset(&loader, 0, sizeof loader); loader.WorldMap = map;
    CLevelLoader::CObject::CLevelFiles files[3];
    files[0].LevelID = 4; files[1].LevelID = 9; files[2].LevelID = 2;
    CLevelLoader::CObject o; memset(&o, 0, sizeof o);
    o.RegionLevelFiles[0] = files; o.RegionLevelFiles[1] = files + 3;
    o.OnAdd(loader);
    if (o.PLevelLoader != &loader || g_map != map || g_n != 3 || !g_flag) return 1;
    if (g_changed[0] != 4 || g_changed[1] != 9 || g_changed[2] != 2) return 2;
    o.RegionLevelFiles[1] = files;
    o.OnAdd(loader);
    if (g_n != 3) return 3;
    puts("006c20b0_TEST PASS");
    return 0;
}
