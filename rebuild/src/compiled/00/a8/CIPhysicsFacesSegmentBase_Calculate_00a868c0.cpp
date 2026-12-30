// Flags: /O2 /Oy /W3 /d2inlT52
// CIPhysicsFacesSegmentBase::CalculateDividingPlane, Calculate and Create -- how the faces of a mesh are split into a tree of segments
// Leaf: ?Calculate@CIPhysicsFacesSegmentBase@@KI_NABV?$CArray@VC3DTriangle2@@@@ABV?$CArray@VC3DVector@@@@ABV?$CArray@G@@JAAVCPlane@@AAV4@4@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A86110 (1967 bytes), 0x00A868C0 (585) and 0x00A86CD0 (331); static __fastcall functions.
// Names: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
// Unit: the three functions stand in one source file here; the rows 0x00A86110 and 0x00A86CD0 include this file. In 0x00A86CD0 Fable.exe keeps the end of the face list
//   in a register while the list is filled: the compiler saw that neither Calculate nor what it calls keeps the list's address. With declarations only the function
//   has 335 bytes instead of 331.
// Callees of Calculate: CalculateDividingPlane 0x00A86110, CArray<unsigned short>::push_back 0x009B4A20 (three of the four appends; the first is expanded) and std::vector<unsigned short>::_M_insert_overflow.
// Inline-budget: VC7.1 scores the four original CArray appends of Calculate at 51, 61, 61, 61.
// T=51 expands none, 52..61 expand the first only, and 62 expands all four.
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CPLANE_NORMAL_CTOR_PASS23
#define FABLE_RETAIL_CIPHYSICS_DIVIDING_PLANE_PASS24
#define FABLE_RETAIL_C3DPRIMITIVE_CORNER_ACCESSORS
#define FABLE_RETAIL_CARRAY_ORIGINAL_INDEX_BASE_PASS22
#define FABLE_RETAIL_PHYSICS_FACE_SEGMENT_CALCULATE_PASS32
#define FABLE_RETAIL_CARRAY_PUSHBACK
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_ASSERT_DEAD_ARM
#define FABLE_RETAIL_C3DVECTOR_SUBTRACT_ASSIGN
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_CARRAY_ORIGINAL_USER_SPECIAL_MEMBERS_PASS22
#define FABLE_RETAIL_CPLANE_THREEPOINT_CONSTRUCTOR_PASS22
#define FABLE_RETAIL_CPLANE_LINE
#define FABLE_RETAIL_PHYSICS_FACE_SEGMENT_CONSTRUCTORS_PASS32
#define FABLE_RETAIL_CPHYSICSFACESSEGMENTLEAF_VIRTUAL_MODEL
#define FABLE_RETAIL_CPHYSICSFACESSEGMENTBRANCH_VIRTUAL_MODEL
#define FABLE_RETAIL_FACE_LEAF_MEMBERS_PASS33
#define FABLE_RETAIL_PHYSICS_FACE_SEGMENT_CREATE
#include "fable_assert.h"
#include "engine/CArray.h"
#include "engine/C3DVector.h"
#include "engine/CPlane.h"
#include "engine/C3DTriangle2.h"
#include "engine/CIPhysicsFacesSegmentBase.h"
#include "engine/CPhysicsFacesSegmentLeaf.h"
#include "engine/CPhysicsFacesSegmentBranch.h"

// 0x00A86110: the plane that halves the faces of a segment, across the axis of its level.
namespace {
C3DVector SDividingPlaneNormalTable[3] = {
    C3DVector(0.0f, 0.0f, 1.0f),
    C3DVector(1.0f, 0.0f, 0.0f),
    C3DVector(0.0f, 1.0f, 0.0f)
};
}

