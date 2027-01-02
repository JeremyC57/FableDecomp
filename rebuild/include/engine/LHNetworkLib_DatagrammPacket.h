#ifndef FABLE_ENGINE_LHNETWORKLIB_DATAGRAMMPACKET_H
#define FABLE_ENGINE_LHNETWORKLIB_DATAGRAMMPACKET_H
// LHNetworkLib::DatagrammPacket, a received datagram and where it came from (first user: row 0x0090BA20, its destructor).
// Ego_r.pdb type record: vector<char> Data, LAddress Source, a destructor written by hand; the constructors and operator= are the compiler's.
// FableWin.pdb: ??1DatagrammPacket@LHNetworkLib@@QAE@XZ, lserversocket.h lines 20 to 22, no statement of its own.
// Fable.exe: sizeof 0x28, with the 12-byte vector and string of STLport; `new DatagrammPacket` in LSocketServer::Think 0x0090B160.
#include "rebuild_abi.h"
#include "engine/LSocket.h"
#include "stlport/fable_containers.h"
namespace LHNetworkLib {
struct DatagrammPacket {
    ~DatagrammPacket() { }
    std::vector<char> Data;                                              // +0x00
    LAddress Source;                                                     // +0x0C
};
}
FABLE_STATIC_ASSERT(sizeof(LHNetworkLib::DatagrammPacket) == 0x28);
#endif // FABLE_ENGINE_LHNETWORKLIB_DATAGRAMMPACKET_H
