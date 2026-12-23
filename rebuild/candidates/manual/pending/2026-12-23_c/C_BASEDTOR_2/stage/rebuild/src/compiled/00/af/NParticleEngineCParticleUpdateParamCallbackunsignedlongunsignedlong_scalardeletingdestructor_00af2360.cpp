// Leaf: ?ScalarDeletingDestructor@CParticleUpdateParamCallback@@QAEPAXI@Z
// __fastcall this=ecx, flags=stack. base /O2 /Oy (no pragma). family len30 x22 (template 00412b00)
#include "engine/CBaseClassNonCopyable.h"
struct CParticleUpdateParamCallback : public CBaseClassNonCopyable { void* ScalarDeletingDestructor(unsigned flags); };
void __cdecl operator delete(void* p);
void* CParticleUpdateParamCallback::ScalarDeletingDestructor(unsigned flags) {
    this->CBaseClassNonCopyable::~CBaseClassNonCopyable();
    if (flags & 1) ::operator delete(this);
    return this;
}