// long CPersistContext_TransferableVector<class CDefString>::Size(void) -- the element count of the transferred vector
// Leaf: ?Size@?$CPersistContext_TransferableVector@VCDefString@@@@EAEJXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00F33470, 12 bytes, slot 0 of the class table 0x01301C1C of CPersistContext_TransferableVector<CDefString>,
//   which TransferVector<CDefString> 0x00F333B0 stores for its text arms (0x009BB110, 0x009BAC80). Name: Ego_r.pdb and FableWin.pdb.
// Form: the private Size override of engine/CPersistContext_TransferableVector.h, template member definition + explicit instantiation (as the landed 0x0049B060).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#include "fable_string.h"
#include "engine/CDefString.h"
#include "engine/CPersistContext_TransferableVector.h"
template <class T>
long CPersistContext_TransferableVector<T>::Size()
{
    return TransVector->size();
}
template long CPersistContext_TransferableVector<CDefString>::Size();
