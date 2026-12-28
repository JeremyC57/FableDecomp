// LHNetworkLib::LSocket::IsWriteable(long) -- select() says that data can be sent
// Leaf: ?IsWriteable@LSocket@LHNetworkLib@@AAE_NJ@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x008F82E0. Name: FableWin.pdb and Ego_r.pdb.
// Callees: select (WSOCK32), __WSAFDIsSet 0x00C003EC. Its twin is IsReadable 0x008F8210.
#define FABLE_RETAIL_LSOCKET_SEND_PASS23
#include "rebuild_abi.h"
struct timeval {                                   // winsock timeval
    long tv_sec;
    long tv_usec;
};

struct fd_set {                                    // winsock 1.1 fd_set, FD_SETSIZE 64
    unsigned int fd_count;
    unsigned int fd_array[64];
};

extern "C" __declspec(dllimport) int __stdcall select(int nfds, fd_set* readfds, fd_set* writefds, fd_set* exceptfds,
                                                      const timeval* timeout);   // WSOCK32 #18
extern "C" int __stdcall __WSAFDIsSet(unsigned int fd, fd_set* set);              // 0x00C003EC (wsock32.lib stub)

#define FD_ZERO(set) (((fd_set*)(set))->fd_count = 0)
#define FD_SET(fd, set) do { \
    if (((fd_set*)(set))->fd_count < 64) \
        ((fd_set*)(set))->fd_array[((fd_set*)(set))->fd_count++] = (fd); \
} while (0)
#define FD_ISSET(fd, set) __WSAFDIsSet((unsigned int)(fd), (fd_set*)(set))
#include "engine/LSocket.h"
namespace LHNetworkLib {
bool LSocket::IsWriteable(long timeoutMs)
{
    timeval timeout;
    timeout.tv_sec = 0;
    if (timeoutMs == 0)
        timeout.tv_usec = 50;
    else
        timeout.tv_usec = timeoutMs * 1000;
    fd_set writeSet;
    FD_ZERO(&writeSet);
    FD_SET(Socket, &writeSet);
    int result = select(0, 0, &writeSet, 0, &timeout);
    if (result == -1)
        return false;
    if (result == 1 && FD_ISSET(Socket, &writeSet))
        return true;
    return false;
}
}
