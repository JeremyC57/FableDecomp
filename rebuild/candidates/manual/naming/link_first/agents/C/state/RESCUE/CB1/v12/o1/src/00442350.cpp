// std::vector<CEnginePrimitiveHandle>::_M_fill_insert -- STLport 4.6 _vector.c: puts n copies of a primitive handle at the position
// Leaf: ?_M_fill_insert@?$vector@VCEnginePrimitiveHandle@@V?$allocator@VCEnginePrimitiveHandle@@@std@@@std@@QAEXPAVCEnginePrimitiveHandle@@IABV3@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00442350, 353 bytes, thiscall, `ret 0Ch`; callers 0x00442950 (jump), 0x004434E8 and 0x00443FE7.
// Callees: __uninitialized_copy 0x004400C0 (two sites), __copy_backward 0x00440390, fill 0x00440100, uninitialized_fill_n 0x00440180, _M_insert_overflow 0x004413C0,
// ~CBaseClass 0x0099A2E0. The copy of the value is built and destroyed in place (class table 0x0122F598).
// Name: STLport 4.6 _vector.c for the element that the code copies; the PDB builds use another STL. The caller 0x00443F90 calls it by this name.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_DTOR
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_ASSIGN
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_ASSIGN_FORCEINLINE
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEBASE_ATTACHED
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_RETAIL_STLP_UNINIT_FILL_N_FORCEINLINE
#define FABLE_RETAIL_STLP_UNINITIALIZED_FILL_N_NOINLINE
#define FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD
#define FABLE_RETAIL_STLP_COPY_BACKWARD_NOINLINE
#define FABLE_RETAIL_STLP_FILL_NOINLINE
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY
#include "stlport/fable_containers.h"
#include "engine/CEnginePrimitiveHandle.h"

template void std::vector<CEnginePrimitiveHandle>::_M_fill_insert(CEnginePrimitiveHandle*, unsigned int, const CEnginePrimitiveHandle&);
