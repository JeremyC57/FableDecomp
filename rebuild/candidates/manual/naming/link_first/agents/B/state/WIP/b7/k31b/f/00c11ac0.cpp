// Flags:    /EHsc
// Leaf: ?FindEvent@CSoundEventManager@@UAEHIABVCET@LHA@@@Z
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
// Callees: PKCProtectionInstance ctor/dtor 0x00C0FFC0 / 0x00C0FFE0 over g_lock_0143bb14 (0x0143BB14),
//   CObjectMap_00c196a0::Find 0x00C196A0 (the landed spelling; the map pointer sits at +0x68 of the manager's +4 owner),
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
extern PKCCriticalSection g_lock_0143bb14;          // 0x0143BB14: the module's critical section


struct CEntry_00c119d0;                             // the entry type slot 18 takes (landed 0x00C119D0)

struct CUnprovenEntryTable_00C11AC0 {               // the object's entry table (no evidence of its class)
    virtual void UnprovenSlot00();
    virtual void UnprovenSlot01();
    virtual void UnprovenSlot02();
    virtual void UnprovenSlot03();
    virtual unsigned long GetEntryCount(unsigned long group);                    // slot 4
    virtual unsigned long GetGroupCount();                                       // slot 5
    virtual CEntry_00c119d0* GetEntry(unsigned long group, unsigned long index); // slot 6
};

struct CObject_00c196a0 {                           // the entry CObjectMap::Find returns
    virtual void UnprovenSlot00();
    virtual void UnprovenSlot01();
    virtual void UnprovenSlot02();
    virtual void UnprovenSlot03();
    virtual void UnprovenSlot04();
    virtual CUnprovenEntryTable_00C11AC0* GetEntryTable();                      // slot 5
};

class CNamedEntry;
struct SObjectKey;
class CObjectMap { public:                         // the libpk object map (landed 0x00C196A0)
    CNamedEntry* Find(const SObjectKey* key);     // 0x00C196A0
};

struct CUnprovenOwner_00C11AC0 {                    // the manager's +4 owner
    unsigned char _pad[0x68];
    CObjectMap* m_pObjectMap;                       // +0x68
};

int CSoundEventManager::FindEvent(unsigned int tag, const LHA::CET& et)
{
    PKCProtectionInstance lock(&g_lock_0143bb14);
    const SObjectKey* key = reinterpret_cast<const SObjectKey*>(&et);
    CObject_00c196a0* object = reinterpret_cast<CObject_00c196a0*>(reinterpret_cast<CUnprovenOwner_00C11AC0*>(Owner)->m_pObjectMap->Find(key));
    if (object == 0)
        return -1;
    for (unsigned long group = 0; group < object->GetEntryTable()->GetGroupCount(); ++group) {
        for (unsigned long index = 0; index < object->GetEntryTable()->GetEntryCount(group); ++index) {
            CEntry_00c119d0* entry = object->GetEntryTable()->GetEntry(group, index);
            int state = FindEvent(tag, reinterpret_cast<LHA::CDriver*>(entry));   // slot 18 (+72), the driver overload 0x00C119D0
            if (state >= 0)
                return state;
        }
    }
    return -1;
}
