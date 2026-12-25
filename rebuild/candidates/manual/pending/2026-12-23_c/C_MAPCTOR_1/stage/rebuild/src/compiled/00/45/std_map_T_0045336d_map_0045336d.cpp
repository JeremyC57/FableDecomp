// std::map<long, CBlendedParticleEffectSet>::map() -- STLport 4.6 map default constructor: the tree constructor with empty less / allocator temporaries
// Leaf: ??0?$map@JVCBlendedParticleEffectSet@@U?$less@J@std@@V?$allocator@U?$pair@$$CBJVCBlendedParticleEffectSet@@@std@@@3@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0045336D, 25 bytes, thiscall, plain `ret`, /Os (frame; both empty temporaries share the slot [ebp-1]; returns this).
// Type: Member: CMaterialDef::BlendedSwordHitEffects +0x8C; caller 0x00455CD1. The member has this type in Ego_r.pdb.
// Name: STLport 4.6 _map.h `map() : _M_t(_Compare(), allocator_type()) {}`; FableWin.pdb has the name too.
// Callee: the tree constructor 0x00451835.
// Model: the landed 0x00453554 form (map<EDamageAttribute, float>).
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_CTOR_DTOR_OUTOFLINE
#define FABLE_RETAIL_STLP_TREE_DTOR_DECL_ONLY
#include "stlport/fable_map.h"
#include "engine/CBlendedParticleEffectSet.h"
template std::map<long, CBlendedParticleEffectSet, std::less<long>, std::allocator<std::pair<long const, CBlendedParticleEffectSet> > >::map();
