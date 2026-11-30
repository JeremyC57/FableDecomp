// CCountedPointer<NPlayerGui::CDrawMiniMap>::DeleteData(void* data) -- the counted pointer's per-type deleter: `delete (T*)data`,
// null-guarded; the implicit ~CDrawMiniMap is called out of line (0x00443CF0), then operator delete 0x00BFE9BC.
// Leaf: ?DeleteData@?$CCountedPointer@VCDrawMiniMap@NPlayerGui@@@@SIXPAX@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00445350, a static __fastcall member (data in ecx), plain `ret`. Only its address is used: the
//   one reference in the image is CCountedPointer<NPlayerGui::CDrawMiniMap>::Reset 0x00445400 storing it as the count block's
//   DeleteFunc (no rel32 caller).
// Name fix (NF519, R514-1 / RHP23-1): was the free stand-in `extern "C" void __fastcall OnDie(T*)` (@OnDie@4, a made-up name shared by the
//   other drawers' deleters) over a local `T::Cleanup_00443cf0`. Ego_r.pdb + FableWin.pdb ?DeleteData@?$CCountedPointer@VCDrawMiniMap@NPlayerGui@@@@SIXPAX@Z;
//   Ego_r CPlayerGui::PDrawMiniMap is CCountedPointer<NPlayerGui::CDrawMiniMap>. The form is NF518's 0x004439C0 (A1) on the preamble of
//   HP24's drawer pair 0x00443CF0 / 0x00444E90 (whose objects already carry this DeleteData copy): the class is engine/CDrawMiniMap.h's
//   `_TYPED_PASS26` NPlayerGui::CDrawMiniMap (RHP24-2), so the drawer's `??1` is the landed 0x00443CF0 ??1CDrawMiniMap@NPlayerGui@@QAE@XZ.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_DTOR
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_HANDLES
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_IMPLICIT_DTOR
#define FABLE_RETAIL_CMINIMAPDISPLAY
#define FABLE_RETAIL_NPLAYERGUI_CDRAWMINIMAP_TYPED_PASS26
#include "engine/NPlayerGui_CDrawBase.h"
#include "engine/CEnginePrimitiveHandle.h"
#include "fable_string.h"
#include "engine/CDrawMiniMap.h"   // the existing TYPED_PASS26 class (RHP24-2)
#include "engine/CCountedPointer.h"

template void FABLE_FASTCALL CCountedPointer<NPlayerGui::CDrawMiniMap>::DeleteData(void*);
