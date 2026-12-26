// PKCTRMultiKeyedList<CSoundAtmosChannel, LHA::CBank*, &CSoundAtmosChannel::GetBank>::IsKeyLess -- whether the key is below the bank of the channel
// Leaf: ?IsKeyLess@?$PKCTRMultiKeyedList@VCSoundAtmosChannel@@PAVCBank@LHA@@$1?GetBank@1@QBEABQAV23@XZ@@UBEHPBX0@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C15640, 22 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Slot 3 of the tables 0x012B28D8 (CSoundAtmosBankChannelList) and 0x012B2968, the list class below it. Classes: libpk/CSoundAtmos.h, libpk/PKCTRKeyedList.h.
// Naming (kit C_EVENT_LISTS_1, 2026-12-23): the self was ?LessThanKey@CVtable_012b28d8@@UBEHABKPBUCUnprovenItem_012b28d8@@@Z.
#define FABLE_RETAIL_CSOUNDATMOSCHANNEL_GETBANK
#include "libpk/CSoundAtmos.h"

template <class T, class V, const V& (T::*Getter)() const>
int PKCTRMultiKeyedList<T, V, Getter>::IsKeyLess(const void* key, const void* item) const
{
    return *static_cast<const V*>(key) < (static_cast<const T*>(item)->*Getter)();
}

template int PKCTRMultiKeyedList<CSoundAtmosChannel, LHA::CBank*, &CSoundAtmosChannel::GetBank>::IsKeyLess(const void* key, const void* item) const;
