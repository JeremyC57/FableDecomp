// Naming (NF160, 2026-11-20, q6213): the local CRetailHandleVector stand-in replaced by the shared STLport 4.6 std::vector<CEnginePrimitiveHandle>
//   (stlport/fable_containers.h, FABLE_RETAIL_STLP_VECTOR_RESIZE_ONE_DECL; the landed 0x0064E1E4 / 0x0064ED06 recipe), so its resize call binds
//   0x00443F90 as ?resize@?$vector@VCEnginePrimitiveHandle@@V?$allocator@VCEnginePrimitiveHandle@@@std@@@std@@QAEXI@Z (STLport one-argument
//   resize; the self row and 29 landed callers bind it).
//
// Landed inline notes (they annotated the code this port replaced; kept for the record):
//   NPlayerGui::CDrawMeleeActionButtonEffects::CDrawMeleeActionButtonEffects(CPlayerGui*, std::vector<CDrawBase*>*) -- CDrawBase(gui, list), own vtable, an empty emitter vector, three timers at -1, a zero effect and a null ability def, three emitter slots and one primitive handle reserved
//   Retail: Fable.exe (TLC, VC7.1) function @ 0x00654258, length 76 bytes.
//   Callees: NPlayerGui::CDrawBase::CDrawBase @ 0x0064CC65 (pass-through pushes), the emitter vector's resize @ 0x00657037 (on +0x28, 3; manifest "_Dest_val<...>" is
//   propagated), the primitive-handle vector's resize @ 0x00443F90 (on +0x1c, 1). Vtable 0x0125A714 = NPlayerGui::CDrawMeleeActionButtonEffects (rtti-vtables.tsv).
//   Size TU: the -1 stores are `or dword ptr [..],-1`, the zeroes share eax, and the emitter vector's three words are zeroed through its address in ecx
//   (an inline constructor on the member; ecx then serves as `this` of the resize call). PDB (80 bytes): the emitter vector +0x2c, FlashTimer +0x3c,
//   ComboLoadingIconTimer +0x40, FlourishCounter +0x44, FlourishEffect +0x48, PMeleeAbilityDef +0x4c -- retail 4 lower for the vector, 8 lower after it.
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00654258 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ??0CDrawMeleeActionButtonEffects@NPlayerGui@@QAE@AAVCPlayerGui@@AAV?$vector@PAVCDrawBase@NPlayerGui@@V?$allocator@PAVCDrawBase@NPlayerGui@@@std@@@std@@@Z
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
#define FABLE_RETAIL_STLP_VECTOR_DTOR_OUTOFLINE
#define FABLE_RETAIL_DRAW_MELEE_CTOR_PASS33
#define FABLE_RETAIL_NPLAYERGUI_CDRAWMELEEACTIONBUTTONEFFECTS_HP24
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_ONE_DECL
#include "engine/CEnginePrimitiveHandle.h"
#pragma optimize("s", on)
#include "engine/CIntelligentPointer.h"
#include "engine/NPlayerGui_CDrawMeleeActionButtonEffects.h"

namespace NPlayerGui {
CDrawMeleeActionButtonEffects::CDrawMeleeActionButtonEffects(CPlayerGui& gui, std::vector<CDrawBase*>& illustrators)
    : CDrawBase(gui, illustrators), FlashTimer(-1), ComboLoadingIconTimer(-1),
      FlourishCounter(-1), FlourishEffect(0)
{
    Effects.resize(3);
    PrimitiveHandles.resize(1);
}
}
