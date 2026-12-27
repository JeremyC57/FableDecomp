// CLoadLog::CLoadLog() -- an empty log
// Leaf: ??0CLoadLog@@QAE@XZ
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C308F0, 78 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Callers 0x00C172F0 and 0x00C17640 bind it so. Class: libpk/CLoadLog.h.
// Naming (kit C_PKTABLES_3, 2026-12-25): the self was ??0CThingGraphicByPassFlagState@@QAE@XZ.
#define FABLE_RETAIL_BANK_LOAD_WRAPPER_PASS23
#include "libpk/CLoadLog.h"

CLoadLog::CLoadLog()
    : m_messages(0), Valid(true)
{
}
