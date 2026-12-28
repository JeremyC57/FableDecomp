// std::vector<CCardPositionsDef>::_M_clear() -- STLport 4.6 _vector.h: destroys the definitions and frees the storage
// Leaf: ?_M_clear@?$vector@VCCardPositionsDef@@V?$allocator@VCCardPositionsDef@@@std@@@std@@IAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004EBD8D, 35 bytes, thiscall, compiled for size; two calls, at 0x004EBCF2 in operator= 0x004EBCA9 and at 0x004FA06A in _M_insert_overflow 0x004F9FA3.
// Name: no PDB lists it, because the PDB builds use another STL; STLport 4.6 source.
// Callees: __destroy_aux 0x004DA61A and free 0x00BFEA14.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_FALSE_TAG_POD
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL
#define FABLE_RETAIL_STLP_DESTROY_DISPATCH_FORCEINLINE
#include "fable_compiler.h"
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#pragma optimize("s", on)
#include "engine/CCardPositionsDef.h"

template void std::vector<CCardPositionsDef>::_M_clear();
