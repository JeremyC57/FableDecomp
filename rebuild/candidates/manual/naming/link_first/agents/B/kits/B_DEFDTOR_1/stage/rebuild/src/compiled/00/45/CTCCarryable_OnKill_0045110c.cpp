// std::_Rb_tree<EOpinionReactionType, pair<EOpinionReactionType const, bool>, _Select1st<..>, less<EOpinionReactionType>, allocator<..> >::clear()
// Leaf: ?clear@?$_Rb_tree@W4EOpinionReactionType@@U?$pair@$$CBW4EOpinionReactionType@@_N@std@@U?$_Select1st@U?$pair@$$CBW4EOpinionReactionType@@_N@std@@@3@U?$less@W4EOpinionReactionType@@@3@V?$allocator@U?$pair@$$CBW4EOpinionReactionType@@_N@std@@@3@@std@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0045110C, 41 bytes, thiscall; size TU; callee _M_erase 0x004507FB of the same tree (landed under that name)
// Identity: the landed callers 0x0045DD2C (_Rb_tree::operator=) and 0x0045DF5E (GFSerialiseMapBinaryIn<bool, EOpinionReactionType>) bind this
//   address under exactly this name; the third caller is ~_Rb_tree 0x00451981 (COpinionSourceDef::ReactionFlag, map<EOpinionReactionType, bool>
//   in Ego_r.pdb). Was the stand-in CTCCarryable_OnKill.
// Model: the text of the landed 0x004511F3 (the same member of map<EOpinion, float>) with the other key and value type.
#define FABLE_RETAIL_STLP_TREE_ASSIGN_BODY
#include "stlport/fable_map.h"
#define FABLE_RETAIL_OPINION_FILTER_PASS27   // enum EOpinionReactionType
#include "engine/EOpinionReactionType.h"

#pragma optimize("s", on)
template void std::_Rb_tree<EOpinionReactionType, std::pair<EOpinionReactionType const, bool>, std::_Select1st<std::pair<EOpinionReactionType const, bool> >, std::less<EOpinionReactionType>, std::allocator<std::pair<EOpinionReactionType const, bool> > >::clear();
