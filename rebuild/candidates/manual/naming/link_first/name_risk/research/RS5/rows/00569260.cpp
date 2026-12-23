// __thiscall std::map<long, class CCountedPointer<class CTexture>, struct std::less<long>, class std::allocator<struct std::pair<long const, class CCountedPointer<class CTexture>>>>::~map<long, class CCountedPointer<class CTexture>, struct std::less<long>, class std::allocator<struct std::pair<long const, class CCountedPointer<class CTexture>>>>(void)
// Leaf: ??1?$map@JV?$CCountedPointer@VCTexture@@@@U?$less@J@std@@V?$allocator@U?$pair@$$CBJV?$CCountedPointer@VCTexture@@@@@std@@@3@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00569260
// Name: calls the landed _M_erase of this tree at 00567980.
//   STLport members are in no PDB name set: descriptive, basis one-source:callee-tree 0x00567980 + pair order. Was ??1CRetailTree_erase00567980@@QAE@XZ.
// The body is stlport/fable_map.h's; _M_erase stays declared only, 0x00567980 has its own row.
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
