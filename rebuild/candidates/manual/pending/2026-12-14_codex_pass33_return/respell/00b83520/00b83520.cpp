// Leaf: ?find@?$_Rb_tree@KU?$pair@$$CBKV?$CArray@VC3DVector@@@@@std@@U?$_Select1st@U?$pair@$$CBKV?$CArray@VC3DVector@@@@@std@@@2@U?$less@K@2@V?$allocator@U?$pair@$$CBKV?$CArray@VC3DVector@@@@@std@@@2@@std@@QAE?AU?$_Rb_tree_iterator@U?$pair@$$CBKV?$CArray@VC3DVector@@@@@std@@U?$_Nonconst_traits@U?$pair@$$CBKV?$CArray@VC3DVector@@@@@std@@@2@@2@ABK@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_STLP_MAP
#include "engine/C3DVector.h"
#include "engine/CArray.h"
#include "stlport/fable_map.h"

typedef std::pair<const unsigned long, CArray<C3DVector> > BoneEntry;
typedef std::_Rb_tree<unsigned long, BoneEntry, std::_Select1st<BoneEntry>,
                     std::less<unsigned long>, std::allocator<BoneEntry> > BoneTree;

template BoneTree::iterator BoneTree::find(const unsigned long&);
