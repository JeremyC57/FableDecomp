// Leaf: ??0?$_Rb_tree@KU?$pair@$$CBKK@std@@U?$_Select1st@U?$pair@$$CBKK@std@@@2@U?$less@K@2@V?$allocator@U?$pair@$$CBKK@std@@@2@@std@@QAE@ABU?$less@K@1@ABV?$allocator@U?$pair@$$CBKK@std@@@1@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004301C9.
// Form: as row 0x004DD287 (the same template function), shared headers.
// Flags: /O2 /Oy /W3
#ifdef _MSC_VER
#pragma optimize("s",on)
#endif
#define FABLE_RETAIL_STLP_MAP
#include "fable_compiler.h"
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "stlport/fable_map.h"
template std::_Rb_tree<unsigned long, std::pair<unsigned long const, unsigned long>, std::_Select1st<std::pair<unsigned long const, unsigned long> >, std::less<unsigned long>, std::allocator<std::pair<unsigned long const, unsigned long> > >::_Rb_tree(std::less<unsigned long> const &, std::allocator<std::pair<unsigned long const, unsigned long> > const &);
