// std::_Rb_tree<EUISpellCategory, pair<const EUISpellCategory, CComponent*> >::_M_create_node(const value_type&) -- STLport 4.6: allocate the 24-byte node and copy the pair to +0x10
// Leaf: ?_M_create_node@?$_Rb_tree@W4EUISpellCategory@CTCInventoryAbilities@@U?$pair@$$CBW4EUISpellCategory@CTCInventoryAbilities@@PAVCComponent@NUISystem@@@std@@U?$_Select1st@U?$pair@$$CBW4EUISpellCategory@CTCInventoryAbilities@@PAVCComponent@NUISystem@@@std@@@4@U?$less@W4EUISpellCategory@CTCInventoryAbilities@@@4@V?$allocator@U?$pair@$$CBW4EUISpellCategory@CTCInventoryAbilities@@PAVCComponent@NUISystem@@@std@@@4@@std@@IAEPAU?$_Rb_tree_node@U?$pair@$$CBW4EUISpellCategory@CTCInventoryAbilities@@PAVCComponent@NUISystem@@@std@@@2@ABU?$pair@$$CBW4EUISpellCategory@CTCInventoryAbilities@@PAVCComponent@NUISystem@@@2@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005F8C1F, 124 bytes.
// Caller: _M_insert 0x005F915D of the same tree. Callee: malloc 0x00BFEA0E. Unit in size mode.
#include "fable_compiler.h"
#define FABLE_RETAIL_QUICK_MENU_PAIR_CONSTRUCT_PASS27   // _Construct expanded in place (0x005F8C27)
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_MAP_ORIGINAL_INSERT_BODY
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYABILITIES
#define FABLE_RETAIL_CTCINVENTORYABILITIES_MAGIC
namespace NUISystem { class CComponent; }
#include "stlport/fable_map.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/CTCInventoryAbilities.h"
typedef std::pair<const CTCInventoryAbilities::EUISpellCategory, NUISystem::CComponent*> TValue;
typedef std::_Rb_tree<CTCInventoryAbilities::EUISpellCategory, TValue, std::_Select1st<TValue>, std::less<CTCInventoryAbilities::EUISpellCategory>, std::allocator<TValue> > TTree;
#ifdef _MSC_VER
#pragma optimize("s", on)
#endif
template std::_Rb_tree_node<TValue>* TTree::_M_create_node(const TValue&);
