// void CPersistContext_TransferableVector<unsigned __int64>::TransferOut(CPersistContext&, CCharString&, long) -- appends element `index` as decimal text (GFUHUGEToCharString 0x0099F930)
// Leaf: ?TransferOut@?$CPersistContext_TransferableVector@_K@@EAEXAAVCPersistContext@@AAVCCharString@@J@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00614450, slot 2 of the vftable of CPersistContext_TransferableVector<unsigned __int64>.
// Name evidence: Ego_r.pdb 0x00665660 + FableWin.pdb 0x020C8BE0 ?TransferOut@?$CPersistContext_TransferableVector@_K@@EAEXAAVCPersistContext@@AAVCCharString@@J@Z; retail symbol map tier P1 (vt,cdx: the retail vftable slot = the donor vftable slot).
//   Was a shared stand-in spelling (group-1 collision). Form: the private TransferOut override of engine/CPersistContext_TransferableVector.h,
//   explicit specialization for unsigned __int64 (the CPersistTraits<unsigned __int64> writer inline, as the landed component writer 0x0044B800).
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#include "engine/CPersistContext_TransferableVector.h"
CCharString __fastcall GFUHUGEToCharString(unsigned __int64 value);   // 0x0099F930 ?GFUHUGEToCharString@@YI?AVCCharString@@_K@Z (no shared header declares it)
template <> void CPersistContext_TransferableVector<unsigned __int64>::TransferOut(CPersistContext& context, CCharString& out, long index)
{
    out += GFUHUGEToCharString((*TransVector)[index]);
}
