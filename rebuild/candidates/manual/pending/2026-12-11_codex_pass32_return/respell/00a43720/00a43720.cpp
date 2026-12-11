// Leaf: ??$__copy_backward@PAVCLipSyncDataBankEntry@@PAV1@H@std@@YIPAVCLipSyncDataBankEntry@@PAV1@00ABUrandom_access_iterator_tag@0@PAH@Z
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

template CLipSyncDataBankEntry* __fastcall std::__copy_backward(CLipSyncDataBankEntry*, CLipSyncDataBankEntry*, CLipSyncDataBankEntry*, const std::random_access_iterator_tag&, int*);
