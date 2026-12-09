// CSoundEventManager::`scalar deleting destructor'(unsigned int flags) -- run the destructor 0x00C13470, free the object when bit 0 of the flags is set, return it
// Leaf: ??_GCSoundEventManager@@QAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C09810, 30 bytes: `push esi ; mov esi,ecx ; call 0x00C13470 ; test byte [esp+8],1 ;
//   je ; push esi ; call operator delete 0x00BFE9BC ; add esp,4 ; mov eax,esi ; pop esi ; ret 4` (no xrefs of its own).
// Identity (R-NFB17-1, run sndsys 2026-12-09; was the __fastcall stand-in
//   ?CSoundEventManager_scalar_deleting_destructor@@YIPAXPAUCSoundEventManager@@HI@Z): the destructor 0x00C13470 is not virtual (vtable
//   0x012B2748 has no deleting-destructor slot), so this is the pick-any ??_G that VC7.1 emits for a `delete` through a non-virtual
//   destructor; it lies in the CSoundSystem compiland, after ~CSoundSystem 0x00C09380 (whose `delete m_pEventManager` emits the same copy)
//   and its unwind 0x00C09770. Probe: runs/sndsys/evidence/vc71_nonvirtual_delete_probe.*.
#define FABLE_RETAIL_CSOUNDEVENTMANAGER_DTOR
#include "libpk/CSoundEventManager.h"

void Kill_00c09810(CSoundEventManager* manager)   // forces the scalar deleting destructor into the object; not part of the retail body
{
    delete manager;
}
