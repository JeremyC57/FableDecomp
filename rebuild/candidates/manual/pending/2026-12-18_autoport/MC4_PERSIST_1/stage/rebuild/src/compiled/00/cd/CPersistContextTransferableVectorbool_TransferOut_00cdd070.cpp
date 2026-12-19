// CPersistContext_TransferableVector<bool>::TransferOut(CPersistContext&, CCharString& out, long index) -- append "TRUE" or "FALSE" for element index
// Leaf: ?TransferOut@?$CPersistContext_TransferableVector@_N@@EAEXAAVCPersistContext@@AAVCCharString@@J@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00CDD070, 45 bytes, thiscall; slot 2 of the vtable at 0x012C2EDC; the inline CPersistTraits<bool>::TransferOut (CCharString::operator+=(const char*) 0x0099F100 with the literals 0x0122D6D4 / 0x0122D6CC) is written out here.
// Identity: Ego_r.pdb + FableWin.pdb (the leaf spelling); the shared header engine/CPersistContext_TransferableVector.h declares the member.
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#include "engine/CPersistContext_TransferableVector.h"
template <class T>
void CPersistContext_TransferableVector<T>::TransferOut(CPersistContext& context, CCharString& out, long index)
{
    if ((*TransVector)[index])
        out += "TRUE";
    else
        out += "FALSE";
}
template void CPersistContext_TransferableVector<bool>::TransferOut(CPersistContext&, CCharString&, long);
