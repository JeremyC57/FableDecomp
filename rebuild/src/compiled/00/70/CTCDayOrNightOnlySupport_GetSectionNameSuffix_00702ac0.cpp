// CTCDayOrNightOnlySupport::GetSectionNameSuffix(const CCharString&) const -- the name with the suffix of the day or of the night, or an empty string
// Leaf: ?GetSectionNameSuffix@CTCDayOrNightOnlySupport@@QBE?AVCCharString@@ABV2@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00702AC0, 74 bytes, `ret 8`.
// Callees: CCharString::CCharString 0x0099EBF0, operator+ 0x0099F570. Globals: DAY_ONLY_SUFFIX 0x013BAC18, NIGHT_ONLY_SUFFIX 0x013BAC1C.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_CONCAT_STRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CQUESTMANAGER_SECTIONNAMES_PASS29
#define FABLE_RETAIL_QUEST_SECTION_OVERFLOW_PASS29
#define FABLE_RETAIL_CTCDAYORNIGHTONLYSUPPORT_LIFETIME
#include "fable_string.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/CTCDayOrNightOnlySupport.h"

CCharString CTCDayOrNightOnlySupport::GetSectionNameSuffix(const CCharString& name) const
{
    switch (DayNightOrBoth) {
    case DAY_ONLY:
        return name + DAY_ONLY_SUFFIX;
    case NIGHT_ONLY:
        return name + NIGHT_ONLY_SUFFIX;
    }
    return CCharString("", -1);
}
