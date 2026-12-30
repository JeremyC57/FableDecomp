// list<CBoast>::operator=(const list& x) -- STLport list assignment of quest boasts: assign element-wise over the common prefix, then erase this list's surplus or insert x's remainder
// Leaf: ??4?$list@VCBoast@CQuestManager@@V?$allocator@VCBoast@CQuestManager@@@std@@@std@@QAEAAV01@ABV01@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005E9630, 224 bytes, `ret 4` (__fastcall), returns this.
// Element: CQuestManager::CBoast (Ego_r.pdb, 0x20 bytes at node+8; see 0x005E90B0); the list is
//   CTCQuestCompletionUI::Boasts (copied from the quest manager's boast list in CTCQuestCompletionUI::Activate 0x005E4430).
// Callees: 0x0099EFB0 CCharString::operator=, 0x0099B7D0 CWideString::operator= (twice), 0x005E90B0
//   erase(first, last), 0x005E9280 _M_insert_dispatch(pos, first, last, __false_type).
// Shape: STLport `if (this != &x) { first1 = begin(); last1 = end(); first2 = x.begin(); last2 = x.end();
//   while (first1 != last1 && first2 != last2) *first1++ = *first2++; if (first2 == last2) erase(first1, last1);
//   else insert(last1, first2, last2); } return *this;` -- the element's implicit operator= inline; the by-value iterator
//   arguments are built in place at esp (iterator's user copy ctor) while the const_iterators are plain pushes (the
//   STLport `_List_iterator(const iterator&)` is only a converting ctor for them); erase's discarded result
//   and the range insert's __false_type tag are homed in x's
//   argument slot.
// Label correction: catalogued as `std_List_Swap`; the body is STLport `list::operator=`.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_ASSIGN_BODY
#define FABLE_RETAIL_STLP_LIST_INSERT_DISPATCH_DECL_PASS33
#define FABLE_RETAIL_CQUESTMANAGER
#define FABLE_RETAIL_CQUESTMANAGER_OBJECTIVE
#include "engine/CQuestManager.h"
typedef std::list<CQuestManager::CBoast> CBoastList;
extern template CBoastList::iterator CBoastList::erase(CBoastList::iterator, CBoastList::iterator);   // 0x005E90B0
template CBoastList& CBoastList::operator=(const CBoastList&);
