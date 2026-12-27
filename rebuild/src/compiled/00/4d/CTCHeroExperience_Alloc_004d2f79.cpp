// CTCHeroExperience::Alloc(CThing& thing) -- a new component for the thing
// Leaf: ?Alloc@CTCHeroExperience@@SIPAVCTCBase@@AAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004D2F79, 29 bytes, __fastcall, plain `ret`.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
// Calls: operator new 0x00BFEA1A, the constructor 0x006D7170.
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCHEROEXPERIENCE
#define FABLE_RETAIL_CTCHEROEXPERIENCE_CTOR_IMPLICIT_DTOR
#define FABLE_RETAIL_CTCHEROEXPERIENCE_ALLOC
#include "engine/ETCInterfaceType.h"
#include "engine/CTCHeroExperience.h"

#pragma optimize("s", on)
CTCBase* FABLE_FASTCALL CTCHeroExperience::Alloc(CThing& thing)
{
    return new CTCHeroExperience(thing);
}
