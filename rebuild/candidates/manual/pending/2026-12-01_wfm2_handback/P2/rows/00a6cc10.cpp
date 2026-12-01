// 00a6cc10 CPhysicsMesh::GetMeshDataFromFileData
// Leaf: ?GetMeshDataFromFileData@CPhysicsMesh@@AAEXABVC3DMeshFile@@@Z
// Flags: /Gr /GS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CMOVABLERESOURCE
#define FABLE_RETAIL_CCHUNKEDFILECHUNK
#define FABLE_RETAIL_CCHUNKEDFILESUPERCHUNK
#define FABLE_RETAIL_C3DMESHFILEHELPERSCHUNK
#define FABLE_RETAIL_C3DMESHFILEHELPERSCHUNK_FINDERS
#define FABLE_RETAIL_C3DMESHFILEROOTCHUNK_HELPERS
#define FABLE_RETAIL_C3DMESHFILEHELPERPOINTCHUNK
#define FABLE_RETAIL_C3DMESHFILEHELPERPOINTCHUNK_GETTERS
#define FABLE_RETAIL_C3DMESHFILEDUMMYOBJECTCHUNK
#define FABLE_RETAIL_C3DMESHFILEDUMMYOBJECTCHUNK_GETTERS
#define FABLE_RETAIL_C3DMESHFILECONVEXVOLUMECHUNK_GETTERS
#define FABLE_RETAIL_C3DHELPERPOINT_LAYOUT_PASS27
#define FABLE_RETAIL_PHYSICS_FILE_COPY_CTORS_PASS29
#define FABLE_RETAIL_C3DMESHVOLUME_CHUNKCTOR
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_CSYMBOLMAP
#define FABLE_RETAIL_CSYMBOLMAP_SLONGMAP
#define FABLE_RETAIL_CCHARSTRING_SUBSTRING
#define FABLE_RETAIL_CCHARSTRING_STARTSWITH
#define FABLE_RETAIL_CCONTAINMENTVOLUME
#define FABLE_RETAIL_CPHYSICSMESH_NAVIGATION
#define FABLE_RETAIL_PHYSICS_MESH_FILE_MAPS_PASS29
#define FABLE_RETAIL_CVECTORMAP_INSERT_KEYVALUE
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CVECTORMAP_SORT_INLINE
#define FABLE_RETAIL_ASSERT_DEAD_ARM
#define FABLE_RETAIL_CCHUNKEDFILE_GETCHUNKEDFILEROOT
#define FABLE_RETAIL_PHYSICS_MESH_READER_PASS30
#define FABLE_RETAIL_CPHYSICSMESH_INTERSECTION_PASS23
#define FABLE_RETAIL_C3DMESHFILESUBMESHCHUNK
#define FABLE_RETAIL_C3DMESHFILEPRIMITIVECHUNK
#define FABLE_RETAIL_C3DMESHFILEPRIMITIVECHUNK_ACCESSORS
#define FABLE_RETAIL_C3DPRIMITIVE2_LOADER
#define FABLE_RETAIL_C3DMESHFILEVERTICESCHUNK
#define FABLE_RETAIL_C3DMESHFILETRIANGLESCHUNK
#define FABLE_RETAIL_C3DMESHFILETRIANGLESCHUNK_ACCESSORS
#define FABLE_RETAIL_C3DPRIMITIVE_CORNER_ACCESSORS
#define FABLE_RETAIL_CARRAY_DEALLOCATEUNUSEDMEMORY
#define FABLE_RETAIL_CARRAY_PUSHBACK
#define FABLE_RETAIL_PHYSICS_MESH_READER_ROOT_PASS30
#include "fable_assert.h"
#include "engine/CPhysicsMesh.h"
#include "engine/C3DMeshFile.h"
#include "engine/C3DMeshFileRootChunk.h"
#include "engine/C3DMeshFileHelpersChunk.h"
#include "engine/C3DMeshFileHelperPointChunk.h"
#include "engine/C3DMeshFileDummyObjectChunk.h"
#include "engine/C3DMeshFileConvexVolumeChunk.h"
#include "engine/CContainmentVolume.h"
#include "engine/C3DMeshFileSubMeshChunk.h"
#include "engine/C3DMeshFilePrimitiveChunk.h"
#include "engine/C3DMeshFileVerticesChunk.h"
#include "engine/C3DMeshFileTrianglesChunk.h"
#include "engine/C3DVertex2.h"
void CPhysicsMesh::GetMeshDataFromFileData(const C3DMeshFile& file_data)
{
    CCountedPointer<const C3DMeshFileRootChunk> root = file_data.GetRoot();
    CCountedPointer<const C3DMeshFileSubMeshChunk> submesh_data = file_data.GetRoot()->FindFirstSubMesh();
    while (submesh_data.Get()) {
        CCountedPointer<const C3DMeshFilePrimitiveChunk> prim_data = submesh_data->FindFirstPrimitive();
        while (prim_data.Get()) {
            const C3DMeshFileVerticesChunk* vertex_data = prim_data->PeekVertices().Get();
            const C3DVertex2* vertex_list = vertex_data->GetList();
            long index_offset = TotalPoints.size();
            TotalPoints.reserve(index_offset + vertex_data->GetCount());
            FABLE_RETAIL_ASSERT(vertex_data->GetCount() != 0);
            for (unsigned long i = 0; i < vertex_data->GetCount(); ++i) {
                TotalPoints.push_back(vertex_list[i].Position);
            }
            const C3DMeshFileTrianglesChunk* triangle_data = prim_data->PeekTriangles().Get();
            const C3DTriangle2* triangle_list = triangle_data->GetList();
            TotalFaceIndices.reserve(TotalFaceIndices.size() + triangle_data->GetCount());
            FABLE_RETAIL_ASSERT(triangle_data->GetCount() < 65535);
            for (unsigned long i = 0; i < triangle_data->GetCount(); ++i) {
                C3DTriangle2 face = triangle_list[i];
                face.SetA(face.GetA() + index_offset);
                face.SetB(face.GetB() + index_offset);
                face.SetC(face.GetC() + index_offset);
                TotalFaceIndices.push_back(face);
            }
            prim_data = submesh_data->FindNextPrimitive(prim_data);
        }
        submesh_data = root->FindNextSubMesh(submesh_data);
    }
    TotalPoints.DeallocateUnusedMemory();
}
