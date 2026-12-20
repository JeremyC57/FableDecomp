// PKCTRList<SSampleIndexNode>::PKCTRList(PKCContainer_00c17b70* impl) -- the list front's constructor: the list's abstract vtable, then the
//   container implementation pointer (+4)
// Leaf: ??0?$PKCTRList@USSampleIndexNode@@@@QAE@PAVPKCContainer_00c17b70@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C3B260, 18 bytes, thiscall, `ret 4`: `mov eax,ecx ; mov ecx,[esp+4] ;
//   mov dword ptr [eax],12B55C0h ; mov [eax+4],ecx`. Out of line in retail (the base CTypedListBase vtable store is dead).
// Identity (descriptive; libpk has no PDB or RTTI): the only code reference to 0x012B55C0, PKCTRList<SSampleIndexNode>'s abstract vtable
//   (slot 4 its deleting destructor 0x00C3B350, slot 11 the landed GetFirst 0x00C3B300); the libpk/PKCTRList.h explicit constructor, instantiated here for the SSampleIndexNode instance.
//   The out-of-line destructor overlay (FABLE_RETAIL_PKCTRLIST_DTOR, as the deleting destructor row 0x00C3B350) keeps the ??_G copy this
//   object emits with the vtable identical to that row's (it calls 0x00C3B250).
#define FABLE_RETAIL_PKCTRLIST_DTOR
#include "libpk/PKCTRList.h"

struct SSampleIndexNode;         // the item type of this list instance (as the landed PKCTRList<SSampleIndexNode>::GetFirst 0x00C3B300)

template PKCTRList<SSampleIndexNode>::PKCTRList(PKCContainer_00c17b70* impl);
