// CCollectFreeMatchesB::~CCollectFreeMatchesB() -- empty virtual destructor: only the base vtable store is left
// Leaf: ??1CCollectFreeMatchesB@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C10760, 7 bytes, thiscall, plain `ret`.
// Identity: CItemDispatcher::ReleaseBank 0x00C104F0 builds the visitor on its stack and lets it die there; the EH unwind funclet 0x012113E4, its only caller besides the deleting
//   destructor, destroys it. The own vtable is 0x012B261C (slot 0 0x00C10190, landed as CCollectFreeMatchesB::Visit).
//   libpk has no PDB or RTTI; the class name is descriptive (landed on the same table).
// Shape: the own vtable store is dead before the inlined base destructor, so only the store of the base vtable 0x012B260C is left.
// Destructor: written out in the class (kit NE3_ITEM_LISTS_1, 2026-12-23; implicit before, with the same bytes). 0x00C104F0 builds the visitor and emits the same pick-any copy.
// Naming (GEN5, 2026-12-22, hand kit 3): the self was the stand-in ??1T@@QAE@XZ.
#include "engine/CItemVisitor.h"   // CItemVisitor and its three visitors (descriptive libpk model)

namespace {
// Fidelity: scaffolding, not retail: makes this object emit the implicit destructor out of line as a pick-any COMDAT. File-local; never called.
void EmitVisitorDestructor(CCollectFreeMatchesB* visitor)
{
    visitor->CCollectFreeMatchesB::~CCollectFreeMatchesB();
}
}
