// Leaf: ?ScalarDeletingDestructor@CGame@@QAEPAXI@Z
// __fastcall this=ecx, flags=stack. base /O2 /Oy (no pragma). family len30 x22 (template 00412b00)
#include "engine/CInitBaseClass.h"
class CGame { public: void* ScalarDeletingDestructor(unsigned flags); };
void __cdecl operator delete(void* p);
void* CGame::ScalarDeletingDestructor(unsigned flags) {
    // The destructor body is the base's (Ego_r + FableWin ??1CInitBaseClass@@UAE@XZ, 0x0099A410; virtual through CBaseClass), called
    // directly by qualified name (was the stand-in ?Dtor@CGame@@QAEXXZ).
    reinterpret_cast<CInitBaseClass*>(this)->CInitBaseClass::~CInitBaseClass();
    if (flags & 1) ::operator delete(this);
    return this;
}