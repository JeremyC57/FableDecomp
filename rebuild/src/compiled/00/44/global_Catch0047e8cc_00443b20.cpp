// CCountedPointer<NPlayerGui::CDrawMouseCursor>::DeleteData(void* data) -- the counted pointer's per-type deleter: `delete (T*)data`, null-guarded; the implicit destructor leaves only the PrimitiveHandles vector's teardown
// Leaf: ?DeleteData@?$CCountedPointer@VCDrawMouseCursor@NPlayerGui@@@@SIXPAX@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00443B20, 63 bytes, a static __fastcall member (data in ecx), plain `ret`. Callees: each handle's virtual
//   destructor (vtable slot 0, flag 0) over [+0x1C, +0x20) in 8-byte steps, free 0x00BFEA14 (the STLport malloc allocator's block),
//   operator delete 0x00BFE9BC. Only its address is used: it is stored as the count block's DeleteFunc by the Reset at 0x00444C90.
// Names (CX1, link-first group 1): FableWin.pdb ?DeleteData@?$CCountedPointer@VCDrawMouseCursor@NPlayerGui@@@@SIXPAX@Z (one PDB); its only reference
//   is the Reset 0x00444C90, which CPlayerGui::CPlayerGui 0x0043B570 calls on the member at +0x240, Ego_r.pdb CPlayerGui::PDrawMouseCursor =
//   CCountedPointer<NPlayerGui::CDrawMouseCursor> (engine/CPlayerGui.h).
// Model: NPlayerGui::CDrawBase from engine/NPlayerGui_CDrawBase.h (PrimitiveHandles = vector<CEnginePrimitiveHandle>, 8-byte polymorphic
//   elements) with the IMPLICIT_DTOR opt-in (retail stores no vptr: no user destructor is expanded), the form of the landed siblings
//   0x00443580..0x00443A60; the derived class adds no member that needs destruction (no engine header models it; declared here).
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_HANDLES
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_IMPLICIT_DTOR
#include "engine/NPlayerGui_CDrawBase.h"
#include "engine/CEnginePrimitiveHandle.h"
namespace NPlayerGui {
class CDrawMouseCursor : public CDrawBase {
};
}

#include "engine/CCountedPointer.h"

template void FABLE_FASTCALL CCountedPointer<NPlayerGui::CDrawMouseCursor>::DeleteData(void*);
