// std::map<long, CDefString>::map() -- STLport 4.6 map default constructor: the tree constructor with empty less / allocator temporaries
// Leaf: ??0?$map@JVCDefString@@U?$less@J@std@@V?$allocator@U?$pair@$$CBJVCDefString@@@std@@@3@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004DF84E, 25 bytes, thiscall, plain `ret`, /Os (frame; both empty temporaries share the slot [ebp-1]; returns this).
// Callers: 0x004EB9E8 (the CHeroExperienceDef constructor, five members).
// Type: SoundIntensityThresholds, ComboMultiplierIncrease, -Lock, -Lost, -RunningHitsIncrease of CHeroExperienceDef are map<long,CDefString> in Ego_r.pdb.
// Name: STLport 4.6 _map.h `map() : _M_t(_Compare(), allocator_type()) {}`; a plain std:: spelling.
// Callee: the tree constructor 0x004DD1F2, whose only caller this is.
// Model: the landed 0x004DFA89 form (map<EIdleStateGroup, long>).
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_CTOR_DTOR_OUTOFLINE
#define FABLE_RETAIL_STLP_TREE_DTOR_DECL_ONLY
#include "stlport/fable_map.h"
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#include "engine/CDefString.h"
template std::map<long, CDefString, std::less<long>, std::allocator<std::pair<const long, CDefString> > >::map();
