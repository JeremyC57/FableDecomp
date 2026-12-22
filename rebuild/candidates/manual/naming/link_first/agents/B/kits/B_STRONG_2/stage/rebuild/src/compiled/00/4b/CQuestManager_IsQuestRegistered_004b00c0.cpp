// Leaf: ?IsQuestRegistered@CQuestManager@@QBE_NABVCCharString@@@Z
#define FABLE_RETAIL_CCHARSTRING_SUBSTRING
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CQUESTMANAGER
#define FABLE_RETAIL_CQUESTMANAGER_LOADGAMESTATE
#define FABLE_RETAIL_CQUESTMANAGER_ACTIVEQUEST
#define FABLE_RETAIL_CQUESTMANAGER_ACTIVATEMULTIPLEQUESTS
#define FABLE_RETAIL_CQUESTMANAGER_SAVEGAMESTATE
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_FIND_NOINLINE_BODY
#define FABLE_RETAIL_STLP_FIND_RANDOM_DISPATCH
#define FABLE_RETAIL_CBASICSTRING_COMPARE_BODY
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "stlport/fable_algorithm.h"
#include "engine/CScriptBase.h"
#include "engine/CScriptInfo.h"
#include "engine/CScriptDataBase.h"
#include "engine/CMessageEventManager.h"
#include "engine/CTBaseSingleton.h"
class CScriptInfoManager;
#include "engine/CQuestManager.h"

inline CCharString GetQuestNameFromSectionName(const CCharString& name)   // the part before any '%'
{
    long pos = name.FindCharPos('%');
    if (pos > -1)
        return name.GetSubString(0, pos);
    return name;
}

bool CQuestManager::IsQuestRegistered(const CCharString& name) const
{
    CCharString questName = GetQuestNameFromSectionName(name);
    if (questName == "NULL")
        return true;
    return std::find(RegisteredQuestNames.begin(), RegisteredQuestNames.end(), questName) != RegisteredQuestNames.end();
}
