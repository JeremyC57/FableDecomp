// CCountedPointer<NPlayerGui::CDrawStamina>::DeleteData(void* data) -- the counted pointer's per-type deleter: `delete (T*)data`,
// null-guarded; the implicit ~CDrawStamina is called out of line (0x00441870), then operator delete 0x00BFE9BC.
// Leaf: ?DeleteData@?$CCountedPointer@VCDrawStamina@NPlayerGui@@@@SIXPAX@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00443520, a static __fastcall member (data in ecx), plain `ret`. Only its address is used: the
//   one reference in the image is CCountedPointer<NPlayerGui::CDrawStamina>::Reset 0x004440C0 storing it as the count block's
//   DeleteFunc (no rel32 caller).
// Name fix (NF515, HP20 NAME_FIXES): was the free stand-in `extern "C" void __fastcall OnDie(T*)` (@OnDie@4, a made-up name shared by
//   the other drawers' deleters) over a local `T::Cleanup_00441870`. Ego_r.pdb + FableWin.pdb
//   ?DeleteData@?$CCountedPointer@VCDrawStamina@NPlayerGui@@@@SIXPAX@Z; Ego_r CPlayerGui::PDrawStamina is
//   CCountedPointer<NPlayerGui::CDrawStamina>. The form is the landed sibling 0x004437C0 (CDrawStatUpdates) with HP20's shared
//   NPlayerGui_CDrawStamina.h (the preamble of 0x00441870, whose object already carries this DeleteData copy).
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_HANDLES
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_IMPLICIT_DTOR
#include "engine/NPlayerGui_CDrawBase.h"
#include "engine/CEnginePrimitiveHandle.h"
namespace NParticleEngine { class CParticleEmitter; }          // the header names it without a declaration (as 0x00441870)
#include "engine/NPlayerGui_CDrawStamina.h"
#include "engine/CCountedPointer.h"

template void FABLE_FASTCALL CCountedPointer<NPlayerGui::CDrawStamina>::DeleteData(void*);
