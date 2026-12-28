// C3DMeshInfo::PeekPhysicsMesh() const -- the physics mesh of this mesh, read from the bank
// Leaf: ?PeekPhysicsMesh@C3DMeshInfo@@QBEPBVCPhysicsMeshInfo@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A24A70. Name: FableWin.pdb and Ego_r.pdb.
// Layout: PhysicsMeshIndex +0x3c; MeshesAndAnimations +0x380 of the bank.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#define FABLE_RETAIL_CBANKFILE_ENTRYQUERY
#define FABLE_RETAIL_CMESHDATABANK
#define FABLE_RETAIL_CMESHDATABANK_BASES
#define FABLE_RETAIL_CMESHDATABANK_CTOR
#define FABLE_RETAIL_CMESHDATABANKENTRY
#define FABLE_RETAIL_CMESHDATABANK_INITIALISEENTRY_PASS27
#define FABLE_RETAIL_CARRAY_AT
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_PACKED
#define FABLE_RETAIL_C3DMESHINFO_BOUNDINGBOX
#define FABLE_RETAIL_C3DBOUNDINGSPHERE
#define FABLE_RETAIL_C3DBOUNDINGBOX
#define FABLE_RETAIL_C3DMESHINFO_PHYSICSMESH
#include "fable_string.h"
#include "engine/CMeshDataBank.h"
#include "engine/C3DMeshInfo.h"
const CPhysicsMeshInfo* C3DMeshInfo::PeekPhysicsMesh() const
{
    return (const CPhysicsMeshInfo*)PeekBank()->MeshesAndAnimations[PhysicsMeshIndex];
}
