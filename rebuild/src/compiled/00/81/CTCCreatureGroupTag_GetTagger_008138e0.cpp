// CTCCreatureGroupTag::GetTagger() -- the tagger's thing when a tagger UID is set and its map entry is still active, else null
// Leaf: ?GetTagger@CTCCreatureGroupTag@@QBEPBVCThingAICreature@@XZ
// Respell (agent DEF68, 2026-12-09, run tagger; queue line 566 / PRIORITY beh61): was ?GetTagger@CTCCreatureGroupTag@@QAEPAVCThing@@XZ. Ego_r.pdb
//   (tc_creature_group_tag.obj 0x00811510, 64 bytes) and FableWin.pdb (0x026C3B70) S_GPROC32 records give the const member returning
//   const CThingAICreature*. The member map's find keeps its landed non-const binder spelling (through a const_cast); bytes unchanged.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008138E0, length 50 bytes. 14 callers in the minion kid group-tag AI state
// (0x00934107..0x009348DA; the landed IsStillValid 0x00934100 calls it as "CheckValid").
// Callees: the Members map find @ 0x00812790, CBaseIntelligentPointer::GetPItem @ 0x00A01B50 (tail jump).
// Shape: `TaggerUID > 0` on the unsigned 64-bit member is the `test edx,edx ; ja` + `cmp [eax],0 ; jbe` pair; the member's
// address (`lea eax,[ecx+28h]`) is formed once because find takes the key by reference. The node's IsActive byte
// (+0x20) gates the GetPItem tail call on the node's PMember (+0x18).
// The define set of the landed sibling CTCCreatureGroup::AddNewMember 0x00813010 (the header's map branch), plus the group-tag class.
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
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY_ORIGINAL_CHAIN
#define FABLE_RETAIL_CINTELLIGENTPOINTER_GET_ORIGINAL_CHAIN
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_FIND_MEMBER_TEMPLATE
#define FABLE_RETAIL_STLP_TREE_CONSTFIND_TEMPLATE_BODY   // const find in line: `return const_iterator(_M_find(k))`, _M_find 0x00812790 out of line
#define FABLE_RETAIL_KID_EVADE_PASS23              // engine/CTCCreatureGroupTag.h: the retail class over CTCCreatureGroup
#include "engine/CThingAICreature.h"
#include "engine/CGroupMemberData.h"
#include "engine/CTCCreatureGroup.h"
#include "engine/CTCCreatureGroupTag.h"

const CThingAICreature* CTCCreatureGroupTag::GetTagger() const
{
    if (TaggerUID > 0) {
        std::map<unsigned __int64,CGroupMemberData>::const_iterator it = Members.find(TaggerUID);
        if (it != Members.end() && it->second.IsActive)
            return it->second.PMember.Get();
    }
    return 0;
}
