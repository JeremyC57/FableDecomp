// CTCDCameraPoint::Create(def_index, position) -- creates a thing for player 4 on the map under the position, places its camera point there and activates it;
//   a thing without a camera point is killed; null when a step fails
// Leaf: ?Create@CTCDCameraPoint@@SIPAVCThing@@JABVC3DVector@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x007E8980, 94 bytes.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
// Class: it is the only caller of Construct 0x007E8870 and stands before CThing::GetTCDriver<CTCDCameraPoint> 0x007E89E0. The bit it tests is interface 62,
//   TCI_DRIVER_CAMERA_POINTS.
// Callees: CWorldMap::GetMapNumberAt (slot 16), CThing::Create 0x004CA1D0, CTCDCameraPoint::Construct 0x007E8870, CThing::DoActivationSequence 0x004C9CA0,
//   CThing::Kill 0x004C9B80. Nothing in Fable.exe calls this function.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_CTHING_CREATE
#define FABLE_RETAIL_CTHING_MANAGERACCESS
#define FABLE_RETAIL_CTHING_GETTCDRIVER
#define FABLE_RETAIL_CTHINGMANAGER_WORLDMAP
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CCLASSFACTORY
#define FABLE_RETAIL_CTHINGMANAGER
#define FABLE_RETAIL_CWORLDMAP
#define FABLE_RETAIL_CTC_DRIVER_BASE
#define FABLE_RETAIL_CTCDCAMERAPOINT_CONSTRUCT
#define FABLE_RETAIL_CTCDCAMERAPOINT_CREATE
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CThing.h"
#include "engine/CThingManager.h"
#include "engine/CWorldMap.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CTCDCameraPoint.h"

CThing* FABLE_FASTCALL CTCDCameraPoint::Create(long def_index, const C3DVector& position)
{
    CThing* thing = CThing::Create(def_index, 4, CThing::GetPCurrentThingManager()->GetWorldMap().GetMapNumberAt(position), true);
    CThing* result = 0;
    if (thing) {
        CTCDCameraPoint* point;
        if (thing->GetTCDriver(&point)) {
            point->Construct(position);
            if (thing->DoActivationSequence())
                result = thing;
        }
        else
            thing->Kill(false);
    }
    return result;
}
