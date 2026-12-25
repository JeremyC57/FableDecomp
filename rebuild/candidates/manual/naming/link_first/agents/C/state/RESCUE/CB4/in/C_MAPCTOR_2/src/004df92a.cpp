// std::map<EOpinionAttitudeType, float>::map() -- STLport 4.6 map default constructor: the tree constructor with empty less / allocator temporaries
// Leaf: ??0?$map@W4EOpinionAttitudeType@@MU?$less@W4EOpinionAttitudeType@@@std@@V?$allocator@U?$pair@$$CBW4EOpinionAttitudeType@@M@std@@@3@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004DF92A, 25 bytes, thiscall, plain `ret`, /Os (frame; both empty temporaries share the slot [ebp-1]; returns this).
// Type: Members: CShopDef::AttitudeBuyPriceMultiplier +0x64 and AttitudeSellPriceMultiplier +0x74; caller 0x004E06C3. The member has this type in Ego_r.pdb.
// Name: STLport 4.6 _map.h `map() : _M_t(_Compare(), allocator_type()) {}`; FableWin.pdb has the name too.
// Callee: the tree constructor 0x004DD3C4.
// Model: the landed 0x00453554 form (map<EDamageAttribute, float>).
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_CTOR_DTOR_OUTOFLINE
#define FABLE_RETAIL_STLP_TREE_DTOR_DECL_ONLY
#include "stlport/fable_map.h"
#include "engine/EOpinionAttitudeType.h"
template std::map<EOpinionAttitudeType, float, std::less<EOpinionAttitudeType>, std::allocator<std::pair<EOpinionAttitudeType const, float> > >::map();
