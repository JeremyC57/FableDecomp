// std::map<CDefString, long, CCompareDefString<long> >::map() -- STLport 4.6: Compare() and allocator() temporaries passed to the tree constructor
// Leaf: ??0?$map@VCDefString@@JV?$CCompareDefString@J@@V?$allocator@U?$pair@$$CBVCDefString@@J@std@@@std@@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004DF974, 25 bytes, compiled for size.
// Identity: called by CFireEffectCreationSet::CFireEffectCreationSet 0x004E0A05 for ContainmentMap; two empty temporaries share one stack byte. The type
//   is the member's type in Ego_r.pdb.
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_CTOR_DTOR_OUTOFLINE
#include "stlport/fable_map.h"
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CDEFSTRING_COMPARE_FRIEND
#include "engine/CFireEffectCreationSet.h"
#pragma optimize("s", on)
template std::map<CDefString, long, CCompareDefString<long>, std::allocator<std::pair<CDefString const, long> > >::map();
