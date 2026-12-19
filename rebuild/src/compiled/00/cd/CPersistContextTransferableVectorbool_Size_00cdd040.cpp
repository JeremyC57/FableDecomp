// CPersistContext_TransferableVector<bool>::Size() -- the vector's element count (bytes: end - begin)
// Leaf: ?Size@?$CPersistContext_TransferableVector@_N@@EAEJXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00CDD040, 9 bytes, thiscall; slot 0 of the vtable at 0x012C2EDC (cells: Size 0x00CDD040, Resize 0x00CDD0A0 landed, TransferOut 0x00CDD070, TransferIn 0x00CDD050, deleting dtor 0x00CDD250).
// Identity: Ego_r.pdb + FableWin.pdb (the leaf spelling); the shared header engine/CPersistContext_TransferableVector.h declares the member.
#include "engine/CPersistContext_TransferableVector.h"
template <class T>
long CPersistContext_TransferableVector<T>::Size()
{
    return TransVector->size();
}
template long CPersistContext_TransferableVector<bool>::Size();
