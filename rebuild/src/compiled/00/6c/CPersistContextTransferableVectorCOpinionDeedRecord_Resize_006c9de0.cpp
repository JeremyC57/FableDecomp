// CPersistContext_TransferableVector<std::pair<long, COpinionDeed*> >::Resize(long size) -- resize the wrapped vector
// Leaf: ?Resize@?$CPersistContext_TransferableVector@U?$pair@JPAVCOpinionDeed@@@std@@@@EAEXJ@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x006C9DE0.
// Identity: slot 1 of retail vftable 0x0125E9DC (RTTI class table of this instance); Ego_r.pdb and FableWin.pdb list the member.
// Callees: vector<pair<long, COpinionDeed*> >::erase 0x006C7FE0 and _M_fill_insert 0x006C8610.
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
#include "stlport/fable_containers.h"
class COpinionDeed;
#include "engine/CPersistContext_TransferableVector.h"

template <class T>
void CPersistContext_TransferableVector<T>::Resize(long size)
{
    TransVector->resize(size);
}
template void CPersistContext_TransferableVector<std::pair<long, COpinionDeed*> >::Resize(long);
