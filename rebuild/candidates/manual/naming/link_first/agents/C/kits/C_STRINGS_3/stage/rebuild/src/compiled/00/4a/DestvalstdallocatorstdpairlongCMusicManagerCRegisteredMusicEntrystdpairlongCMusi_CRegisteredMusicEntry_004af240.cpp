// CQuestManager::CQuestCard::~CQuestCard() -- the compiler-generated destructor: destroys the script name, then the definition name
// Leaf: ??1CQuestCard@CQuestManager@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004AF240; no vftable store.
// Name: after ~CBoast 0x004AF220; chain ~T 0x004AF240, ??_G 0x004B7600, std::_Destroy 0x004B83B0. By emission order: CPersistInfo (0x004B65C0) has two strings at the same offsets and the same bytes.
//   The type records of Ego_r.pdb and FableWin.pdb mark the destructor of this class compiler-generated.
// Form: the implicit destructor of the shared class with an emission harness, as the landed 0x00A44610.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CQUESTMANAGER
#define FABLE_RETAIL_CQUESTMANAGER_ACTIVEQUEST
#define FABLE_RETAIL_CQUESTMANAGER_BOASTMADE
#define FABLE_RETAIL_CQUESTMANAGER_POSTBOAST
#define FABLE_RETAIL_CQUESTMANAGER_FAILUREBOOKKEEP
#include "stlport/fable_containers.h"
#include "engine/CCountedPointer.h"
#include "engine/CQuestManager.h"
namespace {
// Fidelity: scaffolding, not retail: makes VC7.1 emit the implicit destructor (the row's leaf) as its COMDAT. Never called.
typedef CQuestManager::CQuestCard TDestroyed;
void EmitDestructor_004af240(TDestroyed* p)
{
    p->TDestroyed::~TDestroyed();
}
}
