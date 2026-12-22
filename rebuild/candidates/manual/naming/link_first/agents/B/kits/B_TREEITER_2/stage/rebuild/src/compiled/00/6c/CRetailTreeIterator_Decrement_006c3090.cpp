// std map<CCharString, CCountedPointer<C3DSkeletalMorphTarget>> tree -- STLport 4.6 _tree.h iterator pre-decrement (_Rb_global::_M_decrement expanded)
// Leaf: ??F?$_Rb_tree_iterator@U?$pair@$$CBVCCharString@@V?$CCountedPointer@VC3DSkeletalMorphTarget@@@@@std@@U?$_Nonconst_traits@U?$pair@$$CBVCCharString@@V?$CCountedPointer@VC3DSkeletalMorphTarget@@@@@std@@@2@@std@@QAEAAU01@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x006C3090, 79 bytes.
// Identity: only caller insert_unique 006c3410 (landed, binds this name); Ego_r layout CSkeletalMorphResourceManager.CachedMorphs
// Model: the shared stlport/fable_map.h and the element type's shared header; the explicit instantiation emits the member as its own COMDAT.
#define FABLE_RETAIL_STLP_RB_GLOBAL_DECREMENT_SIZE_BODY
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_LESS_INLINE
#define FABLE_RETAIL_CBASICSTRING_LESS_BODY
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "stlport/fable_map.h"
class C3DSkeletalMorphTarget;
template std::_Rb_tree_iterator<std::pair<CCharString const, CCountedPointer<C3DSkeletalMorphTarget> >, std::_Nonconst_traits<std::pair<CCharString const, CCountedPointer<C3DSkeletalMorphTarget> > > >& std::_Rb_tree_iterator<std::pair<CCharString const, CCountedPointer<C3DSkeletalMorphTarget> >, std::_Nonconst_traits<std::pair<CCharString const, CCountedPointer<C3DSkeletalMorphTarget> > > >::operator--();
