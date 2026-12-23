// PKCTRList<CItem>::PKCTRList(PKCContainer_00c17b70* impl) -- the list front's constructor: the list's abstract vtable, then the
//   container implementation pointer (+4)
// Leaf: ??0?$PKCTRList@UCItem@@@@QAE@PAVPKCContainer_00c17b70@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C09DE0, 18 bytes, thiscall, `ret 4`: `mov eax,ecx ; mov ecx,[esp+4] ;
//   mov dword ptr [eax],12B1BC0h ; mov [eax+4],ecx`. Out of line in retail (the base CTypedListBase vtable store is dead).
// Identity (descriptive; libpk has no PDB or RTTI): the only code reference to 0x012B1BC0, PKCTRList<CItem>'s abstract vtable
//   (slot 4 its deleting destructor 0x00C09E00, slot 11 the landed GetFirst 0x00C09C40); the libpk/PKCTRList.h explicit constructor,
//   instantiated here for the CItem instance. The out-of-line destructor overlay (FABLE_RETAIL_PKCTRLIST_DTOR, as the deleting
//   destructor row 0x00C09E00) keeps the ??_G copy this object emits with the vtable identical to that row's (it calls 0x00C098B0).
// Naming (kit NE3_ITEM_LISTS_1, 2026-12-23): the item type was CListItem, a second model of CItem (libpk/CItem.h).
#define FABLE_RETAIL_PKCTRLIST_DTOR
#include "libpk/PKCTRList.h"

struct CItem;                              // the item type of this list instance (as the landed forwarders 0x00C09C40 .. 0x00C09C80)

template PKCTRList<CItem>::PKCTRList(PKCContainer_00c17b70* impl);
