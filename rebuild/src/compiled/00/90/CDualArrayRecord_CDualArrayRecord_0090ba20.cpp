// LHNetworkLib::DatagrammPacket::~DatagrammPacket() -- free the server name of the source address, then the data
// Leaf: ??1DatagrammPacket@LHNetworkLib@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0090BA20, 36 bytes, thiscall; no caller and no stored address in Fable.exe.
// Name: Ego_r.pdb and FableWin.pdb, LServerSocket.obj (lserversocket.h, lines 20 to 22). Both mark it as written by hand; in FableWin.exe it has no statement of its own.
//   CDualArrayRecord, the name before, was made up. Callee: free 0x00BFEA14, twice.
#include "engine/LHNetworkLib_DatagrammPacket.h"
namespace {
// Fidelity: scaffolding, not retail. Its use makes the compiler write the inline destructor; internal to this unit, never called.
void DestroyPacket(LHNetworkLib::DatagrammPacket* packet) { packet->~DatagrammPacket(); }
void (*const DestroyPacketUse)(LHNetworkLib::DatagrammPacket*) = &DestroyPacket;
}
