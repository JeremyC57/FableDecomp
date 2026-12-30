// std::map<CTCInventoryAbilities::EUISpellCategory, NUISystem::CComponent*>::insert(iterator position, const value_type& x) -- STLport 4.6 hinted insert (stlport/fable_map.h)
// Leaf: ?insert@?$map@W4EUISpellCategory@CTCInventoryAbilities@@PAVCComponent@NUISystem@@U?$less@W4EUISpellCategory@CTCInventoryAbilities@@@std@@V?$allocator@U?$pair@$$CBW4EUISpellCategory@CTCInventoryAbilities@@PAVCComponent@NUISystem@@@std@@@6@@std@@QAE?AU?$_Rb_tree_iterator@U?$pair@$$CBW4EUISpellCategory@CTCInventoryAbilities@@PAVCComponent@NUISystem@@@std@@U?$_Nonconst_traits@U?$pair@$$CBW4EUISpellCategory@CTCInventoryAbilities@@PAVCComponent@NUISystem@@@std@@@2@@2@U32@ABU?$pair@$$CBW4EUISpellCategory@CTCInventoryAbilities@@PAVCComponent@NUISystem@@@2@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x005F9C88, 29 bytes (`ret 0Ch`: the hidden result, the position, the pair).
// Caller: the map's operator[] 0x005F9E60. Callee: _Rb_tree::insert_unique(iterator, const value_type&) 0x005F9714. The twin for EHeroAbility is 0x005F9CA5.
#pragma optimize("s", on)
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYABILITIES
#define FABLE_RETAIL_CTCINVENTORYABILITIES_MAGIC
#define FABLE_RETAIL_STLP_MAP
#include "fable_string.h"
#include "engine/CTCInventoryAbilities.h"
#include "stlport/fable_map.h"
namespace NUISystem { class CComponent; }
typedef std::map<CTCInventoryAbilities::EUISpellCategory, NUISystem::CComponent*> CSpellCategoryMap;
template CSpellCategoryMap::iterator CSpellCategoryMap::insert(CSpellCategoryMap::iterator, const CSpellCategoryMap::value_type&);
