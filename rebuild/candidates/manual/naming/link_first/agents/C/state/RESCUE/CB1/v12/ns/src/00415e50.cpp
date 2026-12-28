// CNetworkServer::CNetworkServer() -- the base constructor, then the class table
// Leaf: ??0CNetworkServer@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00415E50, 18 bytes, thiscall.
// Name: FableWin.pdb and Ego_d.pdb. The class records of Ego_r.pdb and FableWin.pdb mark the constructor as made by the compiler; the class of the shared header declares none.
// Callee: CInitBaseClass::CInitBaseClass 0x0099A310. Class table 0x0122ED30, two slots: the deleting destructor 0x00415E67 and CInitBaseClass::Validate 0x0099A340.
// Built for size: no filler stands between 0x00415E17 and 0x00415E83, and the deleting destructor 0x00415E67 of the same object has the size-compiled form.
#define FABLE_RETAIL_CINITBASECLASS_VALIDATE
#include "engine/CNetworkServer.h"
#ifdef _MSC_VER
#pragma optimize("s", on)
#endif
namespace {
// Fidelity: scaffolding, not retail: makes this object write the constructor and the class table. Internal to this file; never called.
template <class T> T* Make() { return new T; }
template CNetworkServer* Make<CNetworkServer>();
}
