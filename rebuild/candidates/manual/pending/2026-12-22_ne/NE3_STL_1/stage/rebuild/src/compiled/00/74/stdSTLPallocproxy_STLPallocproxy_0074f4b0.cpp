// std::_STLP_alloc_proxy<std::pair<long, CCharString>*, std::pair<long, CCharString>, ...>::_STLP_alloc_proxy(const allocator&, pointer)
// Leaf: ??0?$_STLP_alloc_proxy@PAU?$pair@JVCCharString@@@std@@U12@V?$allocator@U?$pair@JVCCharString@@@std@@@2@@std@@QAE@ABV?$allocator@U?$pair@JVCCharString@@@std@@@1@PAU?$pair@JVCCharString@@@1@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0074F4B0.
// Identity: caller CHeroBoastsScript::Main 0x00CE1AF0 binds the _STLP_alloc_proxy constructor on pair<long,CCharString>.
// Form of the landed 0x004502EB.
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#include "stlport/fable_containers.h"
typedef std::pair<long, CCharString> CEntry;
template std::_STLP_alloc_proxy<CEntry*, CEntry, std::allocator<CEntry> >::_STLP_alloc_proxy(const std::allocator<CEntry>&, CEntry*);
