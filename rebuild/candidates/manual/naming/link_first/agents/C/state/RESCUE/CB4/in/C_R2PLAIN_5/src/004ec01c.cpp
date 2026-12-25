// std::vector<CCardDef>::_M_clear() -- STLport: destroy [_M_start, _M_finish) and free the block
// Leaf: ?_M_clear@?$vector@VCCardDef@@V?$allocator@VCCardDef@@@std@@@std@@IAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004EC01C, 35 bytes, plain `ret` (__thiscall).
// Identity: the element is CCardDef: the element copy-constructor 0x004EC08A stores vtable 0x01243A44, whose RTTI locator is `.?AVCCardDef@@`; the retail element stride is 0x44
// (Ego_r.pdb CCardDef is 72 bytes with its debug-build containers). The destroy callee 0x004DA636 walks the range in 0x44
// steps calling virtual slot 0 (the scalar deleting destructor, flag 0). Callers: operator= 0x004EBF32 (call 0x004EBF83) and the vector's binary loader 0x004FA434 (call 0x004FA4FA). The old label
// (an "OnReadFinished" / "StdList_Dtor" propagation) described only the body.
// Body: `_Destroy(_M_start, _M_finish)` = `__destroy_aux(first, last, __false_type())` (0x004DA636; the tag lives in the
// high byte of the pushed ecx slot, `lea eax,[esp+7]`), then the malloc allocator's deallocate: free(_M_start) when non-null.
// Body: the shared STLport template, explicit instantiation (form of the landed row 0x004EABC2 of the same function)
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_DESTROY_DISPATCH_FORCEINLINE
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL_DECL
#include "stlport/fable_containers.h"
#pragma optimize("s", on)
#include "engine/CCardDef.h"
template void std::vector<CCardDef, std::allocator<CCardDef> >::_M_clear();
