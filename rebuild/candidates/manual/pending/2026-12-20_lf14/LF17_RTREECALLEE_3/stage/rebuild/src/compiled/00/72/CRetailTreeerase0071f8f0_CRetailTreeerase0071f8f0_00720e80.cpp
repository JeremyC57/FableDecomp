// std::map<CCharString, pair<long, CDateAndTime> >::~map() -- STLport 4.6 container destructor: the member tree's ~_Rb_tree inline (clear(): _M_erase
//   0x0071F8F0 on the root when the tree holds nodes, header reset, count zeroed; then the header node freed, free 0x00BFEA14)
// Leaf: ??1?$map@VCCharString@@U?$pair@JVCDateAndTime@@@std@@U?$less@VCCharString@@@3@V?$allocator@U?$pair@$$CBVCCharString@@U?$pair@JVCDateAndTime@@@std@@@std@@@3@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00720E80, speed TU; unreferenced (no call or address reference in Fable.exe; /OPT:NOREF).
// Identity (LF17): map<CCharString, pair<long, CDateAndTime> > (Ego_r CTCHeroMorph::CustomToBankIndex), whose tree's _M_erase is 0x0071F8F0; the spelling is
//   in the PDB name sets (one-PDB proven). Twin of 0x007208E0 (the tree destructor). Order: this body directly follows map::map() 0x00720E40 (agree_pdb).
// Form: STLport's map has no user-declared destructor; the header's existing opt-in declares it and this row supplies the same empty body (the
//   member tree's destructor does the work), explicitly instantiated so VC7.1 emits the out-of-line copy retail keeps.
// Was the stand-in ??1CRetailTree_erase0071f8f0@@QAE@XZ over a local node model, shared with 0x007208E0 (group-1 collision).
#define FABLE_RETAIL_STLP_MAP_DTOR_DECL_ONLY
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_MAP
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "stlport/fable_map.h"
#include "engine/CDateAndTime.h"

template <class K, class V, class Compare, class A>
std::map<K, V, Compare, A>::~map()
{
}

template std::map<CCharString, std::pair<long, CDateAndTime> >::~map();
