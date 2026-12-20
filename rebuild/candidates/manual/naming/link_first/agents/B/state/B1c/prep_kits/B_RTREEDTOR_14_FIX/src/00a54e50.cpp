// std::multimap<CCharString, float>::~multimap() -- STLport 4.6 container destructor: the member tree's ~_Rb_tree inline (clear(): _M_erase
//   0x00A54240 on the root when the tree holds nodes, header reset, count zeroed; then the header node freed, free 0x00BFEA14)
// Leaf: ??1?$multimap@VCCharString@@MU?$less@VCCharString@@@std@@V?$allocator@U?$pair@$$CBVCCharString@@M@std@@@3@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A54E50, 66-byte shape, speed TU; unreferenced (no call or address reference in Fable.exe; /OPT:NOREF).
// Identity (B1c, B_RTREEDTOR_14_FIX, A batch-3 ruling (2), same-tree-container hit): the only container over the tree of callee 0x00A54240 is
//   multimap<CCharString, float> (C3DAnimationStats::TimingEvents, Ego_r.pdb); FableWin.pdb spells this destructor (one PDB set). B_RTREEDTOR_14
//   had landed it as ~map<CCharString, float>, a spelling in no PDB set, following the auto-RE map label of the constructor 0x00A54E10.
//   Byte-identical twin of 0x00A54950 (the tree destructor). Order: this body directly follows the container's constructor 0x00A54E10
//   (VC7.1 emits a container's constructor and destructor together).
// Form: STLport's multimap has no user-declared destructor; the header's FABLE_RETAIL_STLP_MULTIMAP_DTOR_DECL_ONLY (B_RTREEDTOR_15) declares it
//   and this row supplies the same empty body, explicitly instantiated so VC7.1 emits the out-of-line copy retail keeps.
#define FABLE_RETAIL_STLP_MULTIMAP_DTOR_DECL_ONLY
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_MAP
#include "fable_string.h"
#include "stlport/fable_map.h"

template <class K, class V, class Compare, class A>
std::multimap<K, V, Compare, A>::~multimap()
{
}

template std::multimap<CCharString, float>::~multimap();
