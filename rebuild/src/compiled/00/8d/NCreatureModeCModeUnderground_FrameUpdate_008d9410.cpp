// NCreatureMode::CModeUnderground::FrameUpdate() -- vtable slot 3: the base frame update, then an underground creature whose linked thing (component 0x111) is gone or dead kills itself
// Leaf: ?FrameUpdate@CModeUnderground@NCreatureMode@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008D9410, 109 bytes (+3 int3 padding).
// Name: FableWin.pdb ?FrameUpdate@CModeUnderground@NCreatureMode@@UAEXXZ.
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
#include "engine/CTCGeneratedCreature.h"
#include "engine/CTCCreatureModeManager.h"
#include "engine/CModeStandBase.h"
#include "engine/CAnimFilterOfGroup.h"

namespace NCreatureMode {
// No shared header has this class. Ego_r.pdb: CModeUnderground : CModeStandBase, Filter +0x68, OldTargetingFlags +0x74.
class CModeUnderground : public CModeStandBase {
public:
    virtual void FrameUpdate();                   // slot 3, 0x008D9410
private:
    CAnimFilterOfGroup Filter;                    // +0x68
    unsigned long OldTargetingFlags;              // +0x74
};
}

void NCreatureMode::CModeUnderground::FrameUpdate()
{
    CModeBase::FrameUpdate();
    const CTCGeneratedCreature* generated;
    if (ParentThing.PeekTC(TCI_GENERATED_CREATURE, &generated)) {
        if (!generated->PGenerator.Get() || generated->PGenerator.Get()->IsDead())
            ParentThing.Kill(false);
    }
}
