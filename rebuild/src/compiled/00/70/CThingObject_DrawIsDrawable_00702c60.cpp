// CThingObject::DrawIsDrawable() -- base CThing test; a dying-off object blinks (drawn on odd timer ticks) once its remaining time, in seconds, is under 5
// Leaf: ?DrawIsDrawable@CThingObject@@UBE_NXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00702C60, length 75 bytes (vtable 0x01264DCC slot 27).
// Callees: ?DrawIsDrawable@CThing@@UBE_NXZ @ 0x004C7790 (called non-virtually), ?PeekComponent@CThing@@QBEABVCMainGameComponent@@XZ @ 0x004C7A70
//   (Ego_r + FableWin), ?ConvertWFToSeconds@CMainGameComponent@@SIMM@Z @ 0x00415FD3 (Ego_r + FableWin; static __fastcall, float on the stack).
// Port (agent BEH28, 2026-12-06): the local CThing / CThingObject / CDisplayEngine models replaced by the shared headers; the two made-up
//   binder spellings (?GetDisplayEngine@CThing@@QBEPAVCDisplayEngine@@XZ, ?DivideByGameSpeed@CDisplayEngine@@SGMM@Z) become the PDB names.
// Shape: the static ConvertWFToSeconds is reached through the PeekComponent() object expression: the call is still evaluated (its result
//   unused, ecx never loaded); `(float)DieOffTimer` is the `fild` into the argument slot; `x < 5.0f` is `fcomp ; test ah,5 ; jp`; the blink
//   parity `return (DieOffTimer & 1) ? true : false;` narrows to the byte load `mov al,[esi+0D4h] ; and al,1`; the base test wraps the body
//   (`if (base) { ... } return false;` keeps retail's `xor al,al` tail). Layout: DieOffTimer +0xD4, DiesOff +0xD8 (Ego_r CThingObject).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCLASS_CTOR
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_ORIGINAL_VTABLE
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CDEFPOINTER_RELEASE_SELFDELETING_POINTEE
#define FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_RELEASE_DELETES
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CRESOURCE
#define FABLE_RETAIL_CTHINGOBJECTDEF_VALIDATE
#define FABLE_RETAIL_CTHINGOBJECT_DEFINITION
#define FABLE_RETAIL_CTHINGOBJECT_OVERRIDES
#include "fable_string.h"
#include "engine/CThingObject.h"
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT_CONVERTWFTOSECONDS
#include "engine/CMainGameComponent.h"

bool CThingObject::DrawIsDrawable() const
{
    if (CThing::DrawIsDrawable()) {
        if (DiesOff && PeekComponent().ConvertWFToSeconds((float)DieOffTimer) < 5.0f)
            return (DieOffTimer & 1) ? true : false;
        return true;
    }
    return false;
}
