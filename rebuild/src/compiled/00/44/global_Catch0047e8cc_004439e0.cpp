// CCountedPointer<NPlayerGui::CDrawLetterBoxBlackBars>::DeleteData(void* data) -- the counted pointer's per-type deleter: `delete (T*)data`, null-guarded; the implicit destructor leaves only the PrimitiveHandles vector's teardown
// Leaf: ?DeleteData@?$CCountedPointer@VCDrawLetterBoxBlackBars@NPlayerGui@@@@SIXPAX@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004439E0, 63 bytes, a static __fastcall member (data in ecx), plain `ret`. Callees: each handle's virtual
//   destructor (vtable slot 0, flag 0) over [+0x1C, +0x20) in 8-byte steps, free 0x00BFEA14 (the STLport malloc allocator's block),
//   operator delete 0x00BFE9BC. Only its address is used: it is stored as the count block's DeleteFunc by the Reset at 0x004449F0.
// Names (CX1, link-first group 1): FableWin.pdb ?DeleteData@?$CCountedPointer@VCDrawLetterBoxBlackBars@NPlayerGui@@@@SIXPAX@Z (one PDB); its only reference
//   is the Reset 0x004449F0, which CPlayerGui::CPlayerGui 0x0043B570 calls on the member at +0x208, Ego_r.pdb CPlayerGui::PDrawLetterBoxBlackBars =
//   CCountedPointer<NPlayerGui::CDrawLetterBoxBlackBars> (engine/CPlayerGui.h).
// Model: NPlayerGui::CDrawBase from engine/NPlayerGui_CDrawBase.h (PrimitiveHandles = vector<CEnginePrimitiveHandle>, 8-byte polymorphic
//   elements) with the IMPLICIT_DTOR opt-in (retail stores no vptr: no user destructor is expanded), the form of the landed siblings
//   0x00443580..0x00443A60; the derived class is the shared engine/NPlayerGui_CDrawLetterBoxBlackBars.h model (no member needs destruction).
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_HANDLES
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_IMPLICIT_DTOR
#include "engine/NPlayerGui_CDrawBase.h"
#include "engine/CEnginePrimitiveHandle.h"
#define FABLE_RETAIL_DRAW_LETTERBOX_PASS29
#include "engine/NPlayerGui_CDrawLetterBoxBlackBars.h"

#include "engine/CCountedPointer.h"

template void FABLE_FASTCALL CCountedPointer<NPlayerGui::CDrawLetterBoxBlackBars>::DeleteData(void*);
