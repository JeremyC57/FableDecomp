// CThingAICreature::SetNewBrain(CDefPointer<const CBrainDef> brain) -- tells the idle scheduler (when present) a new brain is coming, builds a brain
//   for this creature from the def over the main game component, world, thing and player managers, and installs it in the counted brain pointer
// Leaf: ?SetNewBrain@CThingAICreature@@QAEXV?$CDefPointer@$$CBVCBrainDef@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00833010, 178 bytes (+14 int3). `ret 4` (the def pointer passed by value).
// Port (agent BEH29, 2026-12-06): was a local model (stand-in CThingAICreature / CThing / CTCIdleScheduler / CAIBrain classes, a free
//   GetThingManager() helper and the made-up callee spellings ?OnNewBrain_008018b0@CTCIdleScheduler@@QAEXXZ,
//   ?GetPlayerManager@CThingAICreature@@QAEPAVCPlayerManager@@XZ, ?PeekWorld@CThingAICreature@@QAEPAVCWorld@@XZ and
//   ?GetDisplayEngine@CThingAICreature@@QAEPAVCDisplayEngine@@XZ); now the shared headers, binding the callees' PDB spellings (Ego_r + FableWin):
//   0x008018B0 ?Clear@CTCIdleScheduler@@QAEXXZ (engine/CTCIdleScheduler.h), 0x004C7A00 ?GetPlayerManager@CThing@@IAEAAVCPlayerManager@@XZ,
//   0x004C7AA0 ?GetWorld@CThing@@IAEAAVCWorld@@XZ and 0x004C7A70 ?PeekComponent@CThing@@QBEABVCMainGameComponent@@XZ (engine/CThing.h), the
//   CAIBrain ctor 0x0088C160 (engine/CAIBrain.h, the NF198 reference form) and ?Reset@?$CCountedPointer@VCAIBrain@@@@QAEXPAVCAIBrain@@@Z
//   0x00834E40 on PBrain (+0x1A8, engine/CThingAICreature.h FABLE_RETAIL_CTHINGAICREATURE_DEBUGRENDER). The idle scheduler is
//   CThing::GetTC<CTCIdleScheduler> (FABLE_RETAIL_CTHING_GETTC_EXPANDED: the presence bit word +0x38 bit 19 = TCI_IDLE_SCHEDULER 211,
//   CVectorMap::LowerBound 0x0040F020). The thing manager is CThing::GetThingManager() (FABLE_RETAIL_CTHING_GETTHINGMANAGER, inline in retail:
//   `mov ebx,[0x013B8A1C]` ahead of the getter calls).
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CTHINGAICREATURE_HOMEBUILDING
#define FABLE_RETAIL_CTHINGAICREATURE_SAVE
#define FABLE_RETAIL_CTHINGAICREATURE_DEBUGRENDER
#define FABLE_RETAIL_CTHINGAICREATURE_SETNEWBRAIN
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHING_MANAGERACCESS
#define FABLE_RETAIL_CTHING_GETTHINGMANAGER
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CCOUNTEDPOINTER_RESET_CAMERA_DECL
#define FABLE_RETAIL_CAIBRAIN_CTOR_PASS23
#include "fable_string.h"
#include "engine/CDefClassBase.h"
#include "engine/CThing.h"
#include "engine/CDefPointer.h"
#include "stlport/fable_containers.h"
#include "engine/EMovementType.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CThingCreatureDef.h"
#include "engine/CThingAICreature.h"
#include "engine/CAIBrain.h"
#include "engine/CTCIdleScheduler.h"

void CThingAICreature::SetNewBrain(CDefPointer<const CBrainDef> brain)
{
    CTCIdleScheduler* idle_scheduler;
    if (GetTC(&idle_scheduler))
        idle_scheduler->Clear();
    PBrain.Reset(new CAIBrain(PeekComponent(), GetWorld(), GetThingManager(), GetPlayerManager(), *this, brain));
}
