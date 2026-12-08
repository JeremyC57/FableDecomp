// std::_Rb_tree<long, pair<const long, NUISystem::CComponent*>, ...>::_Rb_tree(const less<long>&, const allocator_type&) -- STLport 4.6 tree
//   constructor: the base allocates the header node, then the count is zeroed and the header made an empty tree (colour red, no parent,
//   left / right to itself)
// Leaf: ??0?$_Rb_tree@JU?$pair@$$CBJPAVCComponent@NUISystem@@@std@@U?$_Select1st@U?$pair@$$CBJPAVCComponent@NUISystem@@@std@@@2@U?$less@J@2@V?$allocator@U?$pair@$$CBJPAVCComponent@NUISystem@@@std@@@2@@std@@QAE@ABU?$less@J@1@ABV?$allocator@U?$pair@$$CBJPAVCComponent@NUISystem@@@std@@@1@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00593A9D, 42 bytes, thiscall `ret 8`, /Os.
// Identity: the only caller is map<long,NUISystem::CComponent*>::map() 0x00593ED0 (respelt in this run), which passes its packed less /
//   allocator temporaries; the base constructor it calls is 0x005932EA (respelt in this run). The landed map<long,long> twin is 0x004DD287.
// Name: STLport 4.6 `_Rb_tree(const _Compare& __comp, const allocator_type& __a)` (`_tree.h`); a plain std:: spelling (agree_std, Q57-2:
//   no descriptive line). Was the made-up ?Queue_Init@ListNodeOwner_00593a9d@@QAEPAU1@KK@Z (catalog Queue_Init) over a row-local node model.
// Model: stlport/fable_map.h's STLport body, kept out of line as retail does (FABLE_RETAIL_STLP_TREE_CTOR_DTOR_OUTOFLINE); the base
//   constructor is not expanded in the size TU (call 0x005932EA).
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_CTOR_DTOR_OUTOFLINE
#define FABLE_RETAIL_STLP_TREE_DTOR_DECL_ONLY
#include "stlport/fable_map.h"
namespace NUISystem { class CComponent; }
template std::_Rb_tree<long, std::pair<const long, NUISystem::CComponent*>, std::_Select1st<std::pair<const long, NUISystem::CComponent*> >,
    std::less<long>, std::allocator<std::pair<const long, NUISystem::CComponent*> > >::_Rb_tree(const std::less<long>&,
    const std::allocator<std::pair<const long, NUISystem::CComponent*> >&);
