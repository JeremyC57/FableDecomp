// LHA::CAtmosSystem::~CAtmosSystem() -- interface base destructor
// Leaf: ??1CAtmosSystem@LHA@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C14770.
// Name: Ego_r.pdb and FableWin.pdb type records of LHA::CAtmosSystem: the virtual destructor is slot 17; vftable store only.
// Form: the shared header's inline destructor, emitted out of line.
#include "engine/LHA_CAtmosSystem.h"

namespace {   // Fidelity: scaffolding, not retail (the smallest use of the inline destructor, so that this object emits it; never called)
void DestroyBase(LHA::CAtmosSystem* object) { object->LHA::CAtmosSystem::~CAtmosSystem(); }
}
