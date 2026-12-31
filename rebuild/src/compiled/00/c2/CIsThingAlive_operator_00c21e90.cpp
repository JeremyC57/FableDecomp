// Leaf: ?AddPlayback@CSoundEventSet@@QAEXPAUCCodaPlayback@@@Z
// Name: ForwardToMemberVirtual_00c21e90 is a generated link-only name (owner 2026-12-21, EXTRA_RULES "generated link-only stand-in names"): there was
//   insufficient naming evidence for this address (no PDB name set, symbol map, RTTI, string or SDK name), so it takes
//   <stem>_<address>; the stem (ForwardToMemberVirtual) says what the body does. descriptive_names.tsv basis generated:link-only:self-only; later evidence replaces it.
//   Self-only collision rename (owner 2026-12-21 "Allow, link-fix only"): the old self ?Op@C@@QAEXXZ was a shared catalog label, also
//   defined at 0x00C21EA0. Callers resolve through the alias table: they keep their spelling (?Add@CPlayerList@@QAEXPAUCPhysicalPlayer@@@Z), which only this address
//   defines after the rename; that spelling is the callers' own unproven guess, kept as the other candidate.
//   GameCODA 2.10 SDK searched (library bytes, strings, classes): no name.
//   The class token C is a pre-existing stand-in, kept because renaming it would move other symbols.
// The sibling 0x00C21EA0 is RemovePlayback (slot 8 of the same list).
#define FABLE_RETAIL_LIBPK_EVENT_SCRIPT_CTOR_PASS23
#define FABLE_RETAIL_PK_FRALLOC_TREE_NODES_PASS32
#define FABLE_RETAIL_PK_FRALLOC_SOUND_EVENTS_PASS32
#define FABLE_RETAIL_CSOUNDEVENTSET_AGGREGATE
#define FABLE_RETAIL_LIBPK_EVENT_LISTS_PASS33
#define FABLE_RETAIL_CSOUNDEVENTSET_ADDPLAYBACK_ONE
#include "libpk/CSoundEventSet.h"

void CSoundEventSet::AddPlayback(CCodaPlayback* playback)
{
    m_view228.Add(reinterpret_cast<CUnprovenListItem_012b39f8*>(playback));
}
