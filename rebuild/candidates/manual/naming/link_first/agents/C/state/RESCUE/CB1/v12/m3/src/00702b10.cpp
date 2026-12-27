// CTCDayOrNightOnlySupport::OnInitialActivate() -- reads from the section name of the thing whether it is there by day, by night or always
// Leaf: ?OnInitialActivate@CTCDayOrNightOnlySupport@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00702B10, 176 bytes, slot 6 of the class table 0x01264D3C.
// Callees: CQuestManager::GetDayOrNightOnlyStringFromFullSectionName 0x004AF350, CBasicString<char>::Compare 0x00411570, CCharString::~CCharString 0x0099EAE0.
// Globals: CTBaseSingletonNoDefaultAlloc<CQuestManager>::PClass 0x013B89FC, DAY_ONLY_SUFFIX 0x013BAC18, NIGHT_ONLY_SUFFIX 0x013BAC1C.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CBASICSTRING_COMPARE_BODY
#define FABLE_RETAIL_CQUESTMANAGER
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CQUESTMANAGER_DAYORNIGHTONLYSTRING
#define FABLE_RETAIL_CTHING_MOREACCESS
#define FABLE_RETAIL_CTHING_GETSERIALISATIONSECTIONNAME
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_SET
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CQUESTMANAGER_SECTIONNAMES_PASS29
#define FABLE_RETAIL_QUEST_SECTION_OVERFLOW_PASS29
#define FABLE_RETAIL_CTCDAYORNIGHTONLYSUPPORT_LIFETIME
#include "fable_string.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/CTCDayOrNightOnlySupport.h"
#include "stlport/fable_map.h"
#include "engine/CQuestManager.h"

void CTCDayOrNightOnlySupport::OnInitialActivate()
{
    CCharString suffix = CQuestManager::Get().GetDayOrNightOnlyStringFromFullSectionName(ParentThing->GetSerialisationSectionName());
    if (suffix == DAY_ONLY_SUFFIX) {
        DayNightOrBoth = DAY_ONLY;
        return;
    }
    if (suffix == NIGHT_ONLY_SUFFIX) {
        DayNightOrBoth = NIGHT_ONLY;
        return;
    }
    DayNightOrBoth = BOTH_DAY_AND_NIGHT;
}
