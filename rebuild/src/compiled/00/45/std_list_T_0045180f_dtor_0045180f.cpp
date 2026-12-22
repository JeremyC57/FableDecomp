// std::_Rb_tree<EWorldMapNameGraphic, pair<EWorldMapNameGraphic const, unsigned long>, _Select1st<..>, less<EWorldMapNameGraphic>, allocator<..> >::~_Rb_tree() -- clear (out of line 0x00450F50), then free the header node
// Leaf: ??1?$_Rb_tree@W4EWorldMapNameGraphic@@U?$pair@$$CBW4EWorldMapNameGraphic@@K@std@@U?$_Select1st@U?$pair@$$CBW4EWorldMapNameGraphic@@K@std@@@3@U?$less@W4EWorldMapNameGraphic@@@3@V?$allocator@U?$pair@$$CBW4EWorldMapNameGraphic@@K@std@@@3@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0045180F, 23 bytes, thiscall; size TU
// Identity: NUISystem::CUILocaleGraphicsDef::WorldMapRegionName (+0x3C, call 0x0045A147), map<EWorldMapNameGraphic, unsigned long> in Ego_r.pdb. The 5-byte jump to this address behind the map constructor is ~map (ruling RC1), so the body is ~_Rb_tree.
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_TREE_CLEAR_OUTOFLINE
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/NUISystem_CUILocaleGraphicsDef.h"   // EWorldMapNameGraphic
#include "stlport/fable_map.h"
namespace std {
template _Rb_tree<EWorldMapNameGraphic, pair<EWorldMapNameGraphic const, unsigned long>, _Select1st<pair<EWorldMapNameGraphic const, unsigned long> >, less<EWorldMapNameGraphic>, allocator<pair<EWorldMapNameGraphic const, unsigned long> > >::~_Rb_tree();
} // namespace std
