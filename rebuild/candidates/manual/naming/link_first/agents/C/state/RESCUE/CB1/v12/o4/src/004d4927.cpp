// CTCDayOrNightOnlySupport::Alloc(CThing&) -- the factory of the component for the registry
// Leaf: ?Alloc@CTCDayOrNightOnlySupport@@SIPAVCTCBase@@AAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004D4927, 29 bytes, static, the thing in ecx, compiled for size: operator new 0x00BFEA1A, then the constructor 0x00702AA0.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CQUESTMANAGER_SECTIONNAMES_PASS29
#define FABLE_RETAIL_QUEST_SECTION_OVERFLOW_PASS29
#define FABLE_RETAIL_CTCDAYORNIGHTONLYSUPPORT_LIFETIME
#include "fable_string.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/CTCDayOrNightOnlySupport.h"
#pragma optimize("s", on)

CTCBase* FABLE_FASTCALL CTCDayOrNightOnlySupport::Alloc(CThing& thing)
{
    return new CTCDayOrNightOnlySupport(thing);
}
