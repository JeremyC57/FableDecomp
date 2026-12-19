// CCountedPointer<CJoystick>::CCountedPointer(CJoystick* data) -- store the joystick; when non-null allocate the 12-byte count block (count 1, DeleteData 0x00A5FB70, the object re-read from the member), else null the block
// Leaf: ??0?$CCountedPointer@VCJoystick@@@@QAE@PAVCJoystick@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A5FC30, 78 bytes, thiscall, `ret 4`. Callees: operator new 0x00BFEA1A; the count block
//   stores CCountedPointer<CJoystick>::DeleteData 0x00A5FB70 (Ego_r.pdb + FableWin.pdb ?DeleteData@?$CCountedPointer@VCJoystick@@@@SIXPAX@Z).
// Identity: the CInputManagerDX constructor 0x00A60050 wraps its new CJoystickDX in a counted pointer through this out-of-line
//   instantiation (reloc_bindings: ??0?$CCountedPointer@VCJoystick@@@@QAE@PAVCJoystick@@@Z, witness 0x00A60050). Name: the PDB form of
//   CCountedPointer<T>(T*) for T = CJoystick (the class template's own spelling, as the landed 0x007A4210); T from the caller's argument.
// Naming (kit LF2_INPUTDX_1): was the address-suffixed stand-in ??0CCountedPointer_00a5fc30@@QAE@PAUCObject@@@Z with a local count block,
//   which left 0x00A60050 binding its own pick-any copy of this spelling (link-first wrong binding). Now the explicit instantiation of the
//   shared engine/CCountedPointer.h in-class (T*) constructor (emitted as its COMDAT, `ret 4`) over engine/CJoystick.h's polymorphic
//   retail class (FABLE_RETAIL_CJOYSTICK_VIRTUALS: the DeleteData COMDAT it also emits calls the destructor in slot 9, as 0x00A5FB70).
#define FABLE_RETAIL_CJOYSTICK
#define FABLE_RETAIL_CJOYSTICK_VIRTUALS
#include "engine/CJoystick.h"
#include "engine/CCountedPointer.h"

template CCountedPointer<CJoystick>::CCountedPointer(CJoystick*);
