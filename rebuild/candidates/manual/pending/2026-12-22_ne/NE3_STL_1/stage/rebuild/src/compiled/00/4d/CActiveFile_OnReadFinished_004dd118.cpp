// std::_Rb_tree<EQuestCardPrerequisite, std::pair<const EQuestCardPrerequisite, long>, ...>::~_Rb_tree() -- clear, free the head node
// Leaf: ??1?$_Rb_tree@W4EQuestCardPrerequisite@@U?$pair@$$CBW4EQuestCardPrerequisite@@J@std@@U?$_Select1st@U?$pair@$$CBW4EQuestCardPrerequisite@@J@std@@@3@U?$less@W4EQuestCardPrerequisite@@@3@V?$allocator@U?$pair@$$CBW4EQuestCardPrerequisite@@J@std@@@3@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004DD118.
// Identity: ~CQuestCardDef 0x004E2365 calls it for member Prerequisites, map<EQuestCardPrerequisite,long> in Ego_r.pdb.
// Form of the landed 0x004DD52B.
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_TREE_CLEAR_OUTOFLINE
#include "stlport/fable_map.h"
enum EQuestCardPrerequisite;
typedef std::pair<const EQuestCardPrerequisite, long> CPrerequisite;
template std::_Rb_tree<EQuestCardPrerequisite, CPrerequisite, std::_Select1st<CPrerequisite>, std::less<EQuestCardPrerequisite>, std::allocator<CPrerequisite> >::~_Rb_tree();
