// CGameScriptInterface::CreateExperienceOrb(const C3DVector&, long) const -- an experience orb that does not fade away
// Leaf: ?CreateExperienceOrb@CGameScriptInterface@@UBE?AVCScriptThing@@ABVC3DVector@@J@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0089FBB0, slot 103 of the class table 0x01260F0C (its one reference).
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_STLP_THING_FILL_EXIT_PASS33
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_EXPERIENCE_ORB_CREATE_PASS29
#define FABLE_RETAIL_CTCDEXPERIENCEORB_SETTODECAYOVERTIME
#include "engine/CGameScriptInterface.h"
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CThing.h"
#include "engine/ThingAlive.h"
#include "engine/CGameDefinitionManager.h"
#include "stlport/fable_containers.h"
#include "engine/CTCDExperienceOrb.h"

// The empty handle is built in place at the last return (0x0089FC57: ??0CBaseClass, the class table, two zero words).
inline CScriptThing::CScriptThing() {}

CScriptThing CGameScriptInterface::CreateExperienceOrb(const C3DVector& pos, long experience) const
{
    long def_index = CGameDefinitionManager::Get().GetDefGlobalIndexFromName("THING_EXPERIENCE_ORB");
    if (def_index > 0) {
        CThing* thing = CTCDExperienceOrb::Create(def_index, pos);
        if (IS_THING_ALIVE(thing)) {
            CTCDExperienceOrb* orb;                                      // not set when the component is missing: retail goes on all the same
            thing->GetTC(&orb);
            orb->SetExperiencePoints(experience);
            orb->SetToDecayOverTime(false);
            return thing->GetScriptThing();
        }
    }
    return CScriptThing();
}
