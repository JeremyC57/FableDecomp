// CScriptThing::IsOpenDoor -- forwards to the implementation object through the private PImp (null -> false)
// Leaf: ?IsOpenDoor@CScriptThing@@UBE_NXZ
// Header port (NF524, 2026-11-30; NF520 SLOT_QUEUE n8, R520-2 port_onto_header): defined on the real class of engine/CScriptThing.h
//   (FABLE_RETAIL_NSCRIPT: vtable 0x01238C8C slot 64, `// 64 0x004AB000`, the Ego_r.pdb / FableWin.pdb spelling), in the HP5 form of the
//   landed 0x004AB020 / 0x004AAFC0. Was ?IsOpenDoor@CScriptThing@@QAEDXZ (a local P / CScriptThing model: the pointee at +4, null -> 0,
//   else its own slot-64 virtual).
#include "engine/CCountedPointer.h"
#define FABLE_RETAIL_NSCRIPT
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CScriptThing.h"

bool CScriptThing::IsOpenDoor() const
{
    const CScriptThing* imp = PImp.Data;
    if (imp == 0)
        return false;
    return imp->IsOpenDoor();
}
