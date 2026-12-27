// std::map<NUISystem::CComponent*, NUISystem::CComponent*>::map() -- STLport default constructor: an empty compare and allocator, passed to the tree constructor 0x005B21CA
// Leaf: ??0?$map@PAVCComponent@NUISystem@@PAV12@U?$less@PAVCComponent@NUISystem@@@std@@V?$allocator@U?$pair@QAVCComponent@NUISystem@@PAV12@@std@@@4@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005B2747, 25 bytes, built for size. Name: FableWin.pdb 0x0234E9CB (tc_inventory_trade.obj).
// Identity: CTCInventoryTrade::CTCInventoryTrade 0x0059EB0C calls it at 0x0059EC11 and 0x0059EC1C for its members ItemBuyLists, ItemSellLists, and nothing else does.
// Unit: the tree constructor 0x005B21CA and the tree's base constructor 0x005B1CE5 are instantiated here too; their rows include this file.
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_CTOR_DTOR_OUTOFLINE
#include "fable_string.h"
#include "stlport/fable_map.h"
namespace NUISystem { class CComponent; class CList; }

typedef std::pair<NUISystem::CComponent* const, NUISystem::CComponent* > Entry;
typedef std::allocator<Entry> Alloc;
typedef std::less<NUISystem::CComponent*> Order;

template std::_Rb_tree_base<Entry, Alloc>::_Rb_tree_base(const Alloc&);
template std::_Rb_tree<NUISystem::CComponent*, Entry, std::_Select1st<Entry>, Order, Alloc>::_Rb_tree(const Order&, const Alloc&);
template std::map<NUISystem::CComponent*, NUISystem::CComponent*, Order, Alloc>::map();
