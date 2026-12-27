// std::_List_base<LHNetworkLib::LSocketServer*>::~_List_base() -- frees all nodes, then the sentinel node
// Leaf: ??1?$_List_base@PAVLSocketServer@LHNetworkLib@@V?$allocator@PAVLSocketServer@LHNetworkLib@@@std@@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0090B750, 62 bytes.
// Name: STLport 4.6; the exit destructor 0x0122A230 jumps here for the static std::list<LHNetworkLib::LSocketServer*> LHNetworkLib::LSocketServer::ListOfSocketContainers 0x013BB664.
// Model: the shared stlport/fable_containers.h; the explicit instantiation makes the compiler write this one member.
#define FABLE_RETAIL_STLP_LIST
#include "fable_compiler.h"
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"

namespace LHNetworkLib { class LSocketServer; }
template std::_List_base<LHNetworkLib::LSocketServer*, std::allocator<LHNetworkLib::LSocketServer*> >::~_List_base();
