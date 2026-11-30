// CCountedPointer<NPlayerGui::CDrawAbilityButtons>::DeleteData(void* data) -- the counted pointer's per-type deleter: `delete (T*)data`,
// null-guarded; the implicit ~CDrawAbilityButtons is called out of line (0x00441EE0), then operator delete 0x00BFE9BC.
// Leaf: ?DeleteData@?$CCountedPointer@VCDrawAbilityButtons@NPlayerGui@@@@SIXPAX@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004439C0, a static __fastcall member (data in ecx), plain `ret`. Only its address is used: the
//   one reference in the image is CCountedPointer<NPlayerGui::CDrawAbilityButtons>::Reset 0x00444980 storing it as the count block's
//   DeleteFunc (no rel32 caller).
// Name fix (NF518, R514-1 / RHP23-1): was the free stand-in `extern "C" void __fastcall OnDie(T*)` (@OnDie@4, a made-up name shared by the
//   other drawers' deleters) over a local `T::Cleanup_00441ee0`. Ego_r.pdb + FableWin.pdb ?DeleteData@?$CCountedPointer@VCDrawAbilityButtons@NPlayerGui@@@@SIXPAX@Z;
//   Ego_r CPlayerGui::PDrawAbilityButtons is CCountedPointer<NPlayerGui::CDrawAbilityButtons>. The form is NF517's 0x00443890 (J1) with
//   the preamble of HP23's drawer pair 0x00441EE0 / 0x00442F00 (whose objects already carry this DeleteData copy): the drawer's `??1` is the
//   landed 0x00441EE0 ??1CDrawAbilityButtons@NPlayerGui@@QAE@XZ through engine/NPlayerGui_CDrawAbilityButtons.h.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_DTOR
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_HANDLES
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_IMPLICIT_DTOR
#define FABLE_RETAIL_NPLAYERGUI_CDRAWABILITYBUTTONS_PASS23
#define FABLE_RETAIL_NPLAYERGUI_CDRAWABILITYBUTTONS_IMPLICIT_DTOR
#include "engine/NPlayerGui_CDrawBase.h"
#include "engine/CEnginePrimitiveHandle.h"
enum EEngine2DLayer;   // DrawButton's parameter type (engine/CEnginePrimitive2DSprite.h defines it at global scope; 0x00645292's form)
#include "engine/NPlayerGui_CDrawAbilityButtons.h"
#include "engine/CCountedPointer.h"

template void FABLE_FASTCALL CCountedPointer<NPlayerGui::CDrawAbilityButtons>::DeleteData(void*);
