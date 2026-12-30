// list<CBoast>::_M_insert_dispatch(iterator pos, const_iterator first, const_iterator last, const __false_type&) -- STLport range insert of quest boasts: copy every element of [first, last) into a new node linked in before pos
// Leaf: ??$_M_insert_dispatch@U?$_List_iterator@VCBoast@CQuestManager@@U?$_Const_traits@VCBoast@CQuestManager@@@std@@@std@@@?$list@VCBoast@CQuestManager@@V?$allocator@VCBoast@CQuestManager@@@std@@@std@@QAEXU?$_List_iterator@VCBoast@CQuestManager@@U?$_Nonconst_traits@VCBoast@CQuestManager@@@std@@@1@U?$_List_iterator@VCBoast@CQuestManager@@U?$_Const_traits@VCBoast@CQuestManager@@@std@@@1@1ABU__false_type@1@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005E9280, 146 bytes (+ padding to 160), `ret 10h` (__fastcall: the three
//   iterators by value and the tag reference; `this` unused -- the malloc allocator is stateless).
// Element: CQuestManager::CBoast (Ego_r.pdb, 0x20 bytes at node+8; see 0x005E90B0); the list is
//   CTCQuestCompletionUI::Boasts.
// Callees: 0x00BFEA0E malloc(0x28), 0x0099EC30 CCharString copy ctor, 0x0099B720 CWideString copy ctor (twice).
// Callers: list<CBoast>::operator= 0x005E9630 (the `first1 == last1` arm, through the inline range insert), 0x005E9608.
// Shape: STLport `for (; first != last; ++first) insert(pos, *first);` with insert(pos, x) and _M_create_node inline:
//   malloc through allocator::allocate(1), the null-checked placement copy at node+8 (the element's implicit copy
//   constructor), then the STLport 4.6 link with `p = n->_M_prev` read into a named local first (VC then stores
//   tmp->prev before tmp->next, as retail; the 4.0 `pos._M_node->_M_prev` re-reads give the opposite order); the position
//   node is hoisted into ebp, `last` is re-read from its argument slot each pass.
// Label correction: catalogued as `std_List_CloneNodeRange`; the body is STLport `list::_M_insert_dispatch`.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_ASSIGN_BODY
#define FABLE_RETAIL_CQUESTMANAGER
#define FABLE_RETAIL_CQUESTMANAGER_OBJECTIVE
#include "engine/CQuestManager.h"
typedef std::list<CQuestManager::CBoast> CBoastList;
// the copy constructor (0x004B73A0) member by member: Fable.exe expands it here
inline CQuestManager::CBoast::CBoast(const CBoast& other)
    : ID(other.ID), Cost(other.Cost), Reward(other.Reward), ScriptName(other.ScriptName), Text(other.Text), Title(other.Title),
      Evil(other.Evil), Failed(other.Failed), Completed(other.Completed), GroupIndex(other.GroupIndex) { }
template void CBoastList::_M_insert_dispatch(CBoastList::iterator, CBoastList::const_iterator, CBoastList::const_iterator, const std::__false_type&);
