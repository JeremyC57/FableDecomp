// CScriptThing::MsgHitEnemyWithRangedWeapon -- forwards to the implementation object through the private PImp (null -> false)
// Leaf: ?MsgHitEnemyWithRangedWeapon@CScriptThing@@UBE_NXZ
// Header port (HP5, 2026-11-29; package 3 self_madeup, the made-up class S): defined on the real class of engine/CScriptThing.h
//   (FABLE_RETAIL_NSCRIPT: vtable 0x01238C8C slot 48, `// 48 0x004AAE00`, the FableWin.pdb / Ego_r.pdb spelling), in the NF320
//   form of the landed 0x004AAF40 (CCountedPointer before the NScript class model). Was ?M@S@@QAEDXZ (a local P / S model:
//   the pointee at +4, null -> 0, else its own slot-48 virtual). Leaf raw-equal HEAD v new.
#include "engine/CCountedPointer.h"
#define FABLE_RETAIL_NSCRIPT
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CScriptThing.h"

bool CScriptThing::MsgHitEnemyWithRangedWeapon() const
{
    const CScriptThing* imp = PImp.Data;
    if (imp == 0)
        return false;
    return imp->MsgHitEnemyWithRangedWeapon();
}
