// LHNetworkLib::DatagrammPacket::`scalar deleting destructor'(unsigned int flags) -- free the packet's address string and its data, and the packet for flag bit 0
// Leaf: ??_GDatagrammPacket@LHNetworkLib@@QAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0090BA50, 56 bytes, thiscall, `ret 4`; unreferenced in retail (no call, no data).
// Identity (placed): FableWin.pdb LServerSocket.obj has ??_GDatagrammPacket@LHNetworkLib@@QAEPAXI@Z and ??1DatagrammPacket@LHNetworkLib@@QAE@XZ (one PDB) and no
//   other class with this layout; the landed neighbours 0x0090AEC0, 0x0090AF80, 0x0090B160 and 0x0090B7D0 are that object's (LSocketServer and its
//   list of DatagrammPacket*). Was the stand-in SVectorPair_0090ba50.
// Layout: Ego_r.pdb DatagrammPacket: Data vector<char> +0x00, Source LAddress +0x0C (ServerName std::string first), at retail STLport sizes; 0x0090AF80 reads both.
// Callees: free 0x00BFEA14 (the string at +0x0C, then the vector at +0x00), operator delete 0x00BFE9BC.
// Shape: ~DatagrammPacket() expanded; the members die in reverse order. Both PDBs' class records have the destructor as written in the source (method
//   attributes 0x3; the two constructors are 0x103, compiler-generated); its body is empty.
#include "stlport/fable_containers.h"
#include "engine/LSocket.h"

namespace LHNetworkLib {
struct DatagrammPacket {
    std::vector<char> Data;                      // +0x00
    LAddress          Source;                    // +0x0c
    ~DatagrammPacket();                          // 0x0090BA20
};
DatagrammPacket::~DatagrammPacket() { }
}

namespace {   // Emission harness (not a retail function): deleting a packet makes VC7.1 emit the deleting destructor
void DeletePacket(LHNetworkLib::DatagrammPacket* packet) { delete packet; }
}
