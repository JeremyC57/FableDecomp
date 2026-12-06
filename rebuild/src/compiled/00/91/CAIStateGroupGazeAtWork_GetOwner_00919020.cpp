// Leaf: ?GetOwner@CAIStateGroup_GazeAtWork@@MAEPAVCThingBuilding@@XZ
// Retail: Fable.exe @ 0x00919020 (mov eax,[ecx+4] ; mov eax,[eax+0x18] ; lea ecx,[eax+0x170] ; jmp CBaseIntelligentPointer::GetPItem 0x00A01B50):
//   PBrain -> Creature -> WorkBuilding.Get().
// Respell + port (agent BEH11, from agent BEH10's held respell; NAME_FIXES_QUEUE PRIORITY beh8 ?M@S@@ line): was ?M@S@@QAEPAXXZ, a made-up
//   spelling landed at six addresses; the PDB spelling (Ego_r + FableWin) at retail vftable slot 14 of CAIStateGroup_GazeAtWork = 0x00919020. R522-7: the
//   class is polymorphic, so it comes from engine/CAIStateGroup_GazeAtWork.h's landed _RUNNABLE retail branch + the new add-only nested opt-in _GETOWNER (the GetOwner override declaration), not a local pad struct; PBrain / Creature / WorkBuilding from the shared headers (CAIStateGroupBase
//   _MEMBERS, CAIBrain, CThingAICreature _WORKBUILDING), GetWorkBuilding's inline body (FableWin ?GetWorkBuilding@CThingAICreature@@QBEPAVCThingBuilding@@XZ,
//   inline in retail) defined here as engine/CThingAICreature.h asks.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CTHINGAICREATURE_HOMEBUILDING   // _SAVE and its nested _WORKBUILDING sit inside _HOMEBUILDING (declarations only)
#define FABLE_RETAIL_CTHINGAICREATURE_SAVE
#define FABLE_RETAIL_CTHINGAICREATURE_WORKBUILDING
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CAISTATEGROUP_GAZE
#define FABLE_RETAIL_CAISTATEGROUP_GAZE_UPDATE
#define FABLE_RETAIL_CAISTATEGROUP_GAZEATWORK_RUNNABLE
#define FABLE_RETAIL_CAISTATEGROUP_GAZEATWORK_GETOWNER
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CTCBase.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CThingAICreature.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CAIStateGroupBase.h"
#include "engine/CAIBrain.h"
#include "engine/C3DVector.h"
#include "engine/CRightHandedSet.h"
#include "engine/CThingBuilding.h"
#include "engine/CAIStateGroup_GazeAtWork.h"
inline CThingBuilding* CThingAICreature::GetWorkBuilding() const { return WorkBuilding.Get(); }
CThingBuilding* CAIStateGroup_GazeAtWork::GetOwner()
{
    return PBrain->Creature->GetWorkBuilding();
}
