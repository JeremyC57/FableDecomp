// std::map<EDamageAttribute, float>::map() -- STLport 4.6 map default constructor: the tree constructor with empty less / allocator temporaries
// Leaf: ??0?$map@W4EDamageAttribute@@MU?$less@W4EDamageAttribute@@@std@@V?$allocator@U?$pair@$$CBW4EDamageAttribute@@M@std@@@3@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00453554, 25 bytes, thiscall, plain `ret`, /Os (frame; both empty temporaries share the slot [ebp-1]; returns this).
// Callers: 0x00458573 (the CArmourDef constructor, two members) and 0x00789238 (the CHitParameters constructor).
// Type: DamageTypeResponse and ArmourThresholds of CArmourDef and DamageMap of CHitParameters are map<EDamageAttribute,float> in Ego_r.pdb; ~map's clear 0x0045128D beside it is landed for this type.
// Name: STLport 4.6 _map.h `map() : _M_t(_Compare(), allocator_type()) {}`; a plain std:: spelling.
// Callee: the tree constructor 0x00451A9C, whose only caller this is.
// Model: the landed 0x004DFA89 form (map<EIdleStateGroup, long>).
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_CTOR_DTOR_OUTOFLINE
#define FABLE_RETAIL_STLP_TREE_DTOR_DECL_ONLY
#include "stlport/fable_map.h"
enum EDamageAttribute;
template std::map<EDamageAttribute, float, std::less<EDamageAttribute>, std::allocator<std::pair<const EDamageAttribute, float> > >::map();
