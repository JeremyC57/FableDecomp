// CPhysicsMesh::CalculateNumberOfNavigationLineLevels() -- the highest i in 1..9 for which a helper point named "NAV_LAYER_0<i>" exists (0 when none)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A73DB0, length 153 bytes.
// Callees: GFIntToCharString(long) @ 0x0099F830 and operator+(const char*, const CCharString&) @ 0x0099F690 (both
// __fastcall: hidden result in ecx), ~CCharString @ 0x0099EAE0 (x2), CVectorMap<CCharString,C3DHelperPoint>::LowerBound
// @ 0x00A6F290, CCharString::operator< @ 0x009E6530 (the CCompareString "less"). Literal "NAV_LAYER_0" @ 0x0129DC80.
// Layout: Ego_r.pdb CPhysicsMesh with the retail 16-byte vector maps: HelperPoints +0x10 (vector first/last +0x10/+0x14).
// Shape: a zero-based 9-pass loop using `i + 1` (VC keeps i+1 in ebx and turns i into a count-down frame counter; a
// 1..9 loop compares ebx with 10 instead); `this` spilled to the frame, the map kept in ebp
// ; the number string is a temporary destroyed before the lookup, the name a loop-scope local destroyed at
// the end of each pass; the inline map Find as the landed CSymbolMap::FindSymbol 0x009E51C0, compared with the member
// end() re-read through `this`; `ret`.
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00a73db0 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?CalculateNumberOfNavigationLineLevels@CPhysicsMesh@@ABEJXZ
// Flags: /O2 /Oy /W3 /Gr
#define FABLE_RETAIL_SYMBOL_MAP_CONST_COMPARE_PASS33
#define FABLE_RETAIL_NAVIGATION_LINE_CALLER_PASS33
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
#include "engine/fable_script_text.h"

long CPhysicsMesh::CalculateNumberOfNavigationLineLevels() const
{
    long levels = 0;
    for (long layer = 0; layer < 9; ++layer) {
        CCharString key = "NAV_LAYER_0" + GFIntToCharString(layer + 1);
        if (HelperPoints.Find(key) != HelperPoints.end())
            levels = layer + 1;
    }
    return levels;
}
