// PKCTRList<SRegionNode>::PKCTRList(PKCContainer_00c17b70* impl) -- the list front's constructor: the list's abstract vtable, then the
//   container implementation pointer (+4)
// Leaf: ??0?$PKCTRList@USRegionNode@@@@QAE@PAVPKCContainer_00c17b70@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C469D0, 18 bytes, thiscall, `ret 4`: `mov eax,ecx ; mov ecx,[esp+4] ;
//   mov dword ptr [eax],12B7D68h ; mov [eax+4],ecx`. Out of line in retail (the base CTypedListBase vtable store is dead).
// Identity (descriptive; libpk has no PDB or RTTI): the only code reference to 0x012B7D68, PKCTRList<SRegionNode>'s abstract vtable
//   (slot 4 its deleting destructor 0x00C46AC0, slot 11 the landed GetFirst 0x00C46A70); the libpk/PKCTRList.h explicit constructor, instantiated here for the SRegionNode instance.
//   The out-of-line destructor overlay (FABLE_RETAIL_PKCTRLIST_DTOR, as the deleting destructor row 0x00C46AC0) keeps the ??_G copy this
//   object emits with the vtable identical to that row's (it calls 0x00C469C0).
#define FABLE_RETAIL_PKCTRLIST_DTOR
#include "libpk/PKCTRList.h"

struct SRegionNode;              // the item type of this list instance (as the landed PKCTRList<SRegionNode>::GetFirst 0x00C46A70)

template PKCTRList<SRegionNode>::PKCTRList(PKCContainer_00c17b70* impl);
