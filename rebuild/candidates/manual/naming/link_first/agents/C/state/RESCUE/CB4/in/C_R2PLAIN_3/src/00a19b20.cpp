// __fastcall this=ecx, flags=stack. base /O2 /Oy (no pragma). family len30 x22 (template 00412b00)
// Leaf: ?ScalarDeletingDestructor@CNavigatorFlyer@@QAEPAXI@Z
#define FABLE_RETAIL_CNAVIGATORBASE
#include "engine/CNavigatorBase.h"
class CNavigatorFlyer { public: void* ScalarDeletingDestructor(unsigned flags); };
void __cdecl operator delete(void* p);
void* CNavigatorFlyer::ScalarDeletingDestructor(unsigned flags) {
    reinterpret_cast<CNavigatorBase*>(this)->CNavigatorBase::~CNavigatorBase();
    if (flags & 1) ::operator delete(this);
    return this;
}
