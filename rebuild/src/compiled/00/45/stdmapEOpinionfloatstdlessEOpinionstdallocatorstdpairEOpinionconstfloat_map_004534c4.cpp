// std::map<EOpinion, float>::map() -- STLport 4.6 map default constructor: the tree constructor with empty less / allocator temporaries
// Leaf: ??0?$map@W4EOpinion@@MU?$less@W4EOpinion@@@std@@V?$allocator@U?$pair@$$CBW4EOpinion@@M@std@@@3@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004534C4, 25 bytes, thiscall, plain `ret`, /Os (frame; both empty temporaries share the slot [ebp-1]; returns this).
// Type: Member: COpinionSourceDef::ProducedOpinion +0x3C; caller 0x00456FFE. The member has this type in Ego_r.pdb.
// Name: STLport 4.6 _map.h `map() : _M_t(_Compare(), allocator_type()) {}`; FableWin.pdb has the name too.
// Callee: the tree constructor 0x00451A1A.
// Model: the landed 0x00453554 form (map<EDamageAttribute, float>).
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_CTOR_DTOR_OUTOFLINE
#define FABLE_RETAIL_STLP_TREE_DTOR_DECL_ONLY
#include "stlport/fable_map.h"
#include "engine/EOpinion.h"
template std::map<EOpinion, float, std::less<EOpinion>, std::allocator<std::pair<EOpinion const, float> > >::map();
