// std::__uninitialized_fill_n(CGPUScratchBufferTextureManager::CResourceEntry*, ..) -- STLport 4.6, explicit instantiation of the shared template
// Leaf: ??$__uninitialized_fill_n@PAUCResourceEntry@CGPUScratchBufferTextureManager@@IU12@@std@@YIPAUCResourceEntry@CGPUScratchBufferTextureManager@@PAU12@IABU12@ABU__false_type@0@@Z
// Retail: Fable.exe @ 0x00F37AD0, 96 bytes, `ret 8`, __fastcall.
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#define FABLE_RETAIL_GPU_SCRATCH_RESOURCES_PASS29
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CSURFACE
#define FABLE_RETAIL_CTEXTURE
#define FABLE_RETAIL_C2DEXTENTSI_ORIGINAL_CTOR_BODIES_PASS22
#define FABLE_RETAIL_SHADOW_BUFFERS_PASS27
#include "rebuild_abi.h"
#include "fable_compiler.h"
#include "stlport/fable_containers.h"
#include "engine/C2DExtentsI.h"
#include "engine/CPixelFormat.h"
#include "engine/CGPUScratchBufferTextureManager.h"
namespace {
// Fidelity: scaffolding, not retail: emits the instantiation (a class template, as CResourceEntry is private).
template <class T> struct Emit { static T* Call(T* p, unsigned int n, const T& x) { return std::__uninitialized_fill_n(p, n, x, std::__false_type()); } };
template struct Emit<CGPUScratchBufferTextureManager::CResourceEntry>;
}
