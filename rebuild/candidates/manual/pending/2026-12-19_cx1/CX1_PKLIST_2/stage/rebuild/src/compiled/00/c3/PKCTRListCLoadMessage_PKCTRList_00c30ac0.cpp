// PKCTRList<CLoadMessage>::PKCTRList(PKCContainer_00c17b70* impl) -- the list front's constructor: the list's abstract vtable, then the
//   container implementation pointer (+4)
// Leaf: ??0?$PKCTRList@UCLoadMessage@@@@QAE@PAVPKCContainer_00c17b70@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C30AC0, 18 bytes, thiscall, `ret 4`: `mov eax,ecx ; mov ecx,[esp+4] ;
//   mov dword ptr [eax],12B4C30h ; mov [eax+4],ecx`. Out of line in retail (the base CTypedListBase vtable store is dead).
// Identity (descriptive; libpk has no PDB or RTTI): the only code reference to 0x012B4C30, PKCTRList<CLoadMessage>'s abstract vtable
//   (slot 4 its deleting destructor 0x00C30BB0, slot 11 the landed GetFirst 0x00C30B60); the libpk/PKCTRList.h explicit constructor, instantiated here for the CLoadMessage instance.
//   The out-of-line destructor overlay (FABLE_RETAIL_PKCTRLIST_DTOR, as the deleting destructor row 0x00C30BB0) keeps the ??_G copy this
//   object emits with the vtable identical to that row's (it calls 0x00C30AB0).
#define FABLE_RETAIL_PKCTRLIST_DTOR
#include "libpk/PKCTRList.h"

struct CLoadMessage;             // the item type of this list instance (as the landed PKCTRList<CLoadMessage>::GetFirst 0x00C30B60)

template PKCTRList<CLoadMessage>::PKCTRList(PKCContainer_00c17b70* impl);
