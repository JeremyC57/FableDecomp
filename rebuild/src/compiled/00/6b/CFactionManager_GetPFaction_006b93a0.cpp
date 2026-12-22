// CFactionManager::GetPFaction(unsigned long hash) const -- look a faction up by its name hash in the faction vector map; null when absent
// Leaf: ?GetPFaction@CFactionManager@@QBEPAVCFaction@@K@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006B93A0, 45 bytes (+ int3 padding), `ret 4` (thiscall).
// Callers: one site, 0x006DF156.
// Callees: CVectorMap<unsigned long, CCountedPointer<CFaction> >::LowerBound(const unsigned long&) const @ 0x006B8AE0.
// Identity: Ego_r.pdb ?GetPFaction@CFactionManager@@QBEPAVCFaction@@K@Z (the by-hash overload; the by-name overload is the
//   landed 0x006B93D0, which inlines this one). CFactionManager::Factions is a CVectorMap<unsigned long,
//   CCountedPointer<CFaction> > at +0 (Ego_r.pdb; retail 12-byte STLport vector: First +0, Last +4).
// Shape: the inline CVectorMap::Find `it = LowerBound(key); if (it == Last || key < it->first) it = Last;` (the `Last`
//   load kept in esi, the key re-read from its argument slot), then `it != Last ? it->second.Data : 0`.
// Label correction: the catalog `CVectorMap_Lookup` is descriptive.
// Emission: retail expands this member in the by-name overload 0x006B93D0 and keeps this copy for CTCTrophy::GlobalUpdate, so it is an inline
//   member of the CFactionManager TU: a pick-any COMDAT here and in the 0x006B93D0 row (rule 3 home, inline body + address helper).
#define FABLE_RETAIL_CCHARSTRING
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
namespace {
// Fidelity: scaffolding, not retail: takes the member's address, so this object emits the inline body as a pick-any COMDAT. The helper is
// internal to this TU and unreferenced.
typedef CFaction* (CFactionManager::*GetPFactionByCRC)(unsigned long) const;
GetPFactionByCRC ReferenceGetPFactionByCRC()
{
    return &CFactionManager::GetPFaction;
}
}
