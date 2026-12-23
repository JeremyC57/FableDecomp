// CReplaceableMeshDef::Copy(const CDefClassBase*) -- assigns the other def: the CDefClassBase part and the mesh list
// Leaf: ?Copy@CReplaceableMeshDef@@UAEXPBVCDefClassBase@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004E5F51
// Name: Ego_r.pdb ?Copy@CReplaceableMeshDef@@UAEXPBVCDefClassBase@@@Z; the function is slot 19 of the class table 0x012430BC of CReplaceableMeshDef.
// Callees: CDefClassBase::operator= 0x00431F10, vector<CEngineGraphic>::operator= 0x004E5F70 (Meshes.Vector +0x28).
// Form: engine/CReplaceableMeshDef.h; the assignment of the class is the compiler's own, expanded in place.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CREPLACEABLEMESHDEF_PASS22
#define FABLE_RETAIL_CREPLACEABLEMESHDEF_VIRTUAL_DECLS
#define FABLE_RETAIL_STLP_VECTOR_ASSIGN
#include "engine/CReplaceableMeshDef.h"

void CReplaceableMeshDef::Copy(const CDefClassBase* other)
{
    *this = *static_cast<const CReplaceableMeshDef*>(other);
}
