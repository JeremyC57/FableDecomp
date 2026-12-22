// CPersistContext_TransferableVector<CCrimeWaitingForBribe >::Resize(long size) -- resize the wrapped vector
// Leaf: ?Resize@?$CPersistContext_TransferableVector@VCCrimeWaitingForBribe@@@@EAEXJ@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x007B5310.
// Identity: slot 1 of retail vftable 0x0126D7F8 (RTTI class table of this instance); Ego_r.pdb and FableWin.pdb list the member.
// Callees: vector<CCrimeWaitingForBribe>::erase 0x007B48E0 and _M_fill_insert 0x007B4E00.
// Shape: STLport's one-argument resize(n), expanded.
#define FABLE_RETAIL_PALETTE_BUILD_PASS30
#define FABLE_RETAIL_STLP_VECTOR_ERASE_RANGE_OUTOFLINE
#define FABLE_RETAIL_CPARSEDITEM
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CSTRINGPARSER
#define FABLE_RETAIL_CPERSISTCONTEXT
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/CStringParser.h"
#include "engine/CPersistContext.h"
#define FABLE_RETAIL_CCRIMEWAITINGFORBRIBE_DEFAULT_CTOR
#include "engine/CCrimeWaitingForBribe.h"
#include "engine/CPersistContext_TransferableVector.h"

template <class T>
void CPersistContext_TransferableVector<T>::Resize(long size)
{
    TransVector->resize(size);
}
template void CPersistContext_TransferableVector<CCrimeWaitingForBribe >::Resize(long);
