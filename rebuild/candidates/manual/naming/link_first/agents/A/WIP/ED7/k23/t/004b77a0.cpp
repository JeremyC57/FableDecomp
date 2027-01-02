#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CQUESTMANAGER
#define FABLE_RETAIL_CQUESTMANAGER_LOADGAMESTATE
#define FABLE_RETAIL_CQUESTMANAGER_ACTIVATEMULTIPLEQUESTS
#include "engine/CScriptInfo.h"
#include "engine/CScriptInfoManager.h"
#include "engine/CQuestManager.h"
typedef std::pair<CCharString, NQuestManager::CRuntimeQuestPersistence::CPersistInfo> TPersistEntry;
namespace {
void DeleteEntry(TPersistEntry* entry) { delete entry; }
}
