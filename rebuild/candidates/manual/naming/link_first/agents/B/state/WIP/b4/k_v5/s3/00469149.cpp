// Leaf: ??$uninitialized_fill_n@PAVCRGBColour@@IV1@@std@@YIPAVCRGBColour@@PAV1@IABV1@@Z
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_UNINIT_FILL_N_FORCEINLINE
#define FABLE_RETAIL_STLP_UNINITIALIZED_FILL_N_NOINLINE
#define FABLE_RETAIL_STLP_CONSTRUCT_FASTCALL
#define FABLE_RETAIL_STLP_CONSTRUCT_FASTCALL_DECL
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "engine/CRGBColour.h"
template CRGBColour* __fastcall std::uninitialized_fill_n<CRGBColour*, unsigned int, CRGBColour>(CRGBColour*, unsigned int, const CRGBColour&);
