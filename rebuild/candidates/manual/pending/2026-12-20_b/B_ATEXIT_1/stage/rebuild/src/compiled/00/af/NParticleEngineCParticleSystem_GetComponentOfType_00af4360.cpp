// NParticleEngine::CParticleSystem::GetComponentOfType(EPSCType type, unsigned long index) -- the index'th component of the given type: walk the component map's equal range [LowerBound(type), UpperBound(type)) index steps and return that instance's component pointer, or 0 when the range runs out
// Leaf: ?GetComponentOfType@CParticleSystem@NParticleEngine@@QAEPAVCPSCBase@2@W4EPSCType@2@K@Z
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8). Also: the local CCountedPointer members Block->Info are the header CCountedPointer's (same offsets).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00AF4360, 79 bytes (+1 int3 padding), __fastcall `ret 8`.
// Identity: FableWin.pdb name set `?GetComponentOfType@CParticleSystem@NParticleEngine@@QAEPAVCPSCBase@2@W4EPSCType@2@K@Z`;
//   it sits between CParticleSystem::ClearAllPrimitives 0x00AF4320 and ::GetParticleStats 0x00AF43B0 (both landed) and
//   reads the Components map at +0x0c. Caller 0x00B11B51.
// Callees: CVectorMap<EPSCType, CComponentInstance>::LowerBound 0x00AF60C0 and ::UpperBound 0x00AF6120 (landed as
//   "UpperBoundCVectorMap00af6120"), both `(const EPSCType&)` returning the entry pointer.
// Layout: retail CParticleSystem (vptr +0, Components +0x0c, as the landed 0x00AF4100); a map entry is
//   pair<EPSCType, CComponentInstance> (0x18 bytes): CComponentInstance {vptr +0, CCountedPointer<CPSCBase> Component +4
//   (Data, Block), Enabled +0xc, InstanceName +0x10}, so the component pointer is entry +0x08.
// Label: catalog "Map_CountRangeEntries" is descriptive.
// Shape: the bounded walk `for (i = 0; i < index; ++i) { if (it == last) return 0; ++it; }` then
//   `if (it != last) return <component>; return 0;` -- the positive test keeps the value return on the fall-through and
//   merges both `return 0`s into one block at the function end (`if (it == last) return 0;` splits them).
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CMATRIX3X4
#define FABLE_RETAIL_CMATRIX3X4_TRANSFORMVECTOR
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CPARTICLEEMITTER
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_RELEASE_INNER
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_ASSIGN
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEBASE_ATTACHED
#define FABLE_RETAIL_CIENGINE
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_CRIGHTHANDEDSET
#define FABLE_RETAIL_SCOPED_PTR_RESET
#define FABLE_RETAIL_CQUATERNION_PARTICLE_UPDATE
#define FABLE_RETAIL_C3DVECTOR_PACKED
#define FABLE_RETAIL_CPARTICLE_CLEARPARTICLE
#define FABLE_RETAIL_CPARTICLESYSTEM
#define FABLE_RETAIL_CPARTICLESYSTEM_UPDATE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_DTOR_DECL_ONLY
#define FABLE_RETAIL_CVECTORMAP_PODIUM_UPPERBOUND
#define FABLE_RETAIL_CPARTICLESYSTEM_GENERATEPARTICLE
#include "engine/CParticleSystem.h"

namespace NParticleEngine {
CPSCBase* CParticleSystem::GetComponentOfType(EPSCType type, unsigned long index)
{
    std::pair<EPSCType, CComponentInstance>* it = Components.LowerBound(type);
    std::pair<EPSCType, CComponentInstance>* last = Components.UpperBound(type);
    for (unsigned long i = 0; i < index; ++i) {
        if (it == last)
            return 0;
        ++it;
    }
    if (it != last)
        return it->second.Component.Get();
    return 0;
}
}
