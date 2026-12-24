// NCreatureAction::CActionEventRemoveObject::GetHook() const -- returns the event name "CARRYTHINGREMOVE" as a CCharString
// Leaf: ?GetHook@CActionEventRemoveObject@NCreatureAction@@UBE?AVCCharString@@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006922E0, oracle length 25 bytes.
// Name: Ego_r.pdb and FableWin.pdb. The class table of CActionEventRemoveObject (0x0125C1A0) holds this function in slot 2, the place of
//   GetHook in the virtual list of the base class CActionEventBase.
// Callee: CCharString::CCharString(const char*, long) @ 0x0099EBF0 with length -1 (strlen).
// Shape: a CCharString returned by value: the literal is constructed in the hidden result slot (first stack argument), whose address is
//   returned in eax; `this` is unused.
#include "engine/NCreatureActionEvents.h"

CCharString NCreatureAction::CActionEventRemoveObject::GetHook() const
{
    return CCharString("CARRYTHINGREMOVE", -1);
}
