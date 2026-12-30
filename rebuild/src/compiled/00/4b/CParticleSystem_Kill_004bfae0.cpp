// NGraphicAppearance::CTCGraphicAppearance::RemoveTintColour(void* owner) -- takes the owner's tint out of TintColours, asks for a new render of the thing
// Leaf: ?RemoveTintColour@CTCGraphicAppearance@NGraphicAppearance@@QAEXPAX@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004BFAE0. Ego_r.pdb and FableWin.pdb name; the callers (0x007CE390, 0x007E6450) use it.
// Callees: 0x004C4430 _Rb_tree<void*, pair<void* const, CRGBColour>>::erase(const key&), 0x004C7AC0 CThing::AddToRenderList.
// Layout (engine/NGraphicAppearance_CTCGraphicAppearance.h): the thing at +0x04, TintColours at +0x18, UpdatePrimitiveReasons at +0x58.
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_STLP_TREE_ERASE_KEY_DECL_ONLY
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE_MOVEMENT
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE_REMOVETINT
#include "engine/CThing.h"
#include "engine/NGraphicAppearance_CTCGraphicAppearance.h"

void NGraphicAppearance::CTCGraphicAppearance::RemoveTintColour(void* owner)
{
    TintColours.erase(owner);
    ParentThing->AddToRenderList();
    UpdatePrimitiveReasons |= 4;
}
