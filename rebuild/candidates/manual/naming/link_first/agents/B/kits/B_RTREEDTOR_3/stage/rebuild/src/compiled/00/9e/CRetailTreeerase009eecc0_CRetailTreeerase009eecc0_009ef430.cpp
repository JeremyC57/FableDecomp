// std::_Rb_tree<...>::~_Rb_tree() of the map<char, CCharString> tree -- STLport 4.6 _tree.h destructor: clear() inline (when the tree holds nodes,
//   _M_erase 0x009EECC0 on the root, then the header's left / parent / right reset and the count zeroed), then the inline _Rb_tree_base destructor
//   frees the header node (free 0x00BFEA14)
// Leaf: ??1?$_Rb_tree@DU?$pair@$$CBDVCCharString@@@std@@U?$_Select1st@U?$pair@$$CBDVCCharString@@@std@@@2@U?$less@D@2@V?$allocator@U?$pair@$$CBDVCCharString@@@std@@@2@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009EF430, 66-byte shape, speed TU; unreferenced (no call or address reference in Fable.exe; /OPT:NOREF).
// Identity (B1, B_RTREEDTOR_3, ruling R-B1-2): the tree type is the proven callee's: 0x009EECC0 is STLport _M_erase of map<char, CCharString> (CConsole::KeyBindingMap, Ego_r.pdb; see that
//   row). Retail holds two byte-identical bodies over that callee, 0x009EF430 and 0x009EF8B0 (no identical-code folding): the tree's destructor and the
//   container's (which holds the tree as its member _M_t and inlines this whole body).
// Order (R-B1-2 step 2): (a) the PDB name sets hold no STL instance names; (b) $MAP has no name at either address; (c) retail neighbours decide:
//   0x009EF8B0 directly follows map::map() 0x009EF870 (agree_pdb): VC7.1 emitted the container's constructor and destructor together
//   (likewise 0x009AC1C0 / 0x009AC200, 0x00B442E0 / 0x00B44320); this body sits among tree members (0x009EF320 clear and 0x009EF360 find of the console's map<CCharString, CCharString>), away from its container's constructor. Descriptive-by-library (descriptive_names.tsv line).
// Was the stand-in ??1CRetailTree_erase009eecc0@@QAE@XZ over a local node model, shared with 0x009EF8B0 (group-1 collision).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_MAP
#include "fable_string.h"
#include "stlport/fable_map.h"

template std::_Rb_tree<char, std::pair<char const, CCharString>, std::_Select1st<std::pair<char const, CCharString> >, std::less<char>, std::allocator<std::pair<char const, CCharString> > >::~_Rb_tree();

