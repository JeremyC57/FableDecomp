// PKCTRKeyedList<CSoundEvent, CSampleRef, &CSoundEvent::GetSampleRef>::IsKeyLess -- whether the key is below the sound event's sample reference
// Leaf: ?IsKeyLess@?$PKCTRKeyedList@UCSoundEvent@@VCSampleRef@@$1?GetSampleRef@1@QBEABV2@XZ@@UBEHPBX0@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C247C0, 22 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Slot 3 of the tables 0x012B3B10 (CListeningEventList) and 0x012B3D18, the keyed list below it. Classes: libpk/CSoundEventLists.h, libpk/PKCTRKeyedList.h.
// Naming (kit C_PKLISTS_1, 2026-12-25): the self was ?IsKeyLess@CUnprovenKeyedList_00c24760@@UBEHPBVCUnprovenKey_00c24760@@PAVCUnprovenItem_00c24760@@@Z.
#include "libpk/CSoundEventLists.h"

template <class T, class V, const V& (T::*Getter)() const>
int PKCTRKeyedList<T, V, Getter>::IsKeyLess(const void* key, const void* item) const
{
    return *static_cast<const V*>(key) < (static_cast<const T*>(item)->*Getter)();
}

template int PKCTRKeyedList<CSoundEvent, CSampleRef, &CSoundEvent::GetSampleRef>::IsKeyLess(const void* key, const void* item) const;
