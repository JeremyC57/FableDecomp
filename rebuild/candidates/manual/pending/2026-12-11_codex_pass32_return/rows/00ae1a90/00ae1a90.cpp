// Leaf: ?ExecuteProgram@CParticleProgram@@ABEXAAVCParticleSimulation@@@Z
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CPARTICLEPROGRAM
#define FABLE_RETAIL_CPARTICLESIMULATION
#define FABLE_RETAIL_CARRAY_PUSHBACK
#define FABLE_RETAIL_PARTICLE_EXECUTE_PASS32
#include "engine/CParticleProgram.h"
#include "engine/TConstraintType.h"

void CParticleProgram::ExecuteProgram(CParticleSimulation& sim) const
{
    const unsigned char* data = (const unsigned char*)Constraints.PeekData();
    const unsigned long total_length = Constraints.GetLength();
    LoopStack.clear();
    unsigned long pos = 0;
    while (pos < total_length) {
        const unsigned long* header = (const unsigned long*)(data + pos);
        const unsigned long type = header[0];
        const unsigned long count = header[1];
        const unsigned long length = header[2];
        pos += 3 * sizeof(*header);
        switch (type) {
        case CONSTRAINT_REPEAT: {
            CLoopBegin loop;
            loop.Position = pos + length;
            loop.LoopCount = count;
            LoopStack.push_back(loop);
            break;
        }
        case CONSTRAINT_END_REPEAT: {
            if (LoopStack.empty())
                break;
            CLoopBegin& loop = LoopStack.back();
            if (--loop.LoopCount > 0)
                pos = loop.Position;
            else
                LoopStack.pop_back();
            break;
        }
        case CONSTRAINT_DISTANCE:
            sim.SatisfyDistanceConstraints((const CParticleDistanceConstraint*)(data + pos),count);
            break;
        case CONSTRAINT_MIN_MAX_DISTANCE:
            sim.SatisfyMinMaxDistanceConstraints((const CParticleMinMaxDistanceConstraint*)(data + pos),count);
            break;
        case CONSTRAINT_UNBEND:
            sim.SatisfyUnbendConstraints((const CParticleUnbendConstraint*)(data + pos),count);
            break;
        case CONSTRAINT_SPHERE_COLLISION:
            sim.SatisfySphereCollisionConstraints((const CParticleSphereCollisionConstraint*)(data + pos),count);
            break;
        }
        pos += length;
    }
}
