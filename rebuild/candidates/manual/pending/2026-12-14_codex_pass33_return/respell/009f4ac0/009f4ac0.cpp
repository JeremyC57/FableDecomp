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
