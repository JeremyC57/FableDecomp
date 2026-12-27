// PKCTRKeyedList<CSoundEvent, CSampleRef, &CSoundEvent::GetSampleRef>::FindByKey -- asks the container (+4, its slot 8) for the first sound event with this sample reference
// Leaf: ?FindByKey@?$PKCTRKeyedList@UCSoundEvent@@VCSampleRef@@$1?GetSampleRef@1@QBEABV2@XZ@@UAEPAUCSoundEvent@@ABVCSampleRef@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C24740, 21 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Slot 17 of the tables 0x012B3B10 (CListeningEventList) and 0x012B3D18, the keyed list below it. Classes: libpk/CSoundEventLists.h, libpk/PKCTRKeyedList.h.
// Naming (kit C_PKLISTS_1, 2026-12-25): the self was ?ForwardToMemberVirtual_00c24740@T@@QAEXH@Z.
#include "libpk/CSoundEventLists.h"

template <class T, class V, const V& (T::*Getter)() const>
T* PKCTRKeyedList<T, V, Getter>::FindByKey(const V& key)
{
    return static_cast<T*>(m_pImpl->FindByKey(this, &key));
}

template CSoundEvent* PKCTRKeyedList<CSoundEvent, CSampleRef, &CSoundEvent::GetSampleRef>::FindByKey(const CSampleRef& key);
