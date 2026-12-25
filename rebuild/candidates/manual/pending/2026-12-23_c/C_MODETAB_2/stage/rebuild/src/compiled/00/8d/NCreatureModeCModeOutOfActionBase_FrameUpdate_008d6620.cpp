// NCreatureMode::CModeOutOfActionBase::FrameUpdate() -- per-frame tick of a knocked-out creature mode (dazed, stunned, ...): run the common mode tick, count the recovery frames down and, once the creature is allowed to recover and the count has reached zero, hand over to the mode's Recover hook
// Leaf: ?FrameUpdate@CModeOutOfActionBase@NCreatureMode@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008D6620, length 43 bytes (the catalogue row 008d6620 also held the four
// 8/9-byte forwarders at 0x008D6650..0x008D6680, split via the skipped-row ledger, chunk 909). Vtable 0x0126743C slot 3,
// shared by the CModeDazed (0x01267CC4) and CModeStunned (0x01267C74) vtables.
// Callees: CTCCreatureModeManager::CModeBase::FrameUpdate @ 0x0073AC50 (qualified base call), virtual slot 15 (+0x3c,
// pure in this base) as the tail jump.
// Shape: the counter is read, tested, decremented and stored back; the flag byte is tested before the counter is re-read.
// Class (account C, 2026-12-24): the shared engine/NCreatureMode_CModeOutOfActionBase.h and the shared CThing, CIntelligentPointer in place of the local copies.
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/NCreatureMode_CModeOutOfActionBase.h"
void NCreatureMode::CModeOutOfActionBase::FrameUpdate()
{
    CModeBase::FrameUpdate();
    if (RecoveryCount > 0)
        --RecoveryCount;
    if (Recoverable && RecoveryCount == 0)
        Recover();
}
