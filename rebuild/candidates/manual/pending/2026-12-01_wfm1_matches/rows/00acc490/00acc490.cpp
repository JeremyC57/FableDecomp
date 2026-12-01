// QuadricOptimiserInternals::COptimisedPrimitive::CopyTo(C3DMeshFilePrimitiveChunk&) -- rebuild vertices, groups, and triangles in the destination.
// Leaf: ?CopyTo@COptimisedPrimitive@QuadricOptimiserInternals@@QAEXAAVC3DMeshFilePrimitiveChunk@@@Z
// Flags: /O2 /Oy /Gr /GS
#define FABLE_RETAIL_QUADRIC_COPY_TO_PASS30
#define FABLE_RETAIL_STLP_RB_GLOBAL_INCREMENT_SIZE_BODY_PASS27
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_TO2D
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_CARRAY_ORIGINAL_AT_VECTOR_INDEX_PASS22
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_SET
#define FABLE_RETAIL_STLP_DESTROY_AUX_NOINLINE_FASTCALL
#define FABLE_RETAIL_STLP_DESTROY_DISPATCH_FORCEINLINE_FASTCALL
#define FABLE_RETAIL_STLP_MALLOC_ALLOC_ALLOCATE
#define FABLE_RETAIL_STLP_MALLOC_ALLOC_DEALLOCATE
#define FABLE_RETAIL_CCHUNKEDFILECHUNK
#define FABLE_RETAIL_CCHUNKEDFILESUPERCHUNK
#define FABLE_RETAIL_CCHUNKEDFILESUPERCHUNK_ADDSUBCHUNK
#define FABLE_RETAIL_C3DMESHFILEPRIMITIVECHUNK
#define FABLE_RETAIL_C3DMESHFILEGROUPCHUNK
#define FABLE_RETAIL_C3DMESHFILETRIANGLESCHUNK
#define FABLE_RETAIL_C3DMESHFILEVERTICESCHUNK
#define FABLE_RETAIL_C3DMESHFILEVERTICESCHUNK_CTOR
#define FABLE_RETAIL_C3DTRIANGLE2_SETVERTEXINDEX
#define FABLE_RETAIL_C3DPRIMITIVE2_LOADER
#define FABLE_RETAIL_QUADRIC_CUNIQUEVERTEX
#define FABLE_RETAIL_QUADRIC_COPTIMISEDVERTEX_GROUPS
#define FABLE_RETAIL_QUADRIC_COPTIMISEDFACE
#define FABLE_RETAIL_QUADRIC_FACE_FOLD_PASS27
#define FABLE_RETAIL_QUADRIC_COPTIMISEDEDGE
#define FABLE_RETAIL_QUADRIC_CVERTEXPAIRCONTRACTION
#define FABLE_RETAIL_QUADRIC_COPTIMISEDPRIMITIVE
#define FABLE_RETAIL_QUADRIC_COPTIMISEDPRIMITIVE_CTOR
#include "engine/C2DVector.h"
#include "engine/QuadricOptimiserTypes.h"
#include "engine/COptimisedPrimitive.h"
#include "engine/C3DMeshFilePrimitiveChunk.h"
#include "engine/C3DMeshFileVerticesChunk.h"
#include "engine/C3DMeshFileGroupChunk.h"
#include "engine/C3DMeshFileTrianglesChunk.h"

