// CParentDefClassBase::GetPSubDefInfoMap() -- the address of the sub-def info map (`lea eax,[ecx+0x29] ; ret`)
// Leaf: ?GetPSubDefInfoMap@CParentDefClassBase@@UAEPAV?$CVectorMap@KVCSubDefInfo@CDefClassBase@@V?$CKeyPairCompareLess@KVCSubDefInfo@CDefClassBase@@@@@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004303E0, virtual thiscall. Identity: vtable 0x01230CBC slot 24 (RTTI .?AVCParentDefClassBase@@;
//   engine/CParentDefClassBase.h); Ego_r.pdb + FableWin.pdb ?GetPSubDefInfoMap@CParentDefClassBase@@UAEPAV?$CVectorMap@...@@XZ. The landed
//   vftable emitters (e.g. 0x00456851's ??_7CCameraManagerSetDef) bind this spelling at slot 24 to 0x004303E0.
// Layout: engine/CParentDefClassBase.h (retail 0x39 bytes, packed): SubDefInfoMap at +0x29.
// Port (NF530, 2026-11-30): was the shared address-of stand-in ?GetAddr@T@@QAEPAUSub@@XZ on a row-local packed model.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_PDCB_TYPED_MEMBERS
#include "engine/CDefString.h"
#include "engine/CVectorMap.h"
#include "engine/CParentDefClassBase.h"

CVectorMap<unsigned long, CDefClassBase::CSubDefInfo, CKeyPairCompareLess<unsigned long, CDefClassBase::CSubDefInfo> >*
CParentDefClassBase::GetPSubDefInfoMap()
{
    return &SubDefInfoMap;
}
