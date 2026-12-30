// std::list<LHNetworkLib::LSocket*>::remove -- erases every node with the value
// Leaf: ?remove@?$list@PAVLSocket@LHNetworkLib@@V?$allocator@PAVLSocket@LHNetworkLib@@@std@@@std@@QAEXABQAVLSocket@LHNetworkLib@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0090B8E0, 54 bytes, thiscall, `ret 4`.
// Identity (probable): callers LSocketServer::CloseSocket 0x0090AA10 and GetAcceptedConnectionsOnSocket 0x0090AC50; the stand-in binding ?remove@?$list@PAVLSocket@@@@QAEXABQAVLSocket@@@Z names the element.
// Callee: free 0x00BFEA14 (the node; the pointer element has a trivial destructor).
// Shape (family K114, representative 0x004C3460): the landed list<CCountedPointer<..>>::remove 0x004BA390 with a pointer element:
//   `value` re-read through its reference every trip, the unlink, the node freed.
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_REMOVE_NOINLINE
#include "stlport/fable_containers.h"
namespace LHNetworkLib { class LSocket; }
template void std::list<LHNetworkLib::LSocket*>::remove(LHNetworkLib::LSocket* const&);
