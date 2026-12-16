// CTCDivineWrath::OnRemove() -- the remove path: FinalCleanup
// Leaf: ?OnRemove@CTCDivineWrath@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0078FD50, thiscall, tail jump to FinalCleanup 0x0078FAF0 (no ret).
// Identity (P4A_R11B4; rulings R11b, R11d item e): CTCDivineWrath vftable 0x0126BE84 slot 2, the CTCBase OnRemove slot (CTCBase vftable 0x0125BE0C slot 2 =
//   0x006867F0 ?OnRemove@CTCBase@@UAEXXZ, agree_pdb, the anchor); this address sits in that one slot only, and the base's body differs.
//   Ego_r.pdb and FableWin.pdb both declare a public virtual OnRemove in CTCDivineWrath; retail has no direct call to this address.
// Was: the extern "C" forwarder stand-in CTCDivineWrath_FinalCleanup -> ForwardTarget_0078faf0 (the file keeps its name, ruling NAME-R1).
// Opt-ins as in the landed sibling row CTCDivineWrath_OnKill_0078fd40.cpp (OnKill, slot 14, the same tail call).
#define FABLE_RETAIL_CVECTORMAP_INLINE_LOWERBOUND
#define FABLE_RETAIL_DIVINE_FINALCLEANUP
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_STATTYPEFLAGS
#define FABLE_RETAIL_CTHING_GETTC_ORIGINAL_CHAIN
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY_ORIGINAL_CHAIN
#define FABLE_RETAIL_CINTELLIGENTPOINTER_GET_ORIGINAL_CHAIN
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_CTCSPECIALABILITIES_FULL
#define FABLE_RETAIL_CTCVOLUMECONTAINMENTTRACKER_UPDATE
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE_MOVEMENT
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE_LIGHTINGCHANNEL
#include "engine/CThingCreatureBase.h"
#include "engine/CTCDivineWrath.h"
#include "engine/CTCSpecialAbilities.h"
#include "engine/CTCVolumeContainmentTracker.h"
#include "engine/NGraphicAppearance_CTCGraphicAppearance.h"
#include "engine/ThingAlive.h"
void CTCDivineWrath::OnRemove()
{
    FinalCleanup();
}
