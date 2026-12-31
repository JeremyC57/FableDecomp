// CFaction::SetAsAlliedWithFaction(const CFaction& faction) -- drop the faction from the enemy set and add it to the allied set
// Leaf: ?SetAsAlliedWithFaction@CFaction@@QAEXABV1@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006B94E0, 42 bytes, thiscall `ret 4`.
// Identity (FINDINGS chunk 386 sibling): Ego_r.pdb `?SetAsAlliedWithFaction@CFaction@@QAEXABV1@@Z` (name set) -- the argument is the
//   other CFaction, whose Name (CCharString) sits at +0, so `faction.Name` is the pointer itself; callers CGameScriptInterface::SetFactionAsAlliedToFaction (0x00890870 family) call it on both factions.
// The catalog name SetAlliedToFaction(const CCharString&) was descriptive; manifest "CTCInventory::Copy" is propagated.
// Callees: STLport _Rb_tree<CCharString, CCharString, _Identity, less, allocator>::erase(const key_type&) @ 0x004BB270
//   (the erased count dropped) and ::insert_unique(const value_type&) @ 0x004AC380 (pair<iterator,bool> through
//   the hidden pointer into an 8-byte frame temporary, dropped) -- set::erase / set::insert inline.
// Layout: CFaction from Ego_r.pdb is 36 bytes with 16-byte sets; the shipped STLport set is 12 bytes (_M_header,
//   _M_node_count, _M_key_compare), so EnemyFactions sits at +0x10 (PDB +0x14). No engine header exists for CFaction.
// Replaces a VC6-era _Tree set model (retail STL is STLport) and a descriptive name/signature.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_INSERT_UNIQUE_DECL_ONLY
#define FABLE_RETAIL_STLP_TREE_ERASE_KEY_DECL_ONLY
#define FABLE_RETAIL_CFACTION_SCRIPTRELATIONS
#include "engine/CFaction.h"

void CFaction::SetAsAlliedWithFaction(const CFaction& faction)
{
    EnemyFactions.erase(faction.Name);
    AlliedFactions.insert(faction.Name);
}
