// CTCCreatureGroup::IsMember(const CThingAICreature*) const -- false for a null or dead thing; otherwise whether its unique id is a key of the Members map
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00812F20, length 76 bytes (+ int3 padding).
// Callees: map<unsigned __int64, CGroupMemberData> node lookup @ 0x00812790 (STLport _M_find: the node or
// the header; manifest "Faction_FindMemberIndex" is propagated).
// Layout = Ego_r.pdb CTCCreatureGroup: MemberCount +0xc, ActiveMemberCount +0x10, ShutdownOnEmpty +0x14,
// Members +0x18 (STLport map: the header node pointer first). CThing (retail, 0x10 below the PDB):
// UniqueID +0x18, the Dead bit = bit 0 of the flag byte +0x91 (PDB +0xa1).
// Shape: two SEQUENTIAL early `return false` tests (null, then Dead) put the shared `xor al,al` exit right
// after the second test (the `||` form or a nested success block places it at the end); the 64-bit id is
// copied into the 8-byte frame (low word first) and passed by const reference; `find(id) != end()` reads
// the header after the call and becomes the full-register `xor edx,edx ; setne dl ; mov al,dl` bool.
// Leaf: ?IsMember@CTCCreatureGroup@@QBE_NPBVCThingAICreature@@@Z
// NF555 (2026-11-30; type-model port onto the engine header, NF531-2): Ego_r.pdb / FableWin.pdb
//   ?IsMember@CTCCreatureGroup@@QBE_NPBVCThingAICreature@@@Z, as engine/CTCCreatureGroup.h declares it; the row-local CThing /
//   CGroupMemberMap / CTCCreatureGroup view becomes the header classes (the preamble of the landed sibling AddNewMember 0x00813010):
//   the member's Dead bit / UniqueID through CThing::IsDead / GetUniqueID, the lookup through the STLport map's const find (inline), whose
//   out-of-line _M_find is 0x00812790 (the std-scoped spelling the table already binds from 0x00813010).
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
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_CONSTFIND_TEMPLATE_BODY     // the const find body visible (inline)
#define FABLE_RETAIL_STLP_TREE_MFIND_NOINLINE             // _M_find body visible, out of line: 0x00812790 (the declaration-only form adds an /alternatename line)
#include "engine/CThingAICreature.h"
#include "engine/CGroupMemberData.h"
#include "engine/CTCCreatureGroup.h"

bool CTCCreatureGroup::IsMember(const CThingAICreature* member) const
{
    if (member == 0)
        return false;
    if (member->IsDead())
        return false;
    std::map<unsigned __int64, CGroupMemberData>::const_iterator it = Members.find(member->GetUniqueID());
    return it != Members.end();                     // end() read after the call (retail reloads the header node)
}
