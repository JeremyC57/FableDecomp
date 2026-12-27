// CEmitterCreateEntryVisitor::Invoke(void* item) -- when the emitter's source (+0x08) is the held item's source (+4), run emitter->CreateEntry(item)
// Leaf: ?Invoke@CEmitterCreateEntryVisitor@@UAEXPAX@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00c2bab0, 27 bytes, thiscall, `ret 4` (or a tail jump).
// Identity (descriptive): slot 0 of the two-entry non-RTTI vtable 0x012B44B8 (slot 1 0x00C2BF40); it tail-calls CSoundEmitter::CreateEntry(void*) 0x00C37990; +0x08 of the emitter is the source it plays. libpk: no PDB, no RTTI; the callback class and its slot are named descriptively, the
//   emitter is that of libpk/CSoundEmitter.h.
// Callees: CSoundEmitter::CreateEntry(void*) 0x00C37990 (thiscall; reached by a tail jump with the held item written over the argument slot).
// Shape (family L126): the held item is loaded first, the two sources compared, then the call in tail position.
#include "libpk/CSoundEmitter.h"
#include "libpk/CEmitterVisitors.h"

void CEmitterCreateEntryVisitor::Invoke(void* object)
{
    CSoundEmitter* emitter = static_cast<CSoundEmitter*>(object);
    SEmitterSourceItem* item = m_pItem;
    if (emitter->GetSource() == item->m_pSource)
        emitter->CreateEntry(item);
}
