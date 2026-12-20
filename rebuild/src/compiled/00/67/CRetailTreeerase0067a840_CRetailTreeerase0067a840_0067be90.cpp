// std::map<EOpinionReactionType, float>::~map() -- STLport 4.6 container destructor: the member tree's ~_Rb_tree inline (clear(): _M_erase 0x0067A840 on the root when the
//   tree holds nodes, header reset, count zeroed; then the header node freed, free 0x00BFEA14)
// Leaf: ??1?$map@W4EOpinionReactionType@@MU?$less@W4EOpinionReactionType@@@std@@V?$allocator@U?$pair@$$CBW4EOpinionReactionType@@M@std@@@3@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0067BE90, 66-byte shape, speed TU; unreferenced (no call or address reference in Fable.exe; /OPT:NOREF).
// Identity (LF15, ruling R-B1-2): map<EOpinionReactionType, float> (COpinionReactionManagerDef::PreReactionDelay at +0x60, erased by the landed ~COpinionReactionManagerDef 0x00678460, Ego_r.pdb), whose tree's _M_erase is the proven callee 0x0067A840; the spelling is in FableWin.pdb (one PDB name set).
//   Twin of 0x0067B750 (the tree destructor; same bytes but the rel32 displacements). Order: this body directly follows map::map() 0x0067BE50 (agree_pdb),
//   the container's constructor (VC7.1 emits a container's constructor and destructor together); see 0x0067B750 for the checks.
// Form: STLport's map has no user-declared destructor; the header's existing opt-in declares it and this row supplies the same empty body (the
//   member tree's destructor does the work), explicitly instantiated so VC7.1 emits the out-of-line copy retail keeps.
// Was the stand-in ??1CRetailTree_erase0067a840@@QAE@XZ over a local node model, shared with 0x0067B750 (group-1 collision).
#define FABLE_RETAIL_OPINION_STRENGTH_PASS26
#define FABLE_RETAIL_STLP_MAP_DTOR_DECL_ONLY
#define FABLE_RETAIL_STLP_MAP
#include "stlport/fable_map.h"
#include "engine/EOpinionReactionType.h"
#include "engine/EOpinionAttitudeType.h"
#include "engine/EOpinionTargetingConditionType.h"

template <class K, class V, class Compare, class A>
std::map<K, V, Compare, A>::~map()
{
}

template std::map<EOpinionReactionType, float>::~map();
