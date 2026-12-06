// std::_Rb_tree<EOpinionReactionType, pair<EOpinionReactionType const, EOpinionTargetingConditionType>, ...>::operator=(const _Rb_tree&) -- STLport tree assignment: unless self-assigned, clear() (inline: _M_erase 0x0067a800 of the root, header relinked, count zeroed), zero the count, then either reset the header to an empty tree or _M_copy 0x0067d250 the source root under the header, walk leftmost / rightmost, copy the count
// Leaf: ??4?$_Rb_tree@W4EOpinionReactionType@@U?$pair@$$CBW4EOpinionReactionType@@W4EOpinionTargetingConditionType@@@std@@U?$_Select1st@U?$pair@$$CBW4EOpinionReactionType@@W4EOpinionTargetingConditionType@@@std@@@3@U?$less@W4EOpinionReactionType@@@3@V?$allocator@U?$pair@$$CBW4EOpinionReactionType@@W4EOpinionTargetingConditionType@@@std@@@3@@std@@QAEAAV01@ABV01@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0067D190, 178 bytes, speed TU (clear() expanded inline), thiscall `ret 4`.
// Identity: the COpinionReactionManagerDef map member's tree operator= (called from the def's implicit operator= 0x0067CE50 through the
//   map's inline `_M_t = x._M_t`); its callees are the landed STLport rows _M_erase 0x0067a800 and _M_copy 0x0067d250 of the same tree.
//   Descriptive-by-library (retail is STLport 4.6; both PDBs are Dinkumware builds, whose _Tree / map ??4 spellings name the same assignment).
// PRIORITY def25 (DEF25, rm): an explicit instantiation of stlport/fable_map.h operator= (FABLE_RETAIL_STLP_TREE_ASSIGN_BODY, the NF64 form
//   of 0x004E99AE / 0x0045DD2C) for the tree; was the stand-in `CRetailTree_0067d250::operator=` (bound ?Copy@ / ?Erase@CRetailTree_0067d250 and the
//   0x0067CE50 binder ??4CRetailTree_0067d250); 75 / 75 instructions.
#define FABLE_RETAIL_OPINION_STRENGTH_PASS26
#define FABLE_RETAIL_STLP_TREE_ASSIGN_BODY
#include "stlport/fable_map.h"
#include "engine/EOpinionReactionType.h"
#include "engine/EOpinionTargetingConditionType.h"
namespace std {
template _Rb_tree<EOpinionReactionType, pair<EOpinionReactionType const, EOpinionTargetingConditionType>, _Select1st<pair<EOpinionReactionType const, EOpinionTargetingConditionType> >, less<EOpinionReactionType>, allocator<pair<EOpinionReactionType const, EOpinionTargetingConditionType> > >& _Rb_tree<EOpinionReactionType, pair<EOpinionReactionType const, EOpinionTargetingConditionType>, _Select1st<pair<EOpinionReactionType const, EOpinionTargetingConditionType> >, less<EOpinionReactionType>, allocator<pair<EOpinionReactionType const, EOpinionTargetingConditionType> > >::operator=(const _Rb_tree<EOpinionReactionType, pair<EOpinionReactionType const, EOpinionTargetingConditionType>, _Select1st<pair<EOpinionReactionType const, EOpinionTargetingConditionType> >, less<EOpinionReactionType>, allocator<pair<EOpinionReactionType const, EOpinionTargetingConditionType> > >&);
}
