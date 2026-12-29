// CAmbientCube::ApplyFalloff(const CFloatPair& distances) -- each corner's closest listener distance becomes the attenuation at that distance
// Leaf: ?ApplyFalloff@CAmbientCube@@QAEXABUCFloatPair@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C458A0, length 40 bytes.
// Name: descriptive (libpk has no PDB or RTTI). ResetDistances 0x00C457E0 and UpdateLevel 0x00C45980 of the same class stand beside it; the only caller is
//   CResourceWorld::ApplyFalloff 0x00C36210. The catalog label "CEngineResourceManager::UnloadShaderCode" is propagated.
// Callee: CFloatPair::GetAttenuation 0x00C1BDA0, once for each corner.
// Shape: a counted loop (`mov edi,8 ; ... ; dec edi ; jne`) over the running address in esi (`add esi,1Ch`); the loop head is aligned with `nop`.
#define FABLE_RETAIL_AMBIENT_CUBE_INTERPOLATE_PASS29
#define FABLE_RETAIL_AMBIENT_CUBE_APPLYFALLOFF
#define FABLE_RETAIL_CFLOATPAIR_GETATTENUATION
#include "engine/CAmbientCube.h"

void CAmbientCube::ApplyFalloff(const CFloatPair& distances)
{
    for (int i = 0; i < 8; ++i)
        m_apexes[i].m_minDistance = distances.GetAttenuation(m_apexes[i].m_minDistance);
}
