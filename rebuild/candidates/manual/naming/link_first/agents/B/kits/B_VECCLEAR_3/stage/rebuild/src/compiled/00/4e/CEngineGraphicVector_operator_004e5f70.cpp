// std::vector<CEngineGraphic>::operator=(const vector&) -- STLport 4.6 _vector.c: reallocate when the source outgrows the capacity, else copy over the live elements and construct the tail; returns *this
// Leaf: ??4?$vector@VCEngineGraphic@@V?$allocator@VCEngineGraphic@@@std@@@std@@QAEAAV01@ABV01@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004E5F70, 280 bytes, thiscall, `ret 4`; size TU
// Identity: CReplaceableMeshDef::Copy 0x004E5F51 calls it for Meshes.Vector (Ego_r.pdb).
// Callees: _M_allocate_and_copy 0x004E6088 and _M_clear 0x004E60CA, both out of line.
// Form: explicit instantiation of the shared stlport/fable_containers.h template on the real element type; it was the operator= of a made-up class.
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_VECTOR_ALLOCATE_COPY_DECL
#define FABLE_RETAIL_STLP_VECTOR_CLEAR_DECL
#define FABLE_RETAIL_STLP_UNINIT_COPY_FORCEINLINE
#define FABLE_RETAIL_STLP_DESTROY_DISPATCH_FORCEINLINE
#define FABLE_RETAIL_STLP_COPY_SIZE_FORCEINLINE
#define FABLE_RETAIL_QUICK_MENU_PAIR_CONSTRUCT_PASS27
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "engine/CEngineGraphic.h"
template std::vector<CEngineGraphic>& std::vector<CEngineGraphic>::operator=(const std::vector<CEngineGraphic>&);