CPlane FABLE_FASTCALL CIPhysicsFacesSegmentBase::CalculateDividingPlane(const CArray<C3DVector>& point_list, const CArray<C3DTriangle2>& faces_list, const CArray<unsigned short>& triangle_indices, long level)
{
    const C3DVector& first = point_list[faces_list[triangle_indices[0]].GetVertexIndex(0)];
    C3DVector min_vector(first);
    C3DVector max_vector(first);
    C3DVector plane_normal;
    plane_normal = SDividingPlaneNormalTable[level];
    long index_size = triangle_indices.size();

    for (long c1 = 0; c1 < index_size; ++c1) {
        const long tri_index = triangle_indices[c1];
        const C3DTriangle2& triangle = faces_list[tri_index];
        const long vert_a_index = triangle.GetVertexIndex(0);
        const long vert_b_index = triangle.GetVertexIndex(1);
        const long vert_c_index = triangle.GetVertexIndex(2);
        const C3DVector face_coords[3] = { point_list[vert_a_index], point_list[vert_b_index], point_list[vert_c_index] };
        for (const C3DVector* loop_pos = face_coords; loop_pos < face_coords + 3; ++loop_pos) {
            if (loop_pos->X < min_vector.X) min_vector.X = loop_pos->X;
            if (loop_pos->Y < min_vector.Y) min_vector.Y = loop_pos->Y;
            if (loop_pos->Z < min_vector.Z) min_vector.Z = loop_pos->Z;
            if (loop_pos->X > max_vector.X) max_vector.X = loop_pos->X;
            if (loop_pos->Y > max_vector.Y) max_vector.Y = loop_pos->Y;
            if (loop_pos->Z > max_vector.Z) max_vector.Z = loop_pos->Z;
        }
    }
    C3DVector to_centre = (min_vector + max_vector) * 0.5f;
    C3DVector average_pos(0.0f, 0.0f, 0.0f);
    for (long c1 = 0; c1 < index_size; ++c1) {
        const long tri_index = triangle_indices[c1];
        const C3DTriangle2& triangle = faces_list[tri_index];
        const long vert_b_index = triangle.GetVertexIndex(1);
        const long vert_c_index = triangle.GetVertexIndex(2);
        C3DVector face_coord_b = point_list[vert_b_index];
        C3DVector face_coord_c = point_list[vert_c_index];
        face_coord_b -= to_centre;
        face_coord_c -= to_centre;
        average_pos += (face_coord_c + face_coord_b + face_coord_c) * 0.333333f;
    }
    average_pos /= (float)index_size;
    average_pos += to_centre;
    const float plane_distance = (average_pos.Dot(plane_normal));
    return CPlane(plane_normal, plane_distance);
}

// 0x00A868C0: false when the segment stays whole (at most 40 faces, or level 9).
extern const float DELTA_NOTIONAL_ZERO;
enum { SEGMENTATION_LEVEL_MAX = 9 };

bool FABLE_FASTCALL CIPhysicsFacesSegmentBase::Calculate(const CArray<C3DTriangle2>& face_list,
    const CArray<C3DVector>& point_list, const CArray<unsigned short>& parent_indices, long level,
    CPlane& dividing_plane, CArray<unsigned short>& positive_list, CArray<unsigned short>& negative_list)
{
    if (parent_indices.size() > 40 && level < SEGMENTATION_LEVEL_MAX) {
        dividing_plane = CalculateDividingPlane(point_list, face_list, parent_indices, level);
        long parent_indices_size = parent_indices.size();
        for (long c1 = 0; c1 < parent_indices_size; ++c1) {
            unsigned short point_index_a = face_list[parent_indices[c1]].GetA();
            unsigned short point_index_b = face_list[parent_indices[c1]].GetB();
            unsigned short point_index_c = face_list[parent_indices[c1]].GetC();
            const C3DVector& face_coord_a = point_list[point_index_a];
            const C3DVector& face_coord_b = point_list[point_index_b];
            const C3DVector& face_coord_c = point_list[point_index_c];
            float distance_a = dividing_plane.GetShortestDistanceFromPoint(face_coord_a);
            float distance_b = dividing_plane.GetShortestDistanceFromPoint(face_coord_b);
            float distance_c = dividing_plane.GetShortestDistanceFromPoint(face_coord_c);
            bool positive_a = distance_a > -DELTA_NOTIONAL_ZERO;
            bool negative_a = distance_a < DELTA_NOTIONAL_ZERO;
            bool positive_b = distance_b > -DELTA_NOTIONAL_ZERO;
            bool negative_b = distance_b < DELTA_NOTIONAL_ZERO;
            bool positive_c = distance_c > -DELTA_NOTIONAL_ZERO;
            bool negative_c = distance_c < DELTA_NOTIONAL_ZERO;
            bool all_on_positive_side = positive_a && positive_b && positive_c;
            bool all_on_negative_side = negative_a && negative_b && negative_c;
            if (all_on_positive_side) {
                positive_list.push_back(parent_indices[c1]);
            } else if (all_on_negative_side) {
                negative_list.push_back(parent_indices[c1]);
            } else {
                positive_list.push_back(parent_indices[c1]);
                negative_list.push_back(parent_indices[c1]);
            }
        }
        return true;
    }
    FABLE_RETAIL_ASSERT(level <= SEGMENTATION_LEVEL_MAX);
    return false;
}

// 0x00A86CD0: the root of the tree. The three lists end in one place for both ways.
const CIPhysicsFacesSegmentBase* FABLE_FASTCALL CIPhysicsFacesSegmentBase::Create(const CArray<C3DTriangle2>& triangles,
                                                                            const CArray<C3DVector>& vertices)
{
    CArray<unsigned short> faces;
    for (unsigned long i = 0; i < triangles.size(); ++i)
        faces.push_back((unsigned short)i);
    CArray<unsigned short> positive;
    CArray<unsigned short> negative;
    CPlane plane;
    const CIPhysicsFacesSegmentBase* result;
    if (Calculate(triangles, vertices, faces, 0, plane, positive, negative))
        result = new CPhysicsFacesSegmentBranch(triangles, vertices, plane, positive, negative, 0);
    else
        result = new CPhysicsFacesSegmentLeaf(faces);
    return result;
}
