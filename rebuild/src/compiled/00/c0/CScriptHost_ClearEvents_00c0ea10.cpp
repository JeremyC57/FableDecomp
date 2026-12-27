// CStreamSoundBank::RemoveDeferredTriggerTable(): deletes the lines of the lookup table.
// Leaf: ?RemoveDeferredTriggerTable@CStreamSoundBank@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C0EA10, 52 bytes.
// Identity: slot 3 of table 0x012B25A8, which implements LHA::CBank (class records of Ego_r.pdb and FableWin.pdb): the name is the interface's.
// Naming (kit C_BANK_CLASS_1, 2026-12-23): the function was ClearEvents, and its mangled name held the bank's older descriptive class name.
#define FABLE_RETAIL_BANK_CLASS
#include "libpk/CStreamSoundBank.h"

void CStreamSoundBank::RemoveDeferredTriggerTable()
{
    CDeferredTrigger* trigger = m_deferredTriggers.GetFirst();
    while (trigger) {
        m_deferredTriggers.Remove(trigger);
        delete trigger;
        trigger = m_deferredTriggers.GetFirst();
    }
}
