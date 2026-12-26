// PKCTRList<CSoundAtmos>::PKCTRList(PKCContainer_00c17b70* impl) -- the list front's constructor: the list's abstract vtable, then the
//   container implementation pointer (+4)
// Leaf: ??0?$PKCTRList@VCSoundAtmos@@@@QAE@PAVPKCContainer_00c17b70@@@Z
// Naming (kit C_EVENT_LISTS_1, 2026-12-26): the item class was CEventScript; the list holds the atmospheres of the system, objects of the table 0x012B46FC (libpk/CSoundAtmos.h).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C15290, 18 bytes, thiscall, `ret 4`: `mov eax,ecx ; mov ecx,[esp+4] ;
//   mov dword ptr [eax],12B2888h ; mov [eax+4],ecx`. Out of line in retail (the base CTypedListBase vtable store is dead).
// Identity (descriptive; libpk has no PDB or RTTI): the only code reference to 0x012B2888, PKCTRList<CSoundAtmos>'s abstract vtable
//   (slot 4 its deleting destructor 0x00C15380, slot 11 the landed GetFirst 0x00C15330); the libpk/PKCTRList.h explicit constructor, instantiated here for the CSoundAtmos instance.
//   The out-of-line destructor overlay (FABLE_RETAIL_PKCTRLIST_DTOR, as the deleting destructor row 0x00C15380) keeps the ??_G copy this
//   object emits with the vtable identical to that row's (it calls 0x00C15160).
#define FABLE_RETAIL_PKCTRLIST_DTOR
#include "libpk/PKCTRList.h"

class CSoundAtmos;              // the item type of this list instance (as the landed PKCTRList<CSoundAtmos>::GetFirst 0x00C15330)

template PKCTRList<CSoundAtmos>::PKCTRList(PKCContainer_00c17b70* impl);
