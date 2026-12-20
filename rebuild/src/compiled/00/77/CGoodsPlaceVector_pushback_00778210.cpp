// std::vector<CTCShop::GoodsPlace>::push_back(const CTCShop::GoodsPlace& x) -- copy the goods place to the finish when there is room, else the overflow path
// Leaf: ?push_back@?$vector@UGoodsPlace@CTCShop@@V?$allocator@UGoodsPlace@CTCShop@@@std@@@std@@QAEXABUGoodsPlace@CTCShop@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00778210, length 112 bytes (100 + int3 padding).
// Name (LF6 link-first, 2026-12-19): the Ego_r.pdb + FableWin.pdb spelling above; the retail caller 0x00774B40 binds this address under it (link probe
//   wrong binding: it bound the pick-any copy in 0x00774B40). Was a local STLport stand-in model with a made-up template spelling.
// Form: an explicit instantiation of the shared stlport/fable_containers.h member (route A, as the landed 0x00ADCE10), pick-any like every
//   other instance; FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY keeps _M_insert_overflow (its own row) a call, as retail.
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY   // the overflow path 0x00777FE0 is its own row (retail calls it)
#include "engine/CThing.h"
#include "engine/CTCShop.h"

template void std::vector<CTCShop::GoodsPlace>::push_back(const CTCShop::GoodsPlace&);
