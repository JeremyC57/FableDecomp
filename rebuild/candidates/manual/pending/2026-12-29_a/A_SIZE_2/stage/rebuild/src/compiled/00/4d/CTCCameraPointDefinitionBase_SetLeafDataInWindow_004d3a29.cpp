// CTCCameraPointDefinitionBase::SetLeafDataInWindow(CGuiVarTransferStruct&) const -- does nothing
// Leaf: ?SetLeafDataInWindow@CTCCameraPointDefinitionBase@@UBEXAAVCGuiVarTransferStruct@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004D3A29, thiscall, `ret 4`.
// Identity: slot 31 of CTCCameraPointScriptedSpline's vtable 0x0126A0BC (defined here: the slot holds this body in 10 vtable(s), all of CTCCameraPointDefinitionBase or derived); the Xbox 360 Test PDB virtual order (third source) aligned on 18 TLC-named slots of that vtable puts SetLeafDataInWindow(CGuiVarTransferStruct &) at this slot; Ego_r/FableWin name set: ?SetLeafDataInWindow@CTCCameraPointDefinitionBase@@UBEXAAVCGuiVarTransferStruct@@@Z; `ret` matches the signature.
// Header: engine/CTCCameraPointGeneralCase.h with the overlay opt-in FABLE_RETAIL_CTCCAMERAPOINTDEFINITIONBASE_VSLOTS (needs the polymorphic FABLE_RETAIL_CTCBASE).
// Size mode: 0x004D3A29 is no multiple of 16, so the file was compiled for size (VC7.1 puts a function compiled for speed on a multiple of 16).
#pragma optimize("s", on)
#define FABLE_RETAIL_CTCCAMERAPOINTDEFINITIONBASE_VSLOTS
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#include "fable_string.h"
#include "engine/CTCCameraPointGeneralCase.h"
void CTCCameraPointDefinitionBase::SetLeafDataInWindow(CGuiVarTransferStruct&) const
{
}
