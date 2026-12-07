// std::map<unsigned long, long, less<unsigned long>, allocator<pair<const unsigned long, long> > >::map() -- STLport 4.6 _map.h no-argument
//   constructor: `_M_t(Compare(), allocator_type())`, the two empty temporaries in one reused frame byte, then the tree constructor
//   _Rb_tree(const Compare&, const allocator_type&) 0x004518B7 out of line; returns `this`
// Leaf: ??0?$map@KJU?$less@K@std@@V?$allocator@U?$pair@$$CBKJ@std@@@2@@std@@QAE@XZ
// Respell (agent DEF47, 2026-12-07, R45-4 / PRIORITY def47): was the placeholder ?map@map_T_004533c5@std@@QAEPAU12@XZ. The 0x004DF86C recipe
//   (map<long, long>::map()). Name: FableWin.pdb 0x01953FFE carries this exact spelling (one PDB). Callers (retail E8 scan): CTCInventoryStats::
//   CTCInventoryStats 0x005CD2A6 (CreaturesKilled +0x134, a bare map<unsigned long, long> member in Ego_r.pdb), CSpecialEffectsDef 0x00454629,
//   CPersistContext::Transfer<CSpecialEffectsStringMap> 0x0045C8D3 and 0x00453888 (`push esi ; call ; mov eax,esi ; ret`: the wrapper
//   constructor of CSpecialEffectsStringMap, whose only member ContainmentMap is map<unsigned long, long> at +0).
// Retail: Fable.exe (TLC, VC7.1) @ 0x004533C5, 25 bytes, frame-pointer size TU.
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_CTOR_DTOR_OUTOFLINE
#include "stlport/fable_map.h"

template std::map<unsigned long, long, std::less<unsigned long>, std::allocator<std::pair<unsigned long const, long> > >::map();
