// std::_List_base<const CThing*, std::allocator<const CThing*> >::_List_base(const std::allocator<const CThing*>&) -- STLport 4.6 _list.h: allocate the sentinel node and close it on itself
// Leaf: ??0?$_List_base@PBVCThing@@V?$allocator@PBVCThing@@@std@@@std@@QAE@ABV?$allocator@PBVCThing@@@1@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00615520, 32 bytes, thiscall, `ret 4` (the allocator argument is never read).
// Identity: retail calls it twice, both in NPlayerGui::CDrawMiniMap::UpdateRegionExitNames 0x0064DD9A (0x0064DDDA, 0x0064DEB7), for its local lists of const CThing*;
//   the destructor of the same base stands next to it at 0x00615540.
// Callee: malloc 0x00BFEA0E (the 12-byte node).
#define FABLE_RETAIL_STLP_LIST
#include "stlport/fable_containers.h"
class CThing;
template std::_List_base<const CThing*, std::allocator<const CThing*> >::_List_base(const std::allocator<const CThing*>&);
