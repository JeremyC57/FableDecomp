// CAmbientChannel::GetHandleTable(CAmbientSource* source) -- the sound system's event table, reached through the source's owner
// Leaf: ?GetHandleTable@CAmbientChannel@@QAEPAVCHandleTable@@PAVCAmbientSource@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C62150, length 20 bytes (`ret 4`, ecx unused).
// Name: descriptive (libpk has no PDB), as its twin CAmbientTrigger::GetHandleTable 0x00C62440. Callers: 0x00C62190, 0x00C6229C, 0x00C622E7, 0x00C622FC.
// Each step is one load: source -> +0 -> +4 -> +0 -> +4 -> +0x38.
#include "libpk/CAmbientTrigger.h"
#include "libpk/CGridCursor.h"
#include "libpk/CAmbientSource.h"

CHandleTable* CAmbientChannel::GetHandleTable(CAmbientSource* source)
{
    return reinterpret_cast<CHandleTable*>((*source->m_pOwner->m_ppBank)->Holder->Listener);
}
