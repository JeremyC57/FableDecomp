// std::vector<CCardPositionsDef>::_M_allocate_and_copy(size_type, const CCardPositionsDef*, const CCardPositionsDef*) -- STLport 4.6 _vector.h: room for n elements, then a copy of the range
// Leaf: ??$_M_allocate_and_copy@PBVCCardPositionsDef@@@?$vector@VCCardPositionsDef@@V?$allocator@VCCardPositionsDef@@@std@@@std@@IAEPAVCCardPositionsDef@@IPBV2@0@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004EBEDB, 71 bytes, thiscall, `ret 0Ch`, compiled for size; one call, at 0x004EBCE9 in operator= 0x004EBCA9.
// Name: no PDB lists it, because the PDB builds use another STL; STLport 4.6 source.
// Callees: malloc 0x00BFEA0E, _Construct 0x004EBDF1 for each element.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_VECTOR_ALLOCATE_COPY_ORIGINAL_SCOPE_PASS22
#define FABLE_RETAIL_STLP_UNINIT_COPY_FORCEINLINE
#define FABLE_RETAIL_QUICK_MENU_PAIR_ALLOCATE_PASS27   // allocator::allocate expanded in place, as in Fable.exe
#define FABLE_RETAIL_STLP_CONSTRUCT_FASTCALL
#define FABLE_RETAIL_STLP_CONSTRUCT_FASTCALL_DECL
#include "fable_compiler.h"
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#pragma optimize("s", on)
#include "engine/CCardPositionsDef.h"

template CCardPositionsDef* std::vector<CCardPositionsDef>::_M_allocate_and_copy(unsigned int, const CCardPositionsDef*, const CCardPositionsDef*);
