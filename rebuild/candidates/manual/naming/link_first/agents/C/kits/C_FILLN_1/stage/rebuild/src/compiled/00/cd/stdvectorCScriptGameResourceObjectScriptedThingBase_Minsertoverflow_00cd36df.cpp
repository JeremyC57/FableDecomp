// std::vector<CScriptGameResourceObjectScriptedThingBase>::_M_insert_overflow(CScriptGameResourceObjectScriptedThingBase* position, const CScriptGameResourceObjectScriptedThingBase& x, const __false_type&, unsigned int fillLength, bool atEnd) -- STLport growth path: allocate old+max(old,n), copy the head, n copies of x and the tail unless inserting at the end, clear the old block, adopt the new one
// Leaf: ?_M_insert_overflow@?$vector@VCScriptGameResourceObjectScriptedThingBase@@V?$allocator@VCScriptGameResourceObjectScriptedThingBase@@@std@@@std@@IAEXPAVCScriptGameResourceObjectScriptedThingBase@@ABV3@ABU__false_type@2@I_N@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00CD36DF, 174 bytes, thiscall `ret 14h`; size TU with a frame pointer.
// Identity (proven): reloc_bindings ?_M_insert_overflow@?$vector@VCScriptGameResourceObjectScriptedThingBase@@...; its helpers are bound __uninitialized_copy / __uninitialized_fill_n of the same element (the K101 0x00CD3CCB vector); caller _M_fill_insert 0x00CD378D, push_back 0x00CD3A79.
// Callees: malloc 0x00BFEA0E, __uninitialized_copy 0x00CD25E8 (__fastcall, head and tail), the copy constructor 0x00905330
//   (fillLength == 1), __uninitialized_fill_n 0x00CD2613 (__fastcall), _M_clear 0x00CD325F.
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
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTSCRIPTEDTHINGBASE_OUTOFLINE_COPY
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTSCRIPTEDTHINGBASE_OUTOFLINE_DTOR
#include "stlport/fable_containers.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"
template void std::vector<CScriptGameResourceObjectScriptedThingBase>::_M_insert_overflow(CScriptGameResourceObjectScriptedThingBase*, const CScriptGameResourceObjectScriptedThingBase&, const std::__false_type&, unsigned int, bool);
