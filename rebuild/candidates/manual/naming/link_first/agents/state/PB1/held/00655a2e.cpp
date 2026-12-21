// Leaf: ?pop_front@?$list@JV?$allocator@J@std@@@std@@QAEXXZ
// Name fix (PB1, kit PB1_HDRHOME_2): self respelt from ?pop_front@@YIXPAUMyList@@@Z to the Ego_r.pdb + FableWin.pdb spelling
//   ?pop_front@?$list@JV?$allocator@J@std@@@std@@QAEXXZ that the landed caller(s) already bind (wrong binding: they bound a non-row pick-any
//   copy). The row emits the body from the copy owner 0x00683770's own declarations as the explicit instantiation of the member template;
//   comdat_cmp IDENTICAL to 0x00683770's copy, grade RELOCATION_MATCH.
#define FABLE_RETAIL_HEAD_DEED_PASS29
#define FABLE_RETAIL_CTCCREATUREOPINIONOFHERO_HEADPENDINGDEED
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CTCVILLAGE
#define FABLE_RETAIL_CTCVILLAGE_WITNESSEDCRIME
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_STLP_LIST_REVERSE
#define FABLE_RETAIL_CTCHEROOPINIONDEEDLOG
#define FABLE_RETAIL_CTCHEROOPINIONDEEDLOG_DEEDS
#define FABLE_RETAIL_CTCHEROOPINIONDEEDLOG_COMPLETE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CPLAYERMANAGER
#define FABLE_RETAIL_PLAYER
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_POPBACK
#define FABLE_RETAIL_CTCCREATUREOPINIONOFHERO
#define FABLE_RETAIL_CTCCREATUREOPINIONOFHERO_DEEDS
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CThing.h"
#include "engine/CTCBase.h"
#include "engine/CThingPlayerCreature.h"
#include "engine/CPlayerManager.h"
#include "engine/CPlayer.h"
#include "engine/EOpinionDeedType.h"
#include "engine/CTCCreatureOpinionOfHero.h"
#include "stlport/fable_map.h"
#include "engine/COpinionDeed.h"
#include "engine/CTCHeroOpinionDeedLog.h"
#include "engine/COpinionDeedEffectsDef.h"
#include "engine/CMainGameComponent.h"
#include "engine/CWorld.h"
#include "engine/CTCCreatureModeManager.h"
#include "engine/CTCVillageMember.h"
#include "engine/CTCVillage.h"
#include "engine/NCreatureMode.h"

// Explicit instantiation of the shared-header template body: emits the pick-any COMDAT retail 0x00655A2E is.
template void std::list<long, std::allocator<long> >::pop_front();