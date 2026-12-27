// LHNetworkLib::LSocketServer::LSocketServer() -- an idle socket server (no listener, 2048 max connections, not paused, three empty socket/packet lists, a default UDP listener address) registered in the static ListOfSocketContainers list
// Leaf: ??0LSocketServer@LHNetworkLib@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0090AEC0, 181 bytes (192 with padding), __fastcall, returns this.
// Identity: ??0LSocketServer@LHNetworkLib@@QAE@XZ in Ego_r.pdb, FableWin.pdb and Ego_d.pdb; the only caller is the factory at 0x0090B120 (`new` 0x34
//   bytes = retail sizeof(LSocketServer), then RequestListener 0x0090B080 -- landed). In its PDB namespace. The catalog label "Manager_ConstructAndRegister_0090aec0" is an autoname.
// Callees: malloc 0x00BFEA0E (the three list sentinels, the string's 8-byte initial block and the registration node),
//   STLport basic_string<char>::assign(const char*, const char*) 0x005693B0 (the "" literal 0x0122D70E as both bounds).
// Layout (retail 0x34, Ego_r.pdb names): ListenerSocket +0, MaxConnections +4, Paused +8, ListOfAcceptedConnections +0xC,
//   ListOfConnectedSockets +0x10, ListOfUDPDatagramms +0x14 (STLport lists are one sentinel pointer), UDPListenerAddress
//   +0x18 (retail LAddress 0x1C bytes: the 12-byte STLport string, IP +0xC, port +0x10, protocol +0x14, flags +0x18).
//   The static ListOfSocketContainers (list<LSocketServer*>) lives at 0x013BB664.
// Shape: STLport _List_base ctors (the _STLP_alloc_proxy sentinel zeroed, then the malloc'd node linked to itself), the
//   inline LAddress default ctor of the landed 0x00841E90 (string(), then = "" and the four zero stores in the body), the
//   three scalar members assigned in the BODY (Paused, MaxConnections, ListenerSocket order), then the inline STLport
//   push_back(this) = insert(end(), x) with the placement-new null test on &node->_M_data.
#define FABLE_RETAIL_LSOCKET_LADDRESS
#define FABLE_RETAIL_STLP_LIST
#include "engine/LSocket.h"
#include "stlport/fable_containers.h"
#include "stlport/fable_string_bodies.h"
extern template std::string& std::string::assign(const char*, const char*);   // 0x005693B0, emitted by its own unit

namespace LHNetworkLib {

struct DatagrammPacket;

class LSocketServer {                           // retail 0x34 bytes
private:
    LSocket*          ListenerSocket;             // +0x00
    unsigned long                   MaxConnections;             // +0x04
    bool                            Paused;                     // +0x08
    std::list<LSocket*>             ListOfAcceptedConnections;  // +0x0C
    std::list<LSocket*>             ListOfConnectedSockets;     // +0x10
    std::list<DatagrammPacket*>     ListOfUDPDatagramms;        // +0x14
    LAddress          UDPListenerAddress;         // +0x18
    static std::list<LSocketServer*> ListOfSocketContainers;    // 0x013BB664
public:
    LSocketServer();
};

LSocketServer::LSocketServer()
{
    Paused = false;
    MaxConnections = 0x800;
    ListenerSocket = 0;
    ListOfSocketContainers.push_back(this);
}

}
