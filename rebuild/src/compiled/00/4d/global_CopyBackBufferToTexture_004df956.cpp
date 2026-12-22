// std::map<long, float>::map() -- STLport 4.6 map default constructor: the tree constructor with empty less / allocator temporaries
// Leaf: ??0?$map@JMU?$less@J@std@@V?$allocator@U?$pair@$$CBJM@std@@@2@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004DF956, 25 bytes, thiscall, plain `ret`, /Os (frame; both empty temporaries share the slot [ebp-1]; returns this).
// Callers: 0x004E0860 (the CExperienceDef constructor, two members).
// Type: ParticleScalesPerExperiencePoints and LifeTimeForDistanceThresholds of CExperienceDef are map<long,float> in Ego_r.pdb.
// Name: STLport 4.6 _map.h `map() : _M_t(_Compare(), allocator_type()) {}`; a plain std:: spelling.
// Callee: the tree constructor 0x004DD405, whose only caller this is.
// Model: the landed 0x004DFA89 form (map<EIdleStateGroup, long>).
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_CTOR_DTOR_OUTOFLINE
#define FABLE_RETAIL_STLP_TREE_DTOR_DECL_ONLY
#include "stlport/fable_map.h"
template std::map<long, float, std::less<long>, std::allocator<std::pair<const long, float> > >::map();
