// CTCCreatureGroupTag::RemoveMember(const CThingAICreature* member) -- base removal, then re-pick the tagger if the tagger left
// Leaf: ?RemoveMember@CTCCreatureGroupTag@@UAE_NPBVCThingAICreature@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00813860, length 55 bytes (+9 int3). CTCCreatureGroupTag vtable 0x012432F4
// slot 29 (CTCCreatureGroup slot 29 = RemoveMember 0x00813100, called here non-virtually).
// Callees: CTCCreatureGroup::RemoveMember @ 0x00813100, CTCCreatureGroupTag::FindNewTagger @ 0x008137E0 (private, Ego_r.pdb `?FindNewTagger@CTCCreatureGroupTag@@AAE_NXZ`; FINDINGS chunk 399, was "ChooseNewTagger") (first active
// member becomes the tagger, else TaggerUID = 0; its bool result is dropped).
// Shape: two separate exits (`mov al,1` / `xor al,al`); the 64-bit equality compares the low then the high dword with the
// member's word on the right (`TaggerUID == member->GetUniqueID()`).
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCBOASTINGCROWDCONTROL
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_CLEAR_OUTOFLINE
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#define FABLE_RETAIL_STLP_TREE_FIND_MEMBER_TEMPLATE
#define FABLE_RETAIL_KID_EVADE_PASS23
#include "engine/CWorld.h"
#include "engine/CThingAICreature.h"
#include "engine/CGroupMemberData.h"
#include "engine/CTCCreatureGroup.h"
#include "engine/CTCCreatureGroupTag.h"

bool CTCCreatureGroupTag::RemoveMember(const CThingAICreature* member)
{
    if (CTCCreatureGroup::RemoveMember(member)) {
        if (TaggerUID == member->GetUniqueID())
            FindNewTagger();
        return true;
    }
    return false;
}
