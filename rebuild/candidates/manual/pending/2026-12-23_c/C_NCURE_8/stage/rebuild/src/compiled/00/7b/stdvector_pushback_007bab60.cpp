// std::vector::push_back(const CIntelligentPointer<CThingObject>& __x) -- (vector<CIntelligentPointer<CThingObject> >) append, growing through _M_insert_overflow when full
// Leaf: ?push_back@?$vector@V?$CIntelligentPointer@VCThingObject@@@@V?$allocator@V?$CIntelligentPointer@VCThingObject@@@@@std@@@std@@QAEXABV?$CIntelligentPointer@VCThingObject@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x007BAB60, 82 bytes, thiscall, `ret 4`.
// Identity (proven): the inline copy stores vtable 0x0125A858, RTTI .?AV?$CIntelligentPointer@VCThingObject@@@@ (the element); the overflow path calls
//   vector<CIntelligentPointer<CThingObject> >::_M_insert_overflow 0x007B99E0; no direct caller (its byte twins serve other element types); the overflow 0x007B99E0 is the landed vector<CIntelligentPointer<CThingObject> >::_M_insert_overflow.
// Callees: CBaseIntelligentPointer::CBaseIntelligentPointer() 0x00A01B10, GetPItem 0x00A01B50, SetPItem 0x00A01B90,
//   _M_insert_overflow(pointer, const value_type&, const __false_type&, size_type, bool) 0x007B99E0.
// Shape (family M077, representative 0x004AD520): STLport `if (_M_finish != _M_end_of_storage._M_data) { _Construct(_M_finish,
//   __x); ++_M_finish; } else _M_insert_overflow(_M_finish, __x, __false_type(), 1UL, true);` -- the intelligent pointer's
//   copy constructor inline (`SetPItem(other.GetPItem())` over the out-of-line base constructor); the tag homed in the x slot.
// Model: the shared stlport/fable_containers.h and engine/CIntelligentPointer.h; explicit instantiation of the one member; the overflow is declared, its home is 0x007B99E0.
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#define FABLE_RETAIL_TAVERN_TABLE_POINTER_OWNER_PASS33   // ??_G 0x0065D7BA is size code
#include "engine/CIntelligentPointer.h"
#include "stlport/fable_containers.h"
class CThingObject;
typedef CIntelligentPointer<CThingObject> Ptr;
namespace std { template<> void vector<Ptr>::_M_insert_overflow(Ptr*, const Ptr&, const __false_type&, size_t, bool); }   // 0x007B99E0
template void std::vector<Ptr>::push_back(const Ptr&);
