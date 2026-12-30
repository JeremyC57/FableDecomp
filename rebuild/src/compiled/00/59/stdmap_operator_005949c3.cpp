// std::map::operator[](const key_type& k) -- (map<long, NUISystem::CComponent*>) STLport subscript: lower_bound, insert (k, T()) when absent, return the value
// Leaf: ??A?$map@JPAVCComponent@NUISystem@@U?$less@J@std@@V?$allocator@U?$pair@$$CBJPAVCComponent@NUISystem@@@std@@@4@@std@@QAEAAPAVCComponent@NUISystem@@ABJ@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005949C3, 69 bytes, thiscall `ret 4`; size-optimised TU with a frame pointer
//   (`push ebp / mov ebp,esp`, `leave`, unaligned entry).
// Identity (proven): map<long, NUISystem::CComponent*>::operator[]; evidence: CTCInventory::ConstructItemEntry 0x0058A0C7 / ConstructItemEntryPC 0x0058E208 index this+0x1FC through it (and the derived CTCInventoryAbilities::ContructItemLists 0x005F077F) -- Ego_r.pdb's CTCInventory::ItemsMenuEntries / AssignedIcons, both map<long, NUISystem::CComponent*>; the PDB name sets hold this operator[]
// Label: the manifest's "operator[]" is propagated (family H083: six byte-identical subscripts over signed
//   4-byte keys and 4-byte values; retail has no identical-code folding, so each address is one instantiation).
// Callees: _M_lower_bound 0x00593375 (node pointer in eax), insert(iterator, const value_type&) 0x00594821 (the returned
//   iterator in the dead parameter slot).
// Model: the landed map<NUISystem::CComponent*, long>::operator[] 0x0042D1B7 with a signed key (`jge` where the pointer key
//   gives `jae`) and STLport's allocator parameter (the PDB symbol carries it): i = lower_bound(k); if (i == end() ||
//   k < (*i).first) i = insert(i, value_type(k, T())); return (*i).second (node +0x14).
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_BOUNDS_OUTOFLINE
#include <new>
#include "stlport/fable_map.h"
namespace NUISystem { class CComponent; }
template NUISystem::CComponent*& std::map<long, NUISystem::CComponent*>::operator[](long const&);
