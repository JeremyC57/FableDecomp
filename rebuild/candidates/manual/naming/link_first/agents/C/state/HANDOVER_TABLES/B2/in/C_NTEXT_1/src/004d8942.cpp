// CTCCombatLeader::Alloc(CThing& thing) -- the registry factory: a new CTCCombatLeader for `thing`, returned as its CTCBase
// Leaf: ?Alloc@CTCCombatLeader@@SIPAVCTCBase@@AAVCThing@@@Z
// Name: all three PDBs (public static __fastcall). Class: engine/CTCCombatLeader.h.
// Retail: Fable.exe (TLC, VC7.1) @ 0x004D8942, 29 bytes: operator new(0x14) 0x00BFEA1A, null-checked, then the constructor 0x004D4EEF.
#define FABLE_RETAIL_CTCBASE
#include "engine/ETCInterfaceType.h"
#include "engine/CTCCombatLeader.h"
#pragma optimize("s", on)

CTCBase* FABLE_FASTCALL CTCCombatLeader::Alloc(CThing& thing)
{
    return new CTCCombatLeader(thing);
}
