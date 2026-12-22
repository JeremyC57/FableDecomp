// CTCCameraPointScripted::GetCameraPointType() const -- CAMERA_POINT_TYPE_SCRIPTED (6)
// Leaf: ?GetCameraPointType@CTCCameraPointScripted@@UBE?AW4ECameraPointType@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0075EDF0, thiscall.
// Identity: slot 28 of the class's retail RTTI vftable 0x01269C84; Ego_r.pdb and FableWin.pdb both list the method, and the class tables of both
//   donors hold it at the matching slot. The body has byte-identical twins elsewhere; the slot separates them.
// Model: the class has no shared header; the base is the shared one, the class declares only the member this row defines.
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCCAMERAPOINTDEFINITIONBASE_VTABLE
#define FABLE_RETAIL_CTCCAMERAPOINTDEFINITIONBASE_POINTTYPES
#include "engine/CTCCameraPointGeneralCase.h"
class CTCCameraPointScripted : public CTCCameraPointDefinitionBase {
public:
    virtual ECameraPointType GetCameraPointType() const;   // slot 28
};

ECameraPointType CTCCameraPointScripted::GetCameraPointType() const
{
    return CAMERA_POINT_TYPE_SCRIPTED;
}
