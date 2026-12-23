// std::map::~map() -- STLport 4.6 container destructor: the member tree's destructor inline (_M_erase 0x005E1F30 on the root, header reset, count
//   zeroed, header node freed)
// Leaf: ??1?$map@VCCharString@@V?$CIVCountedPointer@VCAnimComponentBase@@@@U?$less@VCCharString@@@std@@V?$allocator@U?$pair@$$CBVCCharString@@V?$CIVCountedPointer@VCAnimComponentBase@@@@@std@@@4@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x005E30C0, 66 bytes; unreferenced (no call, jump or address in Fable.exe).
// Type: std::map<CCharString, CIVCountedPointer<CAnimComponentBase>, std::less<CCharString>, std::allocator<std::pair<CCharString const,
//   CIVCountedPointer<CAnimComponentBase> > > >, the type of the landed callee 0x005E1F30 (_M_erase).
// Name: FableWin.pdb, animation_set.obj. Order: this body directly follows the container's constructor 0x005E3080; VC7.1 emits a container's
//   constructor and destructor together (ruling R-B1-2).
// Was the stand-in ??1CRetailTree_erase005e1f30@@QAE@XZ, shared with 0x005E2980.
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#define FABLE_RETAIL_STLP_MAP_FORCEINLINE_DTOR
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_STLP_MAP_ORIGINAL_INSERT_BODY
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_LESS_INLINE
#define FABLE_RETAIL_CBASICSTRING_LESS_BODY
#include "fable_string.h"
#include "stlport/fable_map.h"
#include "engine/CIVCountedPointer.h"
class CAnimComponentBase;

template std::map<CCharString, CIVCountedPointer<CAnimComponentBase >, std::less<CCharString >, std::allocator<std::pair<CCharString const, CIVCountedPointer<CAnimComponentBase > > > >::~map();
