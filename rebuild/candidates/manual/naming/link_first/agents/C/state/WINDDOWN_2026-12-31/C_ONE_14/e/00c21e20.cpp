// CLookupOwner_00c21e20::FindInChildThenSelf(long key) -- asks the embedded child node (virtual slot 17) for `key` and, when it has nothing, falls back to the owner's own slot-17 lookup
// Leaf: ?FindInChildThenSelf@CSoundEventSet@@QAEPAUCSoundEvent@@J@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C21E20, length 43 bytes (+5 int3 padding). The catalog label
// "CTCInventoryBase::ProcessButtonAReleased" is propagated and wrong: the callers (0x00C11369.. in the 0x00C11330 /
// 0x00C113B0 spell/weapon selection helpers) pass `lea ecx,[esi+2Ch]` and call slot 1/2 of the returned object, so this
// is a lookup on an unnamed polymorphic owner. Class and member names are descriptive.
// Callees: virtual slot 17 (+0x44) of the member object at +0xD8 and of `this`, both taking the key by reference
// (`lea edx,[esp+8] ; push edx`: the address of the by-value argument).
// Shape: speed-optimised (no pragma); the result is a pointer local tested once (`test eax,eax ; jne`).
#define FABLE_RETAIL_CSOUNDEVENT_STRUCT_TAG
#define FABLE_RETAIL_CSOUNDEVENTMANAGER_EVENT_POSITION_PASS23
#define FABLE_RETAIL_SOUND_EVENT_INITIALISE_PASS33
#include "libpk/CSoundEventSet.h"

CSoundEvent* CSoundEventSet::FindInChildThenSelf(long key)
{
    CSoundEvent* found = m_viewD8.FindByKey(reinterpret_cast<const CSampleRef*>(&key));   // slot 17 takes the address of the key
    if (found == 0)
        found = reinterpret_cast<CSoundEventList*>(this)->FindByKey(reinterpret_cast<const CSampleRef*>(&key));
    return found;
}
