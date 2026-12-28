// LHNetworkLib::LSocket::TryToSendDataFromQueue() -- send what waits in the queue if the socket takes it
// Leaf: ?TryToSendDataFromQueue@LSocket@LHNetworkLib@@AAE_NXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x008F8440. Name: FableWin.pdb and Ego_r.pdb.
// Callees: IsWriteable 0x008F82E0, send (WSOCK32), vector<char>::erase 0x0040F390.
#define FABLE_RETAIL_LSOCKET_SEND_PASS23
#define FABLE_RETAIL_LSOCKET_THINK
#include "rebuild_abi.h"
extern "C" __declspec(dllimport) int __stdcall send(unsigned int s, const char* buf, int len, int flags);   // WSOCK32 #19
#include "engine/LSocket.h"
namespace LHNetworkLib {
bool LSocket::TryToSendDataFromQueue()
{
    int sent = 0;
    if (SendOutputQueue.size() != 0 && Socket != (unsigned int)-1) {
        if (IsWriteable(0)) {
            sent = send(Socket, &*SendOutputQueue.begin(), SendOutputQueue.size(), 0);
            if (sent == -1)
                return false;
        }
        SendOutputQueue.erase(SendOutputQueue.begin() + sent, SendOutputQueue.begin() + sent);
    }
    return true;
}
}
