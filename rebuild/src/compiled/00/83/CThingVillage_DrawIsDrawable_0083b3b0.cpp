// CThingVillage::DrawIsDrawable() const -- drawable only when the main game component's slot-9 IsEditorActive says so and the CThing base reports
//   drawable
// Leaf: ?DrawIsDrawable@CThingVillage@@UBE_NXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0083B3B0, length 41 bytes (+ int3 padding). CThingVillage vtable 0x012451BC slot 27.
// Port (agent BEH27, 2026-12-06, scope 2: the 0x004C7A70 binders): was a local model calling 0x004C7A70 as the made-up free function
//   ?GetDisplayEngine@@YAPAVCDisplayEngine@@XZ (slot 9 as a made-up CDisplayEngine::IsDrawingEnabled); now the shared headers, as the landed
//   0x00837040 CThingTrackNode::DrawIsDrawable: Ego_r + FableWin ?PeekComponent@CThing@@QBEABVCMainGameComponent@@XZ (out of line, 0x004C7A70) and
//   its slot 9 ?IsEditorActive@CMainGameComponent@@UBE_NXZ (FableWin, one PDB set; FABLE_RETAIL_CMAINGAMECOMPONENT_EDITOR), then ?DrawIsDrawable@CThing@@UBE_NXZ
//   0x004C7790. Shape: `return a && b;` materialises an int (`mov eax,1` / `xor eax,eax`); `this` is kept in esi across the calls. Self unchanged
//   (Ego_r + FableWin); the Leaf line was the truncated `DrawIsDrawable@CThingVillage`.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCLASS_CTOR
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_ORIGINAL_VTABLE
#define FABLE_RETAIL_CTHING_ORIGINAL_SAVE
#define FABLE_RETAIL_CTHING_DTOR
#define FABLE_RETAIL_CTHING_CLASSTYPE_CTOR
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGPHYSICAL_OVERRIDES
#define FABLE_RETAIL_CTHINGPHYSICAL_HEALTHOVERTIMEHELPER
#define FABLE_RETAIL_CTHINGPHYSICAL_HEALTHOVERTIMEEFFECTS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGGAMEOBJECT_OVERRIDES
#define FABLE_RETAIL_CTHING_OPERATORDELETE
#define FABLE_RETAIL_CTHINGPHYSICAL_CTOR
#define FABLE_RETAIL_CTHINGGAMEOBJECT_CTOR
#include "fable_string.h"
#define FABLE_RETAIL_CTHINGVILLAGE_OVERRIDES
#include "engine/CThingVillage.h"
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT_EDITOR
#include "engine/CMainGameComponent.h"

bool CThingVillage::DrawIsDrawable() const
{
    return PeekComponent().IsEditorActive() && CThing::DrawIsDrawable();
}