namespace QuadricOptimiserInternals {

void COptimisedPrimitive::CopyTo(C3DMeshFilePrimitiveChunk& dst_prim)
{
    dst_prim.SetMaterialIndex(MaterialIndex);
    unsigned long no_faces = Faces.size();
    unsigned long no_verts = Vertices.size();
    CArray<CCountedPointer<C3DMeshFileGroupChunk> > group_chunks;

    for (unsigned long c_vert=0; c_vert<no_verts; ++c_vert)
        Vertices[c_vert].Exists=false;
    for (unsigned long c_tri=0; c_tri<no_faces; ++c_tri)
    {
        COptimisedFace& face=Faces[c_tri];
        if (face.Exists)
        {
            Vertices.At(face.GetA()).Exists=true;
            Vertices.At(face.GetB()).Exists=true;
            Vertices.At(face.GetC()).Exists=true;
        }
    }

    dst_prim.RemoveSubChunksOfType(C3DMeshFileVerticesChunk::GetStaticChunkType());
    CCountedPointer<C3DMeshFileVerticesChunk> vertex_chunk(new C3DMeshFileVerticesChunk);
    dst_prim.AddSubChunk(vertex_chunk);
    C3DMeshFileVerticesChunk& dst_vertices=*vertex_chunk;
    unsigned long next_index=0;
    for (unsigned long c_vert=0; c_vert<no_verts; ++c_vert)
    {
        COptimisedVertex& src_vertex=Vertices[c_vert];
        if (src_vertex.Exists)
        {
            C3DVertex2 vertex;
            vertex.SetPosition(src_vertex.Position);
            vertex.SetNormal(src_vertex.Normal);
            vertex.SetTextureCoord(src_vertex.TextureCoord.ToC2DVector());
            dst_vertices.AddVertex(vertex);
            src_vertex.OutputIndex=next_index;
            src_vertex.LimitGroupCount(Parameters.MaximumBonesPerVertex);

            std::map<unsigned long,float>::iterator itr;
            for (itr=src_vertex.Groups.begin(); itr!=src_vertex.Groups.end(); ++itr)
            {
                long bone_index=itr->first;
                while (group_chunks.size()<=static_cast<unsigned long>(bone_index))
                {
                    CCountedPointer<C3DMeshFileGroupChunk> group_chunk(new C3DMeshFileGroupChunk);
                    group_chunk->SetBoneIndex(group_chunks.size());
                    group_chunks.push_back(group_chunk);
                }
                C3DMeshFileGroupChunk& group_chunk=*group_chunks.At(bone_index);
                group_chunk.AddVertex(C3DVertexBlend2(next_index,itr->second));
            }
            ++next_index;
        }
    }

    dst_prim.RemoveSubChunksOfType(C3DMeshFileGroupChunk::GetStaticChunkType());
    for (long c_group=0; static_cast<unsigned long>(c_group)<group_chunks.size(); ++c_group)
        dst_prim.AddSubChunk(group_chunks[c_group]);

    dst_prim.RemoveSubChunksOfType(C3DMeshFileTrianglesChunk::GetStaticChunkType());
    CCountedPointer<C3DMeshFileTrianglesChunk> dst_triangles(new C3DMeshFileTrianglesChunk);
    dst_prim.AddSubChunk(dst_triangles);
    for (unsigned long c_tri=0; c_tri<no_faces; ++c_tri)
    {
        COptimisedFace& src_face=Faces[c_tri];
        if (src_face.Exists)
        {
            C3DTriangle2 face(static_cast<unsigned short>(src_face.GetA()),static_cast<unsigned short>(src_face.GetB()),static_cast<unsigned short>(src_face.GetC()));
            for (unsigned long c_side=0; c_side<3; ++c_side)
            {
                unsigned long old_index=src_face.GetVertexIndex(c_side);
                const COptimisedVertex& vertex=Vertices.At(old_index);
                face.SetVertexIndex(c_side,static_cast<unsigned short>(vertex.OutputIndex));
            }
            dst_triangles->AddTriangle(face);
        }
    }

    for (unsigned long c_chunk=0; c_chunk<SubChunksToKeep.size(); ++c_chunk)
    {
        CCountedPointer<CChunkedFileChunk> subchunk=SubChunksToKeep[c_chunk];
        if (subchunk->GetParent())
            subchunk->GetParent()->RemoveSubChunk(subchunk);
        dst_prim.AddSubChunk(subchunk);
    }
}
}
