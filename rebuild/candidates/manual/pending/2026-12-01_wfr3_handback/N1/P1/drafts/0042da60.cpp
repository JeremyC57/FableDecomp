// CDefClassBase::GetPSubDefInfo(const CCharString&) const -- the base default (const overload): no sub-def info, returns null
// Leaf: ?GetPSubDefInfo@CDefClassBase@@UBEPBVCSubDefInfo@1@ABVCCharString@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0042DA60, `xor eax,eax ; ret 4` (thiscall, one stack argument).
// Identity: CDefClassBase vftable 0x01230BCC slot 14 (the const overload: the landed const GetSubDef<T> rows, e.g. 0x008C79B0, call
//   [vptr+0x38] from a const member; the CParentDefClassBase override 0x009AD4A0 of the same slot is bound UBE), ??_7CHitLocationsDef@@6B@
//   slot 14 (landed witness 0x0045264E); FableWin.pdb ?GetPSubDefInfo@CDefClassBase@@UBEPBVCSubDefInfo@1@ABVCCharString@@@Z (one PDB).
// Respell (wfn4 F-WN3A-3): was ?GetPSubDefInfo@T@@QAEPAXH@Z on a made-up struct T (shared with 0x0042DA50); now the member of
//   engine/CDefClassBase.h (FABLE_RETAIL_DEF_CLASS_BASE).
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/CDefClassBase.h"
const CDefClassBase::CSubDefInfo* CDefClassBase::GetPSubDefInfo(const CCharString&) const
{
    return 0;
}
