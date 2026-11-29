// CScriptThing::MsgExpressionPerformedTo -- forwards to the implementation object through the private PImp (null -> false)
// Leaf: ?MsgExpressionPerformedTo@CScriptThing@@UBE_NAAVCCharString@@@Z
// Header port (HP7, 2026-11-29; package 3 self_madeup, the made-up class S, RHP6-1 / RHP5-9): defined on the real class of
//   engine/CScriptThing.h (FABLE_RETAIL_NSCRIPT: vtable 0x01238C8C slot 29, `// 29 0x004AABF0`, the FableWin.pdb / Ego_r.pdb
//   spelling), in the NF320 form of the landed 0x004AAF40 (CCountedPointer before the NScript class model). Was ?M@S@@QAEDH@Z (a local
//   P / S model: the pointee at +4, null -> 0, else its own slot-29 virtual).
// One definition (HP7, 2026-11-29, RHP5-9): landed NScript rows also emit this member as a pick-any copy (their in-TU inline wrappers,
//   respelled to the `PImp->` form in the same unit), and every such copy is EQ at 0x004AABF0 (fncmp, relocations masked), so the self
//   is the same body as a pick-any COMDAT in the NF326 CScriptThing pick-any form (0x004AA8D0, 0x004AABD0), not a strong definition
//   over it (R493-1).
#include "engine/CCountedPointer.h"
#define FABLE_RETAIL_NSCRIPT
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CScriptThing.h"

inline bool CScriptThing::MsgExpressionPerformedTo(CCharString& arg0) const
{
    const CScriptThing* imp = PImp.Data;
    if (imp == 0)
        return false;
    return imp->MsgExpressionPerformedTo(arg0);
}

namespace {
// Fidelity: scaffolding, not retail: a non-virtual (qualified) call of the inline MsgExpressionPerformedTo above with inline expansion switched
// off for this one function, so this object emits the body out of line as a pick-any COMDAT (retail's 0x004AABF0, the vftable's copy;
// the nf86 / nf88 / NF326 pattern, as 0x004AA8D0 / 0x004AABD0). The address of a virtual member is a vcall thunk and would not reference
// the body. Internal to this TU; never called.
#pragma inline_depth(0)
bool ReferenceScriptThingMsgExpressionPerformedTo(const CScriptThing& thing, CCharString& a0)
{
    return thing.CScriptThing::MsgExpressionPerformedTo(a0);
}
#pragma inline_depth()
}
