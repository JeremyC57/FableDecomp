// std::_List_base<CThingMarker*, std::allocator<CThingMarker* > >::~_List_base() -- STLport 4.6 list base destructor: free every node, then the sentinel
// Leaf: ??1?$_List_base@PAVCThingMarker@@V?$allocator@PAVCThingMarker@@@std@@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x006153C0, 62 bytes, thiscall.
// Element type: the local list of CTCInventoryMap::TeleportHeroToGuild 0x005FBD90, which calls it.
// Model: explicit instantiation of the shared header (as the landed 0x00436900).
#define FABLE_RETAIL_STLP_LIST
#include "stlport/fable_containers.h"
class CThingMarker;
template std::_List_base<CThingMarker*, std::allocator<CThingMarker* > >::~_List_base();
