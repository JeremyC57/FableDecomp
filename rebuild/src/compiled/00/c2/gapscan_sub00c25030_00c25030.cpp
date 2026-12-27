// PKCTRMultiKeyedList<CSoundEvent, CSoundSample*, &CSoundEvent::GetSample>::IsKeyLess -- whether the key is below the sound event's sample
// Leaf: ?IsKeyLess@?$PKCTRMultiKeyedList@UCSoundEvent@@PAVCSoundSample@@$1?GetSample@1@QBEABQAV2@XZ@@UBEHPBX0@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C25030, 20 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Slot 3 of the tables 0x012B3F58 (CEventSampleList) and 0x012B3C88, the keyed list below it. Classes: libpk/CSoundEventLists.h, libpk/PKCTRKeyedList.h.
// Naming (kit C_PKLISTS_1, 2026-12-25): the self was ?PKCTRList_IsKeyLess_00c25030@@YGHPAUA@@PAUB@@@Z.
#include "libpk/CSoundEventLists.h"

template <class T, class V, const V& (T::*Getter)() const>
int PKCTRMultiKeyedList<T, V, Getter>::IsKeyLess(const void* key, const void* item) const
{
    return *static_cast<const V*>(key) < (static_cast<const T*>(item)->*Getter)();
}

template int PKCTRMultiKeyedList<CSoundEvent, CSoundSample*, &CSoundEvent::GetSample>::IsKeyLess(const void* key, const void* item) const;
