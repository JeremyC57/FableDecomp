// CStreamSoundBank::GetDeferredTriggerParams(key, offset, size): where the sample of a trigger is in the bank file; -1 when the lookup table has no such key.
// Leaf: ?GetDeferredTriggerParams@CStreamSoundBank@@UAEHIAAI0@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C0E6B0, 47 bytes.
// Identity: slot 4 of table 0x012B25A8, which implements LHA::CBank (class records of Ego_r.pdb and FableWin.pdb): the name is the interface's.
// Naming (kit C_BANK_CLASS_1, 2026-12-23): the function was GetQueuedEvent, and its mangled name held the bank's older descriptive class name.
#define FABLE_RETAIL_BANK_CLASS
#include "libpk/CStreamSoundBank.h"

int CStreamSoundBank::GetDeferredTriggerParams(unsigned int key, unsigned int& offset, unsigned int& size)
{
    CDeferredTrigger* trigger = m_deferredTriggers.FindByKey(reinterpret_cast<const unsigned long&>(key));
    if (!trigger)
        return -1;
    offset = trigger->m_offset;
    size = trigger->m_size;
    return 0;
}
