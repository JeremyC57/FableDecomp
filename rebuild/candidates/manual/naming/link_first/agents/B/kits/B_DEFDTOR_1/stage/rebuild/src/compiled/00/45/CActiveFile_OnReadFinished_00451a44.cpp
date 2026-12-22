// std::_Rb_tree<EOpinion, pair<EOpinion const, float>, _Select1st<..>, less<EOpinion>, allocator<..> >::~_Rb_tree() -- clear (out of line 0x004511F3), then free the header node
// Leaf: ??1?$_Rb_tree@W4EOpinion@@U?$pair@$$CBW4EOpinion@@M@std@@U?$_Select1st@U?$pair@$$CBW4EOpinion@@M@std@@@3@U?$less@W4EOpinion@@@3@V?$allocator@U?$pair@$$CBW4EOpinion@@M@std@@@3@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00451A44, 23 bytes, thiscall; size TU
// Identity: COpinionSourceDef::ProducedOpinion (+0x3C, call 0x00457066), map<EOpinion, float> in Ego_r.pdb. The 5-byte jump to this address behind the map constructor is ~map (ruling RC1), so the body is ~_Rb_tree.
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_TREE_CLEAR_OUTOFLINE
#include "engine/EOpinion.h"
#include "stlport/fable_map.h"
namespace std {
template _Rb_tree<EOpinion, pair<EOpinion const, float>, _Select1st<pair<EOpinion const, float> >, less<EOpinion>, allocator<pair<EOpinion const, float> > >::~_Rb_tree();
} // namespace std
