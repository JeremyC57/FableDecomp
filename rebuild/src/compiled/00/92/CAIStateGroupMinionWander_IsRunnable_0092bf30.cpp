// CAIStateGroup_MinionWander::IsRunnable() -- runnable while the minion was rendered last frame
// Leaf: ?IsRunnable@CAIStateGroup_MinionWander@@UAE_NXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0092BF30, 20 bytes, `ret`; vtable 0x0128B0C8 slot 11.
// NF562 (2026-12-01, NF554 slot-named row): was the placeholder ?Is@C@@QAEDXZ on a row-local pointer chain; now the override of
//   engine/CAIStateGroup_MinionWander.h (FABLE_RETAIL_CAISTATEGROUP_MINIONWANDER) through the inline GetCreature (PBrain +4 -> creature
//   +0x18) and CThing::GetTCGraphicAppearance (+0x64). Self = the slot label, Ego_r.pdb / FableWin.pdb.
//   NF542-2: Ego_r 0x0094F050 (20 bytes) calls ?WasRenderedLastFrame@CTCGraphicAppearance@NGraphicAppearance@@QBE_NXZ only, as retail
//   (0x004BD200); FableWin 0x02B4D1E0 calls GetCreature, GetTCGraphicAppearance, WasRenderedLastFrame.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#define FABLE_RETAIL_CAIBRAIN_CREATURE_REFERENCE
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE_WASRENDERED
#define FABLE_RETAIL_CAISTATEGROUP_MINIONWANDER
#include "engine/CThingAICreature.h"
#include "engine/NGraphicAppearance_CTCGraphicAppearance.h"
#include "engine/CAIStateGroup_MinionWander.h"
#include "engine/CAIBrain.h"

bool CAIStateGroup_MinionWander::IsRunnable()
{
    return GetCreature().GetTCGraphicAppearance()->WasRenderedLastFrame() ? true : false;
}
