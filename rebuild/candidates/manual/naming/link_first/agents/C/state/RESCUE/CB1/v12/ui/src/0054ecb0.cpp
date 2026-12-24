// NUISystem::CText::CanScroll(bool down, C2DBoxF& bounds) -- after GetState(TargetState), reports how far the text could still scroll inside the bounds: scrolling down, the UI-scaled text height plus the text position measured against the bottom edge; otherwise the position against the top edge; zero when no room
// Leaf: ?CanScroll@CText@NUISystem@@UAEM_NAAVC2DBoxF@@@Z
// Float literals (NF418, 2026-11-25): retail's merged __real@ pool constants were modelled as data: g_zero (table ?g_zero@@3MB -> 0x0122DEDC) -> 0.0f. Spelled at the use
//   site; VC7.1 references a plain float literal through __real@<bits> (COMDAT, exe-wide merged), e.g. `return 0.0f;` -> fld [__real@00000000].
// Retail: Fable.exe (TLC, VC7.1) @ 0x0054ECB0, 207 bytes (+13 int3). `ret 8`, float on the FPU stack.
// Callees: GetState (slot 135, +0x21C) with TargetState, NUISystem::CManager::GetInstance 0x0041E5F2 (`__fastcall`),
//          NUISystem::CManager::GetUIScale 0x0041CF47 (C2DVector by hidden pointer), own slot 112 (+0x1C0)
//          GetTargetRenderPosition (C2DVector by hidden pointer). Float pool: 0.0f @ 0x0122DEDC.
// Shape: the hidden-result temporary is shared by GetUIScale and GetTargetRenderPosition (one `lea eax,[esp+10h] ; push eax` hoisted
//        above the `down` branch); the height copy sits in the frame word below it, scaled in place (`fstp` back) before
//        the position call; `fcomp ; fnstsw ; test ah,41h` for the `>` test and `test ah,5 ; jp` for the `<` test; each
//        return re-calls GetTargetRenderPosition (no CSE across a virtual call); the shared `fld 0.0f` exit.
// Layout: Size.Y at +0xD0 (CComponent) and TargetState at +0x148 (CChangingStateComponent), both as in the shared headers.
// Identity: slot 88 of the NUISystem::CText vtable 0x01249CCC, and in no other table; Ego_r.pdb and FableWin.pdb spell it as in the Leaf line.
// Name fix (agentNF6 2026-11-10): NUISystem::CManager::GetUIScale 0x0041CF47 is const (?GetUIScale@CManager@NUISystem@@QBE?AVC2DVector@@XZ, Ego_r.pdb / FableWin.pdb; engine/NUISystem_CManager.h).
#define FABLE_RETAIL_CTEXT_OVERRIDES
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_C2DBOXF
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE
#define FABLE_RETAIL_CTEXT
#define FABLE_RETAIL_CTEXT_LAYOUT
#include "engine/CText.h"
#define FABLE_RETAIL_CMANAGER
#include "engine/NUISystem_CManager.h"
float NUISystem::CText::CanScroll(bool down, C2DBoxF& bounds)
{
    GetState(TargetState);
    if (down) {
        C2DVector extent;                                  // only Y is ever set: the frame keeps the unused X word
        extent.Y = Size.Y;
        extent.Y *= NUISystem::CManager::GetInstance()->GetUIScale().Y;
        if (extent.Y + GetTargetRenderPosition().Y > bounds.BRY)
            return bounds.BRY - (extent.Y + GetTargetRenderPosition().Y);
    } else {
        if (GetTargetRenderPosition().Y < bounds.TLY)
            return bounds.TLY - GetTargetRenderPosition().Y;
    }
    return 0.0f;
}