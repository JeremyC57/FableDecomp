// CPersistContext_TransferableVector<ETutorialCategory>::Size() -- the element count of the transferred vector
// Leaf: ?Size@?$CPersistContext_TransferableVector@W4ETutorialCategory@@@@EAEJXZ
// Header port (NF527, 2026-11-30; HP28 SLOT_PDB_CLASSES port_onto_header, R520-2): the private Size override (slot 0) of engine/
//   CPersistContext_TransferableVector.h (Ego_r / FableWin ?Size@?$CPersistContext_TransferableVector@<T>@@EAEJXZ, member TransVector +4),
//   in the landed 0x00615920 / 0x006C5080 form (template member definition + explicit instantiation). Was the row-local model's
//   ?Size@T@@QAEHXZ.
//   Retail: Fable.exe (TLC, VC7.1) function @ 0x0040FB60, slot 0 of the vftable (??_7?$CPersistContext_TransferableVector@W4ETutorialCategory@@@@6B@#0).
#define FABLE_RETAIL_TUTORIAL_CATEGORIES_PASS26
#include "engine/ETutorialCategory.h"
#include "engine/CPersistContext_TransferableVector.h"
template <class T>
long CPersistContext_TransferableVector<T>::Size()
{
    return TransVector->size();
}
template long CPersistContext_TransferableVector<ETutorialCategory >::Size();
