// bool CTCCameraPointDefinitionBase::GetPointType<CTCCameraPointTrack>(const CTCCameraPointTrack** point) const -- checked cast to the camera track
// Leaf: ??$GetPointType@VCTCCameraPointTrack@@@CTCCameraPointDefinitionBase@@QBE_NPAPBVCTCCameraPointTrack@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0087B9F0, 31 bytes, thiscall `ret 4`; no code refers to it.
// Identity: the compare value 3 is CAMERA_POINT_TYPE_TRACK (FableWin.pdb ECameraPointType). FableWin.pdb and Ego_d.pdb have this instance in cm_camera_track.obj
//   (const in FableWin's decorated name), and in retail it stands behind that object's functions (0x0087B910 and others). Was GetPointType<CTCCameraPointFixedPoint>, a label
//   copied over equal bytes.
// Model: engine/CTCCameraPointGeneralCase.h, as the landed 0x0085A680; the leaf has no shared header, and only its type constant is used here.
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCCAMERAPOINTDEFINITIONBASE_VTABLE
#define FABLE_RETAIL_CTCCAMERAPOINTDEFINITIONBASE_POINTTYPES
#define FABLE_RETAIL_CTCCAMERAPOINTDEFINITIONBASE_GETPOINTTYPE
#include "engine/CTCCameraPointGeneralCase.h"

class CTCCameraPointTrack : public CTCCameraPointDefinitionBase {
public:
    static ECameraPointType __fastcall StatGetCameraPointType() { return CAMERA_POINT_TYPE_TRACK; }   // FableWin.pdb ?StatGetCameraPointType@CTCCameraPointTrack@@SI?AW4ECameraPointType@@XZ
};

template bool CTCCameraPointDefinitionBase::GetPointType<CTCCameraPointTrack>(const CTCCameraPointTrack** point) const;
