// void CPersistContext_TransferableVector<class CCharString>::Resize(long) -- resizes the transferred vector to `size`, new elements copied from the traits default (an empty CCharString)
// Leaf: ?Resize@?$CPersistContext_TransferableVector@VCCharString@@@@EAEXJ@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0049B860, 99 bytes, slot 1 of the vftable of CPersistContext_TransferableVector<CCharString>.
// Name evidence: Ego_r.pdb 0x0043D824 + FableWin.pdb 0x018B9150; retail symbol map P1 (vt,cdx). Was the shared stand-in ?Resize@CPersistContext_TransferableVector@@UAEXK@Z
//   (group-1 collision). Form: the private Resize override of engine/CPersistContext_TransferableVector.h, template member definition +
//   explicit instantiation. STLport resize(n, x) inline on the traits default: erase(first, last) 0x0043336A out of line
//   (FABLE_RETAIL_STLP_VECTOR_ERASE_RANGE_OUTOFLINE), _M_fill_insert 0x004333B3 declaration only.
#define FABLE_RETAIL_STLP_VECTOR_ERASE_RANGE_OUTOFLINE
#define FABLE_RETAIL_CPARSEDITEM
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CSTRINGPARSER
#define FABLE_RETAIL_CPERSISTCONTEXT
#define FABLE_RETAIL_CPERSISTTRAITS
#define FABLE_RETAIL_CDATAOUTPUTSTREAM
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#include "engine/CStringParser.h"
#include "engine/CPersistContext.h"
#include "engine/CDataOutputStream.h"
#include "engine/CPersistTraits.h"
#include "engine/CPersistContext_TransferableVector.h"
template <class T>
void CPersistContext_TransferableVector<T>::Resize(long size)
{
    CPersistTraits<T> traits;
    TransVector->resize(size, traits.DefaultVal);
}
template void CPersistContext_TransferableVector<CCharString>::Resize(long);
