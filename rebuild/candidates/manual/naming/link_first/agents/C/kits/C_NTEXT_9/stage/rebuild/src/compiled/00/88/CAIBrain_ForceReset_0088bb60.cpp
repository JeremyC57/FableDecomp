// CAIBrain::ForceReset() -- build a CBrainOutput on the stack (0x00835620), force-reset the brain with it (0x0088BA40, result dropped) and destroy the output: its look-at intelligent pointer (+0x40, 0x00A01C10) then its counted action (+0x20/+0x24: the count block's references decremented, the action destroyed through the block's function and the block freed at zero)
// Leaf: ?ForceReset@CAIBrain@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0088BB60, length 79 bytes.
// Callees: CBrainOutput::CBrainOutput @ 0x00835620, CAIBrain::ForceReset(CBrainOutput&) @ 0x0088BA40, CBaseIntelligentPointer::~CBaseIntelligentPointer @ 0x00A01C10, operator delete @ 0x00BFE9BC. The chunk label "CManager::GetEmbeddedEventNames" is propagated; the 0x48-byte frame is the CBrainOutput of the landed 0x00835620 constructor. Shape: the output at [esp+4], `pop esi` before the inlined release, `ret`.
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CBRAINOUTPUT_ONLY
#define FABLE_RETAIL_CBRAINOUTPUT_ACTION_CALLED_PASS24
#define FABLE_RETAIL_CAIBRAIN_FORCERESET
#define FABLE_RETAIL_CAIBRAIN_FORCERESET_OUTPUT_DECL
#include "engine/campfire_types.h"
#include "engine/CAIBrain.h"

void CAIBrain::ForceReset()
{
    CBrainOutput output;
    ForceReset(output);
}
