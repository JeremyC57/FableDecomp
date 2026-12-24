// Leaf: ?GetSize@CIconText@NUISystem@@UBE?AVC2DVector@@XZ
// public: virtual class C2DVector __thiscall NUISystem::CIconText::GetSize(void) const
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00543A40.
// Copy the members at this+0xcc / this+0xd0 into the caller's 2-dword struct.
// __fastcall this=ecx, out=stack (ret 4).
#define FABLE_RETAIL_C2DVECTOR
#include "engine/C2DVector.h"
namespace NUISystem {
class CIconText { public:
    virtual ~CIconText();
    virtual C2DVector GetSize() const;
    unsigned char _pad04[0xcc - 0x4];
    C2DVector Size;                                                      // +0xCC
};
}
C2DVector NUISystem::CIconText::GetSize() const
{
    return Size;
}
