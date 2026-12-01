// CDefClassBase::GetPSubDefInfoMap() -- the base default: no sub-def map, returns null (CParentDefClassBase overrides it)
// Leaf: ?GetPSubDefInfoMap@CDefClassBase@@UAEPAV?$CVectorMap@KVCSubDefInfo@CDefClassBase@@V?$CKeyPairCompareLess@KVCSubDefInfo@CDefClassBase@@@@@@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0042DAA0, `xor eax,eax ; ret` (thiscall, no arguments).
// Identity: CDefClassBase vftable 0x01230BCC slot 24, ??_7CHitLocationsDef@@6B@ slot 24 (landed witness 0x0045264E); FableWin.pdb
//   ?GetPSubDefInfoMap@CDefClassBase@@UAEPAV?$CVectorMap@KVCSubDefInfo@CDefClassBase@@V?$CKeyPairCompareLess@KVCSubDefInfo@CDefClassBase@@@@@@XZ
//   (one PDB).
// Respell (wfn4 F-WN3A-3): was the free stand-in ?CDefClassBase_GetPSubDefInfoMap@@YIPAUCVectorMap_ulong_CSubDefInfo@@PAVCDefClassBase@@@Z
//   (__fastcall, a made-up map struct); now the member of engine/CDefClassBase.h (FABLE_RETAIL_DEF_CLASS_BASE), whose declaration
//   forward-declares the CVectorMap / CKeyPairCompareLess templates (a pointer return needs no definition).
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/CDefClassBase.h"
CVectorMap<unsigned long, CDefClassBase::CSubDefInfo, CKeyPairCompareLess<unsigned long, CDefClassBase::CSubDefInfo> >*
CDefClassBase::GetPSubDefInfoMap()
{
    return 0;
}
