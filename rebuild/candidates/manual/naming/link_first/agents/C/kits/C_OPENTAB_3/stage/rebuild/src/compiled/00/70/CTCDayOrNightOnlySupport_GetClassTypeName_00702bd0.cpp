// CTCDayOrNightOnlySupport::GetClassTypeName() const -- the class name as a string
// Leaf: ?GetClassTypeName@CTCDayOrNightOnlySupport@@UBE?AVCCharString@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00702BD0, 25 bytes, `ret 4`, slot 22 of the class table 0x01264D3C. StatGetClassTypeName is expanded; callee: CCharString::CCharString 0x0099EBF0.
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

CCharString CTCDayOrNightOnlySupport::GetClassTypeName() const
{
    return StatGetClassTypeName();
}
