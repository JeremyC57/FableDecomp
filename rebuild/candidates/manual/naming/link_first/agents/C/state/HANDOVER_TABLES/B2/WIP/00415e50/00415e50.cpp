// CNetworkServer::CNetworkServer() -- the compiler's default constructor: the base constructor, then this class's table
// Leaf: ??0CNetworkServer@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00415E50, length 18 bytes, thiscall, plain `ret`.
// Callee: CInitBaseClass::CInitBaseClass() 0x0099A310. Class table 0x0122ED30, two slots: the deleting destructor 0x00415E67 and CInitBaseClass::Validate 0x0099A340.
// WORK IN PROGRESS, not landed: see README.md beside this file (section alignment 1 for 16 at HEAD).
#define FABLE_RETAIL_CINITBASECLASS_VALIDATE
#include "engine/CNetworkServer.h"
#pragma optimize("s", on)
namespace {
// Fidelity: scaffolding, not retail (never called): makes the unit write the constructor.
void* MakeServer() { return new CNetworkServer; }
}
#pragma optimize("", on)
