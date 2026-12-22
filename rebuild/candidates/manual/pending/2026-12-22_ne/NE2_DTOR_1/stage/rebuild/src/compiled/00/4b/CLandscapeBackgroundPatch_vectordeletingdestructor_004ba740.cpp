// CQuestManager::CActiveQuest::`scalar deleting destructor'(unsigned int flags) -- the destructor 0x004B9B90, then operator delete when bit 0 of the flags is set; returns this
// Leaf: ??_GCActiveQuest@CQuestManager@@QAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004BA740, 30 bytes, thiscall, `ret 4`. Non-virtual form (the class has no vftable slot for it); compiler-generated.
// Name: FableWin.pdb has this spelling (object debug/quest_manager.obj, symbol 534); one PDB set is enough. No other deleting destructor calls that
//   destructor.
// Callees: ??1CActiveQuest@CQuestManager@@QAE@XZ 0x004B9B90, operator delete 0x00BFE9BC.
// Was the stand-in ?VecDel@T@@QAEPAXI@Z.
// Fidelity: the helper below is scaffolding, not retail: it destroys an object, so that VC7.1 emits the deleting destructor as a pick-any COMDAT. Never called.
#define FABLE_RETAIL_CQUESTMANAGER
#define FABLE_RETAIL_CQUESTMANAGER_ACTIVEQUEST
#define FABLE_RETAIL_CQUESTMANAGER_ACTIVEQUEST_DTOR
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CQuestManager.h"

namespace {
void EmitCActiveQuestDeletingDestructor(CQuestManager::CActiveQuest* p)
{
    p->~CActiveQuest();
}
}
