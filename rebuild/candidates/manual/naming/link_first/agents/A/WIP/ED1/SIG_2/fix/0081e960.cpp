// CMap::GetScriptedMapBrush(const CCharString& name) -- the scripted map brush of that name in ScriptedMapBrushes (+0xc); rethrows (`throw;`) when there is none
// Leaf: ?GetScriptedMapBrush@CMap@@QAEAAVCScriptedMapBrush@@ABVCCharString@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0081E960, length 90 bytes, `ret 4`. Name: Ego_r.pdb and FableWin.pdb; its callers are CMap::UpdateScriptedMapBrushes
// 0x00820AB0 and CMap::ApplyScriptedMapBrush 0x00820B80. The same code stands once more at 0x0081E9F0 (no caller).
// Callees: CScriptedMapBrush::GetName @ 0x0082E250, CBasicString<char>::Compare @ 0x00411570 (from the inline CCharString ==), _CxxThrowException @ 0x00BFEB84.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CSCRIPTEDMAPBRUSH
#define FABLE_RETAIL_CSCRIPTEDMAPBRUSH_GETNAME
#define FABLE_RETAIL_CMAP_SCRIPTEDMAPBRUSHES
#include "fable_string.h"
#include "engine/CScriptedMapBrush.h"
#include "engine/CMap.h"

CScriptedMapBrush& CMap::GetScriptedMapBrush(const CCharString& name)
{
    std::list<CScriptedMapBrush>::iterator it = ScriptedMapBrushes.begin();
    for (; it != ScriptedMapBrushes.end(); ++it) {
        if (it->GetName() == name)
            return *it;
    }
    throw;
    return *it;
}
