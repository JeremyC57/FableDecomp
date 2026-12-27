// CPersistContext_TransferableSubComponent<CTCNoiseDef>::AreDefaultValsApplied() -- reads the component's flag DefaultValsApplied (bit 2 of +0x24)
// Leaf: ?AreDefaultValsApplied@?$CPersistContext_TransferableSubComponent@VCTCNoiseDef@@@@EAE_NXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00455FA8, 12 bytes; slot 1 of the class table 0x012338FC, which CPersistContext::TransferSubComponent<CTCNoiseDef>
//   (0x00455F3C) stores into its wrapper. The three slots lie one behind the other (0x00455FA0, 0x00455FA8, 0x00455FB4).
// Name: Ego_r.pdb and FableWin.pdb.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCNOISEDEF_IMPLICIT_DTOR
#include "fable_string.h"
#include "engine/CTCNoiseDef.h"
#include "engine/CPersistContext_TransferableSubComponent.h"

template bool CPersistContext_TransferableSubComponent<CTCNoiseDef>::AreDefaultValsApplied();
