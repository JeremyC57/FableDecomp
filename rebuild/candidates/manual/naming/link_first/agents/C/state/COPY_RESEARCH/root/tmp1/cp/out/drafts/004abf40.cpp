// CScriptThing::MsgWhoExpressedToMe() -- return who last performed an expression to the thing: a copy of the (null) handle itself when it has no implementation, else the implementation's answer
// Leaf: ?MsgWhoExpressedToMe@CScriptThing@@UBE?AV1@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004ABF40, 57 bytes, thiscall, `ret 4` (the result by hidden pointer).
// Identity (proven): slot 30 of vtable 0x01238C8C (RTTI .?AVCScriptThing@@) and the slot it forwards to (`call
//   [edx+0x78]`); Ego_r.pdb ?MsgWhoExpressedToMe@CScriptThing@@UBE?AV1@XZ (the vtable order around it matches the landed slots: MsgExpressionPerformedTo 29, MsgWhoKnockedMeOut 33).
// Callees: the implementation's own MsgWhoExpressedToMe (virtual slot 30); the copy constructor 0x004ABE90 is inlined (vtable store,
//   two word copies, `inc` of the count block).
// Shape (family M075, representative 0x004ABEC0): the landed twin MsgWhoKnockedMeOut 0x004ABF80 (slot 33) verbatim -- the
//   implementation pointer read into a local (eax for the vtable fetch and `mov ecx,eax`).
// Header debt: engine/CScriptThing.h flattens the vptr into a `__vftable` word and cannot carry the virtual table or the
//   copy constructor, so the class is modelled locally with the header's member names (as the landed slot-33 twin).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CSCRIPTTHING_INLINE_DTOR
#include "engine/C3DVector.h"
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
CScriptThing CScriptThing::MsgWhoExpressedToMe() const
{
    CScriptThing* implementation = PImp.Data;
    if (implementation == 0)
        return *this;
    return implementation->MsgWhoExpressedToMe();
}