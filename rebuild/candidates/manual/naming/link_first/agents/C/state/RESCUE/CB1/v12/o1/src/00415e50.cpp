// CNetworkServer::CNetworkServer() -- made by the compiler: the constructor of the base, then the class table
// Leaf: ??0CNetworkServer@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00415E50, thiscall; stores the class table of CNetworkServer (RTTI: CNetworkServer : CInitBaseClass : CBaseClass).
// Callee: CInitBaseClass::CInitBaseClass 0x0099A310.
// Name: FableWin.pdb and Ego_d.pdb.
#define FABLE_RETAIL_CINITBASECLASS_VALIDATE
#include "engine/CInitBaseClass.h"
#pragma optimize("s", on)   // the deleting destructor 0x00415E67, which the class table takes along, is compiled for size
#include "engine/CNetworkServer.h"

namespace {
#pragma inline_depth(0)
void* ReferenceConstructor() { return new CNetworkServer; }
#pragma inline_depth()
}
