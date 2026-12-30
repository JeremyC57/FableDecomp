// CTCTavernTankard::Alloc(CThing& thing) -- the registry factory: a new CTCTavernTankard for `thing`, returned as its CTCBase
// Leaf: ?Alloc@CTCTavernTankard@@SIPAVCTCBase@@AAVCThing@@@Z
// Name: all three PDBs (public static __fastcall). Class: engine/CTCTavernTankard.h.
// Retail: Fable.exe (TLC, VC7.1) @ 0x004DB124, 29 bytes: operator new(0x3c) 0x00BFEA1A, null-checked, then the constructor 0x004D8B3C.
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/CTCTavernTankard.h"
#pragma optimize("s", on)

CTCBase* FABLE_FASTCALL CTCTavernTankard::Alloc(CThing& thing)
{
    return new CTCTavernTankard(thing);
}
