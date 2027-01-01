// NCameraModes::CPhysicsForceModelBase::DoGroundEvasion() -- rescans the ground points within 50 units of the camera, sums a 5/distance potential at four samples and returns the gradient, flipped to point down when it points up and with its height change clamped to [-1000, 0]
// Leaf: ?DoGroundEvasion@CPhysicsForceModelBase@NCameraModes@@UAE?AVC3DVector@@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008FADB0, 446 bytes, `ret 4` (C3DVector by hidden pointer).
// Callees: the camera manager's (+0xA8) world (+0x74) slot 13 (+0x34, the world map), UpdateScan<const CWorldMap> 0x008FC430,
//   0x008FA9F0 on Ground (manifest "LinkedList_ClearAndReinit"). Constants: offsets 0x013893AC, 0.1f 0x0122EE58, 5.0f
//   0x012462A8, 10.0f 0x01237F0C, 0.0f 0x0122DEDC, -1.0f 0x0122DEE0, -1000.0f 0x012448F8.
// Flags: /d2inlT370
// Inline-budget: /d2inlT370 -- expand PotentialFieldBufferPoints (360 leaves it a call, 370 to 400 give one result).
// TU: Option S owner of 0x008FBB90 PotentialFieldBufferPoints (thin row); 0x008FC430 UpdateScan<const CWorldMap> is called and has a source of its own; cm_sc_physics_force_base.obj.
// Model: the shared engine headers with their opt-ins; no local model.
#include "rebuild_abi.h"
#pragma intrinsic(sin, cos)
extern "C" double FABLE_CDECL sin(double);
extern "C" double FABLE_CDECL cos(double);
#define FABLE_RETAIL_CPHYSICSFORCEMODELBASE_WORLDMAP_SCAN_BODY
#define FABLE_RETAIL_CPHYSICSFORCEMODELBASE_UNITSET_ANONYMOUS
#define FABLE_RETAIL_STLP_LIST_BASE_DTOR_VISIBLE_NOINLINE
#define FABLE_RETAIL_CPHYSICSFORCEMODELBASE_POTENTIAL_OUT_OF_CLASS
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_NCAMERAMODES_CBASE_POSITION
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CGAMECAMERAMANAGER_WORLD
#define FABLE_RETAIL_CPHYSICSCOLLISIONPOINTSOBJECT_POINTS
#include "engine/NCameraModes_CPhysicsForceModelBase.h"
#include "engine/CWorld.h"
C3DVector NCameraModes::CPhysicsForceModelBase::DoThemeEvasion()
{
 std::list<C3DVector> theme_points;
 C3DVector cam_pos=GetPosition();
 const CWorld& world=GetCameraManager().GetWorld();
 GetCollisionPoints<const CWorldMap>(Themes,world.PeekWorldMap(),cam_pos,2,50.0f);
 C3DVector return_value=PotentialFieldBufferPoints(cam_pos,Themes.Points,50.0f,0.0f);
 return return_value;
}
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

C3DVector NCameraModes::CPhysicsForceModelBase::PotentialFieldBufferPoints(const C3DVector& field_is_at,const std::list<C3DVector>& points_list,float override_scale_factor,float r_prime) const      // 0x008FBB90
{
 float field_at_pos[4]={0.0f,0.0f,0.0f,0.0f};
 for(std::list<C3DVector>::const_iterator it=points_list.begin();it!=points_list.end();++it) {
  for(long counter=0;counter<4;++counter) {
   C3DVector pos_to_check=field_is_at+UnitSet[counter]*0.1f;
   field_at_pos[counter]+=PotentialField(pos_to_check,*it,override_scale_factor,r_prime);
  }
 }
 return C3DVector((field_at_pos[1]-field_at_pos[0])/0.1f,(field_at_pos[2]-field_at_pos[0])/0.1f,(field_at_pos[3]-field_at_pos[0])/0.1f);
}
