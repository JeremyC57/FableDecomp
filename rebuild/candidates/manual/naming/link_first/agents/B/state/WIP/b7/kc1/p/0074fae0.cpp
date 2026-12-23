// std::vector<CThingObject*>::push_back(CThingObject* const&) -- construct at the end when there is room, else _M_insert_overflow 0x0074F900 for one element
// Leaf: ?push_back@?$vector@PAVCThingObject@@V?$allocator@PAVCThingObject@@@std@@@std@@QAEXABQAVCThingObject@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0074FAE0, 50 bytes.
// Identity: the landed caller 0x00938DB0 (vector<CThingObject*> SeatList) binds this address under this spelling; its callee 0x0074F900 is the
//   overflow insert of the same vector. Same code as vector<CThing*>::push_back 0x00436C80 apart from the call. Was the stand-in
//   CRetailVector_dword::PushBack_dword_0074fae0.
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE
#include "stlport/fable_containers.h"
class CThingObject;
template void std::vector<CThingObject*>::push_back(CThingObject* const&);
