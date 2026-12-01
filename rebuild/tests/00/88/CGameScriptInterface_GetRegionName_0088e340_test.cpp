// Behaviour test for 0x0088E340 CGameScriptInterface::GetRegionName (wfh4 F-WB1-WORLDMAP; the linked test T3 nf415 asks for): links the row
// object (the row is called by its own symbol: a qualified call, not through the vftable). No class body is defined here: every class
// comes from the row's shared headers (its prelude below, verbatim); callees are defined here as out-of-line members that record their
// calls. The world's slot 13 (PeekWorldMap, +0x34) is planted; CWorldMap::GetLoadedRegion, the const CWorldMap::GetRegion and
// CCharString::NullString are defined here. No region loaded (0, then -1): the row must return &CCharString::NullString after one
// PeekWorldMap and no GetRegion. Region 3 loaded: PeekWorldMap twice, GetRegion(3) once on the world map, and the result is the
// region's Name (+0x18).
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_NULLSTRING
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CWORLDMAP
#define FABLE_RETAIL_CREGION
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/CGameScriptInterface.h"
#include "fable_string.h"
#include "engine/CWorld.h"
#include "engine/CRegion.h"
#include "engine/CWorldMap.h"
#include <stdio.h>
static long g_wm[8], g_region[0x58 / 4];
static int g_peeks = 0, g_loaded_calls = 0, g_region_calls = 0; static long g_loaded = 0, g_arg = 0;
static const void* g_wthis = 0; static const void* g_lthis = 0; static const void* g_rthis = 0;
extern "C" void* __fastcall wh4a_peekworldmap(void* self) { ++g_peeks; g_wthis = self; return g_wm; }
long CWorldMap::GetLoadedRegion() const { ++g_loaded_calls; g_lthis = this; return g_loaded; }
const CRegion& CWorldMap::GetRegion(long region) const { ++g_region_calls; g_rthis = this; g_arg = region; return *(const CRegion*)g_region; }
// CCharString::NullString (0x013BD804): the row binds this symbol; defined here with a test constructor / destructor (as the 0x0122A5E0 test).
CCharString::CCharString() : PStringData(0) { }
CCharString::~CCharString() { }
CCharString CCharString::NullString;
static void* g_wvtbl[40]; static void* g_world[0x40];
static long g_gsi[0x50 / 4];
int main(void)
{
    g_wvtbl[13] = (void*)&wh4a_peekworldmap; g_world[0] = g_wvtbl; g_gsi[1] = (long)g_world;
    const CGameScriptInterface* gsi = (const CGameScriptInterface*)g_gsi;
    g_loaded = 0;
    const CCharString* r = &gsi->CGameScriptInterface::GetRegionName();
    if (r != &CCharString::NullString || g_peeks != 1 || g_wthis != (const void*)g_world
        || g_loaded_calls != 1 || g_lthis != (const void*)g_wm || g_region_calls != 0) { printf("FAIL_0088e340 none\n"); return 1; }
    g_loaded = -1;
    r = &gsi->CGameScriptInterface::GetRegionName();
    if (r != &CCharString::NullString || g_peeks != 2 || g_region_calls != 0) { printf("FAIL_0088e340 negative\n"); return 1; }
    g_loaded = 3;
    r = &gsi->CGameScriptInterface::GetRegionName();
    if ((const void*)r != (const void*)((const char*)g_region + 0x18) || g_peeks != 4 || g_loaded_calls != 3 || g_region_calls != 1
        || g_rthis != (const void*)g_wm || g_arg != 3) { printf("FAIL_0088e340 loaded\n"); return 1; }
    printf("CGameScriptInterface_0088e340_TEST PASS\n"); return 0;
}
