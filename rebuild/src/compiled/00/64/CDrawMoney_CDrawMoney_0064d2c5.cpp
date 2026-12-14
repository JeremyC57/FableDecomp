//
// Landed inline notes (they annotated the code this port replaced; kept for the record):
//   NPlayerGui::CDrawMoney::NPlayerGui::CDrawMoney(CPlayerGui*, void*) -- forwards both arguments to NPlayerGui::CDrawBase, then this class's vtable
//   Retail: Fable.exe (TLC, VC7.1) function @ 0x0064D2C5, oracle length 28 bytes.
//   Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//   13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//   
//   Retail bytes:  push esi ; push [esp+0Ch] ; mov esi,ecx ; push [esp+0Ch] ; call NPlayerGui::CDrawBase::NPlayerGui::CDrawBase ; mov dword ptr [esi],offset NPlayerGui::CDrawMoney::`vftable' ; mov eax,esi ; pop esi ; ret 8
//   Two-argument constructor of a polymorphic class that only forwards its arguments to the base
//   constructor @ 0x0064CC65 and installs this class's vtable (0x0125A544, named through
//   rtti-vtables.tsv). Argument types follow the base constructor's manifest prototype. One of
//   10 bodies of this shape.
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/0064d2c5 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ??0CDrawMoney@NPlayerGui@@QAE@AAVCPlayerGui@@AAV?$vector@PAVCDrawBase@NPlayerGui@@V?$allocator@PAVCDrawBase@NPlayerGui@@@std@@@std@@@Z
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
#define FABLE_RETAIL_DRAW_MONEY_CTOR_PASS33
#include "engine/CEnginePrimitiveHandle.h"
#pragma optimize("s", on)
#include "engine/NPlayerGui_CDrawBase.h"

namespace NPlayerGui {
CDrawMoney::CDrawMoney(CPlayerGui& gui, std::vector<CDrawBase*>& illustrators)
    : CDrawBase(gui, illustrators)
{
}
}
