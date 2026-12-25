// CTCSmashableBase::CTCSmashableBase(CThing& thing) -- CTCBase(thing), then this class's vtable and a null Definition
// Leaf: ??0CTCSmashableBase@@IAE@AAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x007EEBE0, 32 bytes, thiscall, `ret 4`, returns this.
// Identity (proven): stores vtable 0x0127185C (RTTI .?AVCTCSmashableBase@@ : CTCBase); FableWin.pdb ??0CTCSmashableBase@@IAE@AAVCThing@@@Z (protected); callers the CTCSmashableBarrier 0x004DB024 / CTCSmashableWindow 0x004DC6BA ctors (landed); Ego_r.pdb Definition (CDefPointer<const CSmashableDef>) at +0x14.
// Callees: CTCBase::CTCBase(CThing&) 0x00686800.
// Shape (family K017, representative 0x00702AA0): the base call, the vtable store, then the one zero store at 0x14
//   (an init-list zero or an embedded CDefPointer's inline default ctor) -- agent952 H073's TC ctor shape in a speed TU.
#define FABLE_RETAIL_VT_CTCSMASHABLEBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/CTCSmashableBase.h"

CTCSmashableBase::CTCSmashableBase(CThing& thing)
    : CTCBase(thing)
{
}
#pragma optimize("s", on)      // the copies of the template functions, which VC7.1 writes at the end of the file, are compiled for size as their homes are
