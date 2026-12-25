// std::_Rb_tree of map<EQuakeLength, float>: _Rb_tree(const less&, const allocator_type&) -- STLport 4.6 tree constructor:
//   _Rb_tree_base(alloc) allocates the header, then count 0, header red, no parent, linked to itself
// Leaf: ??0?$_Rb_tree@W4EQuakeLength@@U?$pair@$$CBW4EQuakeLength@@M@std@@U?$_Select1st@U?$pair@$$CBW4EQuakeLength@@M@std@@@3@U?$less@W4EQuakeLength@@@3@V?$allocator@U?$pair@$$CBW4EQuakeLength@@M@std@@@3@@std@@QAE@ABU?$less@W4EQuakeLength@@@1@ABV?$allocator@U?$pair@$$CBW4EQuakeLength@@M@std@@@1@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004DD5C4, 42 bytes, thiscall, `ret 8`, /Os.
// Type: called by map<EQuakeLength, float>::map() 0x004DFAE3; see there.
// Name: STLport 4.6 _tree.h `_Rb_tree(const _Compare& __comp, const allocator_type& __a)`.
// Callee: the base constructor 0x004DBCFD.
// Model: the landed 0x00451A9C form.
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_CTOR_DTOR_OUTOFLINE
#define FABLE_RETAIL_STLP_TREE_DTOR_DECL_ONLY
#include "stlport/fable_map.h"
enum EQuakeLength;
template std::_Rb_tree<EQuakeLength, std::pair<EQuakeLength const, float>, std::_Select1st<std::pair<EQuakeLength const, float> >, std::less<EQuakeLength>, std::allocator<std::pair<EQuakeLength const, float> > >::_Rb_tree(
    const std::less<EQuakeLength>&, const std::allocator<std::pair<EQuakeLength const, float> >&);
