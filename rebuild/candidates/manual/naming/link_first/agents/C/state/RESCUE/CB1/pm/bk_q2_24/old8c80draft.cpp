// Leaf: ?ComputeVertexCost@COptimisedPrimitive@QuadricOptimiserInternals@@AAEXAAVCOptimisedVertex@2@@Z
#define FABLE_RETAIL_STLP_SET
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_RESERVE
#define FABLE_RETAIL_STLP_TREE_POSTINC
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_DOT_ORDERED_XYZ
#define FABLE_RETAIL_C3DVECTOR_NORMALISE_NAMED_SQUARED
#define FABLE_RETAIL_C3DVECTOR_SUBTRACT_ASSIGN
#define FABLE_RETAIL_C3DVECTOR_MAGNITUDE_SQRTF
#define FABLE_RETAIL_C3DVECTOR_SUBTRACT_NAMED_RESULT
#define FABLE_RETAIL_C3DVECTOR_CROSS_XZ_GROUP
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_QUADRIC_CUNIQUEVERTEX
#define FABLE_RETAIL_QUADRIC_COPTIMISEDVERTEX_GROUPS
#define FABLE_RETAIL_QUADRIC_COPTIMISEDFACE
#define FABLE_RETAIL_QUADRIC_COPTIMISEDPRIMITIVE
#define FABLE_RETAIL_QUADRIC_COPTIMISEDPRIMITIVE_METHODS
#define FABLE_RETAIL_QUADRIC_COPTIMISEDPRIMITIVE_INITIALISE
#include "stlport/fable_map.h"
#include "engine/CArray.h"
#include "engine/C3DVector.h"
#include "engine/QuadricOptimiserTypes.h"
#include "engine/COptimisedPrimitive.h"
inline float FABLE_FASTCALL GFFloatAbs(float f){unsigned long bits=*(unsigned long*)&f;bits&=0x7fffffff;return *(float*)&bits;}
inline bool FABLE_FASTCALL GFIsNonZero(float f){return GFFloatAbs(f)>DELTA_NOTIONAL_ZERO;}
#ifndef GFSQR_THERE
inline float FABLE_FASTCALL GFSqr(float n){return n*n;}
#endif
namespace QuadricOptimiserInternals {
C3DVector COptimisedPrimitive::GetFaceNormal(const COptimisedFace& face) const
{
    const COptimisedVertex& vertex0 = Vertices[face.VertexIndices[0]];
    const COptimisedVertex& vertex1 = Vertices[face.VertexIndices[1]];
    const COptimisedVertex& vertex2 = Vertices[face.VertexIndices[2]];
    C3DVector normal = (vertex2.Position - vertex0.Position) ^ (vertex1.Position - vertex0.Position);
    if (normal.IsNonZero())
        normal.Normalise();
    return normal;
}
C3DVector COptimisedPrimitive::MakeOrthogonal(const C3DVector& vect,const C3DVector& normal)const
{
 C3DVector result=vect;
 float vect_len=vect.GetMagnitude();
 if(GFIsNonZero(vect_len)){
  result-=normal*vect.Dot(normal);
  if(result.IsNonZero())result*=vect_len/result.GetMagnitude();
 }
 return result;
}

void COptimisedPrimitive::ComputeVertexCost(COptimisedVertex& vertex)
{
    float cost = 0.0f;
    std::set<unsigned long>& face_indices = vertex.FaceList.Indices;
    if (face_indices.size() != 0) {
        std::set<unsigned long>::iterator itr;
        C3DVector vertex_normal(0.0f, 0.0f, 0.0f);
        CArray<C3DVector> face_normals;
        face_normals.reserve(face_indices.size());
        for (itr = face_indices.begin(); itr != face_indices.end(); ++itr) {
            unsigned long face_index = *itr;
            C3DVector face_normal = GetFaceNormal(Faces[face_index]);
            vertex_normal += face_normal;
            face_normals.push_back(face_normal);
        }
        if (vertex_normal.IsNonZero())
            vertex_normal.Normalise();
        itr = face_indices.begin();
        unsigned long face_index = *itr;
        const COptimisedFace& first_face = Faces[face_index];
        C3DVector u_tangent = MakeOrthogonal(first_face.UTangent, vertex_normal);
        C3DVector v_tangent = MakeOrthogonal(first_face.VTangent, vertex_normal);
        C3DVector min_u_tangent = u_tangent;
        C3DVector max_u_tangent = u_tangent;
        C3DVector min_v_tangent = v_tangent;
        C3DVector max_v_tangent = v_tangent;
        float u_magnitude = u_tangent.GetMagnitude();
        float v_magnitude = v_tangent.GetMagnitude();
#pragma inline_depth(0)
        itr++;
#pragma inline_depth()
        for (; itr != face_indices.end(); itr++) {
            face_index = *itr;
            const COptimisedFace& face = Faces[face_index];
            u_tangent = MakeOrthogonal(face.UTangent, vertex_normal);
            v_tangent = MakeOrthogonal(face.VTangent, vertex_normal);
            min_u_tangent.LimitUpper(u_tangent);
            max_u_tangent.LimitLower(u_tangent);
            min_v_tangent.LimitUpper(v_tangent);
            max_v_tangent.LimitLower(v_tangent);
            if (u_magnitude < u_tangent.GetMagnitude())
                u_magnitude = u_tangent.GetMagnitude();
            if (v_magnitude < v_tangent.GetMagnitude())
                v_magnitude = v_tangent.GetMagnitude();
        }
        C3DVector delta_u_tangent = max_u_tangent - min_u_tangent;
        C3DVector delta_v_tangent = max_v_tangent - min_v_tangent;
        if (GFIsNonZero(u_magnitude) && cost < delta_u_tangent.GetMagnitude() / u_magnitude)
            cost = delta_u_tangent.GetMagnitude() / u_magnitude;
        if (GFIsNonZero(v_magnitude) && cost < delta_v_tangent.GetMagnitude() / v_magnitude)
            cost = delta_v_tangent.GetMagnitude() / v_magnitude;
    }
    cost = GFSqr(cost);
    if (cost > 1.0f)
        vertex.Cost = Parameters.TexturePenalty;
    vertex.Cost = cost * Parameters.TextureWeight;
}
}
