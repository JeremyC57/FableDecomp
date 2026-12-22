// Leaf: ?DoGroundEvasion@CPhysicsForceModelBase@NCameraModes@@UAE?AVC3DVector@@XZ
// Flags: /d2inlT400
#include "rebuild_abi.h"
#pragma intrinsic(sin, cos)
extern "C" double FABLE_CDECL sin(double);
extern "C" double FABLE_CDECL cos(double);
#define FABLE_RETAIL_CPHYSICSFORCEMODELBASE_WORLDMAP_SCAN_BODY
#define FABLE_RETAIL_STLP_LIST_BASE_DTOR_VISIBLE_NOINLINE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_NCAMERAMODES_CBASE_POSITION
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CGAMECAMERAMANAGER_WORLD
#define FABLE_RETAIL_CPHYSICSCOLLISIONPOINTSOBJECT_POINTS
#include "engine/NCameraModes_CPhysicsForceModelBase.h"
#include "engine/CWorld.h"
C3DVector NCameraModes::CPhysicsForceModelBase::DoGroundEvasion()      // 0x008FADB0
{
 C3DVector cam_pos=GetPosition();
 const CWorld& world=GetCameraManager().GetWorld();
 GetCollisionPoints<const CWorldMap>(Ground,world.PeekWorldMap(),cam_pos,0,50.0f);
 C3DVector return_value=PotentialFieldBufferPoints(cam_pos,Ground.Points,50.0f,0.0f);
 if(return_value.Z>0.0f)return_value*=-1.0f;
 if(return_value.Z<-1000.0f)return_value.Z=-1000.0f;
 else if(return_value.Z>0.0f)return_value.Z=0.0f;
 return return_value;
}
