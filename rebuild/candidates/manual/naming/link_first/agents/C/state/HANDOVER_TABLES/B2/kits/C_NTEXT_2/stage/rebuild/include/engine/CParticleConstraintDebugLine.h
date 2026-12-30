#ifndef FABLE_ENGINE_CPARTICLECONSTRAINTDEBUGLINE_H
#define FABLE_ENGINE_CPARTICLECONSTRAINTDEBUGLINE_H
// CParticleConstraintDebugLine (Ego_r.pdb type record, size 0x0C): Index1 +0, Index2 +4, Tension +8. CParticleProgram::GetDebugLines
// 0x00AE2550 writes two indices and a float for each entry of its vector.
#include "rebuild_abi.h"
class CParticleConstraintDebugLine {
public:
    unsigned long Index1;   // +0x00
    unsigned long Index2;   // +0x04
    float Tension;          // +0x08
};
FABLE_STATIC_ASSERT(sizeof(CParticleConstraintDebugLine) == 0x0C);
#endif
