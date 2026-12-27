// CTCDayOrNightOnlySupport::CTCDayOrNightOnlySupport(CThing&) -- the component of a thing: day and night by default
// Leaf: ??0CTCDayOrNightOnlySupport@@QAE@AAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00702AA0, 32 bytes, `ret 4`. Class table: 0x01264D3C (RTTI .?AVCTCDayOrNightOnlySupport@@).
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
// Callee: CTCBase::CTCBase 0x00686800. The deleting destructor is the compiler's own; its row is this source.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CQUESTMANAGER_SECTIONNAMES_PASS29
#define FABLE_RETAIL_QUEST_SECTION_OVERFLOW_PASS29
#define FABLE_RETAIL_CTCDAYORNIGHTONLYSUPPORT_LIFETIME
#include "fable_string.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/CTCBase.h"
#include "engine/CTCDayOrNightOnlySupport.h"

CTCDayOrNightOnlySupport::CTCDayOrNightOnlySupport(CThing& thing)
    : CTCBase(thing)
    , DayNightOrBoth(BOTH_DAY_AND_NIGHT)
{
}
