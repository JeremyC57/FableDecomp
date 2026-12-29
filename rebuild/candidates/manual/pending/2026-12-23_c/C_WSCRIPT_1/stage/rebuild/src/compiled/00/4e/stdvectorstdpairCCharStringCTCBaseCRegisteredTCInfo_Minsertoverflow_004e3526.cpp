// std::vector<std::pair<CCharString, CTCBase::CRegisteredTCInfo>>::_M_insert_overflow(std::pair<CCharString, CTCBase::CRegisteredTCInfo>* position, const std::pair<CCharString, CTCBase::CRegisteredTCInfo>& x, const __false_type&, unsigned int fillLength, bool atEnd) -- STLport growth path: allocate old+max(old,n), copy the head, n copies of x and the tail unless inserting at the end, clear the old block, adopt the new one
// Leaf: ?_M_insert_overflow@?$vector@U?$pair@VCCharString@@VCRegisteredTCInfo@CTCBase@@@std@@V?$allocator@U?$pair@VCCharString@@VCRegisteredTCInfo@CTCBase@@@std@@@2@@std@@IAEXPAU?$pair@VCCharString@@VCRegisteredTCInfo@CTCBase@@@2@ABU32@ABU__false_type@2@I_N@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004E3526, 174 bytes, thiscall `ret 14h`; size TU with a frame pointer.
// Identity (proven): its placement copies call 0x004D788D, bound ??0?$pair@VCCharString@@VCRegisteredTCInfo@CTCBase@@@std@@QAE@ABU01@@Z (16-byte stride); caller push_back 0x004E40C3.
// Callees: malloc 0x00BFEA0E, __uninitialized_copy 0x004DA4FA (__fastcall, head and tail), the copy constructor 0x004D788D
//   (fillLength == 1), __uninitialized_fill_n 0x004DA525 (__fastcall), _M_clear 0x004E1BFB.
// Shape (family K121, representative 0x004E3526): STLport 4.6 `_M_insert_overflow(.., const __false_type&, ..)` in a frame/size
//   TU (the K102 shape with the copy/fill helpers out of line: their STLport bodies are visible, FABLE_STLP_OUTOFLINE_UNINIT_COPY
//   and _FILL_N of stlport/fable_containers.h, so VC7.1 homes each tag in the top byte of the atEnd slot [ebp+1Bh]).
#pragma optimize("s", on)
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCBASE_REGISTRY
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_VECTOR
#include "fable_compiler.h"
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CTCBase.h"
typedef std::pair<CCharString, CTCBase::CRegisteredTCInfo> TEntry;
extern template void std::vector<TEntry>::_M_clear();   // 0x004E1BFB, called
template void std::vector<TEntry>::_M_insert_overflow(TEntry*, const TEntry&, const std::__false_type&, unsigned int, bool);
