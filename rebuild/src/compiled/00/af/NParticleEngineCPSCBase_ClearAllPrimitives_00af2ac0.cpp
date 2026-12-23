// NParticleEngine::CPSCBase::ClearAllPrimitives(CIEngine*, CEnginePrimitiveHandle&) -- a component without primitives has none to clear
// Leaf: ?ClearAllPrimitives@CPSCBase@NParticleEngine@@UAEXPAVCIEngine@@AAVCEnginePrimitiveHandle@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00AF2AC0, `ret 8`. Slot 29 of CPSCBase's vftable 0x0129F3F4 and of the seven component tables that do not
//   override it; the spelling is in one PDB name set, FableWin.pdb (0x02F10390).
#include "engine/CPSCBase.h"

namespace NParticleEngine {
void CPSCBase::ClearAllPrimitives(CIEngine*, CEnginePrimitiveHandle&) { }
}
