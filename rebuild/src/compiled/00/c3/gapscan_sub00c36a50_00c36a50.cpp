// PKCTRKeyedList<CAmbientEmitter, CAmbientDef*, &CAmbientEmitter::GetDefinition>::IsKeyEqual -- whether the ambient emitter has the definition given as the key
// Leaf: ?IsKeyEqual@?$PKCTRKeyedList@VCAmbientEmitter@@PAUCAmbientDef@@$1?GetDefinition@1@QBEABQAU2@XZ@@UBEHPBX0@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C36A50, 21 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Slot 2 of the tables 0x012B5180 (CAllocationRegistry) and 0x012B5138, the keyed list below it. Classes: libpk/CAmbientEmitterList.h, libpk/PKCTRKeyedList.h.
// Naming (kit C_PKLISTS_2, 2026-12-25): the self was ?PKCTRList_IsKeyEqual_00c36a50@@YG_NPAUA@@PAUB@@@Z.
#include "libpk/CAmbientEmitterList.h"

template <class T, class V, const V& (T::*Getter)() const>
int PKCTRKeyedList<T, V, Getter>::IsKeyEqual(const void* key, const void* item) const
{
    return *static_cast<const V*>(key) == (static_cast<const T*>(item)->*Getter)();
}

template int PKCTRKeyedList<CAmbientEmitter, CAmbientDef*, &CAmbientEmitter::GetDefinition>::IsKeyEqual(const void* key, const void* item) const;
