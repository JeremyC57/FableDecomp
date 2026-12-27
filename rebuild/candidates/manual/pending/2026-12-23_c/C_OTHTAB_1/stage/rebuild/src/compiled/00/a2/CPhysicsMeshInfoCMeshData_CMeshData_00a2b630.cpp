// CPhysicsMeshInfo::CMeshData::~CMeshData() -- implicit physics-mesh data destructor: release Mesh (intrusive count), release FileData (counted pointer), then ~CResource
// Leaf: ??1CMeshData@CPhysicsMeshInfo@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A2B630, 84 bytes (int3 padding follows), thiscall, tail `jmp ~CResource` 0x009FC550.
// Identity (proven, two sources): (1) the sole caller 0x00A2B613 is the scalar deleting destructor 0x00A2B610, slot 0 of vtable
//   0x0129CD78, RTTI .?AVCMeshData@CPhysicsMeshInfo@@ : CResource : CIVCountedPointeeBase; (2) Ego_r.pdb 0x00B66E60 / FableWin.pdb
//   0x03141980 ??1CMeshData@CPhysicsMeshInfo@@UAE@XZ, and the body walks Ego_r's CPhysicsMeshInfo::CMeshData members FileData
//   (CCountedPointer<CBankFileAsyncData>) +0x1C and Mesh (CIVCountedPointer<CPhysicsMesh>) +0x24. No 0x0129CD78 store: the destructor is
//   compiler-generated. The catalog label "CMeshData::~CMeshData" drops the nesting class.
// Callees: CIVCountedPointeeBase::Delete (virtual slot 1) of the mesh, the counted pointer's DeleteFunc, operator delete 0x00BFE9BC,
//   CResource::~CResource 0x009FC550 (tail).
// Shape: members in reverse order (Owner trivial, Mesh, FileData). The intrusive release is FableWin's ~CIVCountedPointer() -> Release()
//   (object copied into a local, zero store inside the null test; chunk 712); the counted release is engine/CCountedPointer.h's dtor
//   (zeroes Data then Info). DestroyOne (ungraded harness, chunks 656/657/
//   712) destroys the object by name so VC7.1 emits this out-of-line ??1, which the TU's ??_G then calls exactly as retail 0x00A2B610 does
//   (that ??_G grades RELOCATION_MATCH too).
// Unit: also the constructor 0x00A2AA80 (a thin row of this file), which stores the class table; class from engine/CPhysicsMeshInfo.h.
// The option set of the landed row 0x00A26D40, which CMeshDataBank needs before it is a complete type.
#define FABLE_RETAIL_STLP_VECTOR_ALLOCATE_COPY_ORIGINAL_SCOPE_PASS22
#define FABLE_RETAIL_STLP_ORIGINAL_COPY_TRIVIAL_BACKWARD_PASS22
#define FABLE_RETAIL_STLP_VECTOR_RESERVE
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_VECTOR_RESERVE_ALLOCATE_AND_COPY
#define FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD
#define FABLE_RETAIL_CRESOURCE_RESOURCELIST
#define FABLE_RETAIL_C3DANIMATIONINFO_BUILD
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
#define FABLE_RETAIL_C3DANIMATIONINFO
#define FABLE_RETAIL_C3DMESHINFO_BOUNDINGBOX
#define FABLE_RETAIL_LOCAL_DETAIL_MESH_CTOR_PASS29
#define FABLE_RETAIL_C3DMESHINFO_RESET
#define FABLE_RETAIL_C3DMESHINFO_RTTI_DECLS
#define FABLE_RETAIL_MESH_BOOTSTRAP_BOUNDS_PASS28
#define FABLE_RETAIL_C3DMESHINFO_DETAILLEVEL
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_RELEASE_ISNULL
#define FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_RELEASE_COUNT
#define FABLE_RETAIL_CMESHDATABANK_NOTIFY_ENTRY
#define FABLE_RETAIL_CPHYSICSMESHINFO_MESHDATA
#define FABLE_RETAIL_CPHYSICSMESHINFO_MESHDATA_ACCESS
#define FABLE_RETAIL_CPHYSICSMESHINFO_MESHDATA_CTOR_BODY
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_C3DMESHINFO_DESTRUCTOR
#include "engine/CMeshDataBank.h"
#include "engine/C3DMeshInfo.h"
#include "engine/C3DAnimationInfo.h"
#include "engine/CPhysicsMeshInfo.h"
#include "engine/CBankFileDataTypeCount.h"

// The constructor 0x00A2AA80 is an inline member of the class; it is written out of line here.
#pragma inline_depth(0)
void* ReferenceMeshDataConstructor(const CPhysicsMeshInfo* owner) { return new CPhysicsMeshInfo::CMeshData(owner); }   // Fidelity: scaffolding, not retail; a use of the constructor
#pragma inline_depth()

// Emission harness (not retail code, not graded): destroying the object by name makes VC7.1 emit the out-of-line implicit ??1.
void DestroyOne(CPhysicsMeshInfo::CMeshData* data)   // Fidelity: scaffolding, not retail; a use of the destructor, so that the compiler writes it
{
    data->CPhysicsMeshInfo::CMeshData::~CMeshData();
}
