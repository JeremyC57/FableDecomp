// CFactionManager::GetPFaction(const CCharString& name) -- CRC the faction name and look it up in the hash-keyed faction map; null when absent
// Leaf: ?GetPFaction@CFactionManager@@QBEPAVCFaction@@ABVCCharString@@@Z
// Retail: Fable.exe @ 0x006B93D0, 92 bytes, thiscall, `ret 4`. Label correction: the manifest's "Faction::FindFactionByHash"
// is Ego_r.pdb ?GetPFaction@CFactionManager@@QBEPAVCFaction@@ABVCCharString@@@Z (11 callers); CFactionManager::Factions is
// a CVectorMap<unsigned long, CCountedPointer<CFaction> > at +0 (Ego_r.pdb).
// Callees: CRC Calc(seed, data, length) 0x004014A0 (`__fastcall`), CVectorMap<unsigned long,CCountedPointer<CFaction>>::LowerBound
// 0x006B8AE0.
// Shape: the inline by-hash GetPFaction: the key copied into a local (homed in the dead `name` slot, the hash itself kept in a
// register for the `hash < it->first` test); the CRC arguments as `Data == 0 ? ... : ...` (null arm first).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_GETCRC_INLINE
#define FABLE_RETAIL_CVECTORMAP_ORIGINAL_FIND
#define FABLE_RETAIL_CVECTORMAP_INLINE_LOWERBOUND
#define FABLE_RETAIL_CFACTIONMANAGER_BYCRC
#include "fable_string.h"
#include "engine/CCRC.h"
#include "engine/CFactionManager.h"
inline CFaction* CFactionManager::GetPFaction(unsigned long crc) const
{
    TFactionMap::const_iterator it = Factions.Find(crc);
    if (it != Factions.end())
        return it->second.Get();
    return 0;
}
CFaction* CFactionManager::GetPFaction(const CCharString& name) const
{
    return GetPFaction(name.GetCRC());
}
