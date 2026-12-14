//
// Landed inline notes (they annotated the code this port replaced; kept for the record):
//   NPlayerGui::CDrawBase::CDrawBase(CPlayerGui*, std::vector<CDrawBase*>*) -- cache the GUI's manager/world/component/bank pointers, clear the drawing flag and the primitive-handle vector, then register this drawer in the GUI's draw list
//   Retail: Fable.exe (TLC, VC7.1) function @ 0x0064CC65, length 78 bytes.
//   Callees: vector<CDrawBase*>::push_back(CDrawBase* const&) @ 0x00656806 (on the list argument; manifest "CDrawBase_PushBackValue"). Vtable 0x0125A52C
//   (NPlayerGui::CDrawBase; not in rtti-vtables.tsv, the 10 landed forwarding constructors call this body). Frame-pointer size TU
//   (`optimize("y",off)` + `("s",on)`). PDB CDrawBase (44 bytes): PlayerGui +4, PlayerManager +8, World +0xc, Component +0x10, Bank +0x14,
//   Drawing +0x18, PrimitiveHandles +0x1c (retail VC6 vector: three words). Shape: PlayerGui is stored before the vtable (hoisted next to its
//   load), the four cached pointers come from the GUI record (+8, +4, +0x10, +0x14), the zero stores share eax, and push_back's by-reference
//   temporary (`this`) is homed in the dead first argument slot (`mov [ebp+8],esi ; lea eax,[ebp+8]`).
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/0064cc65 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ??0CDrawBase@NPlayerGui@@QAE@AAVCPlayerGui@@AAV?$vector@PAVCDrawBase@NPlayerGui@@V?$allocator@PAVCDrawBase@NPlayerGui@@@std@@@std@@@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_STLP_VECTOR_PUSHBACK_OUTOFLINE
#define FABLE_RETAIL_STLP_VECTOR_DTOR_OUTOFLINE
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
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_HANDLES
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_ORIGINAL_REFERENCES
#define FABLE_RETAIL_NPLAYERGUI_CURSOR_ORIGINAL_DECLARATIONS_PASS22
#include "engine/CEnginePrimitiveHandle.h"
#include "engine/CPlayerGui.h"
#pragma optimize("s", on)
#include "engine/NPlayerGui_CDrawBase.h"

namespace NPlayerGui {
CDrawBase::CDrawBase(CPlayerGui& gui, std::vector<CDrawBase*>& illustrators)
    : PlayerGui(gui), PlayerManager(*gui.PlayerManager), World(*gui.World),
      Component(*gui.Component), Bank(*gui.Graphics), Drawing(false)
{
    illustrators.push_back(this);
}
}
