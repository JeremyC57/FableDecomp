// CPanelFailedAllocationHandler::CPanelFailedAllocationHandler(CSoundEventManager* manager, long key) -- base subobject, own vftable, then the two arguments at +4 and +8
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C22060, length 25 bytes.
// Leaf: ??0CPanelFailedAllocationHandler@@QAE@PAUCSoundEventManager@@J@Z
// Retail bytes: mov edx,[esp+8] ; mov eax,ecx ; mov ecx,[esp+4] ; mov dword ptr [eax],offset vftable(0x012B3850) ; mov [eax+4],ecx ; mov [eax+8],edx ; ret 8
// Name: descriptive (libpk has no PDB or RTTI). The class is the one of the landed 0x00C22080, slot 1 of vftable 0x012B3850; the parameter types are those
//   the only caller, CSoundEventSet::AllocateHandle 0x00C22100, passes. The base's own vftable store (0x012B37FC) is dropped by the compiler as dead.
// Unit: the constructor makes VC7.1 emit the vftable, the deleting destructor 0x00C22E30 and the destructor 0x00C22790 here; those two rows include this file (Option S).
// Flags: /O2 /Oy /W3 /EHsc
//   With exception handling on, as its caller's unit is built, the deleting destructor calls the destructor as retail does; without it VC7.1 expands it inline (31 bytes, not 30).
#define FABLE_RETAIL_HANDLE_POOL_LIFETIME_PASS33
#define FABLE_RETAIL_LIBPK_PANEL_FAILURE_HANDLER
#include "libpk/PKCHandleBasedMemoryPool.h"

CPanelFailedAllocationHandler::CPanelFailedAllocationHandler(CSoundEventManager* manager, long key)
    : m_pManager(manager), m_key(key)
{
}
