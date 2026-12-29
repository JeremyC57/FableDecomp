// CTCInterestingToVillagers::Alloc(CThing& thing) -- the registry factory: a new CTCInterestingToVillagers for `thing`, returned as its CTCBase
// Leaf: ?Alloc@CTCInterestingToVillagers@@SIPAVCTCBase@@AAVCThing@@@Z
// Name: all three PDBs (public static __fastcall). Class: engine/CTCInterestingToVillagers.h.
// Retail: Fable.exe (TLC, VC7.1) @ 0x004DC821, 29 bytes: operator new(0x10) 0x00BFEA1A, null-checked, then the constructor 0x004DB0CA.
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/ETCInterfaceType.h"
#include "engine/CTCInterestingToVillagers.h"
#pragma optimize("s", on)

CTCBase* FABLE_FASTCALL CTCInterestingToVillagers::Alloc(CThing& thing)
{
    return new CTCInterestingToVillagers(thing);
}
