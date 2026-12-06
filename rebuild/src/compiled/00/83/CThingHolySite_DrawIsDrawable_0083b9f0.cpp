// CThingHolySite::DrawIsDrawable() const -- drawable only when the main game component's slot-9 IsEditorActive says so and the CThing base reports drawable
// Leaf: ?DrawIsDrawable@CThingHolySite@@UBE_NXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0083B9F0, length 41 bytes (+ int3 padding). CThingHolySite vtable 0x012452DC slot 27.
// Port (agent BEH29, 2026-12-06, the 0x004C7A70 binders, after BEH27's 0x0083B3B0 CThingVillage twin): was a local model calling 0x004C7A70 as the
//   made-up ?GetDisplayEngine@CThing@@QBEPAVCDisplayEngine@@XZ (slot 9 as a made-up CDisplayEngine::IsDrawingEnabled); now the shared headers, as the
//   landed 0x0083B3B0 / 0x00837040: Ego_r + FableWin ?PeekComponent@CThing@@QBEABVCMainGameComponent@@XZ (out of line, 0x004C7A70) and its slot 9
//   ?IsEditorActive@CMainGameComponent@@UBE_NXZ (FableWin, one PDB set; FABLE_RETAIL_CMAINGAMECOMPONENT_EDITOR), and ?DrawIsDrawable@CThing@@UBE_NXZ
//   0x004C7790 called non-virtually. engine/CThingHolySite.h FABLE_RETAIL_CTHINGHOLYSITE_DRAWISDRAWABLE (BEH29, add-only) declares the override. Self unchanged (Ego_r + FableWin); the Leaf line was the truncated `DrawIsDrawable`.
// Shape: `return a && b;` materialises an int (`mov eax,1` / `xor eax,eax`); `this` is kept in esi across the calls.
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
#define FABLE_RETAIL_CTHINGHOLYSITE_DRAWISDRAWABLE
#include "engine/CThingHolySite.h"
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT_EDITOR
#include "engine/CMainGameComponent.h"

bool CThingHolySite::DrawIsDrawable() const
{
    return PeekComponent().IsEditorActive() && CThing::DrawIsDrawable();
}
