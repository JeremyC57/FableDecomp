// CScriptedMapBrush::GetName() const -- the brush's name
// Leaf: ?GetName@CScriptedMapBrush@@QBEABVCCharString@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0082E250, 4 bytes (`lea eax,[ecx+48h] ; ret`). Name: Ego_r.pdb 0x007350B0 and FableWin.pdb 0x027C94E0; BrushName is at
//   +0x48 of the retail class. Bound under this name by 0x004FE550, 0x004FE5B0 and 0x004FF900.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CSCRIPTEDMAPBRUSH
#define FABLE_RETAIL_CSCRIPTEDMAPBRUSH_GETNAME
#include "fable_string.h"
#include "engine/CScriptedMapBrush.h"

const CCharString& CScriptedMapBrush::GetName() const
{
    return BrushName;
}
