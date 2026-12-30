// CAIStateGroup_OpinionReactionRoot::CommentToSelfIsRunnable() -- the thing reacted to is a live hero more than 3 m away
// Leaf: ?CommentToSelfIsRunnable@CAIStateGroup_OpinionReactionRoot@@AAE_NXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00984B40, 158 bytes. The address is only referenced by the static initialiser of the opinion-reaction type table
// (`mov esi,984B40h` at 0x01222924, stored into the OPINION_REACTION_TYPE_COMMENT_TO_SELF row @ 0x013BBC30).
// Callees: CBaseIntelligentPointer::GetPItem @ 0x00A01B50 (ThingReactingTo at the unaligned +0x6b, four times through one `lea esi,[edi+6Bh]`), CThing::GetPos @ 0x004C73D0 (twice).
// Shape: the three guards are nested ifs so they share the trailing `xor al,al`; the creature is read before the target is fetched; the three differences stay
// on the FPU stack; the length is an inline sqrt and the `> 3.0f` result comes back as `mov eax,1` / `xor eax,eax`.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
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
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CAISTATEGROUP_OPINIONREACTIONROOT_WIFEUPDATE
#define FABLE_RETAIL_CAISTATEGROUP_OPINIONREACTIONROOT_THINGREACTINGTO
#define FABLE_RETAIL_CAISTATEGROUP_OPINIONREACTIONROOT_COMMENTTOSELFISRUNNABLE_ONE
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CThingAICreature.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CAIBrain.h"
#include "engine/CAIStateGroup_OpinionReactionRoot.h"

bool CAIStateGroup_OpinionReactionRoot::CommentToSelfIsRunnable()
{
    if (ThingReactingTo.Get() != 0) {
        if (!ThingReactingTo.Get()->IsDead()) {
            if (ThingReactingTo.Get()->HasTC(TCI_HERO_OPINION_DEED_LOG)) {
                const CThing* creature = PBrain->Creature;
                CThing* target = ThingReactingTo.Get();
                return (target->GetPos() - creature->GetPos()).GetMagnitude() > 3.0f;
            }
        }
    }
    return false;
}
