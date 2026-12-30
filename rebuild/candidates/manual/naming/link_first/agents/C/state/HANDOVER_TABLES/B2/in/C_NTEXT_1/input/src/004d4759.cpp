// CTCBoastingCrowdControl::Alloc(CThing& thing) -- the registry factory: a new CTCBoastingCrowdControl for `thing`, returned as its CTCBase
// Leaf: ?Alloc@CTCBoastingCrowdControl@@SIPAVCTCBase@@AAVCThing@@@Z
// Name: all three PDBs (public static __fastcall). Class: engine/CTCBoastingCrowdControl.h.
// Retail: Fable.exe (TLC, VC7.1) @ 0x004D4759, 29 bytes: operator new(0x20) 0x00BFEA1A, null-checked, then the constructor 0x007837C0.
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CQUESTMANAGER
#include "engine/ETCInterfaceType.h"
#include "engine/CTCBoastingCrowdControl.h"
#pragma optimize("s", on)

CTCBase* FABLE_FASTCALL CTCBoastingCrowdControl::Alloc(CThing& thing)
{
    return new CTCBoastingCrowdControl(thing);
}
