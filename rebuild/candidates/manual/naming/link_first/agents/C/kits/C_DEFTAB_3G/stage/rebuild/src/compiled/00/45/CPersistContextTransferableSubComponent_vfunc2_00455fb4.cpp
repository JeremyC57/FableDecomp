// CPersistContext_TransferableSubComponent<CTCNoiseDef>::SetDefaulValsApplied(bool) -- writes the component's flag DefaultValsApplied (bit 2 of +0x24)
// Leaf: ?SetDefaulValsApplied@?$CPersistContext_TransferableSubComponent@VCTCNoiseDef@@@@EAEX_N@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00455FB4, 22 bytes; slot 2 of the class table 0x012338FC, which CPersistContext::TransferSubComponent<CTCNoiseDef>
//   (0x00455F3C) stores into its wrapper. The three slots lie one behind the other (0x00455FA0, 0x00455FA8, 0x00455FB4).
// Name: Ego_r.pdb and FableWin.pdb.
#pragma optimize("s", on)
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCNOISEDEF_IMPLICIT_DTOR
#include "fable_string.h"
#include "engine/CTCNoiseDef.h"
#include "engine/CPersistContext_TransferableSubComponent.h"

template void CPersistContext_TransferableSubComponent<CTCNoiseDef>::SetDefaulValsApplied(bool);
