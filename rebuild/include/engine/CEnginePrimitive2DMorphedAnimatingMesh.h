#ifndef FABLE_ENGINE_CENGINEPRIMITIVE2DMORPHEDANIMATINGMESH_H
#define FABLE_ENGINE_CENGINEPRIMITIVE2DMORPHEDANIMATINGMESH_H

#include "engine/CEnginePrimitive2DAnimatingMesh.h"
#include "engine/CEngineTextureMorph.h"
#include "fable_string.h"
#include "stlport/fable_map.h"

// Ego_r and FableWin name this class and its destructor. Retail uses the
// STLport vector and set sizes for the two fields following the 0x80-byte base.
class CEnginePrimitive2DMorphedAnimatingMesh : public CEnginePrimitive2DAnimatingMesh
{
public:
    std::vector<CEngineTextureMorph> TextureMorphs;
    std::set<CCharString> HiddenMaterialNames;
    ~CEnginePrimitive2DMorphedAnimatingMesh();
};
FABLE_STATIC_ASSERT(sizeof(CEnginePrimitive2DMorphedAnimatingMesh) == 0x98);
FABLE_STATIC_ASSERT(offsetof(CEnginePrimitive2DMorphedAnimatingMesh, TextureMorphs) == 0x80);
FABLE_STATIC_ASSERT(offsetof(CEnginePrimitive2DMorphedAnimatingMesh, HiddenMaterialNames) == 0x8c);
#endif
