// LHA::CSystem::~CSystem() -- interface base destructor
// Leaf: ??1CSystem@LHA@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C09770.
// Name: Ego_r.pdb and FableWin.pdb type records of LHA::CSystem: 14 pure virtuals, then the destructor at slot 14; vftable store only.
// Form: the shared header's inline destructor, emitted out of line.
#include "engine/LHA_CSystem.h"

namespace {   // Fidelity: scaffolding, not retail (the smallest use of the inline destructor, so that this object emits it; never called)
void DestroyBase(LHA::CSystem* object) { object->LHA::CSystem::~CSystem(); }
}
