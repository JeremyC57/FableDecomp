// PKCTRKeyedList<CStreamBuffer, CSample*, &CStreamBuffer::GetSample>::IsKeyLess -- whether the key is below the stream buffer's sample
// Leaf: ?IsKeyLess@?$PKCTRKeyedList@UCStreamBuffer@@PAUCSample@@$1?GetSample@1@QBEABQAU2@XZ@@UBEHPBX0@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C24B20, 19 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Slot 3 of the tables 0x012B3BA8 (CCachedBufferList) and 0x012B3DA8, the keyed list below it. Classes: libpk/CSoundEventLists.h, libpk/PKCTRKeyedList.h.
// Naming (kit C_PKLISTS_1, 2026-12-25): the self was ?PKCTRList_IsKeyLess_00c24b20@@YGHPAUT@@0@Z.
#include "libpk/CSoundEventLists.h"

template <class T, class V, const V& (T::*Getter)() const>
int PKCTRKeyedList<T, V, Getter>::IsKeyLess(const void* key, const void* item) const
{
    return *static_cast<const V*>(key) < (static_cast<const T*>(item)->*Getter)();
}

template int PKCTRKeyedList<CStreamBuffer, CSample*, &CStreamBuffer::GetSample>::IsKeyLess(const void* key, const void* item) const;
