// std::vector::_M_insert_overflow(CIntelligentPointer<const CThing>* position, const CIntelligentPointer<const CThing>& x, const __false_type&, unsigned int fill_len, bool atend) -- grow an intelligent-pointer vector and insert fill_len copies of x
// Retail: Fable.exe (TLC, VC7.1) @ 0x00739550, 263 bytes, `ret 0x14`.
// Label correction: catalog "Vector_Reallocate_IntelligentPointer" -> STLport 4.x
//   vector<CIntelligentPointer<T> >::_M_insert_overflow (callers: the inline push_back 0x007398B0 of the CTCCombat TU and
//   0x008788AA). 8-byte element (`sar eax,3`, `lea [ecx*8]`); T is not recoverable from the body (every
//   CIntelligentPointer<T> shares vtable 0x01237F1C), CThing is a descriptive choice.
// Callees: malloc 0x00BFEA0E, free 0x00BFEA14, __uninitialized_copy 0x00737750, __uninitialized_fill_n 0x007377A0,
//   CBaseIntelligentPointer::CBaseIntelligentPointer 0x00A01B10, ::GetPItem 0x00A01B50, ::SetPItem 0x00A01B90.
// Shape: STLport `_M_insert_overflow` (see 0x006FC6A0): len = size + max(size, fill_len) via the const-ref `max`,
//   allocate, copy the head, construct one element in place (the inlined CIntelligentPointer copy constructor: base
//   ctor, vtable store, SetPItem(x.GetPItem())) or fill_n, copy the tail unless atend; _M_clear's destroy loop is
//   inlined here (each element's virtual destructor through vtable slot 0 with flag 0), then free and _M_set. The
//   copy / fill helpers are same-TU noinline stand-ins (their real bodies are separate rows).
//
// Landed inline notes (they annotated the code this port replaced; kept for the record):
//   Same-TU stand-ins (real bodies: 0x00737750, 0x007377A0).
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00739550 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Flags: /O2 /Oy /W3
// Leaf: ?_M_insert_overflow@?$vector@V?$CIntelligentPointer@$$CBVCThing@@@@V?$allocator@V?$CIntelligentPointer@$$CBVCThing@@@@@std@@@std@@IAEXPAV?$CIntelligentPointer@$$CBVCThing@@@@ABV3@ABU__false_type@2@I_N@Z
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#define FABLE_RETAIL_SHOP_POINTER_COPY_LOCAL
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#include "rebuild_abi.h"
#include "fable_compiler.h"
#include "engine/CIntelligentPointer.h"
#include "stlport/fable_containers.h"
class CThing;
typedef CIntelligentPointer<const CThing> Handle;
template void std::vector<Handle>::_M_insert_overflow(Handle*,const Handle&,const std::__false_type&,unsigned int,bool);
