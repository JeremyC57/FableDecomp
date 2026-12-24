// CTCCreatureGroup::RemoveMember(const CThingAICreature* member) -- erase a member from the group map; an emptied shutdown-on-empty group kills its owner
// Leaf: ?RemoveMember@CTCCreatureGroup@@UAE_NPBVCThingAICreature@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00813100, length 122 bytes (vtable 0x0124326C slot 29).
// Callees: map::find @ 0x00812790, map::erase(const key&) @ 0x00813640, CThing::Kill(bool) @ 0x004C9B80.
// Shape: find and erase each take the by-value result of GetUniqueID(), so retail writes the one key slot before find and again before
// erase (one named local for both calls is written only once: 110 bytes); the emptiness test reads
// the map's node count at +0x1C.
// Layout: Ego_r.pdb CTCCreatureGroup (0x28): MemberCount +0xC, ActiveMemberCount +0x10, ShutdownOnEmpty +0x14,
// Members +0x18 = STLport map<unsigned __int64, CGroupMemberData> {_M_header, _M_node_count}. A node holds the key at +0x10
// and CGroupMemberData at +0x18: PMember +0x18 (8 bytes), IsActive +0x20, JoinedFrame +0x24, DeactivatedFrame +0x28.
// Retail CThing: UniqueID +0x18, Dead bit +0x91. Vtable 0x0124326C: slot 29 RemoveMember, 30 DeactivateMember,
// 31 ActivateMember.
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
#define FABLE_RETAIL_STLP_TREE_ERASE_KEY_DECL_ONLY
#include "engine/CWorld.h"
#include "engine/CThingAICreature.h"
#include "engine/CGroupMemberData.h"
#include "engine/CTCCreatureGroup.h"

bool CTCCreatureGroup::RemoveMember(const CThingAICreature* member)
{
    if (!member)
        return false;
    if (Members.find(member->GetUniqueID()) != Members.end()) {
        Members.erase(member->GetUniqueID());
        --MemberCount;
        if (ShutdownOnEmpty && Members.size() == 0)
            ParentThing->Kill(false);
    }
    return true;
}
