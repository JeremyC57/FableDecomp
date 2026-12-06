// CThingMarker::DrawIsDrawable() const -- drawable only when the main game component's slot-9 IsEditorActive or the marker's graphic-appearance component says so, after the CThing base reports drawable
// Leaf: ?DrawIsDrawable@CThingMarker@@UBE_NXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0083D100, length 52 bytes (+ int3 padding). CThingMarker vtable 0x01245524 slot 27.
// Port (agent BEH29, 2026-12-06, the 0x004C7A70 binders, after BEH27's 0x0083B3B0 CThingVillage twin): was a local model calling 0x004C7A70 as the
//   made-up ?GetDisplayEngine@CThing@@QBEPAVCDisplayEngine@@XZ (slot 9 as a made-up CDisplayEngine::IsDrawingEnabled); now the shared headers, as the
//   landed 0x0083B3B0 / 0x00837040: Ego_r + FableWin ?PeekComponent@CThing@@QBEABVCMainGameComponent@@XZ (out of line, 0x004C7A70) and its slot 9
//   ?IsEditorActive@CMainGameComponent@@UBE_NXZ (FableWin, one PDB set; FABLE_RETAIL_CMAINGAMECOMPONENT_EDITOR), and ?DrawIsDrawable@CThing@@UBE_NXZ
//   0x004C7790 called non-virtually. engine/CThingMarker.h FABLE_RETAIL_CTHINGMARKER_DRAWISDRAWABLE (BEH29, add-only) declares the override; PTCGraphicAppearance is CThing's protected +0x64 (engine/CThing.h). Self unchanged (Ego_r + FableWin); the Leaf line was the truncated `DrawIsDrawable`.
// Shape: the early `return false` gives `xor al,al`; the `||` result in the success arm is a full register 0/1 (`xor eax,eax` / `mov eax,1`).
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
#define FABLE_RETAIL_CTHINGMARKER_DRAWISDRAWABLE
#include "engine/CThingMarker.h"
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT_EDITOR
#include "engine/CMainGameComponent.h"

bool CThingMarker::DrawIsDrawable() const
{
    if (CThing::DrawIsDrawable())
        return PeekComponent().IsEditorActive() || PTCGraphicAppearance != 0;
    return false;
}
