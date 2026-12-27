// PKCTRMultiKeyedList<CCodaPlayback, unsigned long, &CCodaPlayback::GetPriority>::FindByKey -- asks the container (+4, its slot 8) for the first playback with this priority
// Leaf: ?FindByKey@?$PKCTRMultiKeyedList@UCCodaPlayback@@K$1?GetPriority@1@QBEABKXZ@@UAEPAUCCodaPlayback@@ABK@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C248A0, 21 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Slot 17 of the tables 0x012B3B58 (CPlaybackPriorityList) and 0x012B3D60, the keyed list below it. Classes: libpk/CSoundEventLists.h, libpk/PKCTRKeyedList.h.
// Naming (kit C_PKLISTS_1, 2026-12-25): the self was ?ForwardToMemberVirtual_00c248a0@T@@QAEXH@Z.
#include "libpk/CSoundEventLists.h"

template <class T, class V, const V& (T::*Getter)() const>
T* PKCTRMultiKeyedList<T, V, Getter>::FindByKey(const V& key)
{
    return static_cast<T*>(m_pImpl->FindByKey(this, &key));
}

template CCodaPlayback* PKCTRMultiKeyedList<CCodaPlayback, unsigned long, &CCodaPlayback::GetPriority>::FindByKey(const unsigned long& key);
