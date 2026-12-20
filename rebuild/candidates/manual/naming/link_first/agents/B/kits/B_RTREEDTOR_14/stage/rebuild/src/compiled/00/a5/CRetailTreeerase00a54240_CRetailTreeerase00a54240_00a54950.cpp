// std::_Rb_tree<...>::~_Rb_tree() of the map<CCharString, float> tree -- STLport 4.6 _tree.h destructor: clear() inline (when the tree holds nodes,
//   _M_erase 0x00A54240 on the root, then the header's left / parent / right reset and the count zeroed), then the inline _Rb_tree_base destructor
//   frees the header node (free 0x00BFEA14)
// Leaf: ??1?$_Rb_tree@VCCharString@@U?$pair@$$CBVCCharString@@M@std@@U?$_Select1st@U?$pair@$$CBVCCharString@@M@std@@@3@U?$less@VCCharString@@@3@V?$allocator@U?$pair@$$CBVCCharString@@M@std@@@3@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A54950, 66-byte shape, speed TU; unreferenced (no call or address reference in Fable.exe; /OPT:NOREF).
// Identity (B1, B_RTREEDTOR_14, ruling R-B1-2): the tree type is the proven callee's: 0x00A54240 is STLport _M_erase of map<CCharString, float> (the _Rb_tree<CCharString, pair<const CCharString, float> > that multimap<CCharString, float> C3DAnimationStats::TimingEvents (Ego_r.pdb) shares; the map container is the one whose constructor 0x00A54E10 (agree_std) precedes 0x00A54E50; see that
//   row). Retail holds two byte-identical bodies over that callee, 0x00A54950 and 0x00A54E50 (no identical-code folding): the tree's destructor and the
//   container's (which holds the tree as its member _M_t and inlines this whole body).
// Order (R-B1-2 step 2): (a) the PDB name sets hold no STL instance names; (b) $MAP has no name at either address; (c) retail neighbours decide:
//   0x00A54E50 directly follows map::map() 0x00A54E10 (agree_std): VC7.1 emitted the container's constructor and destructor together
//   (likewise 0x009AC1C0 / 0x009AC200, 0x00B442E0 / 0x00B44320); this body sits among this tree's members (_M_insert 0x00A546D0, then a tree _M_copy 0x00A547C0). Descriptive-by-library (descriptive_names.tsv line).
// Was the stand-in ??1CRetailTree_erase00a54240@@QAE@XZ over a local node model, shared with 0x00A54E50 (group-1 collision).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_MAP
#include "fable_string.h"
#include "stlport/fable_map.h"

template std::_Rb_tree<CCharString, std::pair<CCharString const, float>, std::_Select1st<std::pair<CCharString const, float> >, std::less<CCharString>, std::allocator<std::pair<CCharString const, float> > >::~_Rb_tree();

