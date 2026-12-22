// LHA::CMusicSystem::~CMusicSystem() -- interface base destructor
// Leaf: ??1CMusicSystem@LHA@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C15A40.
// Name: Ego_r.pdb and FableWin.pdb type records of LHA::CMusicSystem: the virtual destructor is slot 0; vftable store only.
// Form: the shared header's inline destructor, emitted out of line.
#include "engine/LHA_CMusicSystem.h"

namespace {   // Fidelity: scaffolding, not retail (the smallest use of the inline destructor, so that this object emits it; never called)
void DestroyBase(LHA::CMusicSystem* object) { object->LHA::CMusicSystem::~CMusicSystem(); }
}
