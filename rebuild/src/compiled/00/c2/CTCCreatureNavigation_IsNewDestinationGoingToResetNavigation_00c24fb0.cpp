// PKCTRMultiKeyedList<CSoundEvent, CSoundSample*, &CSoundEvent::GetSample>::FindByKey -- asks the container (+4, its slot 8) for the first sound event with this sample
// Leaf: ?FindByKey@?$PKCTRMultiKeyedList@UCSoundEvent@@PAVCSoundSample@@$1?GetSample@1@QBEABQAV2@XZ@@UAEPAUCSoundEvent@@ABQAVCSoundSample@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C24FB0, 21 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Slot 17 of the tables 0x012B3F58 (CEventSampleList) and 0x012B3C88, the keyed list below it. Classes: libpk/CSoundEventLists.h, libpk/PKCTRKeyedList.h.
// Naming (kit C_PKLISTS_1, 2026-12-25): the self was ?ForwardToMemberVirtual_00c24fb0@T@@QAEXH@Z.
#include "libpk/CSoundEventLists.h"

template <class T, class V, const V& (T::*Getter)() const>
T* PKCTRMultiKeyedList<T, V, Getter>::FindByKey(const V& key)
{
    return static_cast<T*>(m_pImpl->FindByKey(this, &key));
}

template CSoundEvent* PKCTRMultiKeyedList<CSoundEvent, CSoundSample*, &CSoundEvent::GetSample>::FindByKey(CSoundSample* const& key);
