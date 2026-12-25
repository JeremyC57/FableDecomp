// __fastcall this=ecx, flags=stack. base /O2 /Oy (no pragma). family len30 x22 (template 00412b00)
// Leaf: ?ScalarDeletingDestructor@CTCAnimationBase@@QAEPAXI@Z
#define FABLE_RETAIL_CTCBASE
#include "engine/CTCBase.h"
class CTCAnimationBase { public: void* ScalarDeletingDestructor(unsigned flags); };
void __cdecl operator delete(void* p);
void* CTCAnimationBase::ScalarDeletingDestructor(unsigned flags) {
    reinterpret_cast<CTCBase*>(this)->CTCBase::~CTCBase();
    if (flags & 1) ::operator delete(this);
    return this;
}
