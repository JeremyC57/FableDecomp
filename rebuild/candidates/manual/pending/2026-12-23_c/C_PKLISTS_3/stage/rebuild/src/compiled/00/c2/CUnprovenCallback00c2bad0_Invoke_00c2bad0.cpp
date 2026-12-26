// CEmitterDestroyEntryVisitor::Invoke(void* item) -- when the emitter's source (+0x08) is the held item's source (+4), run emitter->DestroyEntry(item)
// Leaf: ?Invoke@CEmitterDestroyEntryVisitor@@UAEXPAX@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00c2bad0, 27 bytes, thiscall, `ret 4` (or a tail jump).
// Identity (descriptive): slot 0 of the two-entry non-RTTI vtable 0x012B44C0 (slot 1 0x00C2BF70); it tail-calls CSoundEmitter::DestroyEntry(void*) 0x00C37B90, the inverse of CreateEntry. libpk: no PDB, no RTTI; the callback class and its slot are named descriptively, the
//   emitter is that of libpk/CSoundEmitter.h.
// Callees: CSoundEmitter::DestroyEntry(void*) 0x00C37B90 (thiscall; reached by a tail jump with the held item written over the argument slot).
// Shape (family L126): the held item is loaded first, the two sources compared, then the call in tail position.
#include "libpk/CSoundEmitter.h"
#include "libpk/CEmitterVisitors.h"

void CEmitterDestroyEntryVisitor::Invoke(void* object)
{
    CSoundEmitter* emitter = static_cast<CSoundEmitter*>(object);
    SEmitterSourceItem* item = m_pItem;
    if (emitter->GetSource() == item->m_pSource)
        emitter->DestroyEntry(item);
}
