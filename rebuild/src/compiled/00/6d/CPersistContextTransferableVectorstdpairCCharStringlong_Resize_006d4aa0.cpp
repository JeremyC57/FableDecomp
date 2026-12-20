// void CPersistContext_TransferableVector<std::pair<CCharString, long> >::Resize(long) -- resizes the transferred vector to `size`, new elements copied from the traits default (the pair ("", 0))
// Leaf: ?Resize@?$CPersistContext_TransferableVector@U?$pair@VCCharString@@J@std@@@@EAEXJ@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x006D4AA0, 143 bytes, slot 1 of the vftable of CPersistContext_TransferableVector<std::pair<CCharString, long> >.
// Name evidence: Ego_r.pdb 0x00709840 + FableWin.pdb 0x02490D50; retail symbol map P1 (vt,cdx). Was the shared stand-in ?Resize@CPersistContext_TransferableVector@@UAEXK@Z
//   (group-1 collision). Form: the private Resize override of engine/CPersistContext_TransferableVector.h, template member definition +
//   explicit instantiation. STLport resize(n, x) inline on the traits default: erase(first, last) 0x006D44F0 out of line
//   (FABLE_RETAIL_STLP_VECTOR_ERASE_RANGE_OUTOFLINE), _M_fill_insert 0x006D4850 declaration only; the traits are the header opt-in
//   FABLE_RETAIL_CPERSISTTRAITS_PAIR_CCHARSTRING_LONG.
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
#define FABLE_RETAIL_CPERSISTTRAITS_PAIR_CCHARSTRING_LONG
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
template void CPersistContext_TransferableVector<std::pair<CCharString, long> >::Resize(long);
