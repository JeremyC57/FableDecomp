// __thiscall std::map<void *, class CRGBColour, struct std::less<void *>, class std::allocator<struct std::pair<void *const, class CRGBColour>>>::~map<void *, class CRGBColour, struct std::less<void *>, class std::allocator<struct std::pair<void *const, class CRGBColour>>>(void)
// Leaf: ??1?$map@PAXVCRGBColour@@U?$less@PAX@std@@V?$allocator@U?$pair@QAXVCRGBColour@@@std@@@3@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004C4310
// Name: calls the landed _M_erase of this tree at 004c2950.
//   STLport members are in no PDB name set: descriptive, basis one-source:callee-tree 0x004C2950 + pair order. Was ??1CRetailTree_erase004c2950@@QAE@XZ.
// The body is stlport/fable_map.h's; _M_erase stays declared only, 0x004C2950 has its own row.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#define FABLE_RETAIL_STLP_MAP_FORCEINLINE_DTOR
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_INSERT_UNIQUE_HINT_BODY
#define FABLE_RETAIL_STLP_TREE_DEC_OUTOFLINE
#define FABLE_RETAIL_STLP_TREE_INC_OUTOFLINE
#define FABLE_RETAIL_STLP_RB_GLOBAL_INCREMENT_SIZE_BODY_PASS27
#define FABLE_RETAIL_STLP_RB_GLOBAL_DECREMENT_SIZE_BODY
#define FABLE_RETAIL_CRGBCOLOUR
#include "engine/CRGBColour.h"
#include "stlport/fable_map.h"

template std::map<void*, CRGBColour, std::less<void* >, std::allocator<std::pair<void* const, CRGBColour > > >::~map();
