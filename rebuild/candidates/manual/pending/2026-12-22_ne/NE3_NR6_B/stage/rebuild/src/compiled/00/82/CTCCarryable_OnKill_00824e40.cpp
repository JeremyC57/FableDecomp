// std::_Rb_tree<unsigned __int64, unsigned __int64, _Identity<unsigned __int64>, ..>::clear() -- STLport 4.6 _tree.h
// Leaf: ?clear@?$_Rb_tree@_K_KU?$_Identity@_K@std@@U?$less@_K@2@V?$allocator@_K@2@@std@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00824E40.
// Name (descriptive): the clear body of the tree whose _M_erase is 0x00824830 (CScriptedMapBrush's ThingsToDelete / ThingsToAdd,
//   set<unsigned __int64>). Its byte-identical twin 0x0082F310 is taken as set::clear: the lower address is the tree's, as in the landed
//   ~_Rb_tree / ~map pairs. No caller in retail.
#define FABLE_RETAIL_STLP_TREE_MERASE_NOINLINE
#include "stlport/fable_map.h"

template void std::_Rb_tree<unsigned __int64, unsigned __int64, std::_Identity<unsigned __int64>, std::less<unsigned __int64>, std::allocator<unsigned __int64> >::clear();
