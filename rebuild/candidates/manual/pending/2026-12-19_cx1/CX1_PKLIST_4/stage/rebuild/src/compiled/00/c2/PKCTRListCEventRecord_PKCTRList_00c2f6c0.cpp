// PKCTRList<CEventRecord>::PKCTRList(PKCContainer_00c17b70* impl) -- the list front's constructor: the list's abstract vtable, then the
//   container implementation pointer (+4)
// Leaf: ??0?$PKCTRList@UCEventRecord@@@@QAE@PAVPKCContainer_00c17b70@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C2F6C0, 18 bytes, thiscall, `ret 4`: `mov eax,ecx ; mov ecx,[esp+4] ;
//   mov dword ptr [eax],12B4A18h ; mov [eax+4],ecx`. Out of line in retail (the base CTypedListBase vtable store is dead).
// Identity (descriptive; libpk has no PDB or RTTI): the only code reference to 0x012B4A18, PKCTRList<CEventRecord>'s abstract vtable
//   (slot 4 its deleting destructor 0x00C2F7B0, slot 11 the landed GetFirst 0x00C2F760); the libpk/PKCTRList.h explicit constructor, instantiated here for the CEventRecord instance.
//   The out-of-line destructor overlay (FABLE_RETAIL_PKCTRLIST_DTOR, as the deleting destructor row 0x00C2F7B0) keeps the ??_G copy this
//   object emits with the vtable identical to that row's (it calls 0x00C2F3A0).
#define FABLE_RETAIL_PKCTRLIST_DTOR
#include "libpk/PKCTRList.h"

struct CEventRecord;             // the item type of this list instance (as the landed PKCTRList<CEventRecord>::GetFirst 0x00C2F760)

template PKCTRList<CEventRecord>::PKCTRList(PKCContainer_00c17b70* impl);
