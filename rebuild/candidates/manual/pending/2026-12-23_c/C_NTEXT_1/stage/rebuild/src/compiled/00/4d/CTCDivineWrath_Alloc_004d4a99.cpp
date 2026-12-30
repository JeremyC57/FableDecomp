// CTCDivineWrath::Alloc(CThing& thing) -- the registry factory: a new CTCDivineWrath for `thing`, returned as its CTCBase
// Leaf: ?Alloc@CTCDivineWrath@@SIPAVCTCBase@@AAVCThing@@@Z
// Name: all three PDBs (public static __fastcall). Class: engine/CTCDivineWrath.h.
// Retail: Fable.exe (TLC, VC7.1) @ 0x004D4A99, 32 bytes: operator new(0xc8) 0x00BFEA1A, null-checked, then the constructor 0x0078ECD0.
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/CTCDivineWrath.h"
#pragma optimize("s", on)

CTCBase* FABLE_FASTCALL CTCDivineWrath::Alloc(CThing& thing)
{
    return new CTCDivineWrath(thing);
}
