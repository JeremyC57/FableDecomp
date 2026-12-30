// std::__copy_ptrs<std::pair<CCharString, CTCBase::CRegisteredTCInfo>*, std::pair<CCharString, CTCBase::CRegisteredTCInfo>*>(first, last, result, const __false_type&) -- STLport 4.6 _algobase.h: passes the range on to __copy (0x004DBDE1)
// Leaf: ??$__copy_ptrs@PAU?$pair@VCCharString@@VCRegisteredTCInfo@CTCBase@@@std@@PAU12@@std@@YIPAU?$pair@VCCharString@@VCRegisteredTCInfo@CTCBase@@@0@PAU10@00ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004DD6D4, 21 bytes, `ret 8`: first in ecx, last in edx, result and the unread type tag on the stack. No call names it.
// Identity: __copy takes the same three iterators and the element type is the one of that home. The landed rows with this shape have this name (0x004719CE, 0x004761AA).
#pragma optimize("s", on)
#pragma optimize("y", off)              // frame pointer kept in this TU
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCBASE_REGISTRY
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_PASS22_FLARE_ABI
#include "fable_compiler.h"
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/CTCBase.h"
typedef std::pair<CCharString, CTCBase::CRegisteredTCInfo> CEntry;
extern template CEntry* __fastcall std::__copy(CEntry*, CEntry*, CEntry*, const std::random_access_iterator_tag&, int*);   // 0x004DBDE1
template CEntry* __fastcall std::__copy_ptrs(CEntry*, CEntry*, CEntry*, const std::__false_type&);
