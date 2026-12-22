// bool CTCCameraPointDefinitionBase::GetPointType<CTCCameraPointScriptedSpline>(const CTCCameraPointScriptedSpline** point) const -- checked cast to the scripted spline
// Leaf: ??$GetPointType@VCTCCameraPointScriptedSpline@@@CTCCameraPointDefinitionBase@@QBE_NPAPBVCTCCameraPointScriptedSpline@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0085A680, 31 bytes, thiscall `ret 4`.
// Identity: the compare value 7 is CAMERA_POINT_TYPE_SCRIPTED_SPLINE (FableWin.pdb ECameraPointType), and slot 28 of the CTCCameraPointScriptedSpline table
//   0x0126A0BC returns 7. FableWin.pdb has two instances: the non-const one is the byte twin 0x0072A430; combat_action_base.obj calls the const one, and
//   retail expands it at 0x00857A6B and 0x0085B00B in the same module as this copy (NR5). No code calls the address.
// Naming (GEN5, 2026-12-22): the self was the generated link-only name ?MatchPointType_0085a680@@YI_NPAVCTCCameraPointDefinitionBase@@PAXPAPAV1@@Z.
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CTCCAMERAPOINTDEFINITIONBASE_VTABLE
#define FABLE_RETAIL_CTCCAMERAPOINTDEFINITIONBASE_POINTTYPES
#define FABLE_RETAIL_CTCCAMERAPOINTDEFINITIONBASE_GETPOINTTYPE
#include "engine/CTCCameraPointScriptedSpline.h"

template bool CTCCameraPointDefinitionBase::GetPointType<CTCCameraPointScriptedSpline>(const CTCCameraPointScriptedSpline** point) const;
