// Leaf: ??_G?$pair@$$CBJVCRegion@@@std@@QAEPAXI@Z
// Flags: /O2 /Oy /W3
// Inferred: MapRegions has value_type pair<const long,CRegion>. The scalar
// cleanup calls ~CRegion on the second member, then conditionally frees the pair.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CREGION
#define FABLE_RETAIL_CREGION_LOADBINARY
#define FABLE_RETAIL_CREGION_ASSIGN
#define FABLE_RETAIL_STLP_VECTOR_ASSIGN
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#define FABLE_RETAIL_CDEFPOINTER_RELEASE_SELFDELETING_POINTEE
#define FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_RELEASE_ORIGINAL_SCOPES_PASS22
#include "engine/CRegion.h"


typedef std::pair<const long,CRegion> MapEntry;
namespace {
// Fidelity: scaffolding, not retail. Request the compiler deletion helper.
void DeleteRegionEntry(MapEntry* p)
{
    delete p;
}
}
