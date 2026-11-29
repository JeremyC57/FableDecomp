// LSocket::CheckReadSize() -- asks winsock how many bytes are waiting on the socket (ioctlsocket FIONREAD) and returns the count
// Leaf: ?CheckReadSize@LSocket@LHNetworkLib@@QAEKXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x008F8370, 33 bytes. Ego_r.pdb ?CheckReadSize@LSocket@LHNetworkLib@@QAEKXZ.
// Callee: ioctlsocket (WSOCK32 ordinal 12, IAT 0x01440558) with FIONREAD = 0x4004667F.
// Layout: retail LSocket, Socket +0x38 (as the landed LSocket::Attach 0x008F8C00).
// Shape: the zeroed count lives in the push-ecx slot; its store is scheduled after the argument pushes.
extern "C" __declspec(dllimport) int __stdcall ioctlsocket(unsigned int s, long cmd, unsigned long* argp);   // WSOCK32 #12
struct __false_type {                              // STLport empty tag; a user constructor keeps the temporary store-free
    __false_type() { }
};

struct CRetailString {                             // STLport basic_string<char>, 12 bytes in retail (global, the landed 0x00841E90 name)
    char* _M_start;
    char* _M_finish;
    char* _M_end_of_storage;
    CRetailString& _M_assign_dispatch(const char* first, const char* last, const __false_type&);   // 0x00569140
    CRetailString& operator=(const CRetailString& other)
    {
        if (&other != this)
            _M_assign_dispatch(other._M_start, other._M_finish, __false_type());
        return *this;
    }
};

struct LAddress {                                  // Ego_r.pdb names; retail 0x1C bytes (12-byte STLport string)
    CRetailString  ServerName;                     // +0x00
    unsigned long  ServerIP;                       // +0x0C
    unsigned short ServerPort;                     // +0x10
    long           TransportProtocol;              // +0x14 LSOCKET_PROTOCOL
    long           TransportFlags;                 // +0x18 LSOCKET_FLAGS
};

struct sockaddr_in {                               // winsock sockaddr_in, 16 bytes
    short          sin_family;
    unsigned short sin_port;
    unsigned long  sin_addr;
    char           sin_zero[8];
};

struct CCharVector {                               // STLport vector<char>, 12 bytes in retail
    char* _M_start;
    char* _M_finish;
    char* _M_end_of_storage;
};

class LSocketServer;

// NF502 scope route: LSocket lives in LHNetworkLib (the PDB spelling's scope)
namespace LHNetworkLib { 
class LSocket {                                    // retail 0x9C bytes (Ego_r.pdb 196 with its larger LAddress/vector)
public:
    LAddress       RemoteAddress;                  // +0x00
    LAddress       LocalAddress;                   // +0x1C
    unsigned int   Socket;                         // +0x38
    sockaddr_in    SocketInformation;              // +0x3C
    sockaddr_in    SocketInterfaceInformation;     // +0x4C
    bool           ListeningSocket;                // +0x5C
    long           ConnectionMode;                 // +0x60 LSOCKET_PROTOCOL
    CCharVector    SendOutputQueue;                // +0x64
    CCharVector    InternalPacketBuffer;           // +0x70
    bool           NoListeningBinding;             // +0x7C
    LSocketServer* ServerObject;                   // +0x80
    bool           ActivityPending;                // +0x84
    unsigned long  NrTotalDataSent;                // +0x88
    unsigned long  NrTotalDataReceived;            // +0x8C
    unsigned long  NrLastDataSent;                 // +0x90
    unsigned long  NrLastDataReceived;             // +0x94
    void*          _DEBUGFP;                       // +0x98
    unsigned long CheckReadSize();
};
}
using LHNetworkLib::LSocket;


unsigned long LHNetworkLib::LSocket::CheckReadSize()
{
    unsigned long size = 0;
    ioctlsocket(Socket, 0x4004667F, &size);
    return size;
}
// Naming (NF502 scope route, R499-5): LSocket moved into LHNetworkLib from the PDB spelling (was ?CheckReadSize@LSocket@@QAEKXZ); body unchanged
