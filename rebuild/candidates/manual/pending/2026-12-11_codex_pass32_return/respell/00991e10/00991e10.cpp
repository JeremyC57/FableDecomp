// Leaf: ?DeleteData@?$CCountedPointer@VCLipSyncDataBank@@@@SIXPAX@Z
// Flags: /Gr
#define FABLE_RETAIL_CLIPSYNCDATABANK_CLASS
#define FABLE_RETAIL_LIPSYNC_BANK_CLOSE
#define FABLE_RETAIL_LIPSYNC_BANK_DTOR
#define FABLE_RETAIL_CLIPSYNCDATABANK_ENTRIES
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#include "engine/CLipSyncDataBank.h"

template void CCountedPointer<CLipSyncDataBank>::DeleteData(void*);
