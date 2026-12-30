// list<CBoast>::erase(iterator first, iterator last) -- STLport range erase of a quest-boast list: unlink, destroy and free every node of [first, last); returns last
// Leaf: ?erase@?$list@VCBoast@CQuestManager@@V?$allocator@VCBoast@CQuestManager@@@std@@@std@@QAE?AU?$_List_iterator@VCBoast@CQuestManager@@U?$_Nonconst_traits@VCBoast@CQuestManager@@@std@@@2@U32@0@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005E90B0, 79 bytes (+ padding to 80), `ret 0Ch` (__fastcall: hidden result
//   iterator, first, last; `this` unused -- the malloc allocator is stateless).
// Element: CQuestManager::CBoast (Ego_r.pdb, 0x20 bytes at node+8: ID, Cost, Reward, CCharString ScriptName +0x14,
//   CWideString Text +0x18 / Title +0x1c, three bools, GroupIndex); the list is CTCQuestCompletionUI::Boasts.
// Callees: 0x0099B510 ~CWideString (twice), 0x0099EAE0 ~CCharString, 0x00BFEA14 free.
// Callers: list<CBoast>::operator= 0x005E9630 (the `first2 == last2` arm).
// Shape: STLport `while (first != last) erase(first++); return last;` with erase(position) inline: next/prev read, the
//   two links stored, the element's implicit destructor (Title, Text, ScriptName), then the node freed.
// Label correction: catalogued as `std_List_DestroyNodeRange`; the body is STLport `list::erase(first, last)`.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_ERASE_RANGE
#define FABLE_RETAIL_CQUESTMANAGER
#define FABLE_RETAIL_CQUESTMANAGER_OBJECTIVE
#include "engine/CQuestManager.h"
typedef std::list<CQuestManager::CBoast> CBoastList;
template CBoastList::iterator CBoastList::erase(CBoastList::iterator, CBoastList::iterator);
