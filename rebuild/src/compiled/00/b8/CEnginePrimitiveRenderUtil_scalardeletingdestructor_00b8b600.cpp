// Leaf: ?ScalarDeletingDestructor@CEnginePrimitiveRenderUtil@@QAEPAXI@Z
// __fastcall this=ecx, flags=stack. base /O2 /Oy (no pragma). family len30 x22 (template 00412b00)
#include "engine/CBaseClassNonCopyable.h"
struct CEnginePrimitiveRenderUtil : public CBaseClassNonCopyable { void* ScalarDeletingDestructor(unsigned flags); };
void __cdecl operator delete(void* p);
void* CEnginePrimitiveRenderUtil::ScalarDeletingDestructor(unsigned flags) {
    this->CBaseClassNonCopyable::~CBaseClassNonCopyable();
    if (flags & 1) ::operator delete(this);
    return this;
}