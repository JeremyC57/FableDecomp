// CPersistContext_TransferableVector<std::pair<long, COpinionDeed*> >::Size() -- the element count of the transferred vector
// Leaf: ?Size@?$CPersistContext_TransferableVector@U?$pair@JPAVCOpinionDeed@@@std@@@@EAEJXZ
// Header port (NF525, 2026-11-30; HP28 SLOT_PDB_CLASSES port_onto_header, R520-2): the private Size override of engine/
//   CPersistContext_TransferableVector.h (Ego_r / FableWin ?Size@?$CPersistContext_TransferableVector@<T>@@EAEJXZ, member TransVector +4),
//   in the landed 0x00615920 form (template member definition + explicit instantiation). Was the row-local struct's
//   ?vfunc_0@CPersistContext_TransferableVector@@QAEJXZ (8-byte element model).
#include "engine/CPersistContext_TransferableVector.h"
class COpinionDeed;
template <class T>
long CPersistContext_TransferableVector<T>::Size()
{
    return TransVector->size();
}
template long CPersistContext_TransferableVector<std::pair<long, COpinionDeed*> >::Size();
