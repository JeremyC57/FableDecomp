// CLoadLog::~CLoadLog() -- deletes the messages
// Leaf: ??1CLoadLog@@QAE@XZ
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C30940, 136 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Stores the table 0x012B4CC0 of its list only, so the log has no table of its own. Class: libpk/CLoadLog.h.
// Naming (kit C_PKTABLES_3, 2026-12-25): the self was ??1CTypedContainer_00c30940@@QAE@XZ.
void __cdecl operator delete(void* block) throw();       // MSVCR71 import thunk 0x00BFE9BC
#define FABLE_RETAIL_BANK_LOAD_WRAPPER_PASS23
#include "libpk/CLoadLog.h"

CLoadLog::~CLoadLog()
{
    while (CLoadMessage* message = m_messages.GetFirst()) {
        m_messages.Remove(message);
        delete message;
    }
}
