// std::_List_base<LHNetworkLib::DatagrammPacket*, std::allocator<LHNetworkLib::DatagrammPacket* > >::~_List_base() -- STLport 4.6 list base destructor: free every node, then the sentinel
// Leaf: ??1?$_List_base@PAUDatagrammPacket@LHNetworkLib@@V?$allocator@PAUDatagrammPacket@LHNetworkLib@@@std@@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0090B7D0, 62 bytes, thiscall.
// Element type: LSocketServer::ListOfUDPDatagramms; called by ~LSocketServer 0x0090AA40.
// Model: explicit instantiation of the shared header (as the landed 0x00436900).
#define FABLE_RETAIL_STLP_LIST
#include "stlport/fable_containers.h"
namespace LHNetworkLib { struct DatagrammPacket; }
template std::_List_base<LHNetworkLib::DatagrammPacket*, std::allocator<LHNetworkLib::DatagrammPacket* > >::~_List_base();
