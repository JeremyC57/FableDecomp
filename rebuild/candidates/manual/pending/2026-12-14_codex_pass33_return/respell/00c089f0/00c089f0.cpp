// Leaf: ?SetBankParsingBufferSize@CSoundSystem@@UAEXI@Z
// Flags: /O2 /Oy /W3
// Descriptive: libpk sound system. Slot and lifetime evidence in 00C16580.
#define FABLE_RETAIL_SOUND_SYSTEM_OWNER_PASS33
#include "libpk/CSoundSystem.h"

void CSoundSystem::SetBankParsingBufferSize(unsigned int size)
{
    Capacity = size;
}
