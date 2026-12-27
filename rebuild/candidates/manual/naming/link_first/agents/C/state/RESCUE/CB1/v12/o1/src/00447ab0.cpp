// CInputTypeMouseButtonEvent::`scalar deleting destructor'(unsigned int) -- empty destructors: stores the class table of CInputTypeBase, then operator delete when bit 0 of the flags is set
// Leaf: ??_GCInputTypeMouseButtonEvent@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00447AB0, 31 bytes, thiscall, `ret 4`; slot 0 of the class table 0x012318C8 (RTTI: CInputTypeMouseButtonEvent : CInputTypeBase).
// Both destructors are expanded: only the store of CInputTypeBase's table 0x01231784 is left. Callee: operator delete 0x00BFE9BC.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
#define FABLE_RETAIL_CONTROL_SCHEME_PASS32
#include "engine/CInputTypeMouseButtonEvent.h"
#include <new>

namespace {
// The class table, and with it the deleting destructor, is written where the class is constructed.
static void CopyEvent(void* destination,const CInputTypeMouseButtonEvent& original)
{
    new (destination) CInputTypeMouseButtonEvent(original);
}
typedef void (*Copy)(void*,const CInputTypeMouseButtonEvent&);
static Copy const& copy = &CopyEvent;
}
