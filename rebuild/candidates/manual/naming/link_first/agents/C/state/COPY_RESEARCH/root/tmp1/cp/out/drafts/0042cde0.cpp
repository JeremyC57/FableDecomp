// std::_Rb_tree::erase(const key_type& __x) -- (map<NUISystem::CComponent*, NUISystem::CComponent*>) STLport erase by key: count the equal_range with distance, erase that range, return the count
// Leaf: ?erase@?$_Rb_tree@
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0042CDE0, 73 bytes (size-optimised TU, ebp frame), thiscall, `ret 4`.
// Identity: std::_Rb_tree<...>::erase(const key_type&) of map<NUISystem::CComponent*, NUISystem::CComponent*> -- proven; evidence: it calls this tree's own equal_range
//   0x0042C058 and erase(iterator, iterator) 0x0042B854 (landed G014 row of this chunk; CTCInventoryTrade::ItemBuyLists / ItemSellLists), whose tree type carries the member evidence (NOTES of those rows).
//   Family G053 (7 tree erase-by-key bodies; the catalogue's "_global::CompareAndCountAllocations" is a propagated / descriptive label).
// Callees: equal_range(k) 0x0042C058 (pair returned through the hidden pointer), __distance(first, last, const
//   input_iterator_tag&) 0x0042A8BD (cdecl, out of line in this size-optimised TU), erase(iterator, iterator) 0x0042B854.
// Shape: STLport 4.6 _tree.h verbatim; the bidirectional tag temporary lives in a byte of the dead key argument slot (it
//   has a user constructor, so nothing is stored), and the caller pops only 8 bytes of the distance call and reuses the
//   third slot for the first by-value iterator argument of erase(first, last) (the iterator's user copy constructor).
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_LIST_SIZE_DISTANCE
#define FABLE_RETAIL_STLP_TREE_ERASE
#define FABLE_RETAIL_STLP_TREE_ERASE_KEY
#define FABLE_RETAIL_STLP_TREE_ERASE_KEY_DISTANCE
#define FABLE_RETAIL_STLP_TREE_POSTINC
#include "stlport/fable_containers.h"
#include "stlport/fable_map.h"
#pragma optimize("s", on)       // after the headers: their inline iterator operators (0x0041C830) are SPEED code in Fable.exe
namespace NUISystem { class CComponent; class CList; }
namespace std {
typedef NUISystem::CComponent* _TreeKey;
typedef pair<NUISystem::CComponent* const, NUISystem::CComponent*> _TreeValue;
typedef allocator<_TreeValue> _TreeAlloc;
typedef _Rb_tree<_TreeKey, _TreeValue, _Select1st<_TreeValue>, less<_TreeKey>, _TreeAlloc> _ComponentTree;
typedef _ComponentTree::iterator _ComponentIterator;
template<> pair<_ComponentIterator, _ComponentIterator> _Rb_tree<_TreeKey, _TreeValue, _Select1st<_TreeValue>, less<_TreeKey>, _TreeAlloc>::equal_range(const _TreeKey&);   // 0x0042C058
template<> void _Rb_tree<_TreeKey, _TreeValue, _Select1st<_TreeValue>, less<_TreeKey>, _TreeAlloc>::erase(_ComponentIterator, _ComponentIterator);                       // 0x0042B854
template size_t _Rb_tree<_TreeKey, _TreeValue, _Select1st<_TreeValue>, less<_TreeKey>, _TreeAlloc>::erase(const _TreeKey&);
}
