// LHNetworkLib::LSocket::Close() -- closes an open socket (false if closesocket fails), unregisters it from its server, clears the buffers and marks it INVALID_SOCKET / no protocol
// Leaf: ?Close@LSocket@LHNetworkLib@@QAE_NXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x008F8C70, 74 bytes (+ int3 padding). Ego_r.pdb ?Close@LSocket@LHNetworkLib@@QAE_NXZ.
// Callees: closesocket (WSOCK32 ordinal 3, IAT 0x01440530), LSocketServer::CloseSocket(LSocket*) @ 0x0090AA10,
// LSocket::ClearData @ 0x008FA120 (manifest "Socket_ReceiveDataAndBuffer"; the PDB's private ClearData).
// Layout: retail LSocket (0x9C bytes) as the landed LSocket::Attach 0x008F8C00: Socket +0x38, ConnectionMode +0x60,
// ServerObject +0x80. PDB member names.
// Shape: the closesocket arm needs both a valid handle and a protocol; its failure returns false straight away.
extern "C" __declspec(dllimport) int __stdcall closesocket(unsigned int s);   // WSOCK32 #3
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

namespace LHNetworkLib {
enum LSOCKET_PROTOCOL { };                          // engine/LHNetworkTypes.h (the values are not needed here)
enum LSOCKET_FLAGS { };

struct LAddress {                                  // Ego_r.pdb names; retail 0x1C bytes (12-byte STLport string)
    CRetailString  ServerName;                     // +0x00
    unsigned long  ServerIP;                       // +0x0C
    unsigned short ServerPort;                     // +0x10
    LSOCKET_PROTOCOL TransportProtocol;            // +0x14
    LSOCKET_FLAGS  TransportFlags;                 // +0x18
};

class LSocket;
class LSocketServer {
public:
    void CloseSocket(LSocket* socket);             // 0x0090AA10
};

class LSocket {                                    // retail 0x9C bytes (Ego_r.pdb 196 with its larger LAddress/vector)
public:
    LAddress       RemoteAddress;                  // +0x00
    LAddress       LocalAddress;                   // +0x1C
    unsigned int   Socket;                         // +0x38
    sockaddr_in    SocketInformation;              // +0x3C
    sockaddr_in    SocketInterfaceInformation;     // +0x4C
    bool           ListeningSocket;                // +0x5C
    LSOCKET_PROTOCOL ConnectionMode;               // +0x60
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
    bool Close();
private:
    void ClearData();                              // 0x008FA120 (private, Ego_r.pdb)
};

} // namespace LHNetworkLib

bool LHNetworkLib::LSocket::Close()
{
    if (Socket != (unsigned int)-1 && ConnectionMode != 0) {
        if (closesocket(Socket) != 0)
            return false;
    }
    if (ServerObject)
        ServerObject->CloseSocket(this);
    ClearData();
    Socket = (unsigned int)-1;
    ConnectionMode = (LSOCKET_PROTOCOL)0;
    return true;
}