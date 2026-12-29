// Leaf: ?FindEvent@CSoundEventManager@@UAEHIABVCET@LHA@@@Z
// Flags: /EHsc
// Name (naming follow-on g01, 2026-12-14; F-NFB20-2): 0x00C11AC0 is slot 17 (+68) of the libpk engine vtable 0x012B2748, the LHA::CEngine slot
//   that Ego_r.pdb (LF_CLASS 0x62CC0) and FableWin.pdb both declare as `int FindEvent(unsigned, const LHA::CET&)` at vftable offset 68; the retail `ret N` agrees.
//   The class is the libpk descriptive owner (no PDB or RTTI). Only the row's own name changed: the local views below are the landed
//   ones, so every callee keeps its landed spelling, and the comments that follow describe them under the old stand-in name.
// Descriptive: class CSoundEventManager; the basis is in rebuild/oracles/descriptive_names.tsv.
// CSoundEventManager::FindFirstEntryState(void* tag, const SObjectKey_00c196a0* key) -- vtable 0x012B2748 slot 17: under the module lock, resolve the key through the owner's object map, then walk the found object's entry table (group by group, entry by entry) and return the first non-negative state slot 18 reports for (tag, entry); -1 when the key resolves to nothing or no entry has a state
// Vendor naming V2 (plan phase 1, header-first): PKCProtectionInstance / PKCCriticalSection come from the shared libpk/PKCProtectionInstance.h (was a local copy).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C11AC0, 320 bytes (no padding after: the next function starts at once), thiscall
//   `ret 8`, EH-framed (one state: the lock).
// Identity: the only reference is vtable 0x012B2748 slot 17 (0x012B278C) -- the libpk sound-event manager of the landed
//   sweep1 class set (CSoundEventManager: ~CSoundEventManager 0x00C13470 stores that vtable; DispatchToEntry slot 24,
//   CountWaitingEvents slot 30, CountPlayingEvents slot 31). libpk has no PDB or RTTI: the method name is descriptive. The
//   catalog's "Combat_IterateAnimationsForCombo" is propagated.
// Callees: PKCProtectionInstance ctor/dtor 0x00C0FFC0 / 0x00C0FFE0 over g_soundSystemLock (0x0143BB14),
//   PKCEventTriggers::Find 0x00C196A0 (the pointer sits at +0x68 of the manager's +4 owner),
//   the found object's virtual slot 5 (its entry table) and the table's slots 4 / 5 / 6 (entry count of a group, group
//   count, entry (group, index)), and this manager's own slot 18 0x00C119D0 (state of (tag, entry); landed under the
//   descriptive CCombatStateTable_00c119d0::ProcessAnimationState).
// Shape: the getters are virtual and re-called every iteration (as retail); unsigned counters; three exits (none, a state,
//   exhausted), each destroying the lock. The entry is a named local: as a nested argument VC7.1 loads this manager's
//   vtable before the GetEntry call and keeps `this` only in the frame (321v320); the parameter order (tag, key) is retail's
//   (Find gets the second argument, slot 18 the first). Virtual slots whose meaning is unknown are named UnprovenSlotNN.
#define FABLE_RETAIL_CSOUNDEVENTMANAGER_LHA_ENGINE
#include "libpk/CSoundEventManager.h"
#include "libpk/PKCProtectionInstance.h"
extern PKCCriticalSection g_soundSystemLock;          // 0x0143BB14: the module's critical section


#include "libpk/PKCEventTriggers.h"       // the map of the events, 0x00C196A0

struct CUnprovenOwner_00C11AC0 {                    // the manager's +4 owner
    unsigned char _pad[0x68];
    PKCEventTriggers* m_pEventTriggers;             // +0x68
};

int CSoundEventManager::FindEvent(unsigned int tag, const LHA::CET& et)
{
    PKCProtectionInstance lock(&g_soundSystemLock);
    CNamedEntry* entry = reinterpret_cast<CUnprovenOwner_00C11AC0*>(Owner)->m_pEventTriggers->Find(et);
    if (entry == 0)
        return -1;
    for (unsigned long subEvent = 0; subEvent < entry->GetList()->GetSubEventCount(); ++subEvent) {
        for (unsigned long variation = 0; variation < entry->GetList()->GetVariationCount(subEvent); ++variation) {
            CDriver* driver = entry->GetList()->GetDriver(subEvent, variation);
            int state = FindEvent(tag, reinterpret_cast<LHA::CDriver*>(driver));   // slot 18 (+72), the driver overload 0x00C119D0
            if (state >= 0)
                return state;
        }
    }
    return -1;
}
