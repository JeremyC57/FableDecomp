// std::_Rb_tree of map<unsigned long, CCountedPointer<C3DAnimation2> >::find<unsigned long>(const unsigned long&) -- STLport 4.6 _tree.h
// Leaf: ??$find@K@?$_Rb_tree@KU?$pair@$$CBKV?$CCountedPointer@VC3DAnimation2@@@@@std@@U?$_Select1st@U?$pair@$$CBKV?$CCountedPointer@VC3DAnimation2@@@@@std@@@2@U?$less@K@2@V?$allocator@U?$pair@$$CBKV?$CCountedPointer@VC3DAnimation2@@@@@std@@@2@@std@@QAE?AU?$_Rb_tree_iterator@U?$pair@$$CBKV?$CCountedPointer@VC3DAnimation2@@@@@std@@U?$_Nonconst_traits@U?$pair@$$CBKV?$CCountedPointer@VC3DAnimation2@@@@@std@@@2@@1@ABK@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A2ADC0, 71 bytes, `ret 8` (hidden iterator result and the key by reference).
// Identity: C3DAnimationInfo::CAnimationData::Animations (+0x1C), called by C3DAnimationInfo::GetAnimation 0x00A26C60. The element is read in the exe:
//   BuildAnimationInstance 0x00A26AD0 stores into the same map (+0x1C, operator[] 0x00A2D810) the counted pointer of an object of 0x7C bytes that
//   the C3DAnimation2 constructor 0x00A4EE10 built; the tree's _M_insert 0x00A2C4E0 allocates 0x1C-byte nodes (16 + key 4 + counted pointer 8).
//   Ego_r.pdb has the member with this type, FableWin.pdb the (Dinkumware) find of this map, non-const only.
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_FIND_MEMBER_TEMPLATE
#include "stlport/fable_map.h"
#include "engine/CCountedPointer.h"
class C3DAnimation2;
typedef std::pair<const unsigned long, CCountedPointer<C3DAnimation2> > CAnimationValue;
typedef std::_Rb_tree<unsigned long, CAnimationValue, std::_Select1st<CAnimationValue>, std::less<unsigned long>, std::allocator<CAnimationValue> > CAnimationTree;
template CAnimationTree::iterator CAnimationTree::find<unsigned long>(const unsigned long&);
