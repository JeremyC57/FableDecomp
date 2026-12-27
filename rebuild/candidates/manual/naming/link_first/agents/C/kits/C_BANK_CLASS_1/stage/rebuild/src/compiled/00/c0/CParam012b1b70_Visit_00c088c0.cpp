// CPurgeOwnersVisitor::Visit(CStreamSoundBank* host) -- slot 0 of the libpk container visitor 0x012B1B70: purge the visited sound bank's unreferenced samples
// Leaf: ?Visit@CPurgeOwnersVisitor@@UAEXPAVCStreamSoundBank@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C088C0, 12 bytes, thiscall `ret 4`: `mov ecx,[esp+4] ; call CStreamSoundBank::DeleteUnreferencedSamples ;
//   ret 4`; slot 0 of the 2-slot vtable 0x012B1B70 (slot 1 its scalar deleting destructor 0x00C09B20); int3 padding to 0x00C088D0.
// Identity (descriptive; libpk has no PDB or RTTI): CSoundSystem::PurgeUnreferencedOwners 0x00C091A0 builds the vtable-only visitor on the stack and hands it to virtual slot 10
//   of its sound bank list at +0x4, the for-each of the container family; this slot is the only caller of CStreamSoundBank::DeleteUnreferencedSamples 0x00C0EC90.
#define FABLE_RETAIL_BANK_CLASS
#define FABLE_RETAIL_PACKED_RESOURCE_OPTIONS_PASS31
#define FABLE_RETAIL_SCRIPT_HOST_PLAY_STRUCT_PASS33
#define FABLE_RETAIL_CUSTOM_DRIVERS_PASS32
#define FABLE_RETAIL_HOST_DRIVER_LIST_PASS33
#include "libpk/CStreamSoundBank.h"
#include "libpk/CSoundSystemVisitors.h"

void CPurgeOwnersVisitor::Visit(CStreamSoundBank* host)
{
    host->DeleteUnreferencedSamples();
}
