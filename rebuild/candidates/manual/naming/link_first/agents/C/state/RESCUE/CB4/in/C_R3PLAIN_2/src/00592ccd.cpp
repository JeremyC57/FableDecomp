// public: void __thiscall std::_List_base<struct std::pair<class NUISystem::CComponent *, class NUISystem::CComponent *>, class std::allocator<struct std::pair<class NUISystem::CComponent *, class NUISystem::CComponent *>>>::clear(void)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00592CCD.
// Leaf: ?clear@?$_List_base@U?$pair@PAVCComponent@NUISystem@@PAV12@@std@@V?$allocator@U?$pair@PAVCComponent@NUISystem@@PAV12@@std@@@2@@std@@QAEXXZ
#include "stlport/fable_containers.h"
namespace NUISystem { class CComponent; }
#pragma optimize("s", on)
template void std::_List_base<std::pair<NUISystem::CComponent *, NUISystem::CComponent *>, std::allocator<std::pair<NUISystem::CComponent *, NUISystem::CComponent *> > >::clear();
