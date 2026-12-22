// CSoundEventSet::RemovePlayback(CCodaPlayback* playback) -- take a playback off the set's list of active playbacks
// Leaf: ?RemovePlayback@CSoundEventSet@@QAEXPAUCCodaPlayback@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C21EA0, 11 bytes: `add ecx,228h ; mov eax,[ecx] ; jmp [eax+20h]` (tail jump, so the argument stays on the stack and slot 8 pops it).
// Identity: the list at set +0x228 (class table 0x012B3B58, node pool at +0x210) has Remove in slot 8 and Add in slot 9 (libpk/PKCTRList.h); called by CCodaPlayback::Detach 0x00C27A60 on the manager's
//   set (+0x2C) with the playback; the sibling 0x00C21E90 is slot 9, called when a playback starts (0x00C271F0).
// Name: descriptive (libpk has no PDB and no RTTI). It had the generated link-only name ForwardToMemberVirtual_00c21ea0, declared without its argument.
#define FABLE_RETAIL_LIBPK_EVENT_SCRIPT_CTOR_PASS23
#define FABLE_RETAIL_PK_FRALLOC_TREE_NODES_PASS32
#define FABLE_RETAIL_PK_FRALLOC_SOUND_EVENTS_PASS32
#define FABLE_RETAIL_CSOUNDEVENTSET_AGGREGATE
#define FABLE_RETAIL_LIBPK_EVENT_LISTS_PASS33
#define FABLE_RETAIL_CSOUNDEVENTSET_PLAYBACK_CALLS
#include "libpk/CSoundEventSet.h"

void CSoundEventSet::RemovePlayback(CCodaPlayback* playback)
{
    m_view228.Remove(reinterpret_cast<CUnprovenListItem_012b39f8*>(playback));
}
