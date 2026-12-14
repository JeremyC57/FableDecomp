// Flags: /O2 /Oy /W3
// Leaf: ??0CWitnessesSearchingDeed@@QAE@JW4EOpinionDeedType@@PAVCThingAICreature@@W4EOpinionPostDeedType@@PBVCFaction@@_N@Z
#define FABLE_RETAIL_POST_DEED_PASS29
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_C3DVECTOR
class CThing;
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_TRESPASSER_CREATURE_POINTER_OWNER_PASS32
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#include "engine/CThingAICreature.h"
#include "engine/CWitnessesSearchingDeed.h"

CWitnessesSearchingDeed::CWitnessesSearchingDeed(long handle, EOpinionDeedType type,
    CThingAICreature* recipient, EOpinionPostDeedType post, const CFaction* faction, bool reverse)
    : DeedHandle(handle), DeedType(type), Recipient(recipient), PostType(post),
      PFaction(faction), ReverseFactionSearch(reverse)
{
}
