// PKCTRKeyedList<CAmbientEmitter, CAmbientDef*, &CAmbientEmitter::GetDefinition>::FindByKey -- asks the container (+4, its slot 8) for the first ambient emitter with this definition
// Leaf: ?FindByKey@?$PKCTRKeyedList@VCAmbientEmitter@@PAUCAmbientDef@@$1?GetDefinition@1@QBEABQAU2@XZ@@UAEPAVCAmbientEmitter@@ABQAUCAmbientDef@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C369F0, 21 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Slot 17 of the tables 0x012B5180 (CAllocationRegistry) and 0x012B5138, the keyed list below it. Classes: libpk/CAmbientEmitterList.h, libpk/PKCTRKeyedList.h.
// Naming (kit C_PKLISTS_2, 2026-12-25): the self was ?ForwardToMemberVirtual_00c369f0@T@@QAEXH@Z.
#include "libpk/CAmbientEmitterList.h"

template <class T, class V, const V& (T::*Getter)() const>
T* PKCTRKeyedList<T, V, Getter>::FindByKey(const V& key)
{
    return static_cast<T*>(m_pImpl->FindByKey(this, &key));
}

template CAmbientEmitter* PKCTRKeyedList<CAmbientEmitter, CAmbientDef*, &CAmbientEmitter::GetDefinition>::FindByKey(CAmbientDef* const& key);
