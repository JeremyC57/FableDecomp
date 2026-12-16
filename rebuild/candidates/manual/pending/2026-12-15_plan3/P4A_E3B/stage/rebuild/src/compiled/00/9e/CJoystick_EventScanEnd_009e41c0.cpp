// CJoystick::EventScanEnd(CInputEventScanInfo*) const -- close an event scan: clear its Started flag and drop the running-scan count
// Leaf: ?EventScanEnd@CJoystick@@MBEXPAVCInputEventScanInfo@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x009E41C0, 16 bytes: `mov eax,[esp+4] ; mov byte [eax],0 ; dec dword [ecx+0D14h] ; ret 4`;
//   vftable 0x0129C0EC slot 2 (retail RTTI .?AVCJoystick@@; CJoystickDX 0x0129EA7C slot 2 inherits it).
// Naming (P4A_E3B, E3): the self moves onto the RTTI class: ?EventScanEnd@CJoystick@@MBEXPAVCInputEventScanInfo@@@Z (Ego_r + FableWin
//   name sets; the protected const slot-2 virtual of engine/CJoystick.h under FABLE_RETAIL_CJOYSTICK + FABLE_RETAIL_CJOYSTICK_VIRTUALS).
//   Was the row-local pad model ?EventScanEnd@S@@QAEXPAVCInputEvent@@@Z. The const member writes NoEventScansRunning (+0xD14), as the
//   landed slot-0 EventScanStart 0x009E4230 bumps it (its local model declares the member mutable; the shared header does not, so the
//   write goes through const_cast: the same bytes).
#define FABLE_RETAIL_CJOYSTICK
#define FABLE_RETAIL_CJOYSTICK_VIRTUALS
#include "engine/CInputEventScanInfo.h"
#include "engine/CJoystick.h"
void CJoystick::EventScanEnd(CInputEventScanInfo* info) const
{
    info->Started = false;
    --const_cast<CJoystick*>(this)->NoEventScansRunning;
}
