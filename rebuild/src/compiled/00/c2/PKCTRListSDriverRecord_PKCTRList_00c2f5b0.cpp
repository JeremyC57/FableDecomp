// PKCTRList<SDriverRecord>::PKCTRList(PKCContainer_00c17b70* impl) -- the list front's constructor: the list's abstract vtable, then the
//   container implementation pointer (+4)
// Leaf: ??0?$PKCTRList@USDriverRecord@@@@QAE@PAVPKCContainer_00c17b70@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C2F5B0, 18 bytes, thiscall, `ret 4`: `mov eax,ecx ; mov ecx,[esp+4] ;
//   mov dword ptr [eax],12B49D8h ; mov [eax+4],ecx`. Out of line in retail (the base CTypedListBase vtable store is dead).
// Identity (descriptive; libpk has no PDB or RTTI): the only code reference to 0x012B49D8, PKCTRList<SDriverRecord>'s abstract vtable
//   (slot 4 its deleting destructor 0x00C2F6A0, slot 11 the landed GetFirst 0x00C2F650); the libpk/PKCTRList.h explicit constructor, instantiated here for the SDriverRecord instance.
//   The out-of-line destructor overlay (FABLE_RETAIL_PKCTRLIST_DTOR, as the deleting destructor row 0x00C2F6A0) keeps the ??_G copy this
//   object emits with the vtable identical to that row's (it calls 0x00C2F390).
#define FABLE_RETAIL_PKCTRLIST_DTOR
#include "libpk/PKCTRList.h"

struct SDriverRecord;            // the item type of this list instance (as the landed PKCTRList<SDriverRecord>::GetFirst 0x00C2F650)

template PKCTRList<SDriverRecord>::PKCTRList(PKCContainer_00c17b70* impl);
