// NPlayerGui::CDrawQuickAccessIconsPC::CDrawQuickAccessIconsPC(CPlayerGui*, std::vector<CDrawBase*>*) -- CDrawQuickAccessIcons(gui, list), own vtable, then the primitive-handle map at +0x94 is given its entry for key 2
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00657D60, length 43 bytes.
// Callees: NPlayerGui::CDrawQuickAccessIcons::CDrawQuickAccessIcons(CPlayerGui*, vector<CDrawBase*>*) @ 0x00652F0A, map<long, CEnginePrimitiveHandle>::operator[](long)
// @ 0x00485D30 (the key by value: `push 2`; its result is dropped -- the call only creates the entry). Vtable 0x0125A804 = NPlayerGui::CDrawQuickAccessIconsPC
// (rtti-vtables.tsv); the chunk label "CDrawBettingHUD::CDrawBettingHUD" is propagated. Shape: a speed body (arguments through registers), the vtable store
// sits between the key push and the member call.
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00657d60 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ??0CDrawQuickAccessIconsPC@NPlayerGui@@QAE@AAVCPlayerGui@@AAV?$vector@PAVCDrawBase@NPlayerGui@@V?$allocator@PAVCDrawBase@NPlayerGui@@@std@@@std@@@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_DTOR
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_PROJECTILE_COUNTED_DTOR_PASS30
#define FABLE_RETAIL_PROJECTILE_COUNTED_RELEASE_PASS30
#define FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_RELEASE_ORIGINAL_SCOPES_PASS22
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_RESET_ADOPT
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_RESET_FORCEINLINE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_RELEASE_FORCEINLINE
#define FABLE_RETAIL_MORPHING_SPRITE_DRAW_PASS29
#define FABLE_RETAIL_PROJECTILE_HANDLE_SPEED_PASS30
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_CLEAR_FORCEINLINE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_HANDLES
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_ORIGINAL_REFERENCES
#define FABLE_RETAIL_NPLAYERGUI_CURSOR_ORIGINAL_DECLARATIONS_PASS22
#define FABLE_RETAIL_QUICK_ACCESS_CONSTRUCTION_PASS33
#define FABLE_RETAIL_STLP_VECTOR_N_OUTOFLINE
#include "engine/CActionInputControl.h"
#include "engine/NPlayerGui_CDrawQuickAccessIconsPC.h"

namespace NPlayerGui {
CDrawQuickAccessIconsPC::CDrawQuickAccessIconsPC(CPlayerGui& gui, std::vector<CDrawBase*>& illustrators)
    : CDrawQuickAccessIcons(gui, illustrators), HotBarPrimitiveHandles(2)
{
}
}
