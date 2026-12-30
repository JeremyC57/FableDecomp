// CAIStateGroup_LightHomeCandle::IsCandleInNeedOfChanging(const CThing& candle) const -- for a creature with a village: true when the candle burns and should not, or does not burn and should
// Leaf: ?IsCandleInNeedOfChanging@CAIStateGroup_LightHomeCandle@@QBE_NABVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00946730, 175 bytes, `ret 4`.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
// Callees: CVectorMap::LowerBound const 0x004365B0 (PeekTC expanded twice, 0x23 and 0x27), CTCVillageMember::GetPVillage 0x007EE540, the virtual ShouldBeLit (slot 15).
// Shape: both components are used without a look at whether the search has found them.
// Classes: the shared headers.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#define FABLE_RETAIL_CLIGHTDEF
#define FABLE_RETAIL_CTCLIGHT_ACTIVE_PASS27
#define FABLE_RETAIL_CAISTATEGROUP_LIGHTHOMECANDLE_VIRTUAL_MODEL
#define FABLE_RETAIL_CAISTATEGROUP_LIGHTHOMECANDLE_REAL_PCANDLE
#define FABLE_RETAIL_CAISTATEGROUP_LIGHTHOMECANDLE_CANDLECALLS
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CThing.h"
#include "engine/CThingAICreature.h"
#include "engine/CRGBColour.h"
#include "engine/CTCVillageMember.h"
#include "engine/CTCLight.h"
#include "engine/CAIStateGroupBase.h"
#include "engine/CAIBrain.h"
#include "engine/CAIStateGroup_LightHomeCandle.h"

bool CAIStateGroup_LightHomeCandle::IsCandleInNeedOfChanging(const CThing& candle) const
{
    const CTCVillageMember* villager;
    GetCreature().PeekTC(TCI_VILLAGE_MEMBER, &villager);
    if (villager->GetPVillage()) {
        const CTCLight* light;
        candle.PeekTC(TCI_LIGHT, &light);
        if (ShouldBeLit())
            return !light->IsActive();
        return light->IsActive();
    }
    return false;
}
