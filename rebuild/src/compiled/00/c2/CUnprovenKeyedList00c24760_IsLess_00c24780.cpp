// PKCTRKeyedList<CSoundEvent, CSampleRef, &CSoundEvent::GetSampleRef>::IsLess -- whether the sample reference of the first sound event is below that of the second
// Leaf: ?IsLess@?$PKCTRKeyedList@UCSoundEvent@@VCSampleRef@@$1?GetSampleRef@1@QBEABV2@XZ@@UBEHPBX0@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C24780, 25 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Slot 1 of the tables 0x012B3B10 (CListeningEventList) and 0x012B3D18, the keyed list below it. Classes: libpk/CSoundEventLists.h, libpk/PKCTRKeyedList.h.
// Naming (kit C_PKLISTS_1, 2026-12-25): the self was ?IsLess@CUnprovenKeyedList_00c24760@@UBEHPAVCUnprovenItem_00c24760@@0@Z.
#include "libpk/CSoundEventLists.h"

template <class T, class V, const V& (T::*Getter)() const>
int PKCTRKeyedList<T, V, Getter>::IsLess(const void* a, const void* b) const
{
    return (static_cast<const T*>(a)->*Getter)() < (static_cast<const T*>(b)->*Getter)();
}

template int PKCTRKeyedList<CSoundEvent, CSampleRef, &CSoundEvent::GetSampleRef>::IsLess(const void* a, const void* b) const;
