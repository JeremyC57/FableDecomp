// std::_Rb_tree<CHeroLogBook::CHeroLogBookEntry::ECategory, ..>::_M_clone_node(node) -- STLport _Rb_tree node clone for map<ECategory, vector<CHeroLogBookEntry> >: allocate a node, copy-construct the value, copy the colour and clear both children
// Leaf: ?_M_clone_node@?$_Rb_tree@W4ECategory@CHeroLogBookEntry@CHeroLogBook@@U?$pair@$$CBW4ECategory@CHeroLogBookEntry@CHeroLogBook@@V?$vector@VCHeroLogBookEntry@CHeroLogBook@@V?$allocator@VCHeroLogBookEntry@CHeroLogBook@@@std@@@std@@@std@@U?$_Select1st@U?$pair@$$CBW4ECategory@CHeroLogBookEntry@CHeroLogBook@@V?$vector@VCHeroLogBookEntry@CHeroLogBook@@V?$allocator@VCHeroLogBookEntry@CHeroLogBook@@@std@@@std@@@std@@@5@U?$less@W4ECategory@CHeroLogBookEntry@CHeroLogBook@@@5@V?$allocator@U?$pair@$$CBW4ECategory@CHeroLogBookEntry@CHeroLogBook@@V?$vector@VCHeroLogBookEntry@CHeroLogBook@@V?$allocator@VCHeroLogBookEntry@CHeroLogBook@@@std@@@std@@@std@@@5@@std@@IAEPAU?$_Rb_tree_node@U?$pair@$$CBW4ECategory@CHeroLogBookEntry@CHeroLogBook@@V?$vector@VCHeroLogBookEntry@CHeroLogBook@@V?$allocator@VCHeroLogBookEntry@CHeroLogBook@@@std@@@std@@@std@@@2@PAU32@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00619950, 67 bytes, `ret 4`. Callees: malloc 0x00BFEA0E (the 0x20-byte node:
// 0x10 links + the 4-byte key + a 12-byte STLport vector), the vector copy constructor 0x0047BB90.
// Unreferenced in the image (recovered from a mis-cut catalog row); `this` (the tree) is not read.
// Shape: STLport `_M_clone_node(x) { tmp = _M_create_node(x->_M_value_field); tmp->_M_color = x->_M_color;
// tmp->_M_left = 0; tmp->_M_right = 0; return tmp; }` -- _M_create_node is malloc plus the placement-new
// construct under its null test; the pair's memberwise copy ctor stores the key before the vector copy.
// Identity: the caller-side tree is that of _M_copy 0x00619A10 (the hero log book entries by category); the vector copy 0x0047BB90 is that element's.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_MCOPY_BODY
#include "fable_string.h"
#include "stlport/fable_map.h"
#include "engine/CHeroLogBook.h"
typedef CHeroLogBook::CHeroLogBookEntry TEntry;
extern template std::vector<TEntry>::vector(const std::vector<TEntry>& x);   // 0x0047BB90
typedef std::pair<const TEntry::ECategory, std::vector<TEntry> > TValue;
template std::_Rb_tree_node<TValue>* std::_Rb_tree<TEntry::ECategory, TValue, std::_Select1st<TValue>, std::less<TEntry::ECategory>, std::allocator<TValue> >::_M_clone_node(std::_Rb_tree_node<TValue>*);
