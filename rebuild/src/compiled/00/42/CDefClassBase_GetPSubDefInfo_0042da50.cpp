// CDefClassBase::GetPSubDefInfo(const CCharString&) -- the base default (non-const overload): no sub-def info, returns null
// Leaf: ?GetPSubDefInfo@CDefClassBase@@UAEPAVCSubDefInfo@1@ABVCCharString@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0042DA50, `xor eax,eax ; ret 4` (thiscall, one stack argument).
// Identity: CDefClassBase vftable 0x01230BCC slot 15 (the non-const overload: VC7.1 lists the overloads in reverse declaration order,
//   engine/CDefClassBase.h; the CParentDefClassBase override 0x009AD510 of the same slot is bound UAE), ??_7CHitLocationsDef@@6B@
//   slot 15 (landed witness 0x0045264E); FableWin.pdb ?GetPSubDefInfo@CDefClassBase@@UAEPAVCSubDefInfo@1@ABVCCharString@@@Z (one PDB).
//   The body is identical to slot 14's const overload 0x0042DA60.
// Respell (wfn4 F-WN3A-3): was ?GetPSubDefInfo@T@@QAEPAXH@Z on a made-up struct T (shared with 0x0042DA60); now the member of
//   engine/CDefClassBase.h (FABLE_RETAIL_DEF_CLASS_BASE).
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/CDefClassBase.h"
CDefClassBase::CSubDefInfo* CDefClassBase::GetPSubDefInfo(const CCharString&)
{
    return 0;
}
