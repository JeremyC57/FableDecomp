// CMap::PeekScriptedMapBrush(const CCharString& name) const -- the first scripted map brush of the list with this name, read only; rethrows when there is none
// Leaf: ?PeekScriptedMapBrush@CMap@@QBEABVCScriptedMapBrush@@ABVCCharString@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0081E9F0, 90 bytes, no direct caller. Callees: CScriptedMapBrush::GetName 0x0082E250, CBasicString<char>::Compare 0x00411570, _CxxThrowException 0x00BFEB84 (`throw;`).
// The four getters: Fable.exe has two index walks (0x0081E930, 0x0081E9C0) and two name walks (0x0081E960, 0x0081E9F0), each pair with the same bytes. 0x0081E960 is Get: its two
//   callers 0x00820AB0 and 0x00820B80 call GetScriptedMapBrush(const CCharString&) in FableWin.exe and in ego_r.exe. The index overload stands directly before the name
//   overload in all PDBs, so 0x0081E930 is Get(long), and 0x0081E9C0 / 0x0081E9F0 are the two Peeks.
#define FABLE_RETAIL_MAP_CACHED_VOLUMES_PASS26
#define FABLE_RETAIL_CMAP_CLASS
#define FABLE_RETAIL_CMAP_THEMEPALETTE
#define FABLE_RETAIL_CMAP_SCRIPTEDMAPBRUSHES
#define FABLE_RETAIL_CIDRAWMAP
#define FABLE_RETAIL_CIDRAWMAP_DRAW
#define FABLE_RETAIL_CHEIGHTMAPCELL
#define FABLE_RETAIL_CHEIGHTMAP_GETCELL
#define FABLE_RETAIL_C2DBOXI
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_CWORLDMAP
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CSCRIPTEDMAPBRUSH
#define FABLE_RETAIL_CSCRIPTEDMAPBRUSH_GETNAME
#include "fable_string.h"
#include "stlport/fable_map.h"
#include "stlport/fable_containers.h"
#include "engine/CContainmentVolume.h"
#include "engine/CMap.h"

const CScriptedMapBrush& CMap::PeekScriptedMapBrush(const CCharString& name) const
{
    std::list<CScriptedMapBrush>::const_iterator it;
    for (it = ScriptedMapBrushes.begin(); it != ScriptedMapBrushes.end(); ++it)
        if (it->GetName() == name)
            return *it;
    throw;
    return *it;
}
