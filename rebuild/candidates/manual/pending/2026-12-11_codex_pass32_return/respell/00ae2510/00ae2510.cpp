// Leaf: ?ApplyConstraints@CParticleProgram@@ABEXAAVCParticleSimulation@@JM@Z
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CPARTICLEPROGRAM
#define FABLE_RETAIL_CPARTICLESIMULATION
#define FABLE_RETAIL_CARRAY_PUSHBACK
#define FABLE_RETAIL_PARTICLE_EXECUTE_PASS32
#include "engine/CParticleProgram.h"
#include "engine/TConstraintType.h"

void CParticleProgram::ApplyConstraints(CParticleSimulation& simulation, long iterations, float tolerance) const
{
    for (long i = 0; i < iterations; ++i) {
        simulation.MaximumAdjustment = 0.0f;
        ExecuteProgram(simulation);
        if (simulation.MaximumAdjustment <= tolerance)
            break;
    }
}