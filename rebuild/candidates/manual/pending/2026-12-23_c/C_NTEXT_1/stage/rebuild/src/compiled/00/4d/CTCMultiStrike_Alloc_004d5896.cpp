// CTCMultiStrike::Alloc(CThing& thing) -- the registry factory: a new CTCMultiStrike for `thing`, returned as its CTCBase
// Leaf: ?Alloc@CTCMultiStrike@@SIPAVCTCBase@@AAVCThing@@@Z
// Name: all three PDBs (public static __fastcall). Class: engine/CTCMultiStrike.h.
// Retail: Fable.exe (TLC, VC7.1) @ 0x004D5896, 29 bytes: operator new(0x58) 0x00BFEA1A, null-checked, then the constructor 0x007CD390.
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCMULTISTRIKE_ORIGINAL_DECLARATIONS_PASS22
#define FABLE_RETAIL_CTCMULTISTRIKE_MEMBERS
#include "engine/ETCInterfaceType.h"
#include "engine/CTCMultiStrike.h"
#pragma optimize("s", on)

CTCBase* FABLE_FASTCALL CTCMultiStrike::Alloc(CThing& thing)
{
    return new CTCMultiStrike(thing);
}
