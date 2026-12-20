// std::_Rb_tree<CCharString, pair<const CCharString, pair<long, CDateAndTime> >, ...>::~_Rb_tree() -- STLport 4.6 _tree.h destructor: clear() inline
//   (when the tree holds nodes, _M_erase 0x0071F8F0 on the root, then the header reset and the count zeroed), then the header node freed (free 0x00BFEA14)
// Leaf: ??1?$_Rb_tree@VCCharString@@U?$pair@$$CBVCCharString@@U?$pair@JVCDateAndTime@@@std@@@std@@U?$_Select1st@U?$pair@$$CBVCCharString@@U?$pair@JVCDateAndTime@@@std@@@std@@@3@U?$less@VCCharString@@@3@V?$allocator@U?$pair@$$CBVCCharString@@U?$pair@JVCDateAndTime@@@std@@@std@@@3@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007208E0, speed TU; unreferenced (no call or address reference in Fable.exe; /OPT:NOREF).
// Identity (LF17, member-run form, EXTRA_RULES "Tree-dtor twin placed by the tree's own member run"): the tree type is the callee's,
//   map<CCharString, pair<long, CDateAndTime> > (see row 0x0071F8F0). Retail holds two bodies over that callee that differ only in their rel32 call
//   displacements, 0x007208E0 and 0x00720E80: the tree's destructor and the map's. Retail links without identical-COMDAT folding, so both stay.
// Order: (a) PDB name sets: no ~_Rb_tree instance name; FableWin.pdb / Ego_r.pdb hold ??0 / ??1 / ??A of map<CCharString, pair<long, CDateAndTime> > and no
//   multimap / set over this tree; (b) $MAP has no name at either address; (c) 0x00720E80 directly follows map::map() 0x00720E40 (agree_pdb), so it is ~map;
//   this body sits in the tree's own member run: its next neighbour 0x00720960 is insert_unique of the same _Rb_tree instantiation (agree_std; the previous
//   neighbour 0x00720810 is split_unknown and is no witness). Descriptive-by-library (descriptive_names.tsv line).
// Was the stand-in ??1CRetailTree_erase0071f8f0@@QAE@XZ over a local node model, shared with 0x00720E80 (group-1 collision).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_MAP
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "stlport/fable_map.h"
#include "engine/CDateAndTime.h"

template std::_Rb_tree<CCharString, std::pair<CCharString const, std::pair<long, CDateAndTime> >, std::_Select1st<std::pair<CCharString const, std::pair<long, CDateAndTime> > >, std::less<CCharString>, std::allocator<std::pair<CCharString const, std::pair<long, CDateAndTime> > > >::~_Rb_tree();
