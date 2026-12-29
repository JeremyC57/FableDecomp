// CCreatureAction_ShowTrophy::FinishAction() -- removes the light over the trophy and tells the trophy that the show is over
// Leaf: ?FinishAction@CCreatureAction_ShowTrophy@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00845850.
// Callees: CBaseIntelligentPointer::GetPItem 0x00A01B50, CThing::Kill 0x004C9B80, the LowerBound of the interface map 0x0040F020 (GetTC is expanded),
//   CTCTrophy::OnShowTrophyFinishAction 0x006DD740, CCreatureActionBase::FinishAction 0x00694430.
#define FABLE_RETAIL_CCREATUREACTION_SHOWTROPHY_USE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_CINTELLIGENTPOINTER_DEREFERENCE
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_FULL_MEMBERS
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CIntelligentPointer.h"
#include "stlport/fable_containers.h"
#include "engine/ThingAlive.h"
#include "engine/CThing.h"
#include "engine/CTCBase.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CTCTrophy.h"
#include "engine/CCreatureAction_ShowTrophy.h"

void CCreatureAction_ShowTrophy::FinishAction()
{
    if (IS_THING_ALIVE(PEmitter))
        PEmitter->Kill(true);
    if (IS_THING_ALIVE(PTrophyBeingShown)) {
        CTCTrophy* trophy;
        PTrophyBeingShown->GetTC(TCI_TROPHY, &trophy);
        trophy->OnShowTrophyFinishAction(*PCreature);
    }
    CCreatureActionBase::FinishAction();
}
