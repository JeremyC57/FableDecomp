// std::_Rb_tree<...>::~_Rb_tree() of the map<EObjectAugmentationType, CObjectAugmentationSoundSet> tree -- STLport 4.6 _tree.h destructor: clear() inline (when the tree holds nodes, _M_erase 0x00769650
//   on the root, then the header's left / parent / right reset and the count zeroed), then the inline _Rb_tree_base destructor frees the header node (free 0x00BFEA14)
// Leaf: ??1?$_Rb_tree@W4EObjectAugmentationType@@U?$pair@$$CBW4EObjectAugmentationType@@VCObjectAugmentationSoundSet@@@std@@U?$_Select1st@U?$pair@$$CBW4EObjectAugmentationType@@VCObjectAugmentationSoundSet@@@std@@@3@U?$less@W4EObjectAugmentationType@@@3@V?$allocator@U?$pair@$$CBW4EObjectAugmentationType@@VCObjectAugmentationSoundSet@@@std@@@3@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0076A6B0, 66-byte shape, speed TU; unreferenced (no call or address reference in Fable.exe; /OPT:NOREF).
// Identity (LF15, ruling R-B1-2): the tree type is the proven callee's: 0x00769650 is STLport _M_erase of map<EObjectAugmentationType, CObjectAugmentationSoundSet> (CTCObjectAugmentations::InitSounds +0x24 / LoopingSounds +0x34 (Ego_r layout), Ego_r.pdb; see that row).
//   Retail holds two bodies over that callee that differ only in their rel32 call displacements (same targets), 0x0076A6B0 and 0x0076AD30: the tree's destructor
//   and the container's (which holds the tree as its member _M_t and inlines this whole body). Retail links without identical-COMDAT folding
//   (/DEBUG defaults NOREF,NOICF; B_RTREEDTOR ICF addendum), so both stay.
// Order (R-B1-2 step 2): (a) PDB name sets: no ~_Rb_tree instance name (none in any set); FableWin.pdb holds the container spelling ??1?$map@W4EObjectAugmentationType@@VCObjectAugmentationSoundSet.. (no address of ours); (b) $MAP has no name at either address;
//   (c) retail neighbours (EXTRA_RULES tree-member run, ead02e1e72): this body sits in its own tree's member run: next 0x0076A700 ?insert_unique@?$_Rb_tree<EObjectAugmentationType, pair<const EObjectAugmentationType, CObjectAugmentationSoundSet>..> (agree_std, the callee's instantiation), prev 0x0076A620 a stand-in (CTCCarryable_OnKill);
//   its twin 0x0076AD30 directly follows map::map() 0x0076ACF0 (agree_pdb). Same-body check: no ~multimap over these tree arguments and no class whose
//   only member is this map in the PDB name sets, the census or the Ego_r layouts. Descriptive-by-library (descriptive_names.tsv line).
// Was the stand-in ??1CRetailTree_erase00769650@@QAE@XZ over a local node model, shared with 0x0076AD30 (group-1 collision).
#define FABLE_RETAIL_COBJECTAUGMENTATIONSOUNDSET_IMPLICIT_DTOR
#define FABLE_RETAIL_STLP_MAP
#include "stlport/fable_map.h"
#include "engine/EObjectAugmentationType.h"
#include "engine/CObjectAugmentationSoundSet.h"

template std::_Rb_tree<EObjectAugmentationType, std::pair<EObjectAugmentationType const, CObjectAugmentationSoundSet >, std::_Select1st<std::pair<EObjectAugmentationType const, CObjectAugmentationSoundSet > >, std::less<EObjectAugmentationType >, std::allocator<std::pair<EObjectAugmentationType const, CObjectAugmentationSoundSet > > >::~_Rb_tree();
