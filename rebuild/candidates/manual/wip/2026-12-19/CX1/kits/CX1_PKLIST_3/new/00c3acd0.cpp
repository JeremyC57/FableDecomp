// PKCTRList<SDriverIndexNode>::PKCTRList(PKCContainer_00c17b70* impl) -- the list front's constructor: the list's abstract vtable, then the
//   container implementation pointer (+4)
// Leaf: ??0?$PKCTRList@USDriverIndexNode@@@@QAE@PAVPKCContainer_00c17b70@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C3ACD0, 18 bytes, thiscall, `ret 4`: `mov eax,ecx ; mov ecx,[esp+4] ;
//   mov dword ptr [eax],12B54E8h ; mov [eax+4],ecx`. Out of line in retail (the base CTypedListBase vtable store is dead).
// Identity (descriptive; libpk has no PDB or RTTI): the only code reference to 0x012B54E8, PKCTRList<SDriverIndexNode>'s abstract vtable
//   (slot 4 its deleting destructor 0x00C3ADC0, slot 11 the landed GetFirst 0x00C3AD70); the libpk/PKCTRList.h explicit constructor, instantiated here for the SDriverIndexNode instance.
//   The out-of-line destructor overlay (FABLE_RETAIL_PKCTRLIST_DTOR, as the deleting destructor row 0x00C3ADC0) keeps the ??_G copy this
//   object emits with the vtable identical to that row's (it calls 0x00C3ACC0).
#define FABLE_RETAIL_PKCTRLIST_DTOR
#include "libpk/PKCTRList.h"

struct SDriverIndexNode;         // the item type of this list instance (as the landed PKCTRList<SDriverIndexNode>::GetFirst 0x00C3AD70)

template PKCTRList<SDriverIndexNode>::PKCTRList(PKCContainer_00c17b70* impl);
