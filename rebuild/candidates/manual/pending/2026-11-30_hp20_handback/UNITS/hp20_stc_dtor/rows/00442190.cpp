// NPlayerGui::CDrawSpiritTargetingCursor::~CDrawSpiritTargetingCursor() -- the compiler-generated destructor: destroy every targeted-thing intelligent pointer and free PTargetedThings, then the CDrawBase part (primitive handles)
// Leaf: ??1CDrawSpiritTargetingCursor@NPlayerGui@@QAE@XZ
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8).
// Retail: Fable.exe @ 0x00442190, 99 bytes, __fastcall, plain `ret`; no vtable store (implicit destructor).
// Identity (proven): CPlayerGui's constructor (0x0043B570) creates `new CDrawSpiritTargetingCursor` (0x34 bytes, constructor
// 0x0064DD4D stores vtable 0x0125A5E8, RTTI .?AVCDrawSpiritTargetingCursor@NPlayerGui@@) and passes it to Reset 0x00444C20
// on PDrawSpiritTargetingCursor (+0x230 = Ego_r +0x238 - 8); that count block's deleter 0x00443B00
// (?DeleteData@?$CCountedPointer@VCDrawSpiritTargetingCursor@NPlayerGui@@@@SIXPAX@Z) calls 0x00442190 then operator delete;
// the unreferenced non-virtual ??_G 0x00443080 calls it too. PDB: ??1CDrawSpiritTargetingCursor@NPlayerGui@@QAE@XZ. The
// label "Catch@0047e8cc" is wrong.
// Layout: CDrawBase as in 0x00441B90 (PrimitiveHandles +0x1C); PTargetedThings vector<CIntelligentPointer<CThing> > +0x28
// (Ego_r +0x2C less the 4 bytes of the debug vector); retail size 0x34.
// Callees: free @ 0x00BFEA14, each element's virtual destructor (vtable slot 0, `push 0`).
// Shape: neither class declares a destructor (a user-declared one would store the vtable); the implicit
//   ~CDrawSpiritTargetingCursor destroys PTargetedThings, then expands the implicit ~CDrawBase (each handle's virtual destructor,
//   then the handle vector's block), and is emitted out of line because it is large: CCountedPointer<..>::DeleteData (retail
//   0x00443B00, 23 bytes) calls it.
// HP20 (2026-11-30, the hp19_dsu_dtor form): the row-local STLport / CEnginePrimitiveHandle / CDrawBase / CDrawSpiritTargetingCursor
//   models replaced by the shared headers: engine/NPlayerGui_CDrawBase.h with the landed opt-ins FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_HANDLES
//   and _IMPLICIT_DTOR (as 0x00441B90), engine/NPlayerGui_CDrawSpiritTargetingCursor.h (Ego_r member), engine/CCountedPointer.h.
//   CCountedPointer<CDrawSpiritTargetingCursor> and its DeleteData are instantiated (as at HEAD) to make the TU emit the destructor
//   (not graded).
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_HANDLES
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_IMPLICIT_DTOR
#include "engine/NPlayerGui_CDrawBase.h"
#include "engine/CEnginePrimitiveHandle.h"
#include "engine/NPlayerGui_CDrawSpiritTargetingCursor.h"
#include "engine/CCountedPointer.h"

template class CCountedPointer<NPlayerGui::CDrawSpiritTargetingCursor>;
template void FABLE_FASTCALL CCountedPointer<NPlayerGui::CDrawSpiritTargetingCursor>::DeleteData(void*);   // 0x00443B00
