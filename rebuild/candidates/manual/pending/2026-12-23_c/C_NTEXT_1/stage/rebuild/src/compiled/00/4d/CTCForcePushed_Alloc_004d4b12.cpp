// CTCForcePushed::Alloc(CThing& thing) -- the registry factory: a new CTCForcePushed for `thing`, returned as its CTCBase
// Leaf: ?Alloc@CTCForcePushed@@SIPAVCTCBase@@AAVCThing@@@Z
// Name: all three PDBs (public static __fastcall). Class: engine/CTCForcePushed.h.
// Retail: Fable.exe (TLC, VC7.1) @ 0x004D4B12, 29 bytes: operator new(0x50) 0x00BFEA1A, null-checked, then the constructor 0x00798570.
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/CDefClassBase.h"
#include "engine/CTCForcePushed.h"
#pragma optimize("s", on)

CTCBase* FABLE_FASTCALL CTCForcePushed::Alloc(CThing& thing)
{
    return new CTCForcePushed(thing);
}
