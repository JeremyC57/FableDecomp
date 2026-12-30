// std::map::operator[](const key_type& k) -- (map<CTCInventoryAbilities::EUISpellCategory, NUISystem::CComponent*>) STLport subscript: lower_bound, insert (k, T()) when absent, return the value
// Leaf: ??A?$map@W4EUISpellCategory@CTCInventoryAbilities@@PAVCComponent@NUISystem@@U?$less@W4EUISpellCategory@CTCInventoryAbilities@@@std@@V?$allocator@U?$pair@$$CBW4EUISpellCategory@CTCInventoryAbilities@@PAVCComponent@NUISystem@@@std@@@6@@std@@QAEAAPAVCComponent@NUISystem@@ABW4EUISpellCategory@CTCInventoryAbilities@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005F9E60, 69 bytes, thiscall `ret 4`; size-optimised TU with a frame pointer
//   (`push ebp / mov ebp,esp`, `leave`, unaligned entry).
// Identity (proven): map<CTCInventoryAbilities::EUISpellCategory, NUISystem::CComponent*>::operator[]; evidence: 0x005EEFF2 indexes this+0x194 through it -- the map just before the two map<EHeroAbility, NUISystem::CComponent*> at +0x1A0 / +0x1AC that 0x005F9EA5 serves: Ego_r.pdb's CTCInventoryAbilities::CategoriesLists (+0x1C4, 16 bytes before UnassignedIcons +0x1D4 and AbilitiesMenuEntries +0x1E4), map<CTCInventoryAbilities::EUISpellCategory, NUISystem::CComponent*>; FableWin.pdb names this map's operator[](key_type&&) (its later STL), confirming the type
// Label: the manifest's "operator[]" is propagated (family H083: six byte-identical subscripts over signed
//   4-byte keys and 4-byte values; retail has no identical-code folding, so each address is one instantiation).
// Callees: _M_lower_bound 0x005F8992 (node pointer in eax), insert(iterator, const value_type&) 0x005F9C88 (the returned
//   iterator in the dead parameter slot).
// Model: the landed map<NUISystem::CComponent*, long>::operator[] 0x0042D1B7 with a signed key (`jge` where the pointer key
//   gives `jae`) and STLport's allocator parameter (the PDB symbol carries it): i = lower_bound(k); if (i == end() ||
//   k < (*i).first) i = insert(i, value_type(k, T())); return (*i).second (node +0x14).
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_BOUNDS_OUTOFLINE
#include <new>
#include "stlport/fable_map.h"
class CTCInventoryAbilities {
public:
    enum EUISpellCategory { UI_SPELL_CATEGORY_0 };
};
namespace NUISystem { class CComponent; }
template NUISystem::CComponent*& std::map<CTCInventoryAbilities::EUISpellCategory, NUISystem::CComponent*>::operator[](CTCInventoryAbilities::EUISpellCategory const&);
