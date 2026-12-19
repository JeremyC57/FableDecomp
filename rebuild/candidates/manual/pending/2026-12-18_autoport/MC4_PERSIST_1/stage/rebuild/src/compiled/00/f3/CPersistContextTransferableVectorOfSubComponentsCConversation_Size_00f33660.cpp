// CPersistContext_TransferableVectorOfSubComponents<CConversation>::Size() -- the conversation count (byte span / 0x5C)
// Leaf: ?Size@?$CPersistContext_TransferableVectorOfSubComponents@VCConversation@@@@EAEJXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00F33660, 28 bytes, thiscall; slot 0 of the vtable at 0x01301C2C (Size 0x00F33660, Resize 0x00F33B60 landed, AreDefaultValsApplied 0x00F33680, SetDefaultValsApplied 0x00F336A0, Transfer 0x00F336D0).
// Identity: Ego_r.pdb + FableWin.pdb (the leaf spelling); the shared header engine/CPersistContext_TransferableVectorOfSubComponents.h declares the member.
// Note: FABLE_RETAIL_CDEFSTRINGTABLE is required with engine/CConversation.h here; without it VC7.1 RTM never finishes compiling the TU.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#include "engine/CConversation.h"
#include "engine/CPersistContext_TransferableVectorOfSubComponents.h"
template long CPersistContext_TransferableVectorOfSubComponents<CConversation>::Size();
