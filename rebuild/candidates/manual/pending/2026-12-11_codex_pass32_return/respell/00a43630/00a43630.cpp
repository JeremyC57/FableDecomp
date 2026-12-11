// Leaf: ??$__uninitialized_copy@PAVCLipSyncDataBankEntry@@PAV1@@std@@YIPAVCLipSyncDataBankEntry@@PAV1@00ABU__false_type@0@@Z
// Flags: /O2 /Oy /W3 /Gr
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CLIPSYNCDATABANK_ENTRIES
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_ASSIGN
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD
#define FABLE_RETAIL_STLP_COPY_BACKWARD_NOINLINE
#define FABLE_RETAIL_STLP_FILL_NOINLINE
#define FABLE_RETAIL_STLP_UNINITIALIZED_FILL_N_NOINLINE
#include "rebuild_abi.h"
#include "engine/CLipSyncDataBankEntry.h"
#include "stlport/fable_containers.h"

template CLipSyncDataBankEntry* __fastcall std::__uninitialized_copy(CLipSyncDataBankEntry*, CLipSyncDataBankEntry*, CLipSyncDataBankEntry*, const std::__false_type&);
