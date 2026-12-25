// CMouseDX::~CMouseDX() -- DirectInput mouse destructor: restore the CMouseDX vtable, unacquire and release the DirectInput mouse device, release the cursor graphic counted pointer, then the CMouse base
// Leaf: ??1CMouseDX@@UAE@XZ
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00AB5320, 109 bytes, thiscall, tail `jmp ??1CMouse@@UAE@XZ` (0x00A66F80).
// Identity (proven): stores vtable 0x0129EA14 first (RTTI .?AVCMouseDX@@ : CMouse : CBaseClassNonCopyable : CBaseClass); sole caller
//   is that vtable's slot-0 scalar deleting destructor 0x00AB5FA0 (call at 0x00AB5FA3); Ego_r.pdb ??1CMouseDX@@UAE@XZ. The tail
//   target 0x00A66F80 stores CMouse's vtable 0x0129DBC4 and is also called by ??_GCMouse 0x00A673B0 = Ego_r ??1CMouse@@UAE@XZ
//   (catalog "CGuiControlTreePane_Destructor"). The catalog label of this row is right.
// Callees: IDirectInputDevice8W::Unacquire (slot 8) and Release (slot 2), the CCPPointerInfo deleter (fastcall), operator delete
//   0x00BFE9BC (count block), ~CMouse 0x00A66F80.
// Layout: Ego_r CMouseDX over the retail CMouse (engine/CMouse.h: STLport sizeof 0x3414 -- the Ego_r offsets less 8 after the
//   4-byte MaintainedEventsList, as the landed SetExclusiveMode 0x00AB5710 / CMouseDX 0x00AB5D00 models): DMouse +0x341C,
//   CursorGraphic (CCountedPointer<CSurface>) +0x4858 (Ego_r +0x4860). engine/CMouse.h is the flattened donor layout with a
//   `void* __vftable` word and byte-array members, so CMouse is re-declared over CBaseClassNonCopyable with its member sizes.
// Shape: the user destructor `if (DMouse) { DMouse->Unacquire(); DMouse->Release(); }` (no zero store), then the CursorGraphic
//   member's ~CCountedPointer (engine/CCountedPointer.h; no shared zero register here: `cmp [eax],0` and immediate stores).
#define FABLE_RETAIL_CMOUSE
class CSurface;
#include "engine/CMouseDX.h"
#include "engine/DirectInputDevice8.h"

CMouseDX::~CMouseDX()
{
    if (DMouse) {
        DMouse->Unacquire();
        DMouse->Release();
    }
}
