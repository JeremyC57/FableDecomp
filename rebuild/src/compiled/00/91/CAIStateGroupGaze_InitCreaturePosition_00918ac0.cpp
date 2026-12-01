// CAIStateGroup_Gaze::InitCreaturePosition() -- when runnable, with a 30% chance places the creature near a free gaze marker (within 1 unit); returns whether it was placed
// Leaf: ?InitCreaturePosition@CAIStateGroup_Gaze@@MAE_NXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00918AC0, length 129 bytes (+ int3 padding), `ret`.
// Callees: `this`'s virtual slot 11 (+0x2c, IsRunnable), CAIStateGroupBase::GetPWorldSeed @ 0x008FCFD0, GFROR13 @ 0x00497890 (__fastcall;
//   the inline GFRandom), CAIStateGroup_Gaze::FindFreeGazePos @ 0x00918880, CThing::GetPos @ 0x004C73D0,
//   CThingCreatureBase::AutoPlaceNear(const C3DVector&, float) @ 0x00665DF0. Constants: 2^32 @ 0x0122DCB4, 30.0f @ 0x0128FDD0.
// NF561 (2026-11-30, NF554-1 slot-named row, slot 3 of vftable 0x0128FDEC): onto engine/CAIStateGroup_Gaze.h (FABLE_RETAIL_CAISTATEGROUP_GAZE +
//   _UPDATE + _RTTI_DECLS declare the protected virtual InitCreaturePosition, slot 3, and FindFreeGazePos) as the landed sibling 0x00918B90
//   (Update); Ego_r.pdb / FableWin.pdb ?InitCreaturePosition@CAIStateGroup_Gaze@@MAE_NXZ, with engine/GFRandom.h for the world random step.
//   Second check (NF542-2): the Ego_r twin 0x0093C520 calls the slot +0x2C virtual, GetPWorldSeed, GFROR13, FindFreeGazePos, GetPos, AutoPlaceNear (`ret`), FableWin 0x02BB3C20 IsRunnable, GetPWorldSeed, GFRandom, FindFreeGazePos, GetPos, GetCreature, AutoPlaceNear; slot 13 (ret 8) of vftable 0x0128FDEC is agree_pdb. Was the row-local public ?InitCreaturePosition@CAIStateGroup_Gaze@@QAE_NXZ.
// Shape: the random draw (range 100) compared as a float against 30 (`fild ; jge ; fadd 2^32 ; fcomp`, the ordered `<`); the marker is a
//   named local taken before the creature (a named local, esi), so the creature load precedes the `push 1.0f` and the GetPos call.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGCREATUREBASE_AUTOPLACENEAR
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#define FABLE_RETAIL_CAIBRAIN_CREATURE_REFERENCE
#define FABLE_RETAIL_CAISTATEGROUP_GAZE
#define FABLE_RETAIL_CAISTATEGROUP_GAZE_UPDATE
#define FABLE_RETAIL_CAISTATEGROUP_GAZE_RTTI_DECLS
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CThing.h"
#include "engine/CThingAICreature.h"
#include "engine/CAIStateGroupBase.h"
#include "engine/CAIBrain.h"
#include "engine/GFRandom.h"
#include "engine/CAIStateGroup_Gaze.h"

bool CAIStateGroup_Gaze::InitCreaturePosition()
{
    if (IsRunnable()) {
        if (GFRandom(100, GetPWorldSeed()) < 30.0f) {
            CThingGameObject* marker = FindFreeGazePos();
            CThingAICreature& creature = GetCreature();
            return creature.AutoPlaceNear(((CThing*)marker)->GetPos(), 1.0f);
        }
    }
    return false;
}
