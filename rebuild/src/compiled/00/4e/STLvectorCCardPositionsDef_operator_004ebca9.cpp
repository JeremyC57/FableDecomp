// std::vector<CCardPositionsDef>::operator=(const vector&) -- STLport 4.6 _vector.c: vector assignment for the card position definitions
// Leaf: ??4?$vector@VCCardPositionsDef@@V?$allocator@VCCardPositionsDef@@@std@@@std@@QAEAAV01@ABV01@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004EBCA9, 228 bytes, thiscall, `ret 4`, compiled for size with a frame pointer; one call, at 0x004EBC91 in 0x004EBC16. The element has 0x48 bytes.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
// Callees: _M_allocate_and_copy 0x004EBEDB, _M_clear 0x004EBD8D, __copy_ptrs 0x004EBDB0, __destroy_aux 0x004DA61A, _Construct 0x004EBDF1.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_VECTOR_ALLOCATE_COPY_DECL
#define FABLE_RETAIL_STLP_VECTOR_CLEAR_DECL
#define FABLE_RETAIL_STLP_FALSE_TAG_POD
#define FABLE_RETAIL_STLP_UNINIT_COPY_FORCEINLINE
#define FABLE_RETAIL_STLP_CONSTRUCT_FASTCALL
#define FABLE_RETAIL_STLP_CONSTRUCT_FASTCALL_DECL
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL
#define FABLE_RETAIL_STLP_DESTROY_DISPATCH_FORCEINLINE
#define FABLE_RETAIL_STLP_COPY_PTRS_FALSE_FASTCALL_DECL
#include "fable_compiler.h"
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#pragma optimize("s", on)
#pragma optimize("y", off)
#include "engine/CCardPositionsDef.h"

template std::vector<CCardPositionsDef>& std::vector<CCardPositionsDef>::operator=(const std::vector<CCardPositionsDef>&);
