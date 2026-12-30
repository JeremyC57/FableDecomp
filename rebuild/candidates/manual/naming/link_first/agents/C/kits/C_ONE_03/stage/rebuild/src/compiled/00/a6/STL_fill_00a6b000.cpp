// std::fill<CIVCountedPointer<CManagedTextureData>*, CIVCountedPointer<CManagedTextureData> >(first, last, val) -- assign val to every counted pointer of [first, last)
// Leaf: ??$fill@PAV?$CIVCountedPointer@VCManagedTextureData@@@@V1@@std@@YIXPAV?$CIVCountedPointer@VCManagedTextureData@@@@0ABV1@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A6B000, 66 bytes, `ret 4`: __fastcall (first ecx -> esi, last edx -> ebx, the value reference on the stack -> edi).
// Identity: its one caller is vector<CIVCountedPointer<CManagedTextureData> >::_M_fill_insert 0x00A6BCD0 (0x00A6BDA8); the element is the one of CPreallocTexturePool::Textures
//   (Ego_r.pdb). The old element CLocalDetailPlacementGrid came from a propagated label.
// Callees: the pointee's virtual destroy (vtable slot 1) when its reference count reaches zero. Body: stlport/fable_containers.h with engine/CIVCountedPointer.h.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_ASSIGN
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_FILL_NOINLINE
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "engine/CIVCountedPointeeBase.h"
#include "engine/CIVCountedPointer.h"
class CManagedTextureData;
template void __fastcall std::fill(CIVCountedPointer<CManagedTextureData>*, CIVCountedPointer<CManagedTextureData>*, const CIVCountedPointer<CManagedTextureData>&);
