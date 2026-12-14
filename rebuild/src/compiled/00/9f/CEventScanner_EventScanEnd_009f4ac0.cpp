//
// Body ported onto the shared headers from the Codex pass 33 unit respell/009f4ac0 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?EventScanEnd@CInputManager@@QBEXAAVCInputEventScanInfo@@@Z
#define FABLE_RETAIL_CINPUTMANAGER_EVENTSCANEND
#define FABLE_RETAIL_EVENT_SCAN_END_PASS33
#include "engine/CInputEventScanInfo.h"
#include "engine/CInputManager.h"

void CInputManager::EventScanEnd(CInputEventScanInfo& scan) const
{
    scan.Started = false;
    --NoEventScansRunning;
}
