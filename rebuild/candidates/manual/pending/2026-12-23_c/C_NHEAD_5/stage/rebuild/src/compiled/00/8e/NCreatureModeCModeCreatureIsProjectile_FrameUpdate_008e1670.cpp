// NCreatureMode::CModeCreatureIsProjectile::FrameUpdate() -- the CModeBase frame update (0x0073AC50), then Recover (0x008E08C0) once the creature has no shot definition component (TCI_SHOT_DEFINITION, 119)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008E1670, length 33 bytes.
// Leaf: ?FrameUpdate@CModeCreatureIsProjectile@NCreatureMode@@UAEXXZ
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
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CThing.h"
#include "engine/CTCCreatureModeManager.h"
#include "engine/CModeStandBase.h"
#include "engine/CAnimFilterOfGroup.h"
#include "engine/CThingCreatureBase.h"

namespace NCreatureMode {
// No shared header has this class. Members: Ego_r.pdb, sizeof 0x88 as in retail.
class CModeCreatureIsProjectile : public CModeStandBase {
public:
    virtual void FrameUpdate();                   // slot 3, 0x008E1670
private:
    void Recover();                               // 0x008E08C0
    C3DVector StartThrow;                         // +0x68
    CAnimFilterOfGroup Filter;                    // +0x74
    unsigned long OldTargetFlags;                 // +0x80
    CThingCreatureBase* PCreature;                // +0x84
};
}

void NCreatureMode::CModeCreatureIsProjectile::FrameUpdate()
{
    CModeBase::FrameUpdate();
    if (!PCreature->HasTC(TCI_SHOT_DEFINITION))
        Recover();
}
