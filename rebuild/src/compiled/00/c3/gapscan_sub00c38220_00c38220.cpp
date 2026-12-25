// PKCTRKeyedList<CAmbientSource, void*, &CAmbientSource::GetDefinition>::IsKeyLess -- whether the key is below the ambient source's definition
// Leaf: ?IsKeyLess@?$PKCTRKeyedList@VCAmbientSource@@PAX$1?GetDefinition@1@QBEABQAXXZ@@UBEHPBX0@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C38220, 20 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Slot 3 of the tables 0x012B5328 (CAmbientSourceList) and 0x012B52E0, the keyed list below it. Classes: libpk/CAmbientSourceList.h, libpk/PKCTRKeyedList.h.
// Naming (kit C_PKLISTS_2, 2026-12-25): the self was ?PKCTRList_IsKeyLess_00c38220@@YGHPAUA@@PAUB@@@Z.
#include "libpk/CAmbientSourceList.h"

template <class T, class V, const V& (T::*Getter)() const>
int PKCTRKeyedList<T, V, Getter>::IsKeyLess(const void* key, const void* item) const
{
    return *static_cast<const V*>(key) < (static_cast<const T*>(item)->*Getter)();
}

template int PKCTRKeyedList<CAmbientSource, void*, &CAmbientSource::GetDefinition>::IsKeyLess(const void* key, const void* item) const;
