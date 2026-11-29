// CScriptThing::MsgIsHitByWithProjectileWeapon -- forwards to the implementation object through the private PImp (null -> false)
// Leaf: ?MsgIsHitByWithProjectileWeapon@CScriptThing@@UBE_NABVCCharString@@AAM@Z
// Header port (HP7, 2026-11-29; package 3 self_madeup, the made-up class S, RHP6-1 / RHP5-9): defined on the real class of
//   engine/CScriptThing.h (FABLE_RETAIL_NSCRIPT: vtable 0x01238C8C slot 25, `// 25 0x004AABB0`, the FableWin.pdb / Ego_r.pdb
//   spelling), in the NF320 form of the landed 0x004AAF40 (CCountedPointer before the NScript class model). Was ?M@S@@QAEDHH@Z (a local
//   P / S model: the pointee at +4, null -> 0, else its own slot-25 virtual).
// One definition (HP7, 2026-11-29, RHP5-9): landed NScript rows also emit this member as a pick-any copy (their in-TU inline wrappers,
//   respelled to the `PImp->` form in the same unit), and every such copy is EQ at 0x004AABB0 (fncmp, relocations masked), so the self
//   is the same body as a pick-any COMDAT in the NF326 CScriptThing pick-any form (0x004AA8D0, 0x004AABD0), not a strong definition
//   over it (R493-1).
#include "engine/CCountedPointer.h"
#define FABLE_RETAIL_NSCRIPT
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CScriptThing.h"

inline bool CScriptThing::MsgIsHitByWithProjectileWeapon(const CCharString& arg0, float& arg1) const
{
    const CScriptThing* imp = PImp.Data;
    if (imp == 0)
        return false;
    return imp->MsgIsHitByWithProjectileWeapon(arg0, arg1);
}

namespace {
// Fidelity: scaffolding, not retail: a non-virtual (qualified) call of the inline MsgIsHitByWithProjectileWeapon above with inline expansion switched
// off for this one function, so this object emits the body out of line as a pick-any COMDAT (retail's 0x004AABB0, the vftable's copy;
// the nf86 / nf88 / NF326 pattern, as 0x004AA8D0 / 0x004AABD0). The address of a virtual member is a vcall thunk and would not reference
// the body. Internal to this TU; never called.
#pragma inline_depth(0)
bool ReferenceScriptThingMsgIsHitByWithProjectileWeapon(const CScriptThing& thing, const CCharString& a0, float& a1)
{
    return thing.CScriptThing::MsgIsHitByWithProjectileWeapon(a0, a1);
}
#pragma inline_depth()
}
