// std::map::operator[](const key_type& k) -- (map<FRONTEND_SCREEN, NUISystem::CComponent*>) STLport subscript: lower_bound, insert (k, T()) when absent, return the value
// Leaf: ??A?$map@W4FRONTEND_SCREEN@@PAVCComponent@NUISystem@@U?$less@W4FRONTEND_SCREEN@@@std@@V?$allocator@U?$pair@$$CBW4FRONTEND_SCREEN@@PAVCComponent@NUISystem@@@std@@@5@@std@@QAEAAPAVCComponent@NUISystem@@ABW4FRONTEND_SCREEN@@@Z
// Port (P4B_R7FIX2; PLAN4 rulings R7 / C5-R1, R7f follow-on): P4B_STL4's measured port, held on R7b until P4B_R7FIX gave
//   stlport/fable_map.h the STLport 4.6.2 `_Link_type` bound return. The row-local STLport model is replaced by the unmodified
//   stlport/fable_map.h (FABLE_RETAIL_STLP_TREE_BOUNDS_OUTOFLINE, FABLE_RETAIL_STLP_MAP); the row keeps its element types. LEAFEQ PASS against HEAD (same bytes and
//   relocations under the callee map; the private _M_lower_bound is now spelt as STLport declares it).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0059B5D7, 69 bytes, thiscall `ret 4`; size-optimised TU with a frame pointer
//   (`push ebp / mov ebp,esp`, `leave`, unaligned entry).
// Identity (proven): map<FRONTEND_SCREEN, NUISystem::CComponent*>::operator[]; evidence: CFrontEndManager::SetMainMenuDefName 0x00595A06 indexes this+0x54 through it four times -- Ego_r.pdb's CFrontEndManager::m_mapScreens (+0x54), map<FRONTEND_SCREEN, NUISystem::CComponent*>; the PDB name sets hold this operator[]
// Label: the manifest's "operator[]" is propagated (family H083: six byte-identical subscripts over signed
//   4-byte keys and 4-byte values; retail has no identical-code folding, so each address is one instantiation).
// Callees: _M_lower_bound 0x0059AF83 (node pointer in eax), insert(iterator, const value_type&) 0x0059B559 (the returned
//   iterator in the dead parameter slot).
// Model: the landed map<NUISystem::CComponent*, long>::operator[] 0x0042D1B7 with a signed key (`jge` where the pointer key
//   gives `jae`) and STLport's allocator parameter (the PDB symbol carries it): i = lower_bound(k); if (i == end() ||
//   k < (*i).first) i = insert(i, value_type(k, T())); return (*i).second (node +0x14).
#define FABLE_RETAIL_STLP_TREE_BOUNDS_OUTOFLINE
#define FABLE_RETAIL_STLP_MAP
#include <new>
#include "stlport/fable_map.h"
#pragma optimize("s", on)
enum FRONTEND_SCREEN { FRONTEND_SCREEN_0 };
namespace NUISystem { class CComponent; }

template NUISystem::CComponent*& std::map<FRONTEND_SCREEN, NUISystem::CComponent* >::operator[](FRONTEND_SCREEN const&);
