// std::_Rb_tree<...>::~_Rb_tree() of the map<unsigned long, CCodeSectionManager::CSectionDesc> tree -- STLport 4.6 _tree.h destructor: clear() inline (when the tree holds nodes,
//   _M_erase 0x009F0D40 on the root, then the header's left / parent / right reset and the count zeroed), then the inline _Rb_tree_base destructor
//   frees the header node (free 0x00BFEA14)
// Leaf: ??1?$_Rb_tree@KU?$pair@$$CBKUCSectionDesc@CCodeSectionManager@@@std@@U?$_Select1st@U?$pair@$$CBKUCSectionDesc@CCodeSectionManager@@@std@@@2@U?$less@K@2@V?$allocator@U?$pair@$$CBKUCSectionDesc@CCodeSectionManager@@@std@@@2@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009F1130, 66-byte shape, speed TU; unreferenced (no call or address reference in Fable.exe; /OPT:NOREF).
// Identity (B1, B_RTREEDTOR_8, ruling R-B1-2): the tree type is the proven callee's: 0x009F0D40 is STLport _M_erase of map<unsigned long, CCodeSectionManager::CSectionDesc> (CCodeSectionManager::SectionDesc, Ego_r.pdb; see that
//   row). Retail holds two byte-identical bodies over that callee, 0x009F1130 and 0x009F1400 (no identical-code folding): the tree's destructor and the
//   container's (which holds the tree as its member _M_t and inlines this whole body).
// Order (R-B1-2 step 2): (a) the PDB name sets hold no STL instance names; (b) $MAP has no name at either address; (c) retail neighbours decide:
//   0x009F1400 directly follows map::map() 0x009F13C0 (agree_pdb): VC7.1 emitted the container's constructor and destructor together
//   (likewise 0x009AC1C0 / 0x009AC200, 0x00B442E0 / 0x00B44320); this body follows this tree's insert_unique 0x009F1040 and _M_insert 0x009F0FA0, among the tree members. Descriptive-by-library (descriptive_names.tsv line).
// Was the stand-in ??1CRetailTree_erase009f0d40@@QAE@XZ over a local node model, shared with 0x009F1400 (group-1 collision).
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_CCODESECTIONMANAGER_GETSECTIONDESC
#include "stlport/fable_map.h"
#include "engine/CCodeSectionManager.h"

template std::_Rb_tree<unsigned long, std::pair<unsigned long const, CCodeSectionManager::CSectionDesc>, std::_Select1st<std::pair<unsigned long const, CCodeSectionManager::CSectionDesc> >, std::less<unsigned long>, std::allocator<std::pair<unsigned long const, CCodeSectionManager::CSectionDesc> > >::~_Rb_tree();

