// CMouse::EventScanEnd(CInputEventScanInfo& scan) const -- end an event scan: clear the scan's Started flag and count one running scan fewer (+0x3408)
// Leaf: ?EventScanEnd@CMouse@@QBEXAAVCInputEventScanInfo@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A66B00, length 16 bytes.
// Body port (NF495, 2026-11-29): was the placeholder `struct S { char pad[0x3408]; int cnt; void M(char*); }` (?M@S@@QAEXPAD@Z); now defined
//   on the real class of engine/CMouse.h (FABLE_RETAIL_CMOUSE) with its PDB-const declaration and `mutable long NoEventScansRunning`
//   (the preamble of the landed CKeyboard::EventScanStart 0x00A667C0, NF321). Identity: both PDB name sets; Ego_r lib_mouse.obj opens with it
//   (16 bytes = retail; retail 0x00A66B00 sits just before the lib_mouse block 0x00A66B10..), and retail 0x00A66B70 / 0x00A66BC0 / 0x00A66B00
//   are the three mouse scan calls of CInputManager::Update 0x009F57A0 (its only caller), the donor caller.
#define FABLE_RETAIL_CMOUSE
#include "stlport/fable_containers.h"
#include "engine/CBaseClass.h"
#include "engine/CInputEvent.h"
#include "engine/CInputEventScanInfo.h"
#include "engine/CMaintainedEvent.h"
#include "engine/CMouse.h"

void CMouse::EventScanEnd(CInputEventScanInfo& scan) const
{
    scan.Started = false;
    --NoEventScansRunning;
}
