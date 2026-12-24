// PKCTRKeyedList<CBufferedSample, unsigned long, &CBufferedSample::GetPosition>::FindByKey -- asks the container (+4, its slot 8) for the first buffered sample with this position
// Leaf: ?FindByKey@?$PKCTRKeyedList@UCBufferedSample@@K$1?GetPosition@1@QBEABKXZ@@UAEPAUCBufferedSample@@ABK@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C0FC70, 21 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Slot 17 of the tables 0x012B2560 (CBufferedSampleList) and 0x012B2440, the keyed list below it. Class: libpk/PKCTRKeyedList.h; item, key and list: libpk/CStreamSoundBank.h.
// Naming (kit C_BANK_LISTS_1, 2026-12-23): the self was ?ForwardToMemberVirtual_00c0fc70@T@@QAEXH@Z.
#define FABLE_RETAIL_BANK_LISTS
#include "libpk/CStreamSoundBank.h"

template <class T, class V, const V& (T::*Getter)() const>
T* PKCTRKeyedList<T, V, Getter>::FindByKey(const V& key)
{
    return static_cast<T*>(m_pImpl->FindByKey(this, &key));
}

template CBufferedSample* PKCTRKeyedList<CBufferedSample, unsigned long, &CBufferedSample::GetPosition>::FindByKey(const unsigned long& key);
