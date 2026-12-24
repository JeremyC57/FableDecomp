// CTCCreatureGroup::IsActiveMember(const CThingAICreature* member) -- the member is alive and its map entry is flagged active
// Leaf: ?IsActiveMember@CTCCreatureGroup@@QBE_NPBVCThingAICreature@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00812F70, length 72 bytes. Called by CTCCreatureGroupTag::SetTagger (0x008137B0).
// Callee: the Members map find @ 0x00812790 (STLport _Rb_tree::_M_find on an unsigned __int64 key, find itself expanded in place; returns the node, the
// header node standing for end()).
// Shape: a null member or one whose Dead bit (CThing +0x91 bit 0; PDB +0xa1, the retail CThing is 0x10 bytes shorter
// in front) is set is not active. The 8-byte UniqueID (CThing +0x18) is copied into an 8-byte frame temporary because
// find takes `const unsigned __int64&` and the UID is the by-value result of GetUniqueID(). The found node is compared
// with the map's header pointer (Members +0, the STLport `_M_header`), and the CGroupMemberData::IsActive byte sits at
// node +0x20 (node: color/parent/left/right, key +0x10, value +0x18 = {CIntelligentPointer PMember, bool IsActive}).
// Members are the PDB names of CTCCreatureGroup (map at +0x18, same offset in retail).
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
#define FABLE_RETAIL_STLP_TREE_CONSTFIND
#include "engine/CWorld.h"
#include "engine/CThingAICreature.h"
#include "engine/CGroupMemberData.h"
#include "engine/CTCCreatureGroup.h"

bool CTCCreatureGroup::IsActiveMember(const CThingAICreature* member) const
{
    if (member != 0 && !member->IsDead()) {
        std::map<unsigned __int64, CGroupMemberData>::const_iterator it = Members.find(member->GetUniqueID());
        if (it != Members.end())
            return it->second.IsActive;
    }
    return false;
}
