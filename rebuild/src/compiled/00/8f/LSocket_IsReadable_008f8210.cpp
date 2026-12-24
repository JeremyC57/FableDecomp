// LSocket::IsReadable(long timeoutMs) -- select()s the socket for reading (50 us when 0, ms*1000 us otherwise, blocking when -1); true when data can be read
// Leaf: ?IsReadable@LSocket@LHNetworkLib@@QAE_NJ@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x008F8210, 197 bytes (+ int3 padding), `ret 4`. Ego_r.pdb ?IsReadable@LSocket@LHNetworkLib@@QAE_NJ@Z.
// Callees: select (WSOCK32 ordinal 18, IAT 0x0144055C), __WSAFDIsSet @ 0x00C003EC (the static wsock32.lib helper).
// Called by LHHttp2::IsDataAvailable (landed 0x0083EA50) with 0.
// Layout: retail LSocket, Socket +0x38 (as the landed LSocket::Attach 0x008F8C00). Frame: timeval +4, fd_set +0x0C (0x10C).
// Shape: the select + result test is the PDB's private SelectStatus(LSOCKET_SELECT, timeval*) inlined twice -- once with the
// timeval, once with NULL for the blocking -1 case -- so each copy builds its own FD_SET stores and the two FD_ISSET calls
// cross-jump into one; the timeout*1000 store precedes the -1 test.
#include "fable_compiler.h"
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

static FABLE_FORCEINLINE bool SelectRead(const unsigned int& socket, timeval* timeout)
{
    fd_set readSet;
    FD_ZERO(&readSet);
    FD_SET(socket, &readSet);
    int result = select(0, &readSet, 0, 0, timeout);
    if (result == -1)
        return false;
    if (result == 1 && FD_ISSET(socket, &readSet))
        return true;
    return false;
}

bool LSocket::IsReadable(long timeoutMs)
{
    timeval timeout;
    timeout.tv_sec = 0;
    if (timeoutMs == 0)
        timeout.tv_usec = 50;
    else
        timeout.tv_usec = timeoutMs * 1000;
    if (timeoutMs == -1)
        return SelectRead(Socket, 0);
    return SelectRead(Socket, &timeout);
}

}
