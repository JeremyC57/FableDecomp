// NParticleEngine::CPSCOrbit::GetGUIName() -- the component's editor name: "Orbit"
// Leaf: ?GetGUIName@CPSCOrbit@NParticleEngine@@UBE?AVCCharString@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00B17910; returns CCharString by value from the literal, length -1. Slot 6 of CPSCOrbit's vftable
//   0x012A0374; the spelling is in Ego_r.pdb and FableWin.pdb.
#define FABLE_RETAIL_CCHARSTRING                     // fable_string.h: CCharString(const char*, long length = -1) 0x0099EBF0
#include "fable_string.h"
#include "engine/NParticleEngine_CPSCOrbit.h"

CCharString NParticleEngine::CPSCOrbit::GetGUIName() const
{
    return CCharString("Orbit", -1);
}
