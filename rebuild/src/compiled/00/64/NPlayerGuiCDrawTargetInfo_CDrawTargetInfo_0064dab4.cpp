//
// Landed inline notes (they annotated the code this port replaced; kept for the record):
//   NPlayerGui::CDrawTargetInfo::CDrawTargetInfo(CPlayerGui*, std::vector<CDrawBase*>*) -- CDrawBase(gui, list), own vtable, then the attack and block alpha fades are constructed
//   Retail: Fable.exe (TLC, VC7.1) function @ 0x0064DAB4, length 44 bytes.
//   Callees: NPlayerGui::CDrawBase::CDrawBase @ 0x0064CC65 (pass-through pushes: a size TU), CFadeInFadeOutBase::CFadeInFadeOutBase() @ 0x00436560 twice (on +0x28
//   and +0x44; the manifest label "CTCHeroStats::SoberUp" is propagated -- the body zeroes the 0x1c-byte fade record and stores an opaque black
//   colour). Vtable 0x0125A5DC (chunk label CDrawTargetInfo; the PDB layout fits: AttackAlphaFade +0x2c, BlockAlphaFade +0x48 -- retail 4 lower, the
//   CDrawBase vector is 12 bytes in the shipped build). Shape: the vtable store sits between the first member's `lea ecx` and its constructor call.
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/0064dab4 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ??0CDrawTargetInfo@NPlayerGui@@QAE@AAVCPlayerGui@@AAV?$vector@PAVCDrawBase@NPlayerGui@@V?$allocator@PAVCDrawBase@NPlayerGui@@@std@@@std@@@Z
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
#define FABLE_RETAIL_TARGET_INFO_PASS30
#define FABLE_RETAIL_DRAW_TARGET_CTOR_PASS33
#define FABLE_RETAIL_CFADEINFADEOUTBASE_HP26_CTOR
#include "engine/CEnginePrimitiveHandle.h"
#pragma optimize("s", on)
#include "engine/NPlayerGui_CDrawTargetInfo.h"

namespace NPlayerGui {
CDrawTargetInfo::CDrawTargetInfo(CPlayerGui& gui, std::vector<CDrawBase*>& illustrators)
    : CDrawBase(gui, illustrators)
{
}
}
