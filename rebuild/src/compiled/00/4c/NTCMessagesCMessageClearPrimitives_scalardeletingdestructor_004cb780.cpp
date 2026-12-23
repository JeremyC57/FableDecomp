// Leaf: ?ScalarDeletingDestructor@CMessageClearPrimitives@@QAEPAXI@Z
// __fastcall this=ecx, flags=stack. base /O2 /Oy (no pragma). family len30 x22 (template 00412b00)
#include "engine/CBaseClass.h"
struct CMessageClearPrimitives : CBaseClass { void* ScalarDeletingDestructor(unsigned flags); };
void __cdecl operator delete(void* p);
void* CMessageClearPrimitives::ScalarDeletingDestructor(unsigned flags) {
    CBaseClass::~CBaseClass();             // 0x0099A2E0
    if (flags & 1) ::operator delete(this);
    return this;
}