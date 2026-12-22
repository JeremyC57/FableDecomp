// std::vector<std::pair<unsigned __int64, CCountedPointer<CActiveEntityScriptBase> >>::_M_insert_overflow -- STLport 4.6: grow to size + max(size, n), copy both halves and construct the new elements between them
// Leaf: ?_M_insert_overflow@?$vector@U?$pair@_KV?$CCountedPointer@VCActiveEntityScriptBase@@@@@std@@V?$allocator@U?$pair@_KV?$CCountedPointer@VCActiveEntityScriptBase@@@@@std@@@2@@std@@IAEXPAU?$pair@_KV?$CCountedPointer@VCActiveEntityScriptBase@@@@@2@ABU32@ABU__false_type@2@I_N@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00CBC850, 230 bytes (padded to 240), `ret 14h`. The catalog label
//   "CVectorMap_EntryScriptBase::AllocateGrowth" is descriptive; the body is the STLport member (callers 0x00CB8A8E,
//   0x00CBD304, 0x00CBD634 are push_back/insert paths of the script base's active-entity-script vector map).
// Callees (all `/Gr` SGI-style free templates, `__fastcall`): __uninitialized_copy 0x00CBA3E0 (first ecx, last edx,
//   result + tag on the stack), __uninitialized_fill_n 0x00CBA420 (first ecx, n edx, x + tag on the stack), the range
//   destroy 0x00CBB1B0 (first ecx, last edx, tag); CRT malloc 0x00BFEA0E / free 0x00BFEA14 (the node allocator).
// Element: pair<unsigned __int64 key, CCountedPointer<CActiveEntityScriptBase>> (16 bytes: key +0, Data +8, Info +0xc;
//   the count block's reference count is its first word).
// Form: explicit instantiation of the shared stlport/fable_containers.h template on the real element type.
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#define FABLE_RETAIL_STLP_DESTROY_AUX_NOINLINE_FASTCALL
#include "stlport/fable_containers.h"
#include "engine/CCountedPointer.h"
class CActiveEntityScriptBase;
typedef std::pair<unsigned __int64, CCountedPointer<CActiveEntityScriptBase> > TElement;
template void std::vector<TElement>::_M_insert_overflow(TElement*, const TElement&, const std::__false_type&, unsigned int, bool);
