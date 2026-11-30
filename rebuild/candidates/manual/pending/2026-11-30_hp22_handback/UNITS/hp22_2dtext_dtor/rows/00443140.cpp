// NPlayerGui::CDraw2DText::~CDraw2DText() -- implicit destructor: clear and free the text-primitive list, then CDrawBase's primitive-handle vector (virtual element destructors, then free the storage)
// Leaf: ??1CDraw2DText@NPlayerGui@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00443140, 75 bytes, plain `ret` (thiscall). Callers: the `scalar deleting destructor' 0x00443BB0 and
//   the CCountedPointer<CDraw2DText> deleter 0x00444D70 (stored by Reset 0x00445120, which CPlayerGui::CPlayerGui 0x0043B570 uses for
//   PDraw2DText).
// Callees: list<CEnginePrimitive2DText>::clear() @ 0x00440770 (out of line), free @ 0x00BFEA14; the handle destructors run through
//   vtable slot 0 (`push 0 ; call [vptr]`).
// Names: FableWin.pdb ??1CDraw2DText@NPlayerGui@@QAE@XZ (0x01A8DB20; one PDB, owner 2026-11-30). Was the behavioural stand-in
//   CRecordWithVectorAndList::~CRecordWithVectorAndList over a row-local record / element model (HP20 NAME_FIXES).
// Layout (engine/NPlayerGui_CDraw2DText.h, Ego_r members, sizeof 0x2C asserted): CDrawBase::PrimitiveHandles +0x1C, TextPrimitives +0x28
//   (STLport list: one sentinel-node pointer; the element is CEnginePrimitive2DText, whose Text CWideString is at +0x24).
// Shape (HP22, 2026-11-30, 0x00441C20's form): neither class declares a destructor: VC7.1 emits the compiler-generated one out of line for
//   CCountedPointer<CDraw2DText>::DeleteData and stores no vtable in it. STLport `~_List_base` = `clear(); _M_node.deallocate(node, 1)` with
//   clear() out of line (FABLE_RETAIL_STLP_LIST_CLEAR_OUTOFLINE); vector teardown = `_Destroy(start, finish)` then `if (start) free(start)`.
//   CCountedPointer<CDraw2DText>::DeleteData alone is instantiated to make the TU emit the destructor (R499-3b).
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_HANDLES
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_IMPLICIT_DTOR
#define FABLE_RETAIL_STLP_LIST_CLEAR_OUTOFLINE
#include "engine/NPlayerGui_CDrawBase.h"
#include "engine/CEnginePrimitiveHandle.h"
#include "engine/NPlayerGui_CDraw2DText.h"
#include "engine/CCountedPointer.h"

template void FABLE_FASTCALL CCountedPointer<NPlayerGui::CDraw2DText>::DeleteData(void*);   // 0x00444D70
