// CStreamSoundBank::AddDeferredTrigger(key, offset, size): one more line of the lookup table.
// Leaf: ?AddDeferredTrigger@CStreamSoundBank@@QAEXKKK@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C0E9E0, 46 bytes.
// Identity: member of the sound bank (table 0x012B25A8); libpk has no PDB or RTTI, the name is descriptive. Called by ReadDeferredBank 0x00C16F00 for each line of a .lut bank; the word is that of the interface's slots 3 and 4.
// Naming (kit C_BANK_CLASS_1, 2026-12-23): the function was QueueEvent, and its mangled name held the bank's older descriptive class name.
#define FABLE_RETAIL_BANK_CLASS
#include "libpk/CStreamSoundBank.h"

void CStreamSoundBank::AddDeferredTrigger(unsigned long key, unsigned long offset, unsigned long size)
{
    CDeferredTrigger* trigger = new CDeferredTrigger;
    trigger->m_offset = offset;
    trigger->m_size = size;
    trigger->m_key = key;
    m_deferredTriggers.Add(trigger);
}
