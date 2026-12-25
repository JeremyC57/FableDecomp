// PKCTRKeyedList<CSoundEvent, CSampleRef, &CSoundEvent::GetSampleRef>::IsEqual -- whether two of the sound events have the same sample reference
// Leaf: ?IsEqual@?$PKCTRKeyedList@UCSoundEvent@@VCSampleRef@@$1?GetSampleRef@1@QBEABV2@XZ@@UBEHPBX0@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C24760, 25 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Slot 0 of the tables 0x012B3B10 (CListeningEventList) and 0x012B3D18, the keyed list below it. Classes: libpk/CSoundEventLists.h, libpk/PKCTRKeyedList.h.
// Naming (kit C_PKLISTS_1, 2026-12-25): the self was ?IsEqual@CUnprovenKeyedList_00c24760@@UBEHPAVCUnprovenItem_00c24760@@0@Z.
#include "libpk/CSoundEventLists.h"

template <class T, class V, const V& (T::*Getter)() const>
int PKCTRKeyedList<T, V, Getter>::IsEqual(const void* a, const void* b) const
{
    return (static_cast<const T*>(a)->*Getter)() == (static_cast<const T*>(b)->*Getter)();
}

template int PKCTRKeyedList<CSoundEvent, CSampleRef, &CSoundEvent::GetSampleRef>::IsEqual(const void* a, const void* b) const;
