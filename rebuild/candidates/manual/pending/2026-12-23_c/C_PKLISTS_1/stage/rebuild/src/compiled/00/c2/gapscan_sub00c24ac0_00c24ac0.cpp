// PKCTRKeyedList<CStreamBuffer, CSample*, &CStreamBuffer::GetSample>::IsEqual -- whether two of the stream buffers have the same sample
// Leaf: ?IsEqual@?$PKCTRKeyedList@UCStreamBuffer@@PAUCSample@@$1?GetSample@1@QBEABQAU2@XZ@@UBEHPBX0@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C24AC0, 20 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Slot 0 of the tables 0x012B3BA8 (CCachedBufferList) and 0x012B3DA8, the keyed list below it. Classes: libpk/CSoundEventLists.h, libpk/PKCTRKeyedList.h.
// Naming (kit C_PKLISTS_1, 2026-12-25): the self was ?PKCTRList_IsEqual_00c24ac0@@YG_NPAUT@@0@Z.
#include "libpk/CSoundEventLists.h"

template <class T, class V, const V& (T::*Getter)() const>
int PKCTRKeyedList<T, V, Getter>::IsEqual(const void* a, const void* b) const
{
    return (static_cast<const T*>(a)->*Getter)() == (static_cast<const T*>(b)->*Getter)();
}

template int PKCTRKeyedList<CStreamBuffer, CSample*, &CStreamBuffer::GetSample>::IsEqual(const void* a, const void* b) const;
