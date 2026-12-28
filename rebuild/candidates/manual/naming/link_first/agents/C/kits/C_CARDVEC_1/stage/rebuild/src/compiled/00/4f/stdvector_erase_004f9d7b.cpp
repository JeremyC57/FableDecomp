// std::vector<CCardPositionsDef>::erase(iterator, iterator) -- STLport 4.6 _vector.h: moves the tail over the range and destroys the surplus at the end
// Leaf: ?erase@?$vector@VCCardPositionsDef@@V?$allocator@VCCardPositionsDef@@@std@@@std@@QAEPAVCCardPositionsDef@@PAV3@0@Z
// Flags: /Gr
// Retail: Fable.exe (TLC, VC7.1) @ 0x004F9D7B, 60 bytes, thiscall, `ret 8`, compiled for size with a frame pointer; one call, at 0x004F9D54 in resize 0x004F9D32.
// Name: no PDB lists it, because the PDB builds use another STL; STLport 4.6 source.
// Callees: __copy_ptrs 0x004F9DB7 and __destroy_aux 0x004DA61A.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_FALSE_TAG_POD
#define FABLE_RETAIL_STLP_COPY_PTRS_FALSE_FASTCALL_DECL
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL
#define FABLE_RETAIL_STLP_DESTROY_DISPATCH_FORCEINLINE
#include "fable_compiler.h"
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#pragma optimize("s", on)
#pragma optimize("y", off)
#include "engine/CCardPositionsDef.h"

template CCardPositionsDef* std::vector<CCardPositionsDef>::erase(CCardPositionsDef*, CCardPositionsDef*);
