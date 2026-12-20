// std::_Rb_tree<...>::~_Rb_tree() of the map<unsigned long, CDefPointer<CDefClassBase> > tree -- STLport 4.6 _tree.h destructor: clear() inline (when the tree holds nodes,
//   _M_erase 0x009B40F0 on the root, then the header's left / parent / right reset and the count zeroed), then the inline _Rb_tree_base destructor
//   frees the header node (free 0x00BFEA14)
// Leaf: ??1?$_Rb_tree@KU?$pair@$$CBKV?$CDefPointer@VCDefClassBase@@@@@std@@U?$_Select1st@U?$pair@$$CBKV?$CDefPointer@VCDefClassBase@@@@@std@@@2@U?$less@K@2@V?$allocator@U?$pair@$$CBKV?$CDefPointer@VCDefClassBase@@@@@std@@@2@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009B6010, 66-byte shape, speed TU; unreferenced (no call or address reference in Fable.exe; /OPT:NOREF).
// Identity (B1, B_RTREEDTOR_17, ruling R-B1-2): the tree type is the proven callee's: 0x009B40F0 is STLport _M_erase of map<unsigned long, CDefPointer<CDefClassBase> > (CDefinitionManager::RecompiledDefs, Ego_r.pdb; see that
//   row). Retail holds two byte-identical bodies over that callee, 0x009B6010 and 0x009B6F80 (no identical-code folding): the tree's destructor and the
//   container's (which holds the tree as its member _M_t and inlines this whole body).
// Order (R-B1-2 step 2): (a) PDB name sets: FableWin.pdb (a Dinkumware build) holds the ~map spelling (the same mangled name as STLport's container destructor) but no ??1?$_Rb_tree, and its addresses do not order retail's; (b) $MAP has no name at either address; (c) retail neighbours decide:
//   0x009B6F80 directly follows map::map() 0x009B6F40 (agree_pdb): VC7.1 emitted the container's constructor and destructor together
//   (likewise 0x009AC1C0 / 0x009AC200, 0x00B442E0 / 0x00B44320); this body sits in the CDefinitionManager TU's run of container helpers (after CArray<pair<unsigned long, unsigned long> >::DeallocateMemory 0x009B5FB0, before a vector _M_insert_overflow 0x009B60D0), not next to the map constructor. Descriptive-by-library (descriptive_names.tsv line).
// Was the stand-in ??1CRetailTree_erase009b40f0@@QAE@XZ over a local node model, shared with 0x009B6F80 (group-1 collision).
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFPOINTER_CDEFCLASSBASE_RELEASE_SIZE_BODY
#define FABLE_RETAIL_STLP_MAP
#include "engine/CDefPointer.h"
#include "engine/CDefClassBase.h"
#include "stlport/fable_map.h"

template std::_Rb_tree<unsigned long, std::pair<unsigned long const, CDefPointer<CDefClassBase> >, std::_Select1st<std::pair<unsigned long const, CDefPointer<CDefClassBase> > >, std::less<unsigned long>, std::allocator<std::pair<unsigned long const, CDefPointer<CDefClassBase> > > >::~_Rb_tree();

