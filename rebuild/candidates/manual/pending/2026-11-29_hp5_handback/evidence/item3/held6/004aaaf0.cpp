// CScriptThing::MsgIsKilledBy -- forwards to the implementation object through the private PImp (null -> false)
// Leaf: ?MsgIsKilledBy@CScriptThing@@UBE_NABVCCharString@@@Z
// Header port (HP5, 2026-11-29; package 3 self_madeup, the made-up class S): defined on the real class of engine/CScriptThing.h
//   (FABLE_RETAIL_NSCRIPT: vtable 0x01238C8C slot 18, `// 18 0x004AAAF0`, the FableWin.pdb / Ego_r.pdb spelling), in the NF320
//   form of the landed 0x004AAF40 (CCountedPointer before the NScript class model). Was ?M@S@@QAEDH@Z (a local P / S model:
//   the pointee at +4, null -> 0, else its own slot-18 virtual). Leaf raw-equal HEAD v new.
#include "engine/CCountedPointer.h"
#define FABLE_RETAIL_NSCRIPT
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CScriptThing.h"

bool CScriptThing::MsgIsKilledBy(const CCharString& arg0) const
{
    const CScriptThing* imp = PImp.Data;
    if (imp == 0)
        return false;
    return imp->MsgIsKilledBy(arg0);
}
