// PKCTRKeyedList<CStreamBuffer, CSample*, &CStreamBuffer::GetSample>::FindByKey -- asks the container (+4, its slot 8) for the first stream buffer with this sample
// Leaf: ?FindByKey@?$PKCTRKeyedList@UCStreamBuffer@@PAUCSample@@$1?GetSample@1@QBEABQAU2@XZ@@UAEPAUCStreamBuffer@@ABQAUCSample@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C24AA0, 21 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Slot 17 of the tables 0x012B3BA8 (CCachedBufferList) and 0x012B3DA8, the keyed list below it. Classes: libpk/CSoundEventLists.h, libpk/PKCTRKeyedList.h.
// Naming (kit C_PKLISTS_1, 2026-12-25): the self was ?ForwardToMemberVirtual_00c24aa0@T@@QAEXH@Z.
#include "libpk/CSoundEventLists.h"

template <class T, class V, const V& (T::*Getter)() const>
T* PKCTRKeyedList<T, V, Getter>::FindByKey(const V& key)
{
    return static_cast<T*>(m_pImpl->FindByKey(this, &key));
}

template CStreamBuffer* PKCTRKeyedList<CStreamBuffer, CSample*, &CStreamBuffer::GetSample>::FindByKey(CSample* const& key);
