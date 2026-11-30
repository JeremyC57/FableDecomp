// NPlayerGui::CDrawPerceivers::~CDrawPerceivers() -- implicit destructor: clear and free the perceived-things list, then CDrawBase's primitive-handle vector (virtual element destructors, then free the storage)
// Leaf: ??1CDrawPerceivers@NPlayerGui@@QAE@XZ
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00441C20, length 75 bytes, plain `ret` (thiscall).
// Callees: list<CIntelligentPointer<const CThing> >::clear() @ 0x0043F230 (out of line), free @ 0x00BFEA14; the handle
// destructors run through vtable slot 0 (`push 0 ; call [vptr]`).
// Label: the catalog "TreePane_DestructorHelper" is behavioural. Callers: the `scalar deleting destructor' 0x00442D30 and the
// CCountedPointer deleter 0x00443820, whose Reset (0x00444670) the CPlayerGui constructor uses for the member it fills with
// `new (0x40) CDrawPerceivers` (ctor 0x0064ED06, landed).
// Layout (engine/NPlayerGui_CDrawPerceivers.h, Ego_r members, sizeof 0x40 asserted): CDrawBase::PrimitiveHandles +0x1C, State +0x28,
//   Allegiance +0x2C, FrameInterp +0x30, ThrobScale +0x34, ThingCount +0x38, Things +0x3C (STLport list: one sentinel-node pointer).
// Shape: neither class declares a destructor: VC7.1 emits the compiler-generated one out of line for CCountedPointer<CDrawPerceivers>::DeleteData
//   (retail 0x00443820, 23 bytes) and stores no vtable in it. STLport `~_List_base` = `clear(); _M_node.deallocate(node, 1)` with clear()
//   out of line (FABLE_RETAIL_STLP_LIST_CLEAR_OUTOFLINE, as 0x0043B570 defines it); vector teardown = `_Destroy(start, finish)` then
//   `if (start) free(start)`.
// HP21 (2026-11-30, hp20_stamina_dtor's form): the row-local STLport vector / list, CEnginePrimitiveHandle, CDrawBase and CDrawPerceivers
//   models and the strong scaffolding deleter DestroyDrawPerceivers are replaced by the shared headers: engine/NPlayerGui_CDrawBase.h with
//   the landed opt-ins FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_HANDLES and _IMPLICIT_DTOR (as 0x00441870), the new engine/NPlayerGui_CDrawPerceivers.h,
//   stlport/fable_containers.h's list, engine/CCountedPointer.h. The list's clear() keeps retail's out-of-line call; its spelling is now the
//   two-argument STLport one (?clear@?$_List_base@V?$CIntelligentPointer@$$CBVCThing@@@@V?$allocator@...@std@@@std@@QAEXXZ, the same target
//   0x0043F230). CCountedPointer<CDrawPerceivers>::DeleteData alone is instantiated to make the TU emit the destructor (R499-3b). Leaf
//   line completed from the prefix `??1CDrawPerceivers` to the full self (comment only).
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_HANDLES
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_IMPLICIT_DTOR
#define FABLE_RETAIL_STLP_LIST_CLEAR_OUTOFLINE
#include "engine/NPlayerGui_CDrawBase.h"
#include "engine/CEnginePrimitiveHandle.h"
#include "engine/NPlayerGui_CDrawPerceivers.h"
#include "engine/CCountedPointer.h"

template void FABLE_FASTCALL CCountedPointer<NPlayerGui::CDrawPerceivers>::DeleteData(void*);   // 0x00443820
