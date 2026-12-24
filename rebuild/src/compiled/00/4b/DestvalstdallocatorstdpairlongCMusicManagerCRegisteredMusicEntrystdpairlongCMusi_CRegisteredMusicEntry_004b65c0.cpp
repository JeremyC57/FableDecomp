// NQuestManager::CRuntimeQuestPersistence::CPersistInfo::~CPersistInfo() -- the compiler-generated destructor: destroys the persist script, then the quest name
// Leaf: ??1CPersistInfo@CRuntimeQuestPersistence@NQuestManager@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004B65C0; no vftable store.
// Name: directly before 0x004B65E0, the assignment of a class of exactly two CCharString, and ~pair<CCharString,CPersistInfo> 0x004B6A80. By emission order: CQuestCard (0x004AF240) has two strings at the same offsets and the same bytes.
//   The type records of Ego_r.pdb and FableWin.pdb mark the destructor of this class compiler-generated.
// Form: the implicit destructor of the shared class with an emission harness, as the landed 0x00A44610.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CQUESTMANAGER
#define FABLE_RETAIL_CQUESTMANAGER_LOADGAMESTATE
#define FABLE_RETAIL_CQUESTMANAGER_ACTIVATEMULTIPLEQUESTS
#include "stlport/fable_containers.h"
#include "engine/CScriptInfo.h"
#include "engine/CScriptInfoManager.h"
#include "engine/CQuestManager.h"
namespace {
// Fidelity: scaffolding, not retail: makes VC7.1 emit the implicit destructor (the row's leaf) as its COMDAT. Never called.
typedef NQuestManager::CRuntimeQuestPersistence::CPersistInfo TDestroyed;
void EmitDestructor_004b65c0(TDestroyed* p)
{
    p->TDestroyed::~TDestroyed();
}
}
