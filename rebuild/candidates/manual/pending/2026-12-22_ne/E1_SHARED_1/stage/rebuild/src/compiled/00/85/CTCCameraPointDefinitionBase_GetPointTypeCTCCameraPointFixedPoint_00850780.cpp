// bool CTCCameraPointDefinitionBase::GetPointType<CTCCameraPointFixedPoint>(const CTCCameraPointFixedPoint** point) const -- checked cast to the fixed point
// Leaf: ??$GetPointType@VCTCCameraPointFixedPoint@@@CTCCameraPointDefinitionBase@@QBE_NPAPBVCTCCameraPointFixedPoint@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00850780, 30 bytes, thiscall `ret 4`; no code refers to it.
// Identity: the compare value 0 is CAMERA_POINT_TYPE_FIXED_POINT (FableWin.pdb ECameraPointType). FableWin.pdb and Ego_d.pdb have this instance in cm_snap_to_point.obj
//   (const in FableWin's decorated name), and in retail it stands behind that object's functions (0x00850700 and others). Was GetPointType<CTCCameraPointFixedPoint>, a label
//   copied over equal bytes.
// Model: engine/CTCCameraPointGeneralCase.h, as the landed 0x0085A680; the leaf has no shared header, and only its type constant is used here.
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCCAMERAPOINTDEFINITIONBASE_VTABLE
#define FABLE_RETAIL_CTCCAMERAPOINTDEFINITIONBASE_POINTTYPES
#define FABLE_RETAIL_CTCCAMERAPOINTDEFINITIONBASE_GETPOINTTYPE
#include "engine/CTCCameraPointGeneralCase.h"

class CTCCameraPointFixedPoint : public CTCCameraPointDefinitionBase {
public:
    static ECameraPointType __fastcall StatGetCameraPointType() { return CAMERA_POINT_TYPE_FIXED_POINT; }   // FableWin.pdb ?StatGetCameraPointType@CTCCameraPointFixedPoint@@SI?AW4ECameraPointType@@XZ
};

template bool CTCCameraPointDefinitionBase::GetPointType<CTCCameraPointFixedPoint>(const CTCCameraPointFixedPoint** point) const;
