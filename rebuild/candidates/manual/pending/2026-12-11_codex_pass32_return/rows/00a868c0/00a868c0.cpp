// Flags: /O2 /Oy /W3 /d2inlT52
// Inline-budget: VC7.1 scores the four original CArray appends at 51, 61, 61, 61.
// T=51 expands none, 52..61 expand the first only, and 62 expands all four.
// Leaf: ?Calculate@CIPhysicsFacesSegmentBase@@KI_NABV?$CArray@VC3DTriangle2@@@@ABV?$CArray@VC3DVector@@@@ABV?$CArray@G@@JAAVCPlane@@AAV4@4@Z
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CPLANE_NORMAL_CTOR_PASS23
#define FABLE_RETAIL_CIPHYSICS_DIVIDING_PLANE_PASS24
#define FABLE_RETAIL_C3DPRIMITIVE_CORNER_ACCESSORS
#define FABLE_RETAIL_CARRAY_ORIGINAL_INDEX_BASE_PASS22
#define FABLE_RETAIL_CARRAY_ORIGINAL_COMPLETE_DECLARATIONS_PASS22
#define FABLE_RETAIL_PHYSICS_FACE_SEGMENT_CALCULATE_PASS32
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_ASSERT_DEAD_ARM
#include "engine/CIPhysicsFacesSegmentBase.h"
#include "fable_assert.h"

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
