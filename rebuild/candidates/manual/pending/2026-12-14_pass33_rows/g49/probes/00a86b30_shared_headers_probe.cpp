// Leaf: ??0CPhysicsFacesSegmentBranch@@QAE@ABV?$CArray@VC3DTriangle2@@@@ABV?$CArray@VC3DVector@@@@ABVCPlane@@ABV?$CArray@G@@3J@Z
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CPLANE_THREEPOINT_CONSTRUCTOR_PASS22
#define FABLE_RETAIL_CPLANE_LINE
#define FABLE_RETAIL_CPHYSICSFACESSEGMENTLEAF_VIRTUAL_MODEL
#define FABLE_RETAIL_CPHYSICSFACESSEGMENTBRANCH_VIRTUAL_MODEL
#define FABLE_RETAIL_PHYSICS_FACE_SEGMENT_CONSTRUCTORS_PASS32
#define FABLE_RETAIL_PHYSICS_FACE_SEGMENT_CALCULATE_PASS32
#define FABLE_RETAIL_FACE_LEAF_CTOR_PASS33
#include "engine/CArray.h"
#include "engine/C3DVector.h"
#include "engine/CPlane.h"
#include "engine/C3DTriangle2.h"
#include "engine/CIPhysicsFacesSegmentBase.h"
#include "engine/CPhysicsFacesSegmentLeaf.h"
#include "engine/CPhysicsFacesSegmentBranch.h"
CPhysicsFacesSegmentBranch::CPhysicsFacesSegmentBranch(const CArray<C3DTriangle2>& triangles, const CArray<C3DVector>& vertices, const CPlane& plane,
                                                       const CArray<unsigned short>& positive, const CArray<unsigned short>& negative, long depth)
    : ChildDividingPlane(plane)
{
    CArray<unsigned short> childPositive;
    CArray<unsigned short> childNegative;
    CPlane childPlane;
    if (Calculate(triangles, vertices, positive, depth + 1, childPlane, childPositive, childNegative))
        PositiveChild = new CPhysicsFacesSegmentBranch(triangles, vertices, childPlane, childPositive, childNegative, depth + 1);
    else
        PositiveChild = new CPhysicsFacesSegmentLeaf(positive);
    childPositive.clear();
    childNegative.clear();
    if (Calculate(triangles, vertices, negative, depth + 1, childPlane, childPositive, childNegative))
        NegativeChild = new CPhysicsFacesSegmentBranch(triangles, vertices, childPlane, childPositive, childNegative, depth + 1);
    else
        NegativeChild = new CPhysicsFacesSegmentLeaf(negative);
}
