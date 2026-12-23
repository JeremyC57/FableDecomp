// NHitLocations::CHitLocation::~CHitLocation() -- releases PArmourDef (+8), then PDef (+4): the count at the pointee's +4 goes down, its virtual slot 1 runs at zero, the word is cleared
// Leaf: ??1CHitLocation@NHitLocations@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004DA6C8, 47 bytes, thiscall, size code (`and dword ptr [esi+8],0`), no vftable store.
// Name: Ego_r.pdb and FableWin.pdb. Ego_r.pdb has the function in tc_register.obj with the same 47 bytes of length.
// Use: the range destroy of pair<CHitLocation, long> 0x004E1C5C and the element destructor call at 0x004DD7EA.
// Form: the class's inline destructor, pick-any: four landed rows of CTCHitLocations hold a copy of it.
#define FABLE_RETAIL_HITLOCATIONS_BOUND
#define FABLE_RETAIL_HITLOCATIONS_ACTIVATE_PASS30
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "rebuild_abi.h"
#pragma optimize("s", on)
#include "engine/NHitLocations_CHitLocation.h"
// Emission harness (not a retail function): a qualified call makes VC7.1 emit the destructor's COMDAT.
void DestroyHitLocation(NHitLocations::CHitLocation* location)
{
    location->NHitLocations::CHitLocation::~CHitLocation();
}
