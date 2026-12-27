// CInputTypeBase::`scalar deleting destructor'(unsigned int) -- empty destructor: stores the class table, then operator delete when bit 0 of the flags is set
// Leaf: ??_GCInputTypeBase@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004455D0, 31 bytes, thiscall, `ret 4`; slot 0 of the class table 0x01231784 (RTTI: CInputTypeBase; slots 1 to 7 are pure).
// Callee: operator delete 0x00BFE9BC.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
#define FABLE_RETAIL_CONTROL_SCHEME_PASS32
#include "engine/CInputTypeKeyboardKeyEvent.h"
#include <new>

namespace {
// CInputTypeBase is abstract. Its class table, and with it the deleting destructor, is written where a derived class is constructed.
static void CopyEvent(void* destination,const CInputTypeKeyboardKeyEvent& original)
{
    new (destination) CInputTypeKeyboardKeyEvent(original);
}
typedef void (*Copy)(void*,const CInputTypeKeyboardKeyEvent&);
static Copy const& copy = &CopyEvent;
}
