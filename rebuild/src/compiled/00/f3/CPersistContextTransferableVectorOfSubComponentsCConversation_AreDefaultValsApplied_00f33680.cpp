// CPersistContext_TransferableVectorOfSubComponents<CConversation>::AreDefaultValsApplied(long index) -- element index's DefaultValsApplied bit (+0x24 bit 2)
// Leaf: ?AreDefaultValsApplied@?$CPersistContext_TransferableVectorOfSubComponents@VCConversation@@@@EAE_NJ@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00F33680, 24 bytes, thiscall; slot 2 of the vtable at 0x01301C2C.
// Identity: Ego_r.pdb + FableWin.pdb (the leaf spelling); the shared header engine/CPersistContext_TransferableVectorOfSubComponents.h declares the member.
// Note: FABLE_RETAIL_CDEFSTRINGTABLE is required with engine/CConversation.h here; without it VC7.1 RTM never finishes compiling the TU.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#include "engine/CConversation.h"
#include "engine/CPersistContext_TransferableVectorOfSubComponents.h"
template bool CPersistContext_TransferableVectorOfSubComponents<CConversation>::AreDefaultValsApplied(long);
