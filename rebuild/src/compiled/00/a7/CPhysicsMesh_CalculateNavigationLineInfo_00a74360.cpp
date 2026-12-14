// CPhysicsMesh::CalculateNavigationLineInfo() -- size the navigation-line table to the number of NAV_LAYER levels (at least one), flag the mesh as having navigation lines when any level exists, clear every level's line list, then rebuild the lines
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A74360, length 160 bytes.
// Callees: CPhysicsMesh::CalculateNumberOfNavigationLineLevels @ 0x00A73DB0, vector<CArray<C2DLineF>>::resize(n, x)
// @ 0x00A75230, CArray<C2DLineF>::erase(first, last) @ 0x00A748E0 (catalogued "Vector_EraseRange"; the inline clear()),
// the line rebuild @ 0x00A74180 (catalogued "NavMesh_ProcessLine_Indices").
// Layout: Ego_r.pdb CPhysicsMesh with the retail containers: NavigationLineListInfo +0x0c (bool), NavigationLines +0x48
// (12-byte vector of 12-byte CArray<C2DLineF>).
// Shape: one zero register (edi) for the empty-array temporary's three words and the loop index; the element count is
// the signed `/12` re-derived every pass (`jl`), the element reached as `*(begin() + i)` and cleared through its inline
// clear(); `ret`.
//
// Landed inline notes (they annotated the code this port replaced; kept for the record):
//   0x00A73DB0
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00a74360 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
#define FABLE_RETAIL_STLP_VECTOR_ASSIGN
#define FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD
#define FABLE_RETAIL_STLP_UNINIT_OUTOFLINE
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_OUTOFLINE
#define FABLE_RETAIL_STLP_VECTOR_ORIGINAL_RESIZE_INSERT_CHAIN_PASS22
// Leaf: ?CalculateNavigationLineInfo@CPhysicsMesh@@AAEXXZ
// Flags: /O2 /Oy /W3 /Gr
#define FABLE_RETAIL_NAVIGATION_LINE_CALLER_PASS33
#define FABLE_RETAIL_STLP_VECTOR_ERASE_RANGE_OUTOFLINE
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
#include "fable_assert.h"
#include "engine/C2DLineF.h"
#include "engine/CPlane.h"
#include "engine/CPhysicsMesh.h"
#include "engine/GFAngles.h"

void CPhysicsMesh::CalculateNavigationLineInfo()
{
    long levels = CalculateNumberOfNavigationLineLevels();
    if (levels)
        NavigationLineListInfo = true;
    if (levels < 1)
        levels = 1;
    NavigationLines.resize(levels, CArray<C2DLineF>());
    for (long i=0; i<static_cast<long>(NavigationLines.size()); ++i)
        NavigationLines[i].clear();
    CalculateLayeredNavigationLineInfo();
}
