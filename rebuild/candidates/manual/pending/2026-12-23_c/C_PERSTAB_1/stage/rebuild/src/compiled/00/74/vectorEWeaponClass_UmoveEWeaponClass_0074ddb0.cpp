// CPersistContext_TransferableVector<CDefIndex>::Resize(long size) -- resizes the vector behind TransVector; new elements are CDefIndex(0)
// Leaf: ?Resize@?$CPersistContext_TransferableVector@VCDefIndex@@@@EAEXJ@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0074DDB0, thiscall, `ret 4`.
// Identity: slot 1 of the class table that the landed CPersistContext::TransferVector<CDefIndex> 0x0074DE50 stores; the RTTI of the table names the class. Name: Ego_r.pdb 0x004FECBC and FableWin.pdb. The row had an invented class and element type before.
// Callee: std::vector<CDefIndex>::resize(unsigned int, const CDefIndex&) 0x004E8A87 (landed).
#include "rebuild_abi.h"
#define FABLE_RETAIL_CDEFINDEX_INLINE_DEFAULT_CTOR
#include "engine/CDefIndex.h"
#include "engine/CPersistContext_TransferableVector.h"

template <> void std::vector<CDefIndex, std::allocator<CDefIndex> >::resize(unsigned int size, const CDefIndex& value);   // 0x004E8A87, out of line

template <class T>
void CPersistContext_TransferableVector<T>::Resize(long size)
{
    TransVector->resize(size, T());
}

template void CPersistContext_TransferableVector<CDefIndex>::Resize(long size);
