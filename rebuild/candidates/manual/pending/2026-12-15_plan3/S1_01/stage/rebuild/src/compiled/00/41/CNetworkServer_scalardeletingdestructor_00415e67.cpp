// Leaf: ?ScalarDeletingDestructor@CNetworkServer@@QAEPAXI@Z
#pragma optimize("s",on)
// vector deleting destructor whose deallocator is the engine free helper (0x00bfe9bc),
// cleaned with `pop ecx` (size peephole). __fastcall this=ecx, flags=stack (ret 4).
#include "engine/CInitBaseClass.h"
struct CNetworkServer { void* ScalarDeletingDestructor(unsigned flags); };
void operator delete(void*);
void* CNetworkServer::ScalarDeletingDestructor(unsigned flags) {
    // The destructor body is the base's (Ego_r + FableWin ??1CInitBaseClass@@UAE@XZ, 0x0099A410; virtual through CBaseClass), called
    // directly by qualified name (was the stand-in ?Dtor@CNetworkServer@@QAEXXZ).
    reinterpret_cast<CInitBaseClass*>(this)->CInitBaseClass::~CInitBaseClass();
    if (flags & 1) operator delete(this);
    return this;
}