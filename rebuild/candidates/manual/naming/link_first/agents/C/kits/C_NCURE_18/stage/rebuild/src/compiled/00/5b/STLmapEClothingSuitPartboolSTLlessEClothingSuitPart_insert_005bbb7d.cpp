// std::map<EClothingSuitPart, bool>::insert(iterator position, const value_type& value) -- the insert with a hint: hands both on to the tree's insert_unique(position, value) and returns its iterator
// Leaf: ?insert@?$map@W4EClothingSuitPart@@_NU?$less@W4EClothingSuitPart@@@std@@V?$allocator@U?$pair@$$CBW4EClothingSuitPart@@_N@std@@@3@@std@@QAE?AU?$_Rb_tree_iterator@U?$pair@$$CBW4EClothingSuitPart@@_N@std@@U?$_Nonconst_traits@U?$pair@$$CBW4EClothingSuitPart@@_N@std@@@2@@2@U32@ABU?$pair@$$CBW4EClothingSuitPart@@_N@2@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005BBB7D, 29 bytes, size TU, thiscall `ret 0Ch` (hidden result, position, value). Its only caller is map<EClothingSuitPart, bool>::operator[] 0x005BBC4E.
// Callees: _Rb_tree::insert_unique(iterator, const value_type&) 0x005BB85A.
// STLport 4.6 _map.h.
#pragma optimize("s", on)
#include "engine/EClothingSuitPart.h"
#include "stlport/fable_map.h"
template std::map<EClothingSuitPart, bool>::iterator std::map<EClothingSuitPart, bool>::insert(iterator, const value_type&);
