// std::map::~map() -- STLport 4.6 container destructor: the member tree's destructor inline (_M_erase 0x004AD690 on the root, header reset, count
//   zeroed, header node freed)
// Leaf: ??1?$map@VCCharString@@V?$CCountedPointer@VC3DSkeletalMorphTarget@@@@U?$less@VCCharString@@@std@@V?$allocator@U?$pair@$$CBVCCharString@@V?$CCountedPointer@VC3DSkeletalMorphTarget@@@@@std@@@4@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004AE200, 66 bytes; called by CSkeletalMorphResourceManager's deleting destructor 0x004AE3B0, whose member
//   CachedMorphs is a map (Ego_r.pdb).
// Type: std::map<CCharString, CCountedPointer<C3DSkeletalMorphTarget>, std::less<CCharString>, std::allocator<std::pair<CCharString const,
//   CCountedPointer<C3DSkeletalMorphTarget> > > >, the type of the landed callee 0x004AD690 (_M_erase).
// Name: FableWin.pdb, world.obj. Order: this body directly follows the container's constructor 0x004AE1C0; VC7.1 emits a container's constructor and
//   destructor together (ruling R-B1-2).
// Was the stand-in ??1CRetailTree_erase004ad690@@QAE@XZ, shared with 0x004ADFF0.
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#define FABLE_RETAIL_STLP_MAP_FORCEINLINE_DTOR
#define FABLE_RETAIL_STLP_MAP_ORIGINAL_INSERT_BODY
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_LESS_INLINE
#define FABLE_RETAIL_CBASICSTRING_LESS_BODY
#include "fable_string.h"
#include "stlport/fable_map.h"
#include "engine/CCountedPointer.h"
class C3DSkeletalMorphTarget;

template std::map<CCharString, CCountedPointer<C3DSkeletalMorphTarget >, std::less<CCharString >, std::allocator<std::pair<CCharString const, CCountedPointer<C3DSkeletalMorphTarget > > > >::~map();
