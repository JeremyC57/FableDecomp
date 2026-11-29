// CScriptThing::MsgIsTalkedToBy -- forwards to the implementation object through the private PImp (null -> false)
// Leaf: ?MsgIsTalkedToBy@CScriptThing@@UBE_NABVCCharString@@@Z
// Header port (HP5, 2026-11-29; package 3 self_madeup, the made-up class S): defined on the real class of engine/CScriptThing.h
//   (FABLE_RETAIL_NSCRIPT: vtable 0x01238C8C slot 27, `// 27 0x004AABD0`, the FableWin.pdb / Ego_r.pdb spelling), in the NF320
//   form of the landed 0x004AAF40 (CCountedPointer before the NScript class model). Was ?M@S@@QAEDH@Z (a local P / S model:
//   the pointee at +4, null -> 0, else its own slot-27 virtual).
// One definition (HP6, 2026-11-29, RHP5-9): the landed NScript row 0x00DEE2E0 also emits this member as a pick-any copy (its in-TU
//   inline wrapper), and that copy is EQ at 0x004AABD0 (fncmp, relocations masked), so the self is the same body as a pick-any COMDAT
//   in the NF326 CScriptThing pick-any form (0x004AA8D0), not a strong definition over it (R493-1).
#include "engine/CCountedPointer.h"
#define FABLE_RETAIL_NSCRIPT
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CScriptThing.h"

inline bool CScriptThing::MsgIsTalkedToBy(const CCharString& arg0) const
{
    const CScriptThing* imp = PImp.Data;
    if (imp == 0)
        return false;
    return imp->MsgIsTalkedToBy(arg0);
}

namespace {
// Fidelity: scaffolding, not retail: a non-virtual (qualified) call of the inline MsgIsTalkedToBy above with inline expansion switched
// off for this one function, so this object emits the body out of line as a pick-any COMDAT (retail's 0x004AABD0, the vftable's copy;
// the nf86 / nf88 / NF326 pattern, as 0x004AA8D0). The address of a virtual member is a vcall thunk and would not reference the body.
// Internal to this TU; never called.
#pragma inline_depth(0)
bool ReferenceScriptThingMsgIsTalkedToBy(const CScriptThing& thing, const CCharString& who)
{
    return thing.CScriptThing::MsgIsTalkedToBy(who);
}
#pragma inline_depth()
}
