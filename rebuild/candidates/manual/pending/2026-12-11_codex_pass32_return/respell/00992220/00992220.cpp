// Leaf: ?Reset@?$CCountedPointer@VCLipSyncDataBank@@@@QAEXPAVCLipSyncDataBank@@@Z
// Flags: /Gr
#define FABLE_RETAIL_CCOUNTEDPOINTER_DELETEDATA_DECL_ONLY
#include "engine/CCountedPointer.h"
class CLipSyncDataBank;

template void CCountedPointer<CLipSyncDataBank>::Reset(CLipSyncDataBank*);
