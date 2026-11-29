// CScriptThing::GetScriptCounter -- forwards to the implementation object through the private PImp (null -> 0)
// Leaf: ?GetScriptCounter@CScriptThing@@UAEJXZ
// Header port (HP5, 2026-11-29; package 3 self_madeup, the made-up class S): defined on the real class of engine/CScriptThing.h
//   (FABLE_RETAIL_NSCRIPT: vtable 0x01238C8C slot 74, `// 74 0x004AB110`, the FableWin.pdb / Ego_r.pdb spelling), in the NF320
//   form of the landed 0x004AAF40 (CCountedPointer before the NScript class model). Was ?M@S@@QAEHXZ (a local P / S model:
//   the pointee at +4, null -> 0, else its own slot-74 virtual). Leaf raw-equal HEAD v new.
#include "engine/CCountedPointer.h"
#define FABLE_RETAIL_NSCRIPT
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CScriptThing.h"

long CScriptThing::GetScriptCounter()
{
    CScriptThing* imp = PImp.Data;
    if (imp == 0)
        return 0;
    return imp->GetScriptCounter();
}
