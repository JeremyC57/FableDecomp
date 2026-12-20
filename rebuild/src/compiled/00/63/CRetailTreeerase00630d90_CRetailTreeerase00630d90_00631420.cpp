// std::map<unsigned long, CCharString>::~map() -- STLport 4.6 container destructor: the member tree's ~_Rb_tree inline (clear(): _M_erase 0x00630D90 on the root when the
//   tree holds nodes, header reset, count zeroed; then the header node freed, free 0x00BFEA14)
// Leaf: ??1?$map@KVCCharString@@U?$less@K@std@@V?$allocator@U?$pair@$$CBKVCCharString@@@std@@@3@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00631420, 66-byte shape, speed TU; unreferenced (no call or address reference in Fable.exe; /OPT:NOREF).
// Identity (LF16, ruling R-B1-2): map<unsigned long, CCharString> (CUIDef::ActionMap at +0x1C4 (Ego_r layout; NF50 nf44 entry 55), Ego_r.pdb), whose tree's _M_erase is the proven callee 0x00630D90; the spelling is in FableWin.pdb (one PDB name set).
//   Twin of 0x006311D0 (the tree destructor; same bytes but the rel32 displacements). Order: this body directly follows map::map() 0x006313E0 (agree_pdb),
//   the container's constructor (VC7.1 emits a container's constructor and destructor together); see 0x006311D0 for the checks.
// Form: STLport's map has no user-declared destructor; the header's existing opt-in declares it and this row supplies the same empty body (the
//   member tree's destructor does the work), explicitly instantiated so VC7.1 emits the out-of-line copy retail keeps.
// Was the stand-in ??1CRetailTree_erase00630d90@@QAE@XZ deriving from std::map<unsigned long, CCharString> (NF50 form; its _M_erase call already bound the callee's STLport spelling), shared with 0x006311D0 (group-1 collision).
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#define FABLE_RETAIL_STLP_MAP_DTOR_DECL_ONLY
#define FABLE_RETAIL_STLP_MAP
#include "stlport/fable_map.h"

template <class K, class V, class Compare, class A>
std::map<K, V, Compare, A>::~map()
{
}

template std::map<unsigned long, CCharString>::~map();
