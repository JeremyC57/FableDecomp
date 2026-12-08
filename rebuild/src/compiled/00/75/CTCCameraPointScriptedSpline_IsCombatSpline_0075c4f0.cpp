// CTCCameraPointDefinitionBase::IsCombatSpline() const -- true when the camera point's virtual type (slot 28) is the scripted spline (7) and the parent thing's def name is "CAMERA_POINT_COMBAT_SPLINE"
// Leaf: ?IsCombatSpline@CTCCameraPointDefinitionBase@@QBE_NXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0075C4F0, length 53 bytes (+ int3 padding), thiscall, `ret`.
// Name (NFB15, 2026-12-08): Ego_r.pdb 0x0076AF40 and FableWin.pdb 0x024F4870 both carry ?IsCombatSpline@CTCCameraPointDefinitionBase@@QBE_NXZ
//   (public const, no argument: retail `ret`); its only retail caller is ?IsCombatSplineValidForAnimAndThing@CTCCameraPointScriptedSpline@@QBE_NJABVCThing@@@Z
//   0x0075D8B0 (both PDBs; const, so the callee is const), and the body is the type test + def-name test the name says. Was the descriptive
//   ?IsCombatSpline@CTCCameraPointScriptedSpline@@QAE_NXZ (descriptive_names: "absent from Ego_r/FableWin", which the PDB name sets contradict).
// Callees: this's virtual slot 28 GetCameraPointType (`call [eax+70h]`), CThing::GetDefName @ 0x004C7CC0 (CDefString through the hidden
// pointer), CDefString::operator==(const char*) const @ 0x005B3440; literal 0x01269B94.
// Model: engine/CTCCameraPointGeneralCase.h (FABLE_RETAIL_CTCCAMERAPOINTDEFINITIONBASE_VTABLE / _POINTTYPES for slot 28 and the enumerator,
//   add-only opt-in FABLE_RETAIL_CTCCAMERAPOINTDEFINITIONBASE_ISCOMBATSPLINE for the declaration), CTCBase's ParentThing at +4, engine/CThing.h
//   GetDefName and engine/CDefString.h FABLE_RETAIL_CDEFSTRING_EQUALS (as row 0x0064BFBA).
// Shape: the parent thing is read into a named local before the literal push (a direct `ParentThing->` loads it after the hidden-pointer
// `lea`; retail uses `mov ecx,[esi+4]` first and `lea edx`); one shared false tail.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CDEFSTRING_EQUALS
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_CTCCAMERAPOINTDEFINITIONBASE_VTABLE
#define FABLE_RETAIL_CTCCAMERAPOINTDEFINITIONBASE_POINTTYPES
#define FABLE_RETAIL_CTCCAMERAPOINTDEFINITIONBASE_ISCOMBATSPLINE
#include "fable_string.h"
#include "engine/CDefString.h"
#include "engine/CTCBase.h"
#include "engine/CThing.h"
#include "engine/CTCCameraPointGeneralCase.h"

bool CTCCameraPointDefinitionBase::IsCombatSpline() const
{
    if (GetCameraPointType() == CAMERA_POINT_TYPE_SCRIPTED_SPLINE) {
        CThing* parent = ParentThing;
        if (parent->GetDefName() == "CAMERA_POINT_COMBAT_SPLINE")
            return true;
    }
    return false;
}
