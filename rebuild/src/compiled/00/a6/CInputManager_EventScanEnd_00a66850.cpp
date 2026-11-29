// CKeyboard::EventScanEnd(CInputEventScanInfo& scan) const -- end an event scan: clear the scan's Started flag and count one running scan fewer (+0x3408)
// Leaf: ?EventScanEnd@CKeyboard@@QBEXAAVCInputEventScanInfo@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A66850, length 16 bytes.
// Body port (NF495, 2026-11-29): was the placeholder `struct S { char pad[0x3408]; int cnt; void M(char*); }` (?M@S@@QAEXPAD@Z); now defined
//   on the real class of engine/CKeyboard.h (FABLE_RETAIL_CKEYBOARD) with its PDB-const declaration and `mutable long NoEventScansRunning`,
//   as the landed CKeyboard::EventScanStart 0x00A667C0 (NF321 preamble). Identity: both PDB name sets; Ego_r lib_keyboard.obj puts it between
//   EventScanNext and UpdateMaintainedEvents (16 bytes = retail), and retail 0x00A667C0 / 0x00A66810 / 0x00A66850 are the three keyboard
//   scan calls of CInputManager::Update 0x009F57A0 (its only caller), the donor caller.
#define FABLE_RETAIL_CKEYBOARD
#include "stlport/fable_containers.h"
#include "engine/CBaseClass.h"
#include "engine/CInputEvent.h"
#include "engine/CInputEventScanInfo.h"
#include "engine/CMaintainedEvent.h"
#include "engine/CKeyboard.h"

void CKeyboard::EventScanEnd(CInputEventScanInfo& scan) const
{
    scan.Started = false;
    --NoEventScansRunning;
}
