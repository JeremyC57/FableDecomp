// NPlayerGui::CDrawStatUpdates::~CDrawStatUpdates() -- the compiler-generated destructor: free PreviousStats, then the CDrawBase part (destroy every primitive handle through its virtual destructor, free the handle vector)
// Leaf: ??1CDrawStatUpdates@NPlayerGui@@QAE@XZ
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8).
// Retail: Fable.exe @ 0x00441B90, 67 bytes, __fastcall, plain `ret`; no vtable store (implicit destructor).
// Identity (proven): CPlayerGui's constructor (0x0043B570) creates `new CDrawStatUpdates` (constructor 0x0064E0A1 stores
// vtable 0x0125A5F4, RTTI .?AVCDrawStatUpdates@NPlayerGui@@) and hands it to CCountedPointer<..>::Reset 0x00444590 on
// PDrawStatUpdates (+0x1A8 = Ego_r +0x1B0 - 8); Reset's count block stores the deleter 0x004437C0
// (?DeleteData@?$CCountedPointer@VCDrawStatUpdates@NPlayerGui@@@@SIXPAX@Z: null test, `call 0x00441B90`, operator delete),
// and the unreferenced non-virtual ??_G 0x00442CC0 calls it too. PDB name sets: ??1CDrawStatUpdates@NPlayerGui@@QAE@XZ,
// ??1CDrawBase@NPlayerGui@@QAE@XZ (both non-virtual). The label "Catch@0047e8cc" is wrong.
// Layout: CDrawBase (Ego_r.pdb, retail 0x28): vptr, PlayerGui +4, PlayerManager +8, World +0xC, Component +0x10, Bank +0x14,
// Drawing +0x18, PrimitiveHandles vector<CEnginePrimitiveHandle> +0x1C (STLport 12 bytes); CDrawStatUpdates:
// LastRenownChange +0x28, LastMoralityChange +0x2C, Initialised +0x30, PreviousStats vector<long> +0x34.
// Callees: free @ 0x00BFEA14 (allocator deallocate), each handle's virtual destructor (vtable slot 0, `push 0`).
// Shape: neither class declares a destructor (a user-declared one would store the vtable); the implicit ~CDrawStatUpdates
//   frees PreviousStats, then expands the implicit ~CDrawBase (each handle's virtual destructor, then the handle vector's block), and
//   is emitted out of line because it is large: CCountedPointer<CDrawStatUpdates>::DeleteData (retail 0x004437C0, 23 bytes) calls it.
// HP19 (2026-11-30, the HP17 implicit-destructor sub-shape): the row-local STLport / CDrawBase / CDrawStatUpdates models replaced by
//   the shared headers: engine/NPlayerGui_CDrawBase.h with the landed opt-ins FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_HANDLES (the
//   vector<CEnginePrimitiveHandle> element type) and _IMPLICIT_DTOR (as the DeleteData rows 0x00443640 / ??_G row 0x00442D50),
//   engine/NPlayerGui_CDrawStatUpdates.h (HP17, Ego_r members), engine/CCountedPointer.h. CCountedPointer<CDrawStatUpdates> and its DeleteData are instantiated (as at
//   HEAD) to make the TU emit the destructor (not graded).
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_HANDLES
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_IMPLICIT_DTOR
#define FABLE_RETAIL_NPLAYERGUI_CDRAWSTATUPDATES
#include "engine/NPlayerGui_CDrawBase.h"
#include "engine/CEnginePrimitiveHandle.h"
#include "engine/NPlayerGui_CDrawStatUpdates.h"
#include "engine/CCountedPointer.h"

template class CCountedPointer<NPlayerGui::CDrawStatUpdates>;
template void FABLE_FASTCALL CCountedPointer<NPlayerGui::CDrawStatUpdates>::DeleteData(void*);   // 0x004437C0
