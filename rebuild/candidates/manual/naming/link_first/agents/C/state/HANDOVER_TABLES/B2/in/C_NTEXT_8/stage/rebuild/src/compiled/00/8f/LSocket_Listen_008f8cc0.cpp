// LHNetworkLib::LSocket::Listen(LAddress& address) -- opens the listening socket: a SO_REUSEADDR stream socket, the interface address resolved from `address` (its port only when it resolved), the local address recorded, then bind and listen; each failure builds the dropped "Winsock Error: " report and returns false; on success the socket is marked listening (TCP)
// Leaf: ?Listen@LSocket@LHNetworkLib@@QAE_NAAULAddress@2@@Z
// Flags: /GS
// Retail: Fable.exe (TLC, VC7.1) @ 0x008F8CC0, 468 bytes (padded to 480), `ret 4`, /GS (cookie 0x0139C8A8,
//   __security_check_cookie 0x00BFE9F9). Ego_r.pdb ?Listen@LSocket@LHNetworkLib@@QAE_NAAULAddress@2@@Z.
// Callees: socket (WSOCK32 #23), setsockopt (WSOCK32 #21; SOL_SOCKET 0xFFFF, SO_REUSEADDR 4, a one-byte bool option),
//   LSocket::ResolveHost(LAddress&, unsigned long&) @ 0x008F86F0 (static __fastcall, landed), htons (WSOCK32 #9),
//   basic_string<char>::_M_assign_dispatch @ 0x00569140 (the inlined LAddress::operator=), bind (WSOCK32 #2), listen
//   (WSOCK32 #13), malloc 0x00BFEA0E / memmove 0x00BFEAE6 / free 0x00BFEA14 (the inline "Winsock Error: " string),
//   basic_string<char>(const char*, const allocator&) @ 0x00568440 (the third report's string, out of line),
//   WSAGetLastError (WSOCK32 #111), _itoa 0x00BFED34.
// Layout: retail LSocket (0x9C bytes) as the landed LSocket rows: LocalAddress +0x1c, Socket +0x38,
//   SocketInterfaceInformation +0x4c, ListeningSocket +0x5c, ConnectionMode +0x60.
// Shape: the report string is inlined at the first two sites and called out of line at the third (VC7.1's inline
//   budget: modelled as a __forceinline constructor at the first two, std::string at the third; with std::string at all three the function has 347 bytes); the first two reports
//   tail-merge; each return keeps its own cookie-check epilogue.
#include "fable_compiler.h"
extern "C" void* __cdecl malloc(unsigned int size);                                // 0x00BFEA0E
extern "C" void* __cdecl memmove(void* dest, const void* src, unsigned int size);  // 0x00BFEAE6
extern "C" void __cdecl free(void* block);                                         // 0x00BFEA14
extern "C" char* __cdecl _itoa(int value, char* buffer, int radix);                // 0x00BFED34
extern "C" __declspec(dllimport) int __stdcall WSAGetLastError();                  // WSOCK32 #111
extern "C" unsigned int __cdecl strlen(const char* text);
#pragma intrinsic(strlen)

#define FABLE_RETAIL_STLP_STRING_CSTR_CTOR_DECL_ONLY   // basic_string<char>(const char*, const allocator&) 0x00568440
#include "stlport/fable_string.h"
struct CNetErrorString {                           // STLport basic_string<char> (12 bytes), built from a literal; the two expanded sites
    char* m_start;
    char* m_finish;
    char* m_endOfStorage;
    static char* CopyTrivial(const char* first, const char* last, char* result)
    {
        return last == first ? result : (char*)memmove(result, first, last - first) + (last - first);
    }
    FABLE_FORCEINLINE CNetErrorString(const char* text)
    {
        unsigned int n = strlen(text);
        m_start = (char*)malloc(n + 1);
        m_finish = m_start;
        m_endOfStorage = m_start + n + 1;
        m_finish = CopyTrivial(text, text + n, m_start);
        *m_finish = 0;
    }
    FABLE_FORCEINLINE ~CNetErrorString()
    {
        if (m_start)
            free(m_start);
    }
};

#define FABLE_RETAIL_LSOCKET_RECEIVE
#define FABLE_RETAIL_LSOCKET_LISTEN_DECL
#include "stlport/fable_containers.h"
#include "engine/LSocket.h"

extern "C" __declspec(dllimport) unsigned short __stdcall htons(unsigned short value);                       // WSOCK32 #9
extern "C" __declspec(dllimport) unsigned int __stdcall socket(int af, int type, int protocol);              // WSOCK32 #23
extern "C" __declspec(dllimport) int __stdcall setsockopt(unsigned int s, int level, int name, const char* value, int length);   // WSOCK32 #21
extern "C" __declspec(dllimport) int __stdcall bind(unsigned int s, const sockaddr_in* name, int length);    // WSOCK32 #2
extern "C" __declspec(dllimport) int __stdcall listen(unsigned int s, int backlog);                         // WSOCK32 #13

bool LHNetworkLib::LSocket::Listen(LAddress& address)
{
    bool reuse = true;
    Socket = socket(2, 1, 0);                      // AF_INET, SOCK_STREAM
    if (setsockopt(Socket, 0xffff, 4, (const char*)&reuse, sizeof(reuse)) != 0) {   // SOL_SOCKET, SO_REUSEADDR
        CNetErrorString error("Winsock Error: ");
        char number[50];
        _itoa(WSAGetLastError(), number, 10);
        return false;
    }
    sockaddr_in information;
    information.sin_port = 0;
    information.sin_family = 2;
    ResolveHost(address, information.sin_addr.S_un.S_addr);
    if (information.sin_addr.S_un.S_addr != 0xffffffff)
        information.sin_port = htons(address.ServerPort);
    SocketInterfaceInformation = information;
    LocalAddress = address;
    if (bind(Socket, &information, sizeof(information)) != 0) {
        CNetErrorString error("Winsock Error: ");
        char number[50];
        _itoa(WSAGetLastError(), number, 10);
        return false;
    }
    if (listen(Socket, 0x7fffffff) != 0) {
        std::string error("Winsock Error: ", std::allocator<char>());
        char number[50];
        _itoa(WSAGetLastError(), number, 10);
        return false;
    }
    ConnectionMode = (LSOCKET_PROTOCOL)1;
    ListeningSocket = true;
    return true;
}
