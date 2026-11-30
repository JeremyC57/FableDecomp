// CCountedPointer<NPlayerGui::CDrawMeleeActionButtonEffects>::DeleteData(void* data) -- the counted pointer's per-type deleter: `delete (T*)data`,
// null-guarded; the implicit ~CDrawMeleeActionButtonEffects is called out of line (0x004420D0), then operator delete 0x00BFE9BC.
// Leaf: ?DeleteData@?$CCountedPointer@VCDrawMeleeActionButtonEffects@NPlayerGui@@@@SIXPAX@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00443AA0, 23 bytes, a static __fastcall member (data in ecx), plain `ret`. Only its address is used:
//   the one reference in the image is CCountedPointer<NPlayerGui::CDrawMeleeActionButtonEffects>::Reset 0x00444B40 storing it as the count
//   block's DeleteFunc (no rel32 caller).
// Names: Ego_r.pdb + FableWin.pdb ?DeleteData@?$CCountedPointer@VCDrawMeleeActionButtonEffects@NPlayerGui@@@@SIXPAX@Z (renamed rename1,
//   2026-10-24, from the propagated CTCMapwho::OnDie label); Ego_r CPlayerGui::PDrawMeleeActionButtonEffects is
//   CCountedPointer<NPlayerGui::CDrawMeleeActionButtonEffects>.
// Form (NF519, 2026-11-30; R514-1 / RHP23-1, NF518 A1's form): was a row-local bodiless NPlayerGui::CDrawMeleeActionButtonEffects (a bare
//   `~CDrawMeleeActionButtonEffects();` declaration) under a whole-class `template class CCountedPointer<...>;`. Now the preamble of HP24's
//   landed drawer pair 0x004420D0 / 0x00443010 (whose objects already carry this DeleteData copy): the class from
//   engine/NPlayerGui_CDrawMeleeActionButtonEffects.h (the HP24 opt-in), so the drawer's `??1` is the landed 0x004420D0
//   ??1CDrawMeleeActionButtonEffects@NPlayerGui@@QAE@XZ, and only DeleteData is instantiated.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_DTOR
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_HANDLES
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_IMPLICIT_DTOR
#define FABLE_RETAIL_NPLAYERGUI_CDRAWMELEEACTIONBUTTONEFFECTS_HP24
#include "engine/NPlayerGui_CDrawBase.h"
#include "engine/CEnginePrimitiveHandle.h"
#include "engine/CIntelligentPointer.h"
#include "engine/NPlayerGui_CDrawMeleeActionButtonEffects.h"
#include "engine/CCountedPointer.h"

template void FABLE_FASTCALL CCountedPointer<NPlayerGui::CDrawMeleeActionButtonEffects>::DeleteData(void*);
