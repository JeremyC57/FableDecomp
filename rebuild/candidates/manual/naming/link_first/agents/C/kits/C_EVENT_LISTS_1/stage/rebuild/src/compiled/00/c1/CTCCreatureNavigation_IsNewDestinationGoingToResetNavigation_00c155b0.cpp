// PKCTRMultiKeyedList<CSoundAtmosChannel, LHA::CBank*, &CSoundAtmosChannel::GetBank>::FindByKey -- asks the container (+4, its slot 8) for the first channel that plays a group of this bank
// Leaf: ?FindByKey@?$PKCTRMultiKeyedList@VCSoundAtmosChannel@@PAVCBank@LHA@@$1?GetBank@1@QBEABQAV23@XZ@@UAEPAVCSoundAtmosChannel@@ABQAVCBank@LHA@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C155B0, 21 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Slot 17 of the tables 0x012B28D8 (CSoundAtmosBankChannelList) and 0x012B2968, the list class below it. Classes: libpk/CSoundAtmos.h, libpk/PKCTRKeyedList.h.
// Naming (kit C_EVENT_LISTS_1, 2026-12-23): the self was ?ForwardToMemberVirtual_00c155b0@T@@QAEXH@Z.
#include "libpk/CSoundAtmos.h"

template <class T, class V, const V& (T::*Getter)() const>
T* PKCTRMultiKeyedList<T, V, Getter>::FindByKey(const V& key)
{
    return static_cast<T*>(m_pImpl->FindByKey(this, &key));
}

template CSoundAtmosChannel* PKCTRMultiKeyedList<CSoundAtmosChannel, LHA::CBank*, &CSoundAtmosChannel::GetBank>::FindByKey(LHA::CBank* const& key);
