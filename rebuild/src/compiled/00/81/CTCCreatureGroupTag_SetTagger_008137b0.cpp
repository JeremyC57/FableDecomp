// CTCCreatureGroupTag::SetTagger(const CThingAICreature* tagger) -- record an active member as the tagger (UID + frame); always returns false
// Leaf: ?SetTagger@CTCCreatureGroupTag@@QAE_NPBVCThingAICreature@@@Z
// Naming (agentNF31, 2026-11-12): parameter respelled const CThing* -> const CThingAICreature* (Ego_r.pdb 0x00811460 + FableWin.pdb
//   0x026C3B20 ?SetTagger@CTCCreatureGroupTag@@QAE_NPBVCThingAICreature@@@Z; the landed caller 0x009341C0 binds it).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008137B0, length 45 bytes (+3 int3). Callers: the minion kid group-tag AI
// state (0x009341AE, 0x00934381).
// Callees: CTCCreatureGroup::IsActiveMember @ 0x00812F70, the world-frame getter @ 0x0049D870 (mov eax,[0x013B89BC]).
// Shape: both exits end in `xor al,al` -- the function's bool result is a constant false (the effect is the two stores).
// TaggerUID (+0x28, unsigned __int64) is copied dword by dword from CThing::UniqueID (+0x18), then TaggedFrame (+0x30)
// takes the current frame. PDB names: CTCCreatureGroupTag {TaggerUID +0x28, TaggedFrame +0x30}, sizeof 0x38.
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

bool CTCCreatureGroupTag::SetTagger(const CThingAICreature* tagger)
{
    if (IsActiveMember(tagger)) {
        TaggerUID = tagger->GetUniqueID();
        TaggedFrame = CWorld::GetFrame();
    }
    return false;
}