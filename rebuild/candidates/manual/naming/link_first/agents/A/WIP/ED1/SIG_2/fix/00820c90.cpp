// CMap::ApplyAllScriptedMapBrushes() -- apply every scripted map brush of ScriptedMapBrushes (+0xc) by its name, over time
// Leaf: ?ApplyAllScriptedMapBrushes@CMap@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00820C90, length 48 bytes. Name: Ego_r.pdb and FableWin.pdb.
// Callees: CScriptedMapBrush::GetName @ 0x0082E250, CMap::ApplyScriptedMapBrush(const CCharString&, bool) @ 0x00820B80 (the name and true).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CSCRIPTEDMAPBRUSH
#define FABLE_RETAIL_CSCRIPTEDMAPBRUSH_GETNAME
#define FABLE_RETAIL_CMAP_SCRIPTEDMAPBRUSHES
#include "fable_string.h"
#include "engine/CScriptedMapBrush.h"
#include "engine/CMap.h"

void CMap::ApplyAllScriptedMapBrushes()
{
    for (std::list<CScriptedMapBrush>::iterator it = ScriptedMapBrushes.begin(); it != ScriptedMapBrushes.end(); ++it)
        ApplyScriptedMapBrush(it->GetName(), true);
}
