// LHNetworkLib::LAddress::operator=(const LAddress& other) -- memberwise assignment: the server name string (self-checked range assign), IP, port, protocol and flags; returns *this
// Leaf: ??4LAddress@LHNetworkLib@@QAEAAU01@ABU01@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00841F60, 64 bytes, `ret 4`. Ego_r.pdb ??4LAddress@LHNetworkLib@@QAEAAU01@ABU01@@Z
// (compiler-generated: the implicit memberwise assignment, a pick-any COMDAT). Called by LSocketServer::RequestListener 0x0090B0B9.
// Callee: STLport basic_string<char>::_M_assign_dispatch(const char* first, const char* last, const __false_type&) @ 0x00569140
// (manifest "std::string_InsertRange"): the inline operator=(const basic_string&) skips self-assignment and passes an
// empty tag temporary homed in the dead argument slot (`lea eax,[esp+0Ch]`).
// Layout: retail LAddress is 0x1C bytes (PDB 44 with a Dinkumware string), as the landed LSocket::Attach 0x008F8C00 and
// the LAddress constructor 0x00841E90 show.
// Fidelity: the helper below is scaffolding, not retail: it assigns one address to another, so that VC7.1 emits the implicit operator. Never called.

#include "stlport/fable_string.h"
namespace LHNetworkLib {
enum LSOCKET_PROTOCOL { };                          // engine/LHNetworkTypes.h (the values are not needed here)
enum LSOCKET_FLAGS { };

struct LAddress {                                  // Ego_r.pdb names; retail 0x1C bytes (12-byte STLport string)
    std::string    ServerName;                   // +0x00
    unsigned long  ServerIP;                       // +0x0C
    unsigned short ServerPort;                     // +0x10
    LSOCKET_PROTOCOL TransportProtocol;            // +0x14
    LSOCKET_FLAGS  TransportFlags;                 // +0x18
};
} // namespace LHNetworkLib

namespace {
void EmitLAddressAssignment(LHNetworkLib::LAddress& to, const LHNetworkLib::LAddress& from)
{
    to = from;
}
}
