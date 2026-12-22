// std::_List_base<NUISystem::CHoverable*, std::allocator<NUISystem::CHoverable*> >::~_List_base() -- STLport 4.6 list base destructor: free every node, then the sentinel
// Leaf: ??1?$_List_base@PAVCHoverable@NUISystem@@V?$allocator@PAVCHoverable@NUISystem@@@std@@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0055C300, 62 bytes, thiscall. The 5-byte jump to it at 0x0055C3B0 is ~list.
// Element type: the static NUISystem::CHoverable::GAlreadyHovered 0x013B8AD4 and its copy in UpdateHovering 0x0055BF10.
// Model: explicit instantiation of the shared header (as the landed 0x006F09D0).
#define FABLE_RETAIL_STLP_LIST
#include "stlport/fable_containers.h"
namespace NUISystem { class CHoverable; }
template std::_List_base<NUISystem::CHoverable*, std::allocator<NUISystem::CHoverable*> >::~_List_base();
