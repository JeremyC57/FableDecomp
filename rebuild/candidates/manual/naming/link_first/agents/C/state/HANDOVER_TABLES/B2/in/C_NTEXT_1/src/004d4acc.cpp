// CTCUnholyPower::Alloc(CThing& thing) -- the registry factory: a new CTCUnholyPower for `thing`, returned as its CTCBase
// Leaf: ?Alloc@CTCUnholyPower@@SIPAVCTCBase@@AAVCThing@@@Z
// Name: all three PDBs (public static __fastcall). Class: engine/CTCUnholyPower.h.
// Retail: Fable.exe (TLC, VC7.1) @ 0x004D4ACC, 32 bytes: operator new(0xd0) 0x00BFEA1A, null-checked, then the constructor 0x007941D0.
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTCUNHOLYPOWER_CANCELFORCUTSCENE
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/CTCUnholyPower.h"
#pragma optimize("s", on)

CTCBase* FABLE_FASTCALL CTCUnholyPower::Alloc(CThing& thing)
{
    return new CTCUnholyPower(thing);
}
