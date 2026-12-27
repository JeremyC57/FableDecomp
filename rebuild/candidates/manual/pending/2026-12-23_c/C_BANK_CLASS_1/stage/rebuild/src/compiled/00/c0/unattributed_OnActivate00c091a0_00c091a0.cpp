// CSoundSystem::PurgeUnreferencedOwners() -- EH-framed: a vtable-only visitor is sent over the sound banks at +0x4; it purges the unreferenced owners of each
// Leaf: ?PurgeUnreferencedOwners@CSoundSystem@@QAEXXZ
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C091A0, 65 bytes.
// Retail bytes:  push -1 ; push offset __ehhandler ; mov eax,fs:[0] ; push eax ; mov fs:[0],esp ; push ecx ; mov dword ptr [esp],offset CPurgeOwnersVisitor::`vftable' ; mov eax,[ecx+0x4] ; add ecx,0x4 ; lea edx,[esp] ; push edx ; mov dword ptr [esp+10h],0 ; call [eax+0x28] ; mov ecx,[esp+4] ; mov fs:[0],ecx ; add esp,10h ; ret
// Identity: the only caller is CSoundSystem::Update 0x00C091F0, on its own object; the list at +0x4 of the sound system holds the sound banks, and slot 0 of the visitor
//   0x012B1B70 calls CStreamSoundBank::DeleteUnreferencedSamples 0x00C0EC90. libpk has no PDB or RTTI; the name is descriptive (was the stand-in CActivator_00c091a0::OnActivate).
// Shape: inline constructor (vtable only), empty inline destructor that gives the frame EH state 0; the list is an embedded member (virtual slot 10 = ForEach).
#define FABLE_RETAIL_BANK_CLASS
#define FABLE_RETAIL_SOUND_SYSTEM_OWNER_PASS33
#define FABLE_RETAIL_CSOUNDSYSTEM_PURGE_OWNERS
#include "libpk/CSoundSystem.h"
#include "libpk/CSoundSystemVisitors.h"

void CSoundSystem::PurgeUnreferencedOwners()
{
    CPurgeOwnersVisitor visitor;
    m_banks.ForEach(&visitor);
}
