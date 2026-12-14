// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_STLP_RB_GLOBAL_INCREMENT_SIZE_BODY_PASS27
#define FABLE_RETAIL_C3DVECTOR_NORMALISE_NAMED_SQUARED
#define FABLE_RETAIL_C3DVECTOR_MAGNITUDE_SQRTF
#define FABLE_RETAIL_C3DVECTOR_SUBTRACT_NAMED_RESULT
#define FABLE_RETAIL_C3DVECTOR_CROSS_XZ_GROUP
// QuadricOptimiserInternals::COptimisedPrimitive::FindAdjacentFaces() -- rebuild edges by pairing faces that share two unique vertices and have compatible normals.
// Leaf: ?FindAdjacentFaces@COptimisedPrimitive@QuadricOptimiserInternals@@AAEXXZ
// Retail: 0x00AC9A60, 745 bytes, thiscall.
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_ERASE_RANGE_OUTOFLINE
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_SET
#define FABLE_RETAIL_STLP_SET_COPY
#define FABLE_RETAIL_STLP_TREE_ERASE_BODY
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_CARRAY_ORIGINAL_AT_VECTOR_INDEX_PASS22
#define FABLE_RETAIL_QUADRIC_ADJACENT_FACE_PASS32
#define FABLE_RETAIL_QUADRIC_FACE_FOLD_PASS27
#define FABLE_RETAIL_C3DVECTOR_DOT_ORIGINAL_SCOPE_PASS23
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_QUADRIC_CUNIQUEVERTEX
#define FABLE_RETAIL_QUADRIC_CINDEXLIST_INTERSECTION
#define FABLE_RETAIL_QUADRIC_COPTIMISEDFACE
#define FABLE_RETAIL_QUADRIC_COPTIMISEDEDGE
#define FABLE_RETAIL_QUADRIC_COPTIMISEDPRIMITIVE
#define FABLE_RETAIL_QUADRIC_COPTIMISEDPRIMITIVE_JOINADJACENTFACES
#define FABLE_RETAIL_QUADRIC_COPTIMISEDPRIMITIVE_METHODS
#define FABLE_RETAIL_QUADRIC_COPTIMISEDPRIMITIVE_INITIALISE
#include "engine/QuadricOptimiserTypes.h"
#include "engine/COptimisedPrimitive.h"

namespace QuadricOptimiserInternals {

inline C3DVector COptimisedPrimitive::GetFaceNormal(const COptimisedFace& face) const
{
    const COptimisedVertex& vertex_a = Vertices[face.VertexIndices[0]];
    const COptimisedVertex& vertex_b = Vertices[face.VertexIndices[1]];
    const COptimisedVertex& vertex_c = Vertices[face.VertexIndices[2]];
    C3DVector normal = (vertex_c.Position - vertex_a.Position) ^ (vertex_b.Position - vertex_a.Position);
    if (normal.IsNonZero())
        normal.Normalise();
    return normal;
}

}
namespace QuadricOptimiserInternals {
void COptimisedPrimitive::FindAdjacentFaces()
{
    Edges.clear();
    for (unsigned long c_face = 0; c_face < Faces.size(); ++c_face) {
        COptimisedFace& face = Faces[c_face];
        for (unsigned long c_side = 0; c_side < 3; ++c_side) {
            if (face.Edges[c_side] == -1) {
                unsigned long unique1 = face.GetUniqueVertexIndex(c_side);
                unsigned long unique2 = face.GetUniqueVertexIndex((c_side + 1) % 3);
                CIndexList facelist_1(UniqueVertices.At(unique1).FaceList);
                CIndexList facelist_2(UniqueVertices.At(unique2).FaceList);
                CIndexList facelist = facelist_1.GetIntersection(facelist_2);
                std::set<unsigned long>::iterator face_itr;
                for (face_itr = facelist.Begin();
                     face_itr != facelist.End(); ++face_itr) {
                    unsigned long face_index = *face_itr;
                    if (face_index != c_face) {
                        COptimisedFace& face2 = Faces[face_index];
                        if (GetFaceNormal(face).Dot(GetFaceNormal(face2)) > -0.99f)
                            JoinAdjacentFaces(c_face, face_index);
                    }
                }
            }
        }
    }
}
}
