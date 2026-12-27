// CScriptThing::MsgWhoHitMe() -- return who last hit the thing: a copy of the (null) handle itself when it has no implementation, else the implementation's answer
// Leaf: ?MsgWhoHitMe@CScriptThing@@UBE?AV1@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004ABEC0, 57 bytes, thiscall, `ret 4` (the result by hidden pointer).
// Identity (proven): slot 26 of vtable 0x01238C8C (RTTI .?AVCScriptThing@@) and the slot it forwards to (`call
//   [edx+0x68]`); Ego_r.pdb ?MsgWhoHitMe@CScriptThing@@UBE?AV1@XZ (the vtable order around it matches the landed slots: MsgIsHitByWithProjectileWeapon 25, MsgWhoKnockedMeOut 33).
// Callees: the implementation's own MsgWhoHitMe (virtual slot 26); the copy constructor 0x004ABE90 is inlined (vtable store,
//   two word copies, `inc` of the count block).
// Shape (family M075, representative 0x004ABEC0): the landed twin MsgWhoKnockedMeOut 0x004ABF80 (slot 33) verbatim -- the
//   implementation pointer read into a local (eax for the vtable fetch and `mov ecx,eax`).
// The class is the one of engine/CScriptThing.h; FABLE_RETAIL_CSCRIPTTHING_INLINE_DTOR gives its copy constructor (home 0x004ABE90)
//   and destructor their inline bodies.
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CSCRIPTTHING_INLINE_DTOR
#include "engine/CScriptThing.h"

CScriptThing CScriptThing::MsgWhoHitMe() const
{
    CScriptThing* implementation = PImp.Data;
    if (implementation == 0)
        return *this;
    return implementation->MsgWhoHitMe();
}
