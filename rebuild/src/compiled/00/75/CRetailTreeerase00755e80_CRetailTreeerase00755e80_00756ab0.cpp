// std::map::~map() -- STLport 4.6 container destructor: the member tree's destructor inline (_M_erase 0x00755E80 on the root, header reset, count
//   zeroed, header node freed)
// Leaf: ??1?$map@VCCharString@@U?$pair@JJ@std@@U?$less@VCCharString@@@3@V?$allocator@U?$pair@$$CBVCCharString@@U?$pair@JJ@std@@@std@@@3@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00756AB0, 66 bytes; called by CTCHeroRememberCrimes' deleting destructor 0x00756CC0.
// Type: std::map<CCharString, std::pair<long, long>, std::less<CCharString>, std::allocator<std::pair<CCharString const, std::pair<long, long> > > >,
//   the type of the landed callee 0x00755E80 (_M_erase).
// Name: FableWin.pdb, tc_hero_remember_crimes.obj. Order: this body directly follows the container's constructor 0x00756A70; VC7.1 emits a
//   container's constructor and destructor together (ruling R-B1-2).
// Was the stand-in ??1CRetailTree_erase00755e80@@QAE@XZ, shared with 0x00756720.
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#define FABLE_RETAIL_STLP_MAP_FORCEINLINE_DTOR
#include "fable_compiler.h"
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_LESS_INLINE
#define FABLE_RETAIL_CBASICSTRING_LESS_BODY
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_BOUNDS_OUTOFLINE
#define FABLE_RETAIL_STLP_TREE_BOUNDS_BODY_PASS22
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "stlport/fable_map.h"

template std::map<CCharString, std::pair<long, long >, std::less<CCharString >, std::allocator<std::pair<CCharString const, std::pair<long, long > > > >::~map();
