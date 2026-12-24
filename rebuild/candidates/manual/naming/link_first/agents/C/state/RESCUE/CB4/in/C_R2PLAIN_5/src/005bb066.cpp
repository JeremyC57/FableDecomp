// Leaf: ??0?$_Rb_tree@W4EClothingSuitPart@@U?$pair@$$CBW4EClothingSuitPart@@_N@std@@U?$_Select1st@U?$pair@$$CBW4EClothingSuitPart@@_N@std@@@3@U?$less@W4EClothingSuitPart@@@3@V?$allocator@U?$pair@$$CBW4EClothingSuitPart@@_N@std@@@3@@std@@QAE@ABU?$less@W4EClothingSuitPart@@@1@ABV?$allocator@U?$pair@$$CBW4EClothingSuitPart@@_N@std@@@1@@Z
// Body: the shared STLport template, explicit instantiation (form of the landed row 0x0042B72B of the same function)
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_MAP
#include "rebuild_abi.h"
#include "stlport/fable_map.h"
enum EClothingSuitPart;
template std::_Rb_tree<EClothingSuitPart, std::pair<EClothingSuitPart const, bool>, std::_Select1st<std::pair<EClothingSuitPart const, bool> >, std::less<EClothingSuitPart>, std::allocator<std::pair<EClothingSuitPart const, bool> > >::_Rb_tree(std::less<EClothingSuitPart> const&, std::allocator<std::pair<EClothingSuitPart const, bool> > const&);
