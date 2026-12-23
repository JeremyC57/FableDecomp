// NHitLocations::CHitLocation::`scalar deleting destructor'(unsigned int) -- ~CHitLocation 0x004DA6C8, then operator delete when bit 0 of the flags is set
// Leaf: ??_GCHitLocation@NHitLocations@@QAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004DD7EA, 28 bytes, thiscall `ret 4`, size code.
// Name: compiler-generated member of the class whose destructor it calls: ~CHitLocation is in Ego_r.pdb and FableWin.pdb; neither lists this function.
//   Was CLandscapeBackgroundPatch::VectorDeletingDtor, a class label propagated from an equal body.
#define FABLE_RETAIL_HITLOCATIONS_BOUND
#define FABLE_RETAIL_HITLOCATIONS_ACTIVATE_PASS30
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "rebuild_abi.h"
#pragma optimize("s", on)
#include "engine/NHitLocations_CHitLocation.h"
// Emission harness (not a retail function): the delete expression makes VC7.1 emit the scalar deleting destructor's COMDAT.
void DeleteHitLocation(NHitLocations::CHitLocation* location)
{
    delete location;
}
