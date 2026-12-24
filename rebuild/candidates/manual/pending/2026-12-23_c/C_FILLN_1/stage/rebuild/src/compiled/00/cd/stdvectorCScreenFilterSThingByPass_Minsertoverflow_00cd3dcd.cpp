// std::vector<CScreenFilterSThingByPass>::_M_insert_overflow(CScreenFilterSThingByPass* position, const CScreenFilterSThingByPass& x, const __false_type&, unsigned int fillLength, bool atEnd) -- STLport growth path: allocate old+max(old,n), copy the head, n copies of x and the tail unless inserting at the end, clear the old block, adopt the new one
// Leaf: ?_M_insert_overflow@?$vector@UCScreenFilterSThingByPass@@V?$allocator@UCScreenFilterSThingByPass@@@std@@@std@@IAEXPAUCScreenFilterSThingByPass@@ABU3@ABU__false_type@2@I_N@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00CD3DCD, 174 bytes, thiscall `ret 14h`; size TU with a frame pointer.
// Identity (proven): reloc_bindings ?_M_insert_overflow@?$vector@UCScreenFilterSThingByPass@@...; its copy ctor 0x00CD2AE2 is bound ??0CScreenFilterSThingByPass@@QAE@ABU0@@Z; caller push_back 0x00CD3E7B.
// Callees: malloc 0x00BFEA0E, __uninitialized_copy 0x00CD2E65 (__fastcall, head and tail), the copy constructor 0x00CD2AE2
//   (fillLength == 1), __uninitialized_fill_n 0x00CD2E90 (__fastcall), _M_clear 0x00CD3D0B.
// Shape (family K121, representative 0x004E3526): STLport 4.6 `_M_insert_overflow(.., const __false_type&, ..)` in a frame/size
//   TU (the K102 shape with the copy/fill helpers out of line: their STLport bodies sit in this TU as noinline stand-ins, as in
//   the landed 0x007B6EF0 / 0x005BC0FB rows, so VC7.1 homes each tag in the top byte of the atEnd slot [ebp+1Bh]).
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_DESTROY_DISPATCH_FORCEINLINE
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL_DECL
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_NSCRIPT
#include "stlport/fable_containers.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CScreenFilterSThingByPass.h"
template void std::vector<CScreenFilterSThingByPass>::_M_insert_overflow(CScreenFilterSThingByPass*, const CScreenFilterSThingByPass&, const std::__false_type&, unsigned int, bool);
