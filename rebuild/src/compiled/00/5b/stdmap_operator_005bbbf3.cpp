// std::map::operator[](const key_type& k) -- (map<EClothingSuitPart, long>) STLport subscript: lower_bound, insert (k, T()) when absent, return the value
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005BBBF3, 69 bytes, thiscall `ret 4`; size-optimised TU with a frame pointer
//   (`push ebp / mov ebp,esp`, `leave`, unaligned entry).
// Identity (proven): map<EClothingSuitPart, long>::operator[]; evidence: CTCInventoryClothing::SetUpSelectedClothes 0x005B4795 and OnItemHighlighted 0x005B5BE6 index this+0x140 through it -- Ego_r.pdb's CTCInventoryClothing::CurrentClothingSelected (+0x15C behind larger debug containers), map<EClothingSuitPart, long>; the PDB name sets hold this operator[]
// Label: the manifest's "operator[]" is propagated (family H083: six byte-identical subscripts over signed
//   4-byte keys and 4-byte values; retail has no identical-code folding, so each address is one instantiation).
// Callees: _M_lower_bound 0x005BAC73 (node pointer in eax), insert(iterator, const value_type&) 0x005BBADC (the returned
//   iterator in the dead parameter slot).
// Model: the landed map<NUISystem::CComponent*, long>::operator[] 0x0042D1B7 with a signed key (`jge` where the pointer key
//   gives `jae`) and STLport's allocator parameter (the PDB symbol carries it): i = lower_bound(k); if (i == end() ||
//   k < (*i).first) i = insert(i, value_type(k, T())); return (*i).second (node +0x14).
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/005bbbf3 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ??A?$map@W4EClothingSuitPart@@JU?$less@W4EClothingSuitPart@@@std@@V?$allocator@U?$pair@$$CBW4EClothingSuitPart@@J@std@@@3@@std@@QAEAAJABW4EClothingSuitPart@@@Z
// Flags: /O2 /Oy /W3
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_BOUNDS_BODY_PASS22
#define FABLE_RETAIL_STLP_TREE_BOUNDS_OUTOFLINE
#include "engine/EClothingSuitPart.h"
#include "stlport/fable_map.h"

template long& std::map<EClothingSuitPart,long>::operator[](const EClothingSuitPart&);
