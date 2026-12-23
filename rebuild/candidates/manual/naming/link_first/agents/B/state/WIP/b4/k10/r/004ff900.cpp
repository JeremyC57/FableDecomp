// CWorldMap::RegisterScriptedMapBrush(long map_id, const CScriptedMapBrush& brush) -- remember under the brush's name on which map it was loaded
// Leaf: ?RegisterScriptedMapBrush@CWorldMap@@QAEXJABVCScriptedMapBrush@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004FF900, thiscall, `ret 8`.
// Name: Ego_r.pdb and FableWin.pdb. LoadedScriptedMapBrushes, map<CCharString, long> at +0x14: Ego_r.pdb.
// Callees: CScriptedMapBrush::GetName 0x0082E250, map<CCharString, long>::operator[] 0x00519230.
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#include "stlport/fable_map.h"

class CScriptedMapBrush {
public:
    const CCharString& GetName() const;                          // 0x0082E250
};

class CWorldMap { public:
    char pad[0x14];
    std::map<CCharString, long> LoadedScriptedMapBrushes;        // +0x14
    void RegisterScriptedMapBrush(long map_id, const CScriptedMapBrush& brush);
};

void CWorldMap::RegisterScriptedMapBrush(long map_id, const CScriptedMapBrush& brush)
{
    LoadedScriptedMapBrushes[brush.GetName()] = map_id;          // operator[] 0x00519230
}
