// CPersistContext_TransferableVector<int>::TransferIn(CPersistContext& context, CStringParser& parser, long index) -- parse element `index` of the vector through the long reader
// Leaf: ?TransferIn@?$CPersistContext_TransferableVector@H@@EAEXAAVCPersistContext@@AAVCStringParser@@J@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00566330, 39 bytes, thiscall, `ret 0Ch`.
// Identity (proven): slot 3 of the vtable 0x0124C5CC, whose RTTI name in Fable.exe is .?AV?$CPersistContext_TransferableVector@H@@ (slot 0 Size 0x00566320, slot 1 Resize
//   0x00569AF0, slot 2 TransferOut 0x00566360); Ego_r.pdb and FableWin.pdb name the instance. The row had the element CTCHeroOnlineScoreboard::EOnlineScoreboardActivity.
// Callee: CPersistTraitsSLONG::TransferIn(CPersistContext&, CStringParser&, long&) 0x009E2590 (static, __fastcall).
// Shape (as row 0x0057F6E9): the vector's start is read before the call (esi), the parsed value lies in the dead parser slot.
// Form: the private override of engine/CPersistContext_TransferableVector.h, template member definition + explicit instantiation.
#include "engine/CPersistContext.h"
#include "engine/CDataOutputStream.h"
#include "engine/CPersistTraits.h"
#include "engine/CPersistContext_TransferableVector.h"
template <class T>
void CPersistContext_TransferableVector<T>::TransferIn(CPersistContext& context, CStringParser& parser, long index)
{
    T* first = TransVector->begin();
    long value;
    CPersistTraitsSLONG::TransferIn(context, parser, value);
    first[index] = (T)value;
}
template void CPersistContext_TransferableVector<int>::TransferIn(CPersistContext&, CStringParser&, long);
