// Leaf: ?GetAsCharArray@CCharString@@QBEPBDXZ
// Flags: /O2 /Oy /W3
// FableWin stream 548, S_FRAMEPROC 0x28020. The inline member is in the shared header.
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"

// Fidelity: scaffolding, not retail. Materialize this inline member alone.
namespace {
    typedef const char* (CCharString::*Accessor)() const;
    Accessor GetAccessor() { return &CCharString::GetAsCharArray; }
}
