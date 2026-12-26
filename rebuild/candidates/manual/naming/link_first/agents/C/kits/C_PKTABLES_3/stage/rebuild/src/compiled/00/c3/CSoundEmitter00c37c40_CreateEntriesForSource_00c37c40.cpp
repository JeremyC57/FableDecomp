// CSoundEmitter::CreateEntriesForSource() -- walks the item list of the emitter's source with a stack visitor that creates one entry per item
// Leaf: ?CreateEntriesForSource@CSoundEmitter@@QAEXXZ
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C37C40, 80 bytes (+ int3 padding), thiscall, no arguments (unwind action 0x01214687
//   calls the visitor destructor 0x00C37F10, which stores the base vtable 0x012B465C).
// Unit owner (Option S): this file also holds the visitor: Visit 0x00C379F0, constructor 0x00C37BD0, destructor 0x00C37F10, deleting
//   destructor 0x00C37F20. The rows of these four only include this file.
//   Retail keeps `this` in edx across the constructor call, so the constructor's body was in this unit; it must be called, not
//   expanded, and not sit under auto_inline(off) (note in 0x00C362F0, the same pair for CAllocateVisitor).
// Identity (descriptive; libpk has no PDB or RTTI): the emitter is the class constructed at 0x00C37C90 (vtable 0x012B5370),
//   which calls this as its last step (0x00C37D7E). See libpk/CSoundEmitter.h.
// Naming (kit C_PKTABLES_3): the self was ?CreateEntriesForSource@CSoundEmitter_00c37c40@@QAEXXZ.
#include "libpk/CSoundEmitter.h"

// CCreateEntryVisitor::Visit(void* item), 0x00C379F0
void CCreateEntryVisitor::Visit(void* item)
{
    m_pEmitter->CreateEntry(item);
}

// CCreateEntryVisitor::CCreateEntryVisitor(CSoundEmitter* emitter), 0x00C37BD0, 18 bytes
__declspec(noinline) CCreateEntryVisitor::CCreateEntryVisitor(CSoundEmitter* emitter)
    : m_pEmitter(emitter)
{
}

void CSoundEmitter::CreateEntriesForSource()
{
    CCreateEntryVisitor visitor(this);
    GetSource()->m_items.ForEach(&visitor);
}

// CCreateEntryVisitor::~CCreateEntryVisitor(), 0x00C37F10: the own vtable store is dead before the inlined base destructor, so only the store of 0x012B465C is left
CCreateEntryVisitor::~CCreateEntryVisitor()
{
}
