// CEngineInternalPrimitiveParticleMeshGroup::PrimTypeMatchesGroup(long) -- true for the group's own particle type
// Leaf: ?PrimTypeMatchesGroup@CEngineInternalPrimitiveParticleMeshGroup@@UAE_NJ@Z
// Identity: slot 29 of CEngineInternalPrimitiveParticleMeshGroup's vftable 0x012A61FC and of no other table; the spelling is in Ego_r.pdb and FableWin.pdb.
#define FABLE_RETAIL_VT_CENGINEINTERNALPRIMITIVEPARTICLEMESHGROUP
#include "engine/CEngineInternalPrimitiveParticleMeshGroup.h"
bool CEngineInternalPrimitiveParticleMeshGroup::PrimTypeMatchesGroup(long type)
{
    return type == ENGINE_PRIMITIVE_PARTICLE_MESH;
}
