// PKCTRMultiKeyedList<CSoundEvent, CSoundSample*, &CSoundEvent::GetSample>::IsLess -- the order of two of the sound events: by sample, then by their own addresses
// Leaf: ?IsLess@?$PKCTRMultiKeyedList@UCSoundEvent@@PAVCSoundSample@@$1?GetSample@1@QBEABQAV2@XZ@@UBEHPBX0@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C24FF0, 29 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Slot 1 of the tables 0x012B3F58 (CEventSampleList) and 0x012B3C88, the keyed list below it. Classes: libpk/CSoundEventLists.h, libpk/PKCTRKeyedList.h.
// Naming (kit C_PKLISTS_1, 2026-12-25): the self was ?LessBySampleThenAddress@CEventSampleList@@SG_NPBUSKeyed@@0@Z.
#include "libpk/CSoundEventLists.h"

template <class T, class V, const V& (T::*Getter)() const>
int PKCTRMultiKeyedList<T, V, Getter>::IsLess(const void* a, const void* b) const
{
    const T* x = static_cast<const T*>(a);
    const T* y = static_cast<const T*>(b);
    if ((x->*Getter)() == (y->*Getter)())
        return x < y;
    return (x->*Getter)() < (y->*Getter)();
}

template int PKCTRMultiKeyedList<CSoundEvent, CSoundSample*, &CSoundEvent::GetSample>::IsLess(const void* a, const void* b) const;
