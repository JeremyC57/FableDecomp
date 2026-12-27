// void CPersistContext_TransferableVector<class CDefString>::Resize(long) -- resizes the transferred vector to `size`, new elements copied from the traits default (an empty CDefString, -1)
// Leaf: ?Resize@?$CPersistContext_TransferableVector@VCDefString@@@@EAEXJ@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00F334C0, 30 bytes, slot 1 of the class table 0x01301C1C of CPersistContext_TransferableVector<CDefString>.
//   Name: Ego_r.pdb and FableWin.pdb. It was landed as _Umove_EWeaponClass, a propagated label.
// Callee: vector<CDefString>::resize(n, x) 0x004658DF, out of line (FABLE_RETAIL_STLP_VECTOR_RESIZE_VALUE_DECL_ONLY).
// Form: as the landed 0x0049B860 (CCharString).
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_VALUE_DECL_ONLY
#define FABLE_RETAIL_CPARSEDITEM
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CSTRINGPARSER
#define FABLE_RETAIL_CPERSISTCONTEXT
#define FABLE_RETAIL_CPERSISTTRAITS
#define FABLE_RETAIL_CDATAOUTPUTSTREAM
#define FABLE_RETAIL_CDEFSTRINGTABLE
#include "fable_string.h"
#include "engine/CStringParser.h"
#include "engine/CPersistContext.h"
#include "engine/CDataOutputStream.h"
#include "engine/CDefString.h"
#include "engine/CPersistTraits.h"
#include "engine/CPersistContext_TransferableVector.h"
template <class T>
void CPersistContext_TransferableVector<T>::Resize(long size)
{
    CPersistTraits<T> traits;
    TransVector->resize(size, traits.DefaultVal);
}
template void CPersistContext_TransferableVector<CDefString>::Resize(long);
