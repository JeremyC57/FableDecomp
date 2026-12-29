// NInventory::CTCInventoryBase::RenderUIBackdropQuad(float alpha) -- render the user-profile manager's UI background at `alpha` (CUserProfileManager::RenderUIBackground 0x004075C0 on the singleton from 0x0040D2A0)
// Leaf: ?RenderUIBackdropQuad@CTCInventoryBase@NInventory@@QAEXM@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005BC6D6, length 23 bytes.
// Identity (CX1 link-first, 2026-12-19): Ego_r.pdb 0x0061F54A + FableWin.pdb 0x0236EA46 ?RenderUIBackdropQuad@CTCInventoryBase@NInventory@@QAEXM@Z
//   (public, one float, `this` unused); every caller is a CTCInventoryBase-derived DrawPreparePrimitivesForRendering (0x0056F090 Experience,
//   0x00581EBD CTCInventory, 0x0059C7C7 Trade, 0x005FAF50 Map, 0x0061B3C0 Quests, 0x0055D5D0) calling it with the clamped fade fraction.
//   Was the descriptive CUIBackgroundOwner_005bc6d6::RenderBackground (the chunk label CSpellContainerList::AddChild is propagated garbage).
// Callees: 0x0040D2A0 (CTBaseSingleton<CUserProfileManager>::Get, no arguments, the manager in eax),
// 0x004075C0 (CUserProfileManager::RenderUIBackground(float), thiscall).
// Shape: the float argument re-pushed through the FPU (a double local narrowed at the call) (`fld [esp+4] ; push ecx ; fstp [esp]`) BEFORE the
// singleton call (VC evaluates the argument first), `mov ecx,eax`, a plain call (no tail jump: the float is
// copied into a new slot) and `ret 4`: a thiscall member whose `this` is unused.
// Retry 10b: the alpha widened into a DOUBLE local and narrowed back at the call gives retail's FPU re-push; passing the float straight
// through is a plain `mov eax ; push eax`.
// Size mode: 0x005BC6D6 is no multiple of 16, so the file was compiled for size (VC7.1 puts a function compiled for speed on a multiple of 16).
#pragma optimize("s", on)
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYBASE_ORIGINAL_COMPLETE_METHODS_PASS22
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CUSERPROFILEMANAGER_UIBACKGROUND
#include "engine/CDefPointer.h"
#include "engine/NInventory_CTCInventoryBase.h"
#include "engine/CUserProfileManager.h"

void NInventory::CTCInventoryBase::RenderUIBackdropQuad(float alpha)
{
    double a = alpha;
    CUserProfileManager::Get().RenderUIBackground((float)a);
}
