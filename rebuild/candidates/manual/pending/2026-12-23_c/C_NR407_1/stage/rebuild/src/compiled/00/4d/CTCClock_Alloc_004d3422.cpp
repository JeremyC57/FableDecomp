// CTCClock::Alloc(CThing& thing) -- the registry factory: a new CTCClock for `thing` (operator new(0x14) 0x00BFEA1A, null-checked, then
//   the constructor 0x00732780), returned as its CTCBase
// Leaf: ?Alloc@CTCClock@@SIPAVCTCBase@@AAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004D3422, 29 bytes, __fastcall.
// Name: Ego_r.pdb and FableWin.pdb (public static __fastcall); the constructor is ??0CTCClock@@QAE@AAVCThing@@@Z in both.
// Class: engine/CTCClock.h. CTCBase is the first base, so the conversion of the result needs no adjustment.
#pragma optimize("s", on)
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_VT_CTCCLOCK
#define FABLE_RETAIL_CTCCLOCK_ALLOC_DECL
#include "engine/CTCClock.h"

CTCBase* FABLE_FASTCALL CTCClock::Alloc(CThing& thing)
{
    return new CTCClock(thing);
}
