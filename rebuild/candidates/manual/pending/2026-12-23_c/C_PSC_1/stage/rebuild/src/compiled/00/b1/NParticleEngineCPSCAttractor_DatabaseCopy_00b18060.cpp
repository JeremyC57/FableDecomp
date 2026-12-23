// NParticleEngine::CPSCAttractor::DatabaseCopy(const CPSCBase&) -- copy an attractor component's database settings: the two flag bits, the position parameter and its name, radius, force, fall-off and the user point list
// Leaf: ?DatabaseCopy@CPSCAttractor@NParticleEngine@@UAEXABVCPSCBase@2@@Z
// Plan phase 4 (2026-11-05), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00B18060, 170 bytes (+ int3 padding; `ret 4`).
// Callees: vector<C3DVector>::reserve(size_type) 0x00920FF0 (manifest "vector_reserve") and resize(size_type, const C3DVector&)
//   0x0075C040 (landed as std::vector<C3DVector>::resize in CTCNymph::OnInitialActivate 0x0080FD90; default, uninitialised C3DVector fill).
// Layout = Ego_r.pdb CPSCAttractor (52 bytes; the user point CArray is a 12-byte STLport vector in retail): AttractorEnabled /
//   AttractorUseParamPosition bits 0/1 of +0x0c, AttractorInfluenceFallOff +0x10, AttractorPositionParam +0x14,
//   AttractorPositionParamName +0x18, AttractorInfluenceRadius +0x1c, AttractorInfluenceForce +0x20,
//   AttractorUserPointsArray +0x24.
// Shape: the source is read through a `const CPSCAttractor* src` local (with the reference itself VC7.1 re-reads
//   the destination flag byte instead of merging through bl); each flag is a bitfield assignment (`xor ; and mask ; xor`
//   read-modify-write); the scalars copy in retail order; the
//   point list is sized with reserve + resize to the source count, then copied element by element (implicit C3DVector
//   assignment) with both arrays re-read each pass.
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_VALUE_DECL_ONLY
#define FABLE_RETAIL_CPSCATTRACTOR_INTERPOLATE_PASS30          // the class of engine/CPSCAttractor.h
#include "engine/CPSCAttractor.h"

namespace NParticleEngine {
void CPSCAttractor::DatabaseCopy(const CPSCBase& copy_from)
{
    const CPSCAttractor* src = static_cast<const CPSCAttractor*>(&copy_from);
    AttractorEnabled = src->AttractorEnabled;
    AttractorPositionParam = src->AttractorPositionParam;
    AttractorUseParamPosition = src->AttractorUseParamPosition;
    AttractorPositionParamName = src->AttractorPositionParamName;
    AttractorInfluenceRadius = src->AttractorInfluenceRadius;
    AttractorInfluenceForce = src->AttractorInfluenceForce;
    AttractorInfluenceFallOff = src->AttractorInfluenceFallOff;
    unsigned int count = src->AttractorUserPointsArray.size();
    AttractorUserPointsArray.reserve(count);
    AttractorUserPointsArray.resize(count);
    for (unsigned int i = 0; i < count; ++i)
        AttractorUserPointsArray[i] = src->AttractorUserPointsArray[i];
}
}
