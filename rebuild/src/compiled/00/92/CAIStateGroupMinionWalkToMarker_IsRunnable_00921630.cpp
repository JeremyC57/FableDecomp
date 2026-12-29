// CAIStateGroup_MinionWalkToMarker::IsRunnable() -- runnable when the creature's AI scratchpad asks for a walk to a marker (random or nearest different) and a thing with the marker's script name exists
// Leaf: ?IsRunnable@CAIStateGroup_MinionWalkToMarker@@MAE_NXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00921630, length 175 bytes.
// Callees: CVectorMap::LowerBound 0x0040F020 (the expanded GetTC<CTCAIScratchpad>; its result is not tested), CCharString copy constructor 0x0099EC30 / destructor 0x0099EAE0,
//   CAIStateGroupBase::PeekThingSearchTools 0x008FD000, CThingSearchTools::GetPFirstThing<CThingFilter_HasScriptName, CThing> 0x0056D050.
// Shape: the name is a named copy and the filter holds its own; the bool result is declared outside their block (kept in bl across both destructors).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAISTATEGROUPBASE_PEEK
#define FABLE_RETAIL_CAISTATEGROUPBASE_PEEK_PROTECTED
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_FIRSTTHING_DECL
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/C3DVector.h"
#include "engine/C2DVector.h"
#include "engine/CThingAICreature.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CAIStateGroupBase.h"
#include "engine/CAIBrain.h"
#include "engine/CTCAIScratchpad.h"
#include "engine/CThingSearchTools.h"
#include "engine/CThingFilter_HasScriptName.h"

class CAIStateGroup_MinionWalkToMarker : public CAIStateGroupBase {
protected:
    virtual bool IsRunnable();
};

bool CAIStateGroup_MinionWalkToMarker::IsRunnable()
{
    CTCAIScratchpad* scratchpad;
    GetCreature().GetTC(&scratchpad);
    if (scratchpad->ScriptingStateGroup == ESSG_WALK_TO_RANDOM || scratchpad->ScriptingStateGroup == ESSG_WALK_TO_NEAREST_DIFFERENT) {
        bool found;
        {
            CCharString name(scratchpad->TargetName);
            CThingFilter_HasScriptName filter(name);
            CThing* marker;
            found = PeekThingSearchTools().GetPFirstThing(filter, &marker);
        }
        if (found)
            return true;
    }
    return false;
}
