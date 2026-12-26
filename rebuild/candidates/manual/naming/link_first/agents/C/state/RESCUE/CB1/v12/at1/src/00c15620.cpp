// PKCTRMultiKeyedList<CSoundAtmosChannel, LHA::CBank*, &CSoundAtmosChannel::GetBank>::IsKeyEqual -- whether the channel plays a group of the bank given as the key
// Leaf: ?IsKeyEqual@?$PKCTRMultiKeyedList@VCSoundAtmosChannel@@PAVCBank@LHA@@$1?GetBank@1@QBEABQAV23@XZ@@UBEHPBX0@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C15620, 23 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Slot 2 of the tables 0x012B28D8 (CSoundAtmosBankChannelList) and 0x012B2968, the list class below it. Classes: libpk/CSoundAtmos.h, libpk/PKCTRKeyedList.h.
// Naming (kit C_EVENT_LISTS_1, 2026-12-23): the self was ?EqualToKey@CVtable_012b28d8@@UBEHABKPBUCUnprovenItem_012b28d8@@@Z.
#define FABLE_RETAIL_CSOUNDATMOSCHANNEL_GETBANK
#include "libpk/CSoundAtmos.h"

template <class T, class V, const V& (T::*Getter)() const>
int PKCTRMultiKeyedList<T, V, Getter>::IsKeyEqual(const void* key, const void* item) const
{
    return *static_cast<const V*>(key) == (static_cast<const T*>(item)->*Getter)();
}

template int PKCTRMultiKeyedList<CSoundAtmosChannel, LHA::CBank*, &CSoundAtmosChannel::GetBank>::IsKeyEqual(const void* key, const void* item) const;
