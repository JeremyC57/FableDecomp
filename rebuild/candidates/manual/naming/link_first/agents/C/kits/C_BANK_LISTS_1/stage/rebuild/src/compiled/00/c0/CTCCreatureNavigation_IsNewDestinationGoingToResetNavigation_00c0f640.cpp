// PKCTRMultiKeyedList<CDriver, CSample*, &CDriver::GetSample>::FindByKey -- asks the container (+4, its slot 8) for the first driver with this sample
// Leaf: ?FindByKey@?$PKCTRMultiKeyedList@UCDriver@@PAUCSample@@$1?GetSample@1@QBEABQAU2@XZ@@UAEPAUCDriver@@ABQAUCSample@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C0F640, 21 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Slot 17 of the tables 0x012B2350 (CDriverList) and 0x012B2488, the keyed list below it. Class: libpk/PKCTRKeyedList.h; item, key and list: libpk/CStreamSoundBank.h.
// Naming (kit C_BANK_LISTS_1, 2026-12-23): the self was ?ForwardToMemberVirtual_00c0f640@T@@QAEXH@Z.
#define FABLE_RETAIL_BANK_LISTS
#include "libpk/CStreamSoundBank.h"

template <class T, class V, const V& (T::*Getter)() const>
T* PKCTRMultiKeyedList<T, V, Getter>::FindByKey(const V& key)
{
    return static_cast<T*>(m_pImpl->FindByKey(this, &key));
}

template CDriver* PKCTRMultiKeyedList<CDriver, CSample*, &CDriver::GetSample>::FindByKey(CSample* const& key);
