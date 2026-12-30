// Leaf: ?Reset@?$CCountedPointer@VCEngineSceneGrid@@@@QAEXPAVCEngineSceneGrid@@@Z
// public: void __thiscall CCountedPointer<CEngineSceneGrid>::Reset(CEngineSceneGrid *)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00B95A30, oracle length 103 bytes.
// Name: as in the PDB name sets; the class is the one of the shared header.
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_DESTROY_AUX_NOINLINE_FASTCALL
#define FABLE_RETAIL_STLP_COPY_NOINLINE
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#define FABLE_RETAIL_STLP_UNINIT_FILL_N_WRAPPER_EXPANSION_PASS27
#define FABLE_RETAIL_STLP_UNINITIALIZED_FILL_N_NOINLINE
#define FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD
#define FABLE_RETAIL_STLP_COPY_BACKWARD_NOINLINE
#define FABLE_RETAIL_STLP_FILL_NOINLINE
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_OUTOFLINE
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA
#include "stlport/fable_containers.h"
#include "engine/CCountedPointer.h"
class CEngineSceneGrid;
template <> void __fastcall CCountedPointer<CEngineSceneGrid>::DeleteData(void *);  // 0x00B94F90
template void CCountedPointer<CEngineSceneGrid>::Reset(CEngineSceneGrid *);
