// CTCFollowed::IsAIFollower(const CThingAICreature* thing) const -- true when the thing is in the AI follower list
// Leaf: ?IsAIFollower@CTCFollowed@@QBE_NPBVCThingAICreature@@@Z
// NF555 (2026-11-30; type-model port onto the engine header, NF531-2): Ego_r.pdb / FableWin.pdb
//   ?IsAIFollower@CTCFollowed@@QBE_NPBVCThingAICreature@@@Z, as engine/CTCFollowed.h declares it; the row-local CTCFollowed / sentinel-list
//   view becomes the header class (AIFollowers +0x10, std::list<CIntelligentPointer<CThingAICreature> >, 4 bytes in retail), with the
//   preamble of the landed sibling IsCreatureValidFollower 0x006D4E60; the node value is compared through the base GetPItem()
//   (0x00A01B50) with the complete CThingAICreature (engine/CThingAICreature.h).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006D4DB0, length 53 bytes.
// Callees: CBaseIntelligentPointer::GetPItem @ 0x00A01B50.
// Callers: CTCFollowed::AddFollower, RemoveFollower, QuitAIFollower, CCreatureAction_PerformExpression::FinishAction,
// CAIStateGroup_MinionReactToCrime::Update.

// Layout: PDB CTCFollowed (56 bytes): Followers +0xc, AIFollowers +0x18, FrameLastIdleReaction +0x24.. -- retail lists are a
// single sentinel pointer (PDB 12 bytes), so AIFollowers sits at +0x10 and the scalars 8 lower.
// Shape: the head read once for begin() and the empty test, the thing argument loaded into ebx after it (hoisted out
// of the rotated loop), `GetPItem()` on the node value (`lea ecx,[esi+8]`), the head re-read from `this` at every
// back edge (the call may change it); `return true` / `return false` as byte exits (`mov al,1` / `xor al,al`).
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_STLP_LIST
#include "engine/CThingAICreature.h"
#include "engine/CTCFollowed.h"

bool CTCFollowed::IsAIFollower(const CThingAICreature* thing) const
{
    for (std::list<CIntelligentPointer<CThingAICreature> >::const_iterator it = AIFollowers.begin(); it != AIFollowers.end(); ++it) {
        if ((*it).GetPItem() == thing)
            return true;
    }
    return false;
}
