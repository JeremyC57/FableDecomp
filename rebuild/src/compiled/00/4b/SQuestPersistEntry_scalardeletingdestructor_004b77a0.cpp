// std::pair<CCharString, NQuestManager::CRuntimeQuestPersistence::CPersistInfo>::`scalar deleting destructor'(unsigned int) -- the implicit destructor (persist script, quest name, then the key), then operator delete for bit 0
// Leaf: ??_G?$pair@VCCharString@@VCPersistInfo@CRuntimeQuestPersistence@NQuestManager@@@std@@QAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004B77A0, 52 bytes, thiscall, `ret 4`; written by the compiler; no caller and no stored address in Fable.exe.
// Name: the class from the object. quest_manager.obj (FableWin.pdb) has this pair, and the function stands among its members: destructor 0x004B6A80, this one, std::_Destroy 0x004B86B0;
//   VC7.1 writes the three in this order. SQuestPersistEntry, the name before, was made up.
// Callees: CCharString::~CCharString 0x0099EAE0 three times, operator delete 0x00BFE9BC.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CQUESTMANAGER
#define FABLE_RETAIL_CQUESTMANAGER_LOADGAMESTATE
#define FABLE_RETAIL_CQUESTMANAGER_ACTIVATEMULTIPLEQUESTS
#include "engine/CScriptInfo.h"
#include "engine/CScriptInfoManager.h"
#include "engine/CQuestManager.h"

typedef std::pair<CCharString, NQuestManager::CRuntimeQuestPersistence::CPersistInfo> TPersistEntry;
namespace {
// Fidelity: scaffolding, not retail. Its use makes the compiler write the deleting destructor; internal to this unit, never called.
void DeleteEntry(TPersistEntry* entry) { delete entry; }
void (*const DeleteEntryUse)(TPersistEntry*) = &DeleteEntry;
}
