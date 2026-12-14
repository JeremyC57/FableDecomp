// Leaf: ?CalculateLayeredNavigationLineInfo@CPhysicsMesh@@AAEXXZ
// Flags: /Gr
#define FABLE_RETAIL_LAYERED_NAVIGATION_LINES_PASS32
#define FABLE_RETAIL_CVECTORMAP_LOWERBOUND_COUNT_FIRST
#define FABLE_RETAIL_ANIMATION_EVENTS_LOAD_PASS29
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CMOVABLERESOURCE
#define FABLE_RETAIL_C3DHELPERPOINT_LAYOUT_PASS27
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
#define FABLE_RETAIL_CPHYSICSMESH_NAVIGATIONLINELEVELS
#define FABLE_RETAIL_CPHYSICSMESH_INTERSECTION_PASS23
#define FABLE_RETAIL_PHYSICS_MESH_READER_PASS30
#define FABLE_RETAIL_C3DPRIMITIVE_CORNER_ACCESSORS
#define FABLE_RETAIL_PHYSICS_MESH_BASELINE_PASS30
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_CPLANE_NORMAL_CTOR_PASS23
#define FABLE_RETAIL_C2DLINEF_FROM3D
#define FABLE_RETAIL_CARRAY_ORIGINAL_COMPLETE_DECLARATIONS_PASS22
#define FABLE_RETAIL_STLP_LONG_OVERFLOW_PASS30
#define FABLE_RETAIL_STLP_VECTOR_LONG_PUSHBACK_OWNER_PASS26
#define FABLE_RETAIL_C2DVECTOR_FROM3D
#define FABLE_RETAIL_CARRAY_ORIGINAL_INDEX_BASE_PASS22
#ifdef _MSC_VER
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#endif
#include "fable_assert.h"
#include "engine/C2DLineF.h"
#include "engine/CPlane.h"
#include "engine/CPhysicsMesh.h"
#include "engine/GFAngles.h"
CCharString __fastcall GFIntToCharString(long);
CCharString __fastcall operator+(const char*,const CCharString&);
#include "engine/CPhysicsMeshGetNumberOfNavigationLineLevels.h"   // the inline body (shared with its owner row 0x00A73CF0)
#include "engine/CPhysicsMeshGenerateLineListFromBaseline.h"     // the inline body (shared with its owner row 0x00A73E50)
void CPhysicsMesh::CalculateLayeredNavigationLineInfo()
{
    CArray<long> used_face_list;
    for (long c1=0;c1<GetNumberOfNavigationLineLevels();++c1) {
        CArray<C2DLineF>& current_line_list=NavigationLines[c1];
        CCharString test_name="NAV_LAYER_0"+GFIntToCharString(c1+1);
        if (HelperPoints.Find(test_name)!=HelperPoints.end()) {
            C3DHelperPoint point=HelperPoints.Find(test_name)->second;
            C3DVector helper_position=point.GetPosition();
            float base_line_z=helper_position.Z;
            GenerateLineListFromBaseline(base_line_z,current_line_list,used_face_list);
        }
    }
    if (!used_face_list.empty()) {
        for (long c1=0;c1<used_face_list.size();++c1) {
            long removeable_face_index=used_face_list[c1];
            C3DTriangle2* it=TotalFaceIndices.begin()+removeable_face_index;
            C3DTriangle2& tri=*it;
            tri.SetA(0xffff);tri.SetB(0xffff);tri.SetC(0xffff);
        }
        long no_removed=0;
        C3DTriangle2* it=TotalFaceIndices.begin();
        do {
            C3DTriangle2& tri=*it;
            if (tri.GetA()==0xffff) {
                it=TotalFaceIndices.erase(it);
                ++no_removed;
            } else {
                ++it;
            }
        } while(it!=TotalFaceIndices.end());
    }
}
