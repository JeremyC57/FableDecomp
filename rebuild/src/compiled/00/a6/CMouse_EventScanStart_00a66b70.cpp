// CMouse::EventScanStart(CInputEventScanInfo& scan, CInputEvent& event) const -- mark the scan started and count a running scan (+0x3408); when events are stored (+0x3404 > 0) the scan count is bumped again, the scan index is 0 and the first stored event (+4) is copied out (13 dwords), returning true
// Leaf: ?EventScanStart@CMouse@@QBE_NAAVCInputEventScanInfo@@AAVCInputEvent@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A66B70, length 74 bytes.
// No callees. Shape: the scan pointer in eax before the saves, the counter incremented twice on the stored path (retail stores both), `rep movsd` through esi/edi, `mov al,1` / `xor al,al` tails, `ret 8`.
// Body port (NF495, 2026-11-29): was ?EventScanStart@CMouse@@UAE... on a local CMouse model whose slot-0 `virtual` stood in for the vfptr
//   (engine/CMouse.h: slot 0 is the scalar deleting destructor 0x00A673B0); now defined on the real class of engine/CMouse.h
//   (FABLE_RETAIL_CMOUSE) with its PDB-const declaration (both PDB name sets: QBE) and `mutable long NoEventScansRunning`, the preamble of
//   the landed CKeyboard::EventScanStart 0x00A667C0 (NF321). Retail's only caller is CInputManager::Update 0x009F57A0 (the donor caller).
#define FABLE_RETAIL_CMOUSE
#include "stlport/fable_containers.h"
#include "engine/CBaseClass.h"
#include "engine/CInputEvent.h"
#include "engine/CInputEventScanInfo.h"
#include "engine/CMaintainedEvent.h"
#include "engine/CMouse.h"

bool CMouse::EventScanStart(CInputEventScanInfo& scan, CInputEvent& event) const
{
    scan.Started = true;
    ++NoEventScansRunning;
    if (NoStoredEvents > 0) {
        ++NoEventScansRunning;
        scan.Index = 0;
        event = EventStore[0];
        return true;
    }
    return false;
}
