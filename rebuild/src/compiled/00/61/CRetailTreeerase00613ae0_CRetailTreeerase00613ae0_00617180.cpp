// std::map<CHeroLogBook::CHeroLogBookEntry::ECategory, NUISystem::CComponent*>::~map() -- STLport 4.6 container destructor: the member tree's ~_Rb_tree inline (clear(): _M_erase 0x00613AE0 on the root when the
//   tree holds nodes, header reset, count zeroed; then the header node freed, free 0x00BFEA14)
// Leaf: ??1?$map@W4ECategory@CHeroLogBookEntry@CHeroLogBook@@PAVCComponent@NUISystem@@U?$less@W4ECategory@CHeroLogBookEntry@CHeroLogBook@@@std@@V?$allocator@U?$pair@$$CBW4ECategory@CHeroLogBookEntry@CHeroLogBook@@PAVCComponent@NUISystem@@@std@@@7@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00617180, 66-byte shape, speed TU; unreferenced (no call or address reference in Fable.exe; /OPT:NOREF).
// Identity (LF15, ruling R-B1-2): map<CHeroLogBook::CHeroLogBookEntry::ECategory, NUISystem::CComponent*> (CTCInventoryMap::CategoriesList, cleared by the landed ~CTCInventoryMap 0x00606F80, Ego_r.pdb), whose tree's _M_erase is the proven callee 0x00613AE0; the spelling is in FableWin.pdb (one PDB name set).
//   Twin of 0x00616970 (the tree destructor; same bytes but the rel32 displacements). Order: this body directly follows map::map() 0x00617140 (agree_pdb),
//   the container's constructor (VC7.1 emits a container's constructor and destructor together); see 0x00616970 for the checks.
// Form: STLport's map has no user-declared destructor; the header's existing opt-in declares it and this row supplies the same empty body (the
//   member tree's destructor does the work), explicitly instantiated so VC7.1 emits the out-of-line copy retail keeps.
// Was the stand-in ??1CRetailTree_erase00613ae0@@QAE@XZ over a local node model, shared with 0x00616970 (group-1 collision).
#define FABLE_RETAIL_STLP_MAP_DTOR_DECL_ONLY
#define FABLE_RETAIL_STLP_MAP
#include "stlport/fable_map.h"
#include "engine/CHeroLogBook.h"
namespace NUISystem { class CComponent; }

template <class K, class V, class Compare, class A>
std::map<K, V, Compare, A>::~map()
{
}

template std::map<CHeroLogBook::CHeroLogBookEntry::ECategory, NUISystem::CComponent*>::~map();
