// CPhysicsMesh::CPhysicsMesh(const C3DMeshFile& file, CMovableResourceMemoryPool* pool) -- builds the mesh from a file: points and faces, helpers, navigation lines, bounds, segments, centre of gravity and containment volumes
// Leaf: ??0CPhysicsMesh@@QAE@ABVC3DMeshFile@@PAVCMovableResourceMemoryPool@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A6DA40, 255 bytes.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
// Caller: 0x00A25D90.
// Callees: GetMeshDataFromFileData 0x00A6CC10, GetHelperDataFromFileData 0x00A6D0E0, CalculateNavigationLineInfo 0x00A74360, CalculateBoundingInfo 0x00A6C640, CalculateCentreOfGravity
//   0x00A6C890, GetContainmentDataFromFileData 0x00A6D670, CIPhysicsFacesSegmentBase::Create 0x00A86CD0, CCountedPointer<const CIPhysicsFacesSegmentBase>::Reset 0x00A6E9A0.
// Unit: with the private CalculateSegmentation 0x00A6C850, which this constructor expands. Class table: 0x0129DC68.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_C3DHELPERPOINT_LAYOUT_PASS27
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_CSYMBOLMAP
#define FABLE_RETAIL_CSYMBOLMAP_SLONGMAP
#define FABLE_RETAIL_CCONTAINMENTVOLUME
#define FABLE_RETAIL_CPHYSICSMESH_NAVIGATION
#define FABLE_RETAIL_PHYSICS_MESH_FILE_MAPS_PASS29
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_DTOR_FORCEINLINE
#define FABLE_RETAIL_CPHYSICSMESH_NAVIGATIONLINELEVELS
#define FABLE_RETAIL_CPHYSICSMESH_INTERSECTION_PASS23
#define FABLE_RETAIL_PHYSICS_MESH_READER_PASS30
#define FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_CTOR
#define FABLE_RETAIL_CVECTORMAP_CTOR
#define FABLE_RETAIL_CCOUNTEDPOINTER_DELETEDATA_DECL_ONLY
#define FABLE_RETAIL_CPHYSICSMESH_CALCULATEBOUNDINGINFO
#define FABLE_RETAIL_CPHYSICSMESH_BOUNDS
#define FABLE_RETAIL_CPHYSICSMESH_CTOR
#define FABLE_RETAIL_PHYSICS_FACE_SEGMENT_CREATE
#define FABLE_RETAIL_CIPHYSICSFACESSEGMENTBASE_LASTSEARCH
#include "fable_string.h"
#include "engine/C2DLineF.h"
#include "engine/CPhysicsMesh.h"

// 0x00A6C850
void CPhysicsMesh::CalculateSegmentation()
{
    if (TotalFaceIndices.size() > 60)
        RootSegment.Reset(CIPhysicsFacesSegmentBase::Create(TotalFaceIndices, TotalPoints));
}

// 0x00A6DA40
CPhysicsMesh::CPhysicsMesh(const C3DMeshFile& file, CMovableResourceMemoryPool* pool)
    : ReferenceCount(1)
{
    NavigationLineListInfo = false;
    MemoryPool = pool;
    GetMeshDataFromFileData(file);
    GetHelperDataFromFileData(file);
    CalculateNavigationLineInfo();
    CalculateBoundingInfo();
    CalculateSegmentation();
    CalculateCentreOfGravity();
    GetContainmentDataFromFileData(file);
}
