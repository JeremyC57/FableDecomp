// std::map::~map() -- STLport 4.6 container destructor: the member tree's destructor inline (_M_erase 0x004C2950 on the root, header reset, count
//   zeroed, header node freed)
// Leaf: ??1?$map@PAXVCRGBColour@@U?$less@PAX@std@@V?$allocator@U?$pair@QAXVCRGBColour@@@std@@@3@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004C4310, 66 bytes; unreferenced (no call, jump or address in Fable.exe).
// Type: std::map<void*, CRGBColour, std::less<void*>, std::allocator<std::pair<void* const, CRGBColour> > >, the type of the landed callee 0x004C2950
//   (_M_erase).
// Name: FableWin.pdb, tc_graphic_appearance.obj. Order: this body directly follows the container's constructor 0x004C42D0; VC7.1 emits a container's
//   constructor and destructor together (ruling R-B1-2).
// Was the stand-in ??1CRetailTree_erase004c2950@@QAE@XZ, shared with 0x004C3F10.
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
