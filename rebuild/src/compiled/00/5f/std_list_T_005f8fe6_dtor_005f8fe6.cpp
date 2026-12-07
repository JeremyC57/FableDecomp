// std::_Rb_tree<CTCInventoryAbilities::EUISpellCategory, pair<const EUISpellCategory, NUISystem::CComponent*>, _Select1st<..>, less<..>,
//   allocator<..> >::~_Rb_tree() -- clear every node (out-of-line _Rb_tree::clear 0x005F8890), then free the header node (the null-tested
//   free): the destructor of CTCInventoryAbilities::CategoriesLists (map<EUISpellCategory, NUISystem::CComponent*>, +0x194; ~CTCInventoryAbilities
//   0x005F3CFE).
// Leaf: ??1?$_Rb_tree@W4EUISpellCategory@CTCInventoryAbilities@@U?$pair@$$CBW4EUISpellCategory@CTCInventoryAbilities@@PAVCComponent@NUISystem@@@std@@U?$_Select1st@U?$pair@$$CBW4EUISpellCategory@CTCInventoryAbilities@@PAVCComponent@NUISystem@@@std@@@4@U?$less@W4EUISpellCategory@CTCInventoryAbilities@@@4@V?$allocator@U?$pair@$$CBW4EUISpellCategory@CTCInventoryAbilities@@PAVCComponent@NUISystem@@@std@@@4@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x005F8FE6, 23 bytes: `push esi ; mov esi,ecx ; call 0x005F8890 ; mov esi,[esi] ; test esi,esi ; je ;
//   push esi ; call free ; pop ecx` (size-optimised TU).
// Respell (agent DEF39, 2026-12-07, the 0x005F3CFE dtor): the 0x00579616 / 0x005796AB recipe on stlport/fable_map.h with the map's key enum from
//   engine/CTCInventoryAbilities.h (_MAGIC; the landed map ctor 0x005F9452's form); was the descriptive stand-in std::list_T_005f8fe6::~list_T_005f8fe6.
//   Spelling by template structure (std::); the clear() it calls is the spelling the landed 0x005F1B10 binds at 0x005F8890.
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_CLEAR_OUTOFLINE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYABILITIES
#define FABLE_RETAIL_CTCINVENTORYABILITIES_MAGIC
#include "rebuild_abi.h"
#include "stlport/fable_map.h"
#include "engine/CTCInventoryAbilities.h"
namespace std {
template _Rb_tree<CTCInventoryAbilities::EUISpellCategory, pair<CTCInventoryAbilities::EUISpellCategory const, NUISystem::CComponent*>, _Select1st<pair<CTCInventoryAbilities::EUISpellCategory const, NUISystem::CComponent*> >, less<CTCInventoryAbilities::EUISpellCategory>, allocator<pair<CTCInventoryAbilities::EUISpellCategory const, NUISystem::CComponent*> > >::~_Rb_tree();
} // namespace std
