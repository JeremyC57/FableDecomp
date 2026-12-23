// std::_Rb_tree::~_Rb_tree() -- STLport 4.6 tree destructor: when the tree holds nodes _M_erase 0x004AD690 on the root, header reset, count zeroed;
//   then the header node freed
// Leaf: ??1?$_Rb_tree@VCCharString@@U?$pair@$$CBVCCharString@@V?$CCountedPointer@VC3DSkeletalMorphTarget@@@@@std@@U?$_Select1st@U?$pair@$$CBVCCharString@@V?$CCountedPointer@VC3DSkeletalMorphTarget@@@@@std@@@3@U?$less@VCCharString@@@3@V?$allocator@U?$pair@$$CBVCCharString@@V?$CCountedPointer@VC3DSkeletalMorphTarget@@@@@std@@@3@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004ADFF0, 66 bytes; unreferenced (no call, jump or address in Fable.exe).
// Type: std::_Rb_tree<CCharString, std::pair<CCharString const, CCountedPointer<C3DSkeletalMorphTarget> >, std::_Select1st<std::pair<CCharString
//   const, CCountedPointer<C3DSkeletalMorphTarget> > >, std::less<CCharString>, std::allocator<std::pair<CCharString const,
//   CCountedPointer<C3DSkeletalMorphTarget> > > >, the type of the landed callee 0x004AD690 (_M_erase).
// Order: of the two bodies over this callee the higher one, 0x004AE200, directly follows the container's constructor 0x004AE1C0 and is ~map; this one
//   is the tree's (ruling R-B1-2). _Rb_tree instances are in no PDB name set: descriptive_names.tsv.
// Was the stand-in ??1CRetailTree_erase004ad690@@QAE@XZ, shared with 0x004AE200.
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
