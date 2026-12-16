// std::_Rb_tree<CDefString, std::pair<const CDefString, long>, std::_Select1st<std::pair<const CDefString, long> >, std::less<CDefString>, std::allocator<std::pair<const CDefString, long> > >::find(const CDefString&) -- STLport 4.6 exact-key lookup returning the iterator by value (the header when absent)
// Retail: Fable.exe (TLC, VC7.1) @ 0x00781670, 71 bytes.
// Types (naming wave 20, chunk 686): the map<CDefString, long> of CFlammableDef (+0x40): the landed GetEffectAtHelperPoint 0x007817F0 and
//   GetAllFireHelpers 0x00781B90 walk the same tree (pair<const CDefString, long> at +0x10; CDefString = long TablePos, Ego_r.pdb); was the CUnproven* placeholders.
// Model: STLport 4.6 stl/_tree.h + stl/_tree.c text in namespace std (speed TU); explicit instantiation emits the member as
//   its own COMDAT, as retail kept every used inline member (no /OPT:REF). Replaces the invented stand-in (was CRetailTree_longkey::find).
// Leaf: ??$find@VCDefString@@@?$_Rb_tree@VCDefString@@U?$pair@$$CBVCDefString@@J@std@@U?$_Select1st@U?$pair@$$CBVCDefString@@J@std@@@3@V?$CCompareDefString@J@@V?$allocator@U?$pair@$$CBVCDefString@@J@std@@@3@@std@@QBE?AU?$_Rb_tree_iterator@U?$pair@$$CBVCDefString@@J@std@@U?$_Const_traits@U?$pair@$$CBVCDefString@@J@std@@@2@@1@ABVCDefString@@@Z
// Port (P4B_STL3, PLAN4 ruling C5-R1; R7: the shared header's emitted spelling is canonical): the row-local STLport model is replaced
//   by the unmodified stlport/fable_map.h (FABLE_RETAIL_STLP_TREE_CONSTFIND_TEMPLATE_NOINLINE); the row keeps its element types and instantiates the
//   one member explicitly. LEAFEQ PASS against HEAD (same bytes and relocations under the respell map).
//   Was ?find@?$_Rb_tree@VCDefString@@U?$pair@$$CBVCDefString@@J@std@@U?$_Select1st@U?$pair@$$CBVCDefString@@J@std@@@3@U?$less@VCDefString@@@3@V?$allocator@U?$pair@$$CBVCDefString@@J@std@@@3@@std@@QAE?AU?$_Rb_tree_iterator@U?$pair@$$CBVCDefString@@J@std@@U?$_Nonconst_traits@U?$pair@$$CBVCDefString@@J@std@@@2@@2@ABVCDefString@@@Z.
#define FABLE_RETAIL_STLP_TREE_CONSTFIND_TEMPLATE_NOINLINE
#include "stlport/fable_map.h"
class CDefString { public: long TablePos; };
template <class T> class CCompareDefString { public: bool operator()(const CDefString& a, const CDefString& b) const { return a.TablePos < b.TablePos; } };
typedef std::pair<const CDefString, long> V;
typedef std::_Rb_tree<CDefString, V, std::_Select1st<V>, CCompareDefString<long>, std::allocator<V> > CPortTree;
template CPortTree::const_iterator CPortTree::find<CDefString>(const CDefString&) const;
