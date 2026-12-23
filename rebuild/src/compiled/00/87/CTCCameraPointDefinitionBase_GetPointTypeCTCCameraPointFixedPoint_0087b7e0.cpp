// bool CTCCameraPointDefinitionBase::GetPointType<CTCCameraPointFixedDolly>(const CTCCameraPointFixedDolly** point) const -- checked cast to the fixed dolly
// Leaf: ??$GetPointType@VCTCCameraPointFixedDolly@@@CTCCameraPointDefinitionBase@@QBE_NPAPBVCTCCameraPointFixedDolly@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0087B7E0, 31 bytes, thiscall `ret 4`; no code refers to it.
// Identity: the compare value 1 is CAMERA_POINT_TYPE_FIXED_DOLLY (FableWin.pdb ECameraPointType). FableWin.pdb and Ego_d.pdb have this instance in cm_fixed_dolly.obj
//   (const in FableWin's decorated name), and in retail it stands behind that object's functions (0x0087B770 and others). Was GetPointType<CTCCameraPointFixedPoint>, a label
//   copied over equal bytes.
// Model: engine/CTCCameraPointGeneralCase.h, as the landed 0x0085A680; the leaf has no shared header, and only its type constant is used here.
// Bytes: eax already holds 1 on the taken branch, so VC7.1 writes the `true` result as `mov al,al`.
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCCAMERAPOINTDEFINITIONBASE_VTABLE
#define FABLE_RETAIL_CTCCAMERAPOINTDEFINITIONBASE_POINTTYPES
#define FABLE_RETAIL_CTCCAMERAPOINTDEFINITIONBASE_GETPOINTTYPE
#include "engine/CTCCameraPointGeneralCase.h"

class CTCCameraPointFixedDolly : public CTCCameraPointDefinitionBase {
public:
    static ECameraPointType __fastcall StatGetCameraPointType() { return CAMERA_POINT_TYPE_FIXED_DOLLY; }   // FableWin.pdb ?StatGetCameraPointType@CTCCameraPointFixedDolly@@SI?AW4ECameraPointType@@XZ
};

template bool CTCCameraPointDefinitionBase::GetPointType<CTCCameraPointFixedDolly>(const CTCCameraPointFixedDolly** point) const;
