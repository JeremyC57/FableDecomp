// PKCTRKeyedList<CAmbientEmitter, CAmbientDef*, &CAmbientEmitter::GetDefinition>::IsEqual -- whether two of the ambient emitters have the same definition
// Leaf: ?IsEqual@?$PKCTRKeyedList@VCAmbientEmitter@@PAUCAmbientDef@@$1?GetDefinition@1@QBEABQAU2@XZ@@UBEHPBX0@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C36A10, 22 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Slot 0 of the tables 0x012B5180 (CAllocationRegistry) and 0x012B5138, the keyed list below it. Classes: libpk/CAmbientEmitterList.h, libpk/PKCTRKeyedList.h.
// Naming (kit C_PKLISTS_2, 2026-12-25): the self was ?PKCTRList_IsEqual_00c36a10@@YG_NPAUT@@0@Z.
#include "libpk/CAmbientEmitterList.h"

template <class T, class V, const V& (T::*Getter)() const>
int PKCTRKeyedList<T, V, Getter>::IsEqual(const void* a, const void* b) const
{
    return (static_cast<const T*>(a)->*Getter)() == (static_cast<const T*>(b)->*Getter)();
}

template int PKCTRKeyedList<CAmbientEmitter, CAmbientDef*, &CAmbientEmitter::GetDefinition>::IsEqual(const void* a, const void* b) const;
