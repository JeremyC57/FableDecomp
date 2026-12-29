// NCreatureMode::CModeWading::FrameUpdate() -- vtable slot 3: pick the wading animation group by whether the creature carries a melee weapon, then the base frame update
// Leaf: ?FrameUpdate@CModeWading@NCreatureMode@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008D75D0, 81 bytes (+15 int3 padding).
// Name: FableWin.pdb ?FrameUpdate@CModeWading@NCreatureMode@@UAEXXZ.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CMODEBASE_VIRTUALS
#define FABLE_RETAIL_CMODEBASE_PARENTTHING
#define FABLE_RETAIL_CTCCREATUREMODEMANAGER
#define FABLE_RETAIL_CMODESTANDBASE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CTCCARRYING_ISTHINGCARRYINGMELEEWEAPON
#define FABLE_RETAIL_CANIMFILTEROFGROUP_SETCURRENTGROUPNAME_DECL
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CThing.h"
#include "engine/CTCCarrying.h"
#include "engine/CTCCreatureModeManager.h"
#include "engine/CModeStandBase.h"
#include "engine/CAnimFilterOfGroup.h"

namespace NCreatureMode {
// No shared header has this class. Ego_r.pdb: CModeWading : CModeStandBase, Filter +0x68.
class CModeWading : public CModeStandBase {
public:
    virtual void FrameUpdate();                   // slot 3, 0x008D75D0
private:
    CAnimFilterOfGroup Filter;                    // +0x68
};
}

void NCreatureMode::CModeWading::FrameUpdate()
{
    if (CTCCarrying::IsThingCarryingMeleeWeapon(ParentThing))
        Filter.SetCurrentGroupName("WADING_WITH_WEAPON");
    else
        Filter.SetCurrentGroupName("WADING_NO_WEAPON");
    CModeBase::FrameUpdate();
}
