// std::map::operator[](const key_type& k) -- (map<EHeroAbility, NUISystem::CComponent*>) STLport subscript: lower_bound, insert (k, T()) when absent, return the value
// Leaf: ??A?$map@W4EHeroAbility@@PAVCComponent@NUISystem@@U?$less@W4EHeroAbility@@@std@@V?$allocator@U?$pair@$$CBW4EHeroAbility@@PAVCComponent@NUISystem@@@std@@@5@@std@@QAEAAPAVCComponent@NUISystem@@ABW4EHeroAbility@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005F9EA5, 69 bytes, thiscall `ret 4`; size-optimised TU with a frame pointer
//   (`push ebp / mov ebp,esp`, `leave`, unaligned entry).
// Identity (proven): map<EHeroAbility, NUISystem::CComponent*>::operator[]; evidence: CTCInventoryAbilities::AssignAbility 0x005F0C5F and 0x005EEFF2 index this+0x1A0 and this+0x1AC through it -- Ego_r.pdb's CTCInventoryAbilities::UnassignedIcons / AbilitiesMenuEntries (+0x1D4 / +0x1E4, 12 bytes apart in retail), both map<EHeroAbility, NUISystem::CComponent*>; the PDB name sets hold this operator[]
// Label: the manifest's "operator[]" is propagated (family H083: six byte-identical subscripts over signed
//   4-byte keys and 4-byte values; retail has no identical-code folding, so each address is one instantiation).
// Callees: _M_lower_bound 0x005F89B7 (node pointer in eax), insert(iterator, const value_type&) 0x005F9CA5 (the returned
//   iterator in the dead parameter slot).
// Model: the landed map<NUISystem::CComponent*, long>::operator[] 0x0042D1B7 with a signed key (`jge` where the pointer key
//   gives `jae`) and STLport's allocator parameter (the PDB symbol carries it): i = lower_bound(k); if (i == end() ||
//   k < (*i).first) i = insert(i, value_type(k, T())); return (*i).second (node +0x14).
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_BOUNDS_OUTOFLINE
#include "engine/EHeroAbility.h"
#include "stlport/fable_map.h"
namespace NUISystem { class CComponent; }
template NUISystem::CComponent*& std::map<EHeroAbility, NUISystem::CComponent*>::operator[](const EHeroAbility&);
