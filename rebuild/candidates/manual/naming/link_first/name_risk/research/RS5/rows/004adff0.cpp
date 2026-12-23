// __thiscall std::_Rb_tree<class CCharString, struct std::pair<class CCharString const, class CCountedPointer<class C3DSkeletalMorphTarget>>, struct std::_Select1st<struct std::pair<class CCharString const, class CCountedPointer<class C3DSkeletalMorphTarget>>>, struct std::less<class CCharString>, class std::allocator<struct std::pair<class CCharString const, class CCountedPointer<class C3DSkeletalMorphTarget>>>>::~_Rb_tree<class CCharString, struct std::pair<class CCharString const, class CCountedPointer<class C3DSkeletalMorphTarget>>, struct std::_Select1st<struct std::pair<class CCharString const, class CCountedPointer<class C3DSkeletalMorphTarget>>>, struct std::less<class CCharString>, class std::allocator<struct std::pair<class CCharString const, class CCountedPointer<class C3DSkeletalMorphTarget>>>>(void)
// Leaf: ??1?$_Rb_tree@VCCharString@@U?$pair@$$CBVCCharString@@V?$CCountedPointer@VC3DSkeletalMorphTarget@@@@@std@@U?$_Select1st@U?$pair@$$CBVCCharString@@V?$CCountedPointer@VC3DSkeletalMorphTarget@@@@@std@@@3@U?$less@VCCharString@@@3@V?$allocator@U?$pair@$$CBVCCharString@@V?$CCountedPointer@VC3DSkeletalMorphTarget@@@@@std@@@3@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004ADFF0
// Name: calls the landed _M_erase of this tree at 004ad690.
//   STLport members are in no PDB name set: descriptive, basis one-source:callee-tree 0x004AD690 + pair order. Was ??1CRetailTree_erase004ad690@@QAE@XZ.
// The body is stlport/fable_map.h's; _M_erase stays declared only, 0x004AD690 has its own row.
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_LESS_INLINE
#define FABLE_RETAIL_CBASICSTRING_LESS_BODY
#define FABLE_RETAIL_STLP_MAP
#include "stlport/fable_map.h"
#include "fable_string.h"
#include "engine/CCountedPointer.h"
class C3DSkeletalMorphTarget;

template std::_Rb_tree<CCharString, std::pair<CCharString const, CCountedPointer<C3DSkeletalMorphTarget > >, std::_Select1st<std::pair<CCharString const, CCountedPointer<C3DSkeletalMorphTarget > > >, std::less<CCharString >, std::allocator<std::pair<CCharString const, CCountedPointer<C3DSkeletalMorphTarget > > > >::~_Rb_tree();
