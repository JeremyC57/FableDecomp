// NCreatureMode::CModeDragonRearUp::OnActivate() -- base activation, then suspend the parent creature's AI while the dragon rears up
// Leaf: ?OnActivate@CModeDragonRearUp@NCreatureMode@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x008D69F0, 27 bytes (virtual, `ret`): CModeStandBase::OnActivate 0x008621A0 (qualified), then, when the parent
//   thing's CClass type (+0x10) is 1, CThingAICreature::SuspendAI 0x00833A10 (true, this).
// Name evidence: Ego_r.pdb 0x00817D70 and FableWin.pdb 0x02864D90 ?OnActivate@CModeDragonRearUp@NCreatureMode@@UAEXXZ; retail symbol map tier P1 (vt, cdx: the
//   retail RTTI vftable of NCreatureMode::CModeDragonRearUp). Was the shared made-up `?OnActivate@CModeDragonRearUp@@QAEXXZ` (three definers,
//   0x008D69D0 / 0x008D69F0 / 0x008D6AA0: group-1 collision).
// Class: no shared header models NCreatureMode::CModeDragonRearUp; a local declaration over the shared engine/CModeStandBase.h, with the
//   define set of the landed 0x008E7CF0 CModeBriarRoseTeleportIntangible::OnDeactivate (the same base call + SuspendAI shape).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHING_ORIGINAL_VTABLE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CTHINGAICREATURE_DRAINED
#define FABLE_RETAIL_CMODEBASE_VIRTUALS
#define FABLE_RETAIL_CMODESTANDBASE
#define FABLE_RETAIL_CMODESTANDBASE_ACTIVATE
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CDefClassBase.h"
#include "engine/CDefinitionManager.h"
#include "engine/CThing.h"
#include "engine/CThingBaseDef.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CThingAICreature.h"
#include "engine/CTCCreatureModeManager.h"
#include "engine/CModeStandBase.h"

namespace NCreatureMode {
class CModeDragonRearUp : public CModeStandBase {
public:
    virtual void OnActivate();
};

void CModeDragonRearUp::OnActivate()
{
    CModeStandBase::OnActivate();
    if (ParentThing.GetType() == 1)
        ((CThingAICreature&)ParentThing).SuspendAI(true, this);
}

}
