// Leaf: ?GetHomeMapName@CScriptThing@@UBE?AVCCharString@@XZ
// Flags: /O2 /Oy /W3
// FableWin and Ego_r identify slot 9 and the protected NullString fallback.
#define FABLE_RETAIL_CSCRIPTTHING_PROTECTED_NULLSTRING_PASS32
#include "engine/CCountedPointer.h"
#define FABLE_RETAIL_CSCRIPTTHING_NULLSTRING
#define FABLE_RETAIL_NSCRIPT
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CScriptThing.h"

CCharString CScriptThing::GetHomeMapName() const
{
    const CScriptThing* imp = PImp.Data;
    if (imp == 0)
        return NullString;
    return imp->GetHomeMapName();
}
