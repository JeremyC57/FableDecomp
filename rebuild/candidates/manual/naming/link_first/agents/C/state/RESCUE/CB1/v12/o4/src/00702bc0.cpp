// CTCDayOrNightOnlySupport::GetInterfaceType() const -- the interface type of the component
// Leaf: ?GetInterfaceType@CTCDayOrNightOnlySupport@@UBE?AW4ETCInterfaceType@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00702BC0, 6 bytes, slot 21 of the class table 0x01264D3C.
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

ETCInterfaceType CTCDayOrNightOnlySupport::GetInterfaceType() const
{
    return TCI_DAY_OR_NIGHT_ONLY_SUPPORT;
}
