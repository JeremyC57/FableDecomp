// CThingPlayerCreature::GetCurrentRelativeMovementAngleXY() const -- the XY angle that the player's stick movement is relative to: of the render camera while the player uses the free camera, else the control angle of the game camera
// Retail: Fable.exe 0x006A9640, 65 bytes.
// Leaf: ?GetCurrentRelativeMovementAngleXY@CThingPlayerCreature@@QBEMXZ
// Name: Ego_r.pdb and FableWin.pdb.
// Callees: CThing::PeekWorld 0x004C7AB0, CWorld::PeekMyPlayer 0x0049D9D0 (UsingFreeCamera +0x220), CWorld slot 6 (+0x18) GetCurrentRenderCamera(), which
//   returns a CCamera of 0x38 bytes by hidden pointer, CCamera::GetAngleXY 0x00A0C380, CAIGameCameraBase slot 7 (+0x1c) GetControlAngleXY of
//   PCurrentGameCamera (+0x34).
// Shape: the world in a local (esi); the camera is a temporary in the 0x38-byte frame; both float results return from the call (no tail jump: the frame
//   must be released).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGPLAYERCREATURE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_PLAYER
#define FABLE_RETAIL_PLAYER_ISSPELLMODE
#define FABLE_RETAIL_PROCESS_ROLLING_PASS30        // CPlayer::IsUsingFreeCamera
#define FABLE_RETAIL_CAIGAMECAMERABASE
#define FABLE_RETAIL_CCAMERA_ANGLES
#include "fable_string.h"
#include "engine/CCamera.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CThingPlayerCreature.h"
#include "engine/CWorld.h"
#include "engine/CPlayer.h"
#include "engine/CAIGameCameraBase.h"

float CThingPlayerCreature::GetCurrentRelativeMovementAngleXY() const
{
    const CWorld& world = PeekWorld();
    if (world.PeekMyPlayer()->IsUsingFreeCamera())
        return world.GetCurrentRenderCamera().GetAngleXY();
    return world.PeekGameCamera()->GetControlAngleXY();
}
