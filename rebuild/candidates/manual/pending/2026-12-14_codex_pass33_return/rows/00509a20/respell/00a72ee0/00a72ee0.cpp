// Leaf: ??$for_each@PBU?$pair@VCCharString@@VC3DHelperPoint@@@std@@V?$CPairToSingleFirst@V?$vector@VCCharString@@V?$allocator@VCCharString@@@std@@@std@@@@@std@@YI?AV?$CPairToSingleFirst@V?$vector@VCCharString@@V?$allocator@VCCharString@@@std@@@std@@@@PBU?$pair@VCCharString@@VC3DHelperPoint@@@0@0V1@@Z
// Flags: /Gr /O2 /Oy /W3
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_CSYMBOLMAP
#define FABLE_RETAIL_CSYMBOLMAP_SLONGMAP
#define FABLE_RETAIL_CPHYSICSMESH_NAVIGATION
#define FABLE_RETAIL_PHYSICS_MESH_FILE_MAPS_PASS29
#define FABLE_RETAIL_C3DHELPERPOINT_LAYOUT_PASS27
#define FABLE_RETAIL_CCHARSTRING_SUBSTRING
#define FABLE_RETAIL_CCHARSTRING_STARTSWITH
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_NAVIGATION_MESH_HELPER_CALLERS_PASS31
#define FABLE_RETAIL_CPAIR_TO_SINGLE_FIRST_PASS33
#include "engine/CPhysicsMesh.h"
namespace std {
template<class I,class Function> Function __fastcall for_each(I first,I last,Function function)
{
    for (;first != last;++first)
        function(*first);
    return function;
}
typedef const pair<CCharString,C3DHelperPoint>* HelperIterator;
typedef CPairToSingleFirst<vector<CCharString> > NameCollector;
template NameCollector __fastcall for_each(HelperIterator,HelperIterator,NameCollector);
}
