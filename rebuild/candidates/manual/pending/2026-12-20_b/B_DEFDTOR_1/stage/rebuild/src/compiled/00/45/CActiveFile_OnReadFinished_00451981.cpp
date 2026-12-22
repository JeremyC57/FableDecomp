// std::_Rb_tree<EOpinionReactionType, pair<EOpinionReactionType const, bool>, _Select1st<..>, less<EOpinionReactionType>, allocator<..> >::~_Rb_tree() -- clear (out of line 0x0045110C), then free the header node
// Leaf: ??1?$_Rb_tree@W4EOpinionReactionType@@U?$pair@$$CBW4EOpinionReactionType@@_N@std@@U?$_Select1st@U?$pair@$$CBW4EOpinionReactionType@@_N@std@@@3@U?$less@W4EOpinionReactionType@@@3@V?$allocator@U?$pair@$$CBW4EOpinionReactionType@@_N@std@@@3@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00451981, 23 bytes, thiscall; size TU
// Identity: COpinionSourceDef::ReactionFlag (+0x50, call 0x0045705E) and COpinionReactionMaskDef::ReactionEnabled (+0x3C, call 0x00456D05), both map<EOpinionReactionType, bool> in Ego_r.pdb. The 5-byte jump to this address behind the map constructor is ~map (ruling RC1), so the body is ~_Rb_tree.
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_TREE_CLEAR_OUTOFLINE
#define FABLE_RETAIL_OPINION_FILTER_PASS27   // enum EOpinionReactionType
#include "engine/EOpinionReactionType.h"
#include "stlport/fable_map.h"
namespace std {
template _Rb_tree<EOpinionReactionType, pair<EOpinionReactionType const, bool>, _Select1st<pair<EOpinionReactionType const, bool> >, less<EOpinionReactionType>, allocator<pair<EOpinionReactionType const, bool> > >::~_Rb_tree();
} // namespace std
