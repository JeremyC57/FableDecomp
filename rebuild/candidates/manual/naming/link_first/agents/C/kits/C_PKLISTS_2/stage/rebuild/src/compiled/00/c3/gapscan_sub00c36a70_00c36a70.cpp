// PKCTRKeyedList<CAmbientEmitter, CAmbientDef*, &CAmbientEmitter::GetDefinition>::IsKeyLess -- whether the key is below the ambient emitter's definition
// Leaf: ?IsKeyLess@?$PKCTRKeyedList@VCAmbientEmitter@@PAUCAmbientDef@@$1?GetDefinition@1@QBEABQAU2@XZ@@UBEHPBX0@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C36A70, 20 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Slot 3 of the tables 0x012B5180 (CAllocationRegistry) and 0x012B5138, the keyed list below it. Classes: libpk/CAmbientEmitterList.h, libpk/PKCTRKeyedList.h.
// Naming (kit C_PKLISTS_2, 2026-12-25): the self was ?PKCTRList_IsKeyLess_00c36a70@@YGHPAUA@@PAUB@@@Z.
#include "libpk/CAmbientEmitterList.h"

template <class T, class V, const V& (T::*Getter)() const>
int PKCTRKeyedList<T, V, Getter>::IsKeyLess(const void* key, const void* item) const
{
    return *static_cast<const V*>(key) < (static_cast<const T*>(item)->*Getter)();
}

template int PKCTRKeyedList<CAmbientEmitter, CAmbientDef*, &CAmbientEmitter::GetDefinition>::IsKeyLess(const void* key, const void* item) const;
