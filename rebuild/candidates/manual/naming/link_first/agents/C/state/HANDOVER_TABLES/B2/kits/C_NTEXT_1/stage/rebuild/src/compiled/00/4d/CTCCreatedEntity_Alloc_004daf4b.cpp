// CTCCreatedEntity::Alloc(CThing& thing) -- the registry factory: a new CTCCreatedEntity for `thing`, returned as its CTCBase
// Leaf: ?Alloc@CTCCreatedEntity@@SIPAVCTCBase@@AAVCThing@@@Z
// Name: all three PDBs (public static __fastcall). Class: engine/CTCCreatedEntity.h.
// Retail: Fable.exe (TLC, VC7.1) @ 0x004DAF4B, 29 bytes: operator new(0x14) 0x00BFEA1A, null-checked, then the constructor 0x004D7DE2.
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/CTCCreatedEntity.h"
#pragma optimize("s", on)

CTCBase* FABLE_FASTCALL CTCCreatedEntity::Alloc(CThing& thing)
{
    return new CTCCreatedEntity(thing);
}
