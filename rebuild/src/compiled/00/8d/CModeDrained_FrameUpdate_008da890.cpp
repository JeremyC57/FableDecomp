// NCreatureMode::CModeDrained::FrameUpdate() -- release the drainer and remove this mode when the living drainer changes mode.
// Leaf: ?FrameUpdate@CModeDrained@NCreatureMode@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x008DA890, 256 bytes; slot 3 of the vftable 0x01268234.
// Name: Ego_r.pdb and FableWin.pdb. Class from engine/NCreatureMode_CModeDrained.h, as the landed OnDeactivate 0x008DA7A0;
//   the row had flattened local models (ModeDrained, ModeStandNative, ThingNative, ModeManager, IntelligentThingPointer).
// Callees: CModeBase::FrameUpdate 0x0073AC50, CTCCreatureModeManager::GetCurrentMode 0x0073A6E0 and RemoveMode 0x0073ABA0,
//   CBaseIntelligentPointer 0x00A01B10 / 0x00A01B50 / 0x00A01B90 / 0x00A01C10.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CMODEBASE_VIRTUALS
#define FABLE_RETAIL_CMODEBASE_PARENTTHING
#define FABLE_RETAIL_CMODESTANDBASE
#define FABLE_RETAIL_CTCCREATUREMODEMANAGER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_IS_THING_ALIVE
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CThing.h"
#include "engine/NCreatureMode_CModeDrained.h"
#include "engine/ThingAlive.h"
void NCreatureMode::CModeDrained::FrameUpdate()
{
    CModeStandBase::FrameUpdate();
    if (IS_THING_ALIVE(PDrainer)) {
        CTCCreatureModeManager* pmanager;
        if (PDrainer->GetTC(CTCCreatureModeManager::StatGetInterfaceType(), &pmanager)) {
            if (pmanager->GetCurrentMode().GetType() != DrainerMode) {
                PDrainer = CIntelligentPointer<CThing>(0);
                if (GetParentThing().GetTC(CTCCreatureModeManager::StatGetInterfaceType(), &pmanager))
                    pmanager->RemoveMode(GetType());
            }
        }
    }
}
