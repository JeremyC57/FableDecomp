// std::map::~map() -- STLport 4.6 container destructor: the member tree's destructor inline (_M_erase 0x00567980 on the root, header reset, count
//   zeroed, header node freed)
// Leaf: ??1?$map@JV?$CCountedPointer@VCTexture@@@@U?$less@J@std@@V?$allocator@U?$pair@$$CBJV?$CCountedPointer@VCTexture@@@@@std@@@3@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00569260, 66 bytes; unreferenced (no call, jump or address in Fable.exe).
// Type: std::map<long, CCountedPointer<CTexture>, std::less<long>, std::allocator<std::pair<long const, CCountedPointer<CTexture> > > >, the type of
//   the landed callee 0x00567980 (_M_erase).
// Name: FableWin.pdb, tc_hero_online_scoreboard.obj. Order: this body directly follows the container's constructor 0x00569220; VC7.1 emits a
//   container's constructor and destructor together (ruling R-B1-2).
// Was the stand-in ??1CRetailTree_erase00567980@@QAE@XZ, shared with 0x005689C0.
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#define FABLE_RETAIL_STLP_MAP_FORCEINLINE_DTOR
#include "fable_compiler.h"
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_INSERT_UNIQUE_HINT_BODY
#define FABLE_RETAIL_STLP_TREE_DEC_OUTOFLINE
#define FABLE_RETAIL_STLP_TREE_INC_OUTOFLINE
#define FABLE_RETAIL_STLP_RB_GLOBAL_INCREMENT_SIZE_BODY_PASS27
#define FABLE_RETAIL_STLP_RB_GLOBAL_DECREMENT_SIZE_BODY
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_CTCHEROONLINESCOREBOARD_MEMBERS
#include "engine/CTCHeroOnlineScoreboard.h"
#include "stlport/fable_map.h"

template std::map<long, CCountedPointer<CTexture >, std::less<long >, std::allocator<std::pair<long const, CCountedPointer<CTexture > > > >::~map();
