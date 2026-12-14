// std::map::operator[](const key_type& k) -- (map<long, long>) STLport subscript: lower_bound, insert (k, T()) when absent, return the value
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005B30BB, 69 bytes, thiscall `ret 4`; size-optimised TU with a frame pointer
//   (`push ebp / mov ebp,esp`, `leave`, unaligned entry).
// Identity (proven): map<long, long>::operator[]; evidence: its callers are CTCInventoryTrade::InitialiseBuyableItems 0x005A30A1 (a local map) and CGameScriptInterface::RegisterTimer 0x006E79E0 -- Ego_r.pdb's CGameScriptInterface::ScriptTimers and CTCInventoryTrade::SpecialItemsToDelete are map<long, long>, one COMDAT for every user; the PDB name sets hold this operator[]
// Label: the manifest's "operator[]" is propagated (family H083: six byte-identical subscripts over signed
//   4-byte keys and 4-byte values; retail has no identical-code folding, so each address is one instantiation).
// Callees: _M_lower_bound 0x005B1DD9 (node pointer in eax), insert(iterator, const value_type&) 0x005B2EA7 (the returned
//   iterator in the dead parameter slot).
// Model: the landed map<NUISystem::CComponent*, long>::operator[] 0x0042D1B7 with a signed key (`jge` where the pointer key
//   gives `jae`) and STLport's allocator parameter (the PDB symbol carries it): i = lower_bound(k); if (i == end() ||
//   k < (*i).first) i = insert(i, value_type(k, T())); return (*i).second (node +0x14).
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/005b30bb (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ??A?$map@JJU?$less@J@std@@V?$allocator@U?$pair@$$CBJJ@std@@@2@@std@@QAEAAJABJ@Z
// Flags: /O2 /Oy /W3
#pragma optimize("s",on)
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_BOUNDS_OUTOFLINE
#include "stlport/fable_map.h"
namespace std {
template long& map<long,long >::operator[](long const&);
}
