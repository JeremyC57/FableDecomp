// CCollectAllItems::~CCollectAllItems() -- empty virtual destructor: only the base vtable store is left
// Leaf: ??1CCollectAllItems@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C10770, 7 bytes, thiscall, plain `ret`.
// Identity: CItemDispatcher::RunAllItems 0x00C10400 builds the visitor on its stack and lets it die there; the EH unwind funclet 0x0121139A, its only caller besides the deleting
//   destructor, destroys it. The own vtable is 0x012B2624 (slot 0 0x00C10720, landed as CCollectAllItems::Visit).
//   libpk has no PDB or RTTI; the class name is descriptive (landed on the same table).
// Shape: the own vtable store is dead before the inlined base destructor, so only the store of the base vtable 0x012B260C is left.
// Destructor: written out in the class (kit NE3_VALIDATE_ITEMS_1; implicit before, with the same bytes). 0x00C10400 builds the visitor and emits the same pick-any copy.
// Naming (GEN5, 2026-12-22, hand kit 3): the self was the stand-in ??1T@@QAE@XZ.
#include "engine/CItemVisitor.h"   // CItemVisitor and its three visitors (descriptive libpk model)

namespace {
// Fidelity: scaffolding, not retail: makes this object emit the inline destructor out of line as a pick-any COMDAT. File-local; never called.
void EmitVisitorDestructor(CCollectAllItems* visitor)
{
    visitor->CCollectAllItems::~CCollectAllItems();
}
}
