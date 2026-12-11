#include <stdio.h>
#define FABLE_RETAIL_PHYSICS_MESH_READER_PASS30
#define FABLE_RETAIL_CPLANE_LINE
#define FABLE_RETAIL_CPLANE_THREEPOINT_CONSTRUCTOR_PASS22
#ifndef FABLE_TEST_LINK_SUBJECT
#include "00a868c0.cpp"
#else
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
#endif

extern const float DELTA_NOTIONAL_ZERO = 0.0001f;
static int failures, planes;
bool FABLE_FASTCALL GFAssertFailed(const char*, const char*, const char*, unsigned long) { ++failures; return false; }
static long expected_level;
static const void* expected_faces;
static const void* expected_points;
static const void* expected_indices;

static void check(bool value) { if (!value) ++failures; }

#ifndef FABLE_TEST_REAL_DIVIDER
CPlane FABLE_FASTCALL CIPhysicsFacesSegmentBase::CalculateDividingPlane(const CArray<C3DVector>& points,
    const CArray<C3DTriangle2>& faces, const CArray<unsigned short>& indices, long level)
{
    ++planes;
    check(&points == expected_points && &faces == expected_faces && &indices == expected_indices && level == expected_level);
    return CPlane(C3DVector(1.0f, 0.0f, 0.0f), 0.0f);
}
#endif

class TestSegment : public CIPhysicsFacesSegmentBase {
public:
    using CIPhysicsFacesSegmentBase::Calculate;
};

static void exercise(int count, long level)
{
    const bool split = count > 40 && level < 9;
    CArray<C3DVector> points;
    float heights[] = { 2.0f, -2.0f, 0.0f, DELTA_NOTIONAL_ZERO, -DELTA_NOTIONAL_ZERO };
    for (int n = 0; n < 5; ++n)
        points.push_back(C3DVector(heights[n], 0.0f, 0.0f));
    // AABB and centroid of the same triangles give the real divider an independent execution path.
    CArray<C3DTriangle2> faces;
    unsigned short corners[][3] = {{0,0,0},{1,1,1},{0,1,2},{2,2,2},{3,3,3},{4,4,4},{2,1,1},{0,2,2},{4,3,2},{0,1,0},{0,0,1}};
    for (int f = 0; f < 11; ++f) {
        C3DTriangle2 t; t.SetA(corners[f][0]); t.SetB(corners[f][1]); t.SetC(corners[f][2]); faces.push_back(t);
    }
    CArray<unsigned short> indices, positive, negative;
    unsigned short seed = 99;
    positive.push_back(seed); negative.push_back(seed);
    for (int i = 0; i < count; ++i) { unsigned short id = (i*7+3)%11; indices.push_back(id); }
    CPlane plane(C3DVector(9.0f, 8.0f, 7.0f), 6.0f);
    expected_points=&points; expected_faces=&faces; expected_indices=&indices; expected_level=level;
    int before=planes;
    const bool result=TestSegment::Calculate(faces,points,indices,level,plane,positive,negative);
    check(result==split);
#ifndef FABLE_TEST_REAL_DIVIDER
    check(planes==before+(split?1:0));
#endif
    unsigned int np=1, nn=1;
    check(positive[0]==seed && negative[0]==seed);
    if (!split) check(plane.Normal.X==9.0f && plane.Normal.Y==8.0f && plane.Normal.Z==7.0f && plane.Distance==6.0f);
    else {
#ifndef FABLE_TEST_REAL_DIVIDER
        check(plane.Normal.X==1.0f && plane.Normal.Y==0.0f && plane.Normal.Z==0.0f && plane.Distance==0.0f);
#endif
        for (int i=0;i<count;++i) {
            unsigned short id=indices[i]; bool pos=true,neg=true;
            for(int k=0;k<3;++k) {
                double d=points[corners[id][k]].X * plane.Normal.X - plane.Distance;
                pos=pos && d > -DELTA_NOTIONAL_ZERO; neg=neg && d < DELTA_NOTIONAL_ZERO;
            }
            if (pos || !neg) { check(np<positive.size()); if(np<positive.size()) check(positive[np]==id); ++np; }
            if (!pos) { check(nn<negative.size()); if(nn<negative.size()) check(negative[nn]==id); ++nn; }
        }
    }
    check(positive.size()==np && negative.size()==nn);
}

int main()
{
    exercise(0,0); exercise(1,0); exercise(40,0); exercise(41,9); exercise(43,10);
    exercise(41,0); exercise(77,1); exercise(111,2);
#ifndef FABLE_TEST_REAL_DIVIDER
    exercise(41,8); exercise(44,-1);
#endif
    if(failures) { printf("FAIL %d\n",failures); return 1; }
    puts("00a868c0_TEST PASS"); return 0;
}
