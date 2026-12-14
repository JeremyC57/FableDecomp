#define FABLE_RETAIL_CAMERA_THING_GROW_PASS33
class CThing;
#include "fable_compiler.h"
#define FABLE_RETAIL_STLP_ORIGINAL_TRUE_UNINIT_COPY_PASS22
#define FABLE_RETAIL_STLP_VECTOR_CLEAR_DECL
#define FABLE_RETAIL_STLP_VECTOR_ALLOCATE_COPY_ORIGINAL_SCOPE_PASS22
#define FABLE_RETAIL_STLP_VECTOR_ULONG_ERASE_COPY_PASS27
#define FABLE_RETAIL_CAMERA_ROOT_ASSIGN_PASS33
#define FABLE_RETAIL_PALETTE_VECTOR_BASE_SIZE_PASS30
#define FABLE_RETAIL_QUICK_MENU_PAIR_ALLOCATE_PASS27
#define FABLE_RETAIL_C2DVECTOR_ORIGINAL_COPIES_PASS26
#define FABLE_RETAIL_C3DVECTOR_GETANGLEYZ
#define FABLE_RETAIL_C3DVECTOR_ADD_XY_GROUP
#define FABLE_RETAIL_C3DVECTOR_ORIGINAL_COMPONENT_CTOR
#define FABLE_RETAIL_C3DVECTOR_ORIGINAL_COPY_FORMAL
#define FABLE_RETAIL_C3DVECTOR_ACCURATE_SQUARE_GROUPS_PASS23
// 00879900 NCameraModes::CProjectileWeapon::Update
// Leaf: ?Update@CProjectileWeapon@NCameraModes@@UAEXXZ
// Flags: /Gr
// Inline-budget: limit growth call suppression to the thing vector. Float roots must expand it.
// FableWin PUB32/GDATA32 and Ego_d PUB32 identify the private InvertY switch read at 013BAF98.
#define FABLE_RETAIL_IS_THING_ALIVE

#define FABLE_RETAIL_SUMMONER_ORB_LIMIT_UPPER
#define FABLE_RETAIL_C2DBOXI_RADIUS_INITIALIZERS_FIRST
#define FABLE_RETAIL_C3DVECTOR_ISNONZERO_ORIGINAL_YXZ
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_CLIPAREA
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_ORIGINAL_ROUGHAREA
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_ROUGHAREA_EGOD
#define FABLE_RETAIL_CTHINGMAP_PEEKCELL_INLINE
#define FABLE_RETAIL_CTCMAPWHO
#define FABLE_RETAIL_CTCMAPWHO_SEARCHID
#define FABLE_RETAIL_CTHINGCREATUREBASE_STATTYPEFLAGS
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_C2DBOXI
#define FABLE_RETAIL_C2DBOXI_COPY
#define FABLE_RETAIL_C2DBOXI_GETWIDTH
#define FABLE_RETAIL_C2DBOXI_GETHEIGHT
#define FABLE_RETAIL_C3DVECTOR_NONZERO
#define FABLE_RETAIL_C2DBOXF
#define FABLE_RETAIL_C3DVECTOR_ACCURATE_MAGNITUDE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_CROSSWITHUP
#define FABLE_RETAIL_PROJECTILE_PRESSURE_PASS28
#define FABLE_RETAIL_PROJECTILE_SETFOV_PASS28
#define FABLE_RETAIL_NCAMERAMODES_CBASE_SETPOSITION_INLINE
#define FABLE_RETAIL_NCAMERAMODES_CBASE_CYLINDER_INPUT
#define FABLE_RETAIL_CCAMERAMODEDEF_CYLINDER
#define FABLE_RETAIL_CPROJECTILEWEAPON_INVERTY_PASS28
#define FABLE_RETAIL_PROJECTILE_UPDATE_PASS28
#define FABLE_RETAIL_NCAMERAMODES_CPROJECTILEWEAPON_HEIGHT
#define FABLE_RETAIL_CUSERPROFILEMANAGER_ORIGINAL_TARGETING_QUERY
#define FABLE_RETAIL_CTCTARGETINGPLAYER_MAXDISTANCE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_NCAMERAMODES_CBASE
#define FABLE_RETAIL_NCAMERAMODES_CBASE_CYLINDER
#define FABLE_RETAIL_NCAMERAMODES_CBASE_INLINE_ACCESSORS
#define FABLE_RETAIL_NCAMERAMODES_CBASE_INLINE_LEFTSTICK
#define FABLE_RETAIL_NCAMERAMODES_CBASE_INLINE_SETTERS
#define FABLE_RETAIL_FIRE_RANGED_WEAPON
#define FABLE_RETAIL_CUSERPROFILEMANAGER
#define FABLE_RETAIL_CUSERPROFILEMANAGER_VIDEODEFAULTS
#define FABLE_RETAIL_CUSERPROFILEMANAGER_CAMERAINPUT
#define FABLE_RETAIL_CTCHERORANGEDATTACKS_ZLOCKPRESSURE_INLINE
#define FABLE_RETAIL_CTCTARGETINGPLAYER_MAXTARGETINGDISTANCE
#define FABLE_RETAIL_CTCHERORANGEDATTACKS
#define FABLE_RETAIL_CTCTARGETINGPLAYER
#define FABLE_RETAIL_CTHINGSEARCHTOOLS
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_CPARENTDEFCLASSBASE
#define FABLE_RETAIL_C3DVECTOR_PACKED
#define FABLE_RETAIL_C3DVECTOR_SQUARED_MAGNITUDE_ORIGINAL_EXPR_PASS23
#define FABLE_RETAIL_C3DVECTOR_MAGNITUDE_SQRTF
#define FABLE_RETAIL_C3DVECTOR_NORMALISE_SQUARE_HELPER
#define FABLE_RETAIL_C3DVECTOR_SQUARE_GROUPED_PASS23
#define FABLE_RETAIL_C3DVECTOR_ORIGINAL_GROUPED_CROSS_PASS22
#define FABLE_RETAIL_C3DVECTOR_CROSS_OPERATOR_PASS29
#include <math.h>
#include <float.h>
#include "fable_assert.h"
#include "engine/GFLimit.h"
#include "engine/CAnimSet.h"
#include "rebuild_abi.h"
#include "engine/ThingAlive.h"
#include "engine/C2DExtentsI.h"
#include "engine/CThing.h"
class CTCMapwho;
#include "engine/CTCMapwho.h"
#include "engine/NThingMap_CThingMap.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CThingSearchTools.h"
#include "engine/C2DBoxI.h"
#include "engine/CThingFilter_IsNot.h"

#include "engine/C2DBoxF.h"
class CThing;
#include "engine/NCameraModes_CProjectileWeapon.h"
#include "engine/CCameraModeDef.h"
#include "engine/NCameraModes_CTools.h"
#include "engine/CThingPhysical.h"
#include "engine/CThingGameObject.h"
#include "engine/CTCHitLocations.h"
#include "engine/CTCTargetingBase.h"
#include "engine/CTCTargetingPlayer.h"
#include "engine/CTCHeroRangedAttacks.h"
#include "engine/C2DBoxI.h"
#include "engine/C2DCoordI.h"
#include "engine/CThingSearchTools.h"
#include "engine/CWorld.h"
#include "engine/CThingFilter_IsNot.h"
#include "fable_user_profile.h"

// The shared trigonometric functions use the same float-rounded turn constant as the root solver.


#include "engine/GFExp.h"
#include "engine/GFSin.h"
#include "engine/GFCos.h"
extern const float DELTA_NOTIONAL_ZERO;
inline double FABLE_FASTCALL GFTan(float angle){return tan(angle * static_cast<double>(6.2831855f));}
namespace {
const float HEIGHT_MIN=0.5f;
const float HEIGHT_MAX=2.5f;
inline float __fastcall GetRadiusFromHeight(float height){const float min_rad=1.0f;const float max_rad=1.0f;float height_var=(height-HEIGHT_MIN)/(HEIGHT_MAX-HEIGHT_MIN);return (max_rad-min_rad)*height_var+min_rad;}
class CTanMethod {
private:
 float Tx,Ty,Rad,Ki;
public:
 CTanMethod(float t_x,float t_y,float rad,float ki):Tx(t_x),Ty(t_y),Rad(rad),Ki(ki){}
 bool IsValid()const { return fabs(Tx/Rad)>1.0f+DELTA_NOTIONAL_ZERO; }
 float GetValue(float x_axis)const {return (float)((Ty/Rad-GFCos(x_axis))/(Tx/Rad-GFSin(x_axis))+GFTan(x_axis+Ki));}
};
class CCotMethod {
private:
 float Tx,Ty,Rad,Ki;
public:
 CCotMethod(float t_x,float t_y,float rad,float ki):Tx(t_x),Ty(t_y),Rad(rad),Ki(ki){}
 bool IsValid()const { return fabs(Ty/Rad)>1.0f+DELTA_NOTIONAL_ZERO; }
 float GetValue(float x_axis)const {return (float)((Tx/Rad-GFSin(x_axis))/(Ty/Rad-GFCos(x_axis))+1.0/GFTan(x_axis+Ki));}
};
}
#include "engine/NMaths_GetRootsNumerically.h"

inline float NCameraModes::CProjectileWeapon::GetPhiForPosition(const C3DVector& pos) const
{
    float target_phi=Phi;
    C3DVector target_pos(pos);
    C3DVector base_pos(GetObservedThing()->GetPos());
    C3DVector t_prime=target_pos-base_pos;
    C3DVector t_prime_again(t_prime.Dot(XAxis),t_prime.Dot(YAxis),t_prime.Dot(ZAxis));
    float rad=GetRadiusFromHeight(0.0f);
    float ki=-(GetCameraModeDef()->ProjectileCameraInitialPhiOffsetForCamera/360.0f-0.25f);
    CTanMethod tanm(t_prime_again.X,t_prime_again.Y,rad,ki);
    CCotMethod cotm(t_prime_again.X,t_prime_again.Y,rad,ki);
    std::vector<float> roots;
    if(fabs(t_prime_again.X)>fabs(t_prime_again.Y)) {
        if(tanm.IsValid()) roots=NMaths::GetRootsNumerically(0.0f,1.0f,tanm,2,2);
    } else {
        if(cotm.IsValid()) roots=NMaths::GetRootsNumerically(0.0f,1.0f,cotm,2,2);
    }
    if(roots.size()==2) {
        long phi_range=static_cast<long>(Phi);
        float root_1,root_2;
        if(Phi>0.0f) {
            root_1=phi_range+roots[0];
            root_2=phi_range+roots[1];
        } else {
            root_1=(phi_range-1)+roots[0];
            root_2=(phi_range-1)+roots[1];
        }
        target_phi=fabs(Phi-root_1)<fabs(Phi-root_2) ? root_1 : root_2;
    }
    return target_phi;
}

extern const float DELTA_NOTIONAL_ZERO;
namespace {
const float HEIGHT_OFFSET=1.6f;
inline float __fastcall GetHeightParamFromHeightOffset(float height_offset){return (height_offset-HEIGHT_MIN)/(HEIGHT_MAX-HEIGHT_MIN);}
inline C3DVector __fastcall GetObservedPositionOnThing(const CThing& thing){C3DVector look_pos=thing.GetPos()+C3DVector(0.0f,0.0f,HEIGHT_OFFSET);return look_pos;}
}
inline float NCameraModes::CProjectileWeapon::GetHeightParamForPostionWithPhi(const C3DVector& pos,float target_phi)const {
 float target_height_param=HeightParam;
 C3DVector target_pos(pos);
 C3DVector base_pos(GetObservedThing()->GetPos());
 C3DVector focus_pos=GetObservedPositionOnThing(*GetObservedThing());
 C3DVector t_prime=target_pos-base_pos;
 C3DVector t_prime_again(t_prime.Dot(XAxis),t_prime.Dot(YAxis),t_prime.Dot(ZAxis));
 float rad=GetRadiusFromHeight(0.0f);
 float ki=-(GetCameraModeDef()->ProjectileCameraInitialPhiOffsetForCamera/360.0f-0.25f);
 C3DVector f_prime=focus_pos-base_pos;
 C3DVector f_prime_again(f_prime.Dot(XAxis),f_prime.Dot(YAxis),f_prime.Dot(ZAxis));
 C3DVector cam_pos_XY(rad*GFSin(target_phi),rad*GFCos(target_phi),0.0f);
 C3DVector crazy_vector_bloke=f_prime_again-cam_pos_XY;
 float factor_x=crazy_vector_bloke.Dot(crazy_vector_bloke)-GFSqr(f_prime_again.Z);
 float c_alpha,c_beta;
 if(fabs(t_prime_again.X)>fabs(t_prime_again.Y)){
  c_alpha=GFSqr(t_prime_again.X-rad*GFSin(target_phi));
  c_beta=GFSqr(GFCos(target_phi+ki));
 }else{
  c_alpha=GFSqr(t_prime_again.Y-rad*GFCos(target_phi));
  c_beta=GFSqr(GFSin(target_phi+ki));
 }
 if(fabs(c_beta)>DELTA_NOTIONAL_ZERO){
  float c_gamma=c_alpha/(c_beta*factor_x);
  float ca=c_gamma-1.0f;
  float cb=2.0f*(t_prime_again.Z-c_gamma*f_prime_again.Z);
  float cc=GFSqr(f_prime_again.Z)*c_gamma-GFSqr(t_prime_again.Z);
  float descriminator=GFSqr(cb)-ca*4.0f*cc;
  if(descriminator>=0.0f && fabs(ca)>DELTA_NOTIONAL_ZERO){
   float root=GFRoot(descriminator);
   float height_1=(-cb+root)/(2.0f*ca);
   float height_2=(-cb-root)/(2.0f*ca);
   float height_param_1=GetHeightParamFromHeightOffset(height_1);
   if(height_param_1<0.0f)height_param_1=0.0f;else if(height_param_1>1.0f)height_param_1=1.0f;
   float height_param_2=GetHeightParamFromHeightOffset(height_2);
   if(height_param_2<0.0f)height_param_2=0.0f;else if(height_param_2>1.0f)height_param_2=1.0f;
   C3DVector view_line_1=GetLookDirectionFromParams(Phi,height_param_1);
   C3DVector view_line_2=GetLookDirectionFromParams(Phi,height_param_2);
   view_line_1.AccurateNormalise();view_line_2.AccurateNormalise();
   C3DVector pos_1=GetPosFromParams(Phi,height_param_1);
   C3DVector pos_2=GetPosFromParams(Phi,height_param_2);
   C3DVector target_line_1=target_pos-pos_1;
   C3DVector target_line_2=target_pos-pos_2;
   target_line_1.AccurateNormalise();target_line_2.AccurateNormalise();
   // Cross in the debug object forwards to operator^. Spell that exact operation here.
   C3DVector vec_compare_1=target_line_1 ^ view_line_1;
   C3DVector vec_compare_2=target_line_2 ^ view_line_2;
   if(vec_compare_1.GetSquaredMagnitude()<vec_compare_2.GetSquaredMagnitude())target_height_param=height_param_1;
   else target_height_param=height_param_2;
  }
 }
 return target_height_param;
}
#ifdef GAME_COMP_DEBUG
#define FABLE_RETAIL_CARRAY_DEBUG_MESSAGE_PASS29
#include "engine/CDebugManager.h"
#if defined(_MSC_VER)
extern "C" __declspec(dllimport) int __stdcall IsDebuggerPresent(void);
#define PROJECTILE_BREAK() do { if (IsDebuggerPresent()) __debugbreak(); } while (false)
#else
#include <cassert>
#define PROJECTILE_BREAK() assert(false)
#endif
extern CDebugManager* GPLibDebugManager;
CCharString FABLE_FASTCALL operator+(const CCharString&, const char*);
#define PROJECTILE_SUCCESS(condition, line) do { \
    if (!(condition) && (!GPLibDebugManager || GPLibDebugManager->DoErrorMessage( \
            CCharString(""), CCharString("Failed success assert on ") + #condition, CWideString(L"cm_projectile_weapon.cpp"), (line), NDebugManager::ERROR_TYPE_CRITICAL))) \
        PROJECTILE_BREAK(); \
} while (false)
#else
#define PROJECTILE_SUCCESS(condition, line) do { if (!(condition)) { FABLE_RETAIL_ASSERT(false); } } while (false)
#endif

namespace NCameraModes {
inline C3DVector CProjectileWeapon::GetLookDirectionFromParams(float phi, float height_param) const
{
    C3DVector position = GetPosFromParams(phi, height_param);
    C3DVector target_direction = GetObservedPositionOnThing(*GetObservedThing()) - position;
    C3DVector direction = GetLookDirectionXYFromParams(phi, height_param);
    C3DVector axis = -direction.CrossWithUp();
    float target_pitch = target_direction.GetAngleYZ();
    float look_pitch = direction.GetAngleYZ();
    direction.Rotate(axis, target_pitch - look_pitch);
    return direction;
}

}
namespace NCameraModes {
void CProjectileWeapon::Update()
{
    bool fov_zoom = GetCameraModeDef()->ProjectileCameraFOVZoom;
    const CTCTargetingBase* ptc_targ = 0;
    PROJECTILE_SUCCESS(GetObservedThing()->PeekTC(&ptc_targ), 427);
    const CThing* ptargeted_thing = ptc_targ->GetPBestThingForProjectileTargetingLock();
    C2DVector ls_vec = GetLeftStickVector();
    if (!CUserProfileManager::Get().IsCameraFPBowYZInverted())
        ls_vec.Y = -ls_vec.Y;
    if (CUserProfileManager::Get().IsCameraFPBowXYInverted())
        ls_vec.X = -ls_vec.X;
    if (InvertY)
        ls_vec.Y *= -1.0f;
    const CTCHeroRangedAttacks* ptc_hero_ranged_attacks;
    PROJECTILE_SUCCESS(GetObservedThing()->PeekTC(&ptc_hero_ranged_attacks), 447);
    float zoom_length = 0.0f;
    C2DBoxF view_bounding_box(0.0f,1.0f,0.0f,0.0f);
    const float NOMINAL_FOV = 80.0f / 360.0f;
    float fov_based_scale_factor = ZoomInFOV / NOMINAL_FOV;
    float phi_coupling_constant = fov_based_scale_factor * GetCameraModeDef()->XAxisDisplacementCoupling;
    float phi_damping_constant = GetCameraModeDef()->XAxisVelocityDamping;
    float height_coupling_constant = fov_based_scale_factor * GetCameraModeDef()->YAxisDisplacementCoupling;
    float height_damping_constant = GetCameraModeDef()->YAxisVelocityDamping;
    float cam_sensitivity = CUserProfileManager::Get().GetCameraSensitivity();
    if (cam_sensitivity < 0.0f) cam_sensitivity = 0.0f; else if (cam_sensitivity > 1.0f) cam_sensitivity = 1.0f;
    phi_coupling_constant *= cam_sensitivity + 0.5f;
    height_coupling_constant *= cam_sensitivity + 0.5f;
    const float time_step=0.2f;
    bool lock_on=false;
    const CTCHitLocations* ptc_hit_locations;
    if (IS_THING_ALIVE(ptargeted_thing) && ptc_hero_ranged_attacks->IsProjectileTargetingZLock() && ptargeted_thing->PeekTC(&ptc_hit_locations)) {
        C3DVector sphere_centre;
        float sphere_rad;
        ptc_hit_locations->GetBoundingSphere(sphere_centre, sphere_rad, true);
        float distance_to_target = (sphere_centre - GetObservedThing()->GetPos()).GetAccurateMagnitude();
        zoom_length = distance_to_target;
        C3DVector base_pos = sphere_centre;
        C3DVector line_to_me = GetObservedThing()->GetPos() - base_pos;
        line_to_me.Z=0.0f;
        C3DVector up(0.0f,0.0f,1.0f);
        // Same forwarding operation as the two height comparisons above.
        C3DVector right = up ^ line_to_me;
        right.AccurateNormalise();
        C3DVector top_left = base_pos + up * sphere_rad - right * sphere_rad;
        C3DVector bottom_right = base_pos - up * sphere_rad + right * sphere_rad;

        view_bounding_box.TLX = GetPhiForPosition(top_left);
        view_bounding_box.BRX = GetPhiForPosition(bottom_right);
        float height1 = GetHeightParamForPostionWithPhi(top_left, view_bounding_box.TLX);
        float height2 = GetHeightParamForPostionWithPhi(bottom_right, view_bounding_box.BRX);
        view_bounding_box.TLY = height1 > height2 ? height1 : height2;
        view_bounding_box.BRY = height1 < height2 ? height1 : height2;
        GFLimitUpper(view_bounding_box.TLY, 1.0f);
        if (view_bounding_box.BRY < 0.0f) view_bounding_box.BRY = 0.0f; else if (view_bounding_box.BRY > view_bounding_box.TLY) view_bounding_box.BRY = view_bounding_box.TLY;
        float target_phi = GetPhiForTargetedThing(*ptargeted_thing);
        float target_height_param = GetHeightParamForTargetedThingWithPhi(*ptargeted_thing, target_phi);
        const float phi_weight = 3.0f;
        Phi = (Phi * phi_weight + target_phi) / (phi_weight + 1.0f);
        const float height_param_weight=3.0f;
        HeightParam = (HeightParam * height_param_weight + target_height_param) / (height_param_weight + 1.0f);
        DeltaLockDeltaPhi += (phi_coupling_constant * ls_vec.X - phi_damping_constant * DeltaLockDeltaPhi) * time_step;
        DeltaLockDeltaHeightParam += (height_coupling_constant * ls_vec.Y - height_damping_constant * DeltaLockDeltaHeightParam) * time_step;
        float test_lock_delta_phi = DeltaLockDeltaPhi * time_step + LockDeltaPhi;
        float test_lock_delta_height_param = DeltaLockDeltaHeightParam * time_step + LockDeltaHeightParam;
        float min_lock_delta_phi = view_bounding_box.TLX - target_phi;
        float max_lock_delta_phi = view_bounding_box.BRX - target_phi;
        if (test_lock_delta_phi < min_lock_delta_phi) test_lock_delta_phi = min_lock_delta_phi; else if (test_lock_delta_phi > max_lock_delta_phi) test_lock_delta_phi = max_lock_delta_phi;
        float min_lock_height_param = view_bounding_box.BRY - target_height_param;
        float max_lock_height_param = view_bounding_box.TLY - target_height_param;
        if (test_lock_delta_height_param < min_lock_height_param) test_lock_delta_height_param = min_lock_height_param; else if (test_lock_delta_height_param > max_lock_height_param) test_lock_delta_height_param = max_lock_height_param;
        DeltaPhi = 0.0f;
        DeltaHeightParam = 0.0f;
        float final_phi = test_lock_delta_phi + target_phi;
        float final_height_param = test_lock_delta_height_param + target_height_param;
        C3DVector test_cam_pos = GetPosFromParams(final_phi, final_height_param);
        C3DVector test_look_direction = GetLookDirectionFromParams(final_phi, final_height_param);
        std::vector<const CThing*> thing_in_a_list;
        thing_in_a_list.push_back(ptargeted_thing);
        C3DVector collision_pos;
        C3DVector normal_vect;
        float cam_rad;
        const CThing* pthing = 0;
        if (!GetCamTools().IsLineOfSight(thing_in_a_list, test_cam_pos, test_cam_pos + test_look_direction * (distance_to_target + 2.0f * sphere_rad), collision_pos, normal_vect, cam_rad, &pthing, (CTools::ELOSTest)15, false)
            && IS_THING_ALIVE(pthing)) {
            LockDeltaPhi = test_lock_delta_phi;
            LockDeltaHeightParam = test_lock_delta_height_param;
        } else {
            DeltaLockDeltaPhi = 0.0f;
            DeltaLockDeltaHeightParam = 0.0f;
        }
    } else {
        Phi += LockDeltaPhi;
        HeightParam = LockDeltaHeightParam + HeightParam;
        LockDeltaPhi = 0.0f;
        LockDeltaHeightParam = 0.0f;
        DeltaLockDeltaPhi = 0.0f;
        DeltaLockDeltaHeightParam = 0.0f;
        DeltaPhi += (phi_coupling_constant * ls_vec.X - phi_damping_constant * DeltaPhi) * time_step;
        DeltaHeightParam += (height_coupling_constant * ls_vec.Y - height_damping_constant * DeltaHeightParam) * time_step;
    }
    Phi += DeltaPhi * time_step;
    HeightParam += DeltaHeightParam * time_step;
    if (HeightParam < 0.0f) HeightParam = 0.0f; else if (HeightParam > 1.0f) HeightParam = 1.0f;
    float phi_to_use = Phi + LockDeltaPhi;
    float height_param_to_use = LockDeltaHeightParam + HeightParam;
    if (height_param_to_use < 0.0f) height_param_to_use = 0.0f; else if (height_param_to_use > 1.0f) height_param_to_use = 1.0f;
    C3DVector cam_pos = GetPosFromParams(phi_to_use, height_param_to_use);
    C3DVector look_direction = GetLookDirectionFromParams(phi_to_use, height_param_to_use);
    float look_distance = 1.0f;
    if (look_direction.IsNonZero()) {
        look_direction.AccurateNormalise();
        const CTCTargetingPlayer* ptc_player_targ=0;
        if (GetObservedThing()->PeekTC(&ptc_player_targ))
            look_distance = ptc_player_targ->GetMaxTargetingDistance();
    }
    C3DVector look_at_pos = cam_pos + look_direction * look_distance;
    C3DVector base_camera_pos(cam_pos);
    float zoom_offset_distance = GetCameraModeDef()->ProjectileCameraDefaultTranslationalZoomOffset;
    GFLimitLower(zoom_length, zoom_offset_distance);
    C3DVector zoom_offset = look_direction * zoom_offset_distance;
    if (!fov_zoom) {
        float zoom_in_length_param=1.0f;
        zoom_offset += look_direction * (zoom_length-zoom_offset_distance) * zoom_in_length_param;
    }
    float target_zoomin_param = 1.0f;
    if (ptc_hero_ranged_attacks->IsUsingProjectileTargetingAnalogueZoom())
        target_zoomin_param = ptc_hero_ranged_attacks->GetProjectileTargetingZoomParameter();
    float target_zoomin_fov = NOMINAL_FOV;
    if (target_zoomin_param >= 0.0f)
        target_zoomin_fov = (MaxZoomInFOV - target_zoomin_fov) * target_zoomin_param + target_zoomin_fov;
    float weight=3.0f;
    ZoomInFOV = (ZoomInFOV * weight + target_zoomin_fov) / (1.0f + weight);
    SetFOV(ZoomInFOV);
    cam_pos += zoom_offset;
    C3DVector out(look_direction);
    out.Z=0.0f;
    FABLE_RETAIL_ASSERT(out.IsNonZero());
    out.AccurateNormalise();
    out = out.CrossWithUp();
    float pop_out_param=height_param_to_use-0.5f;
    const float pop_out_max_amp=0.25f;
    const float pop_out_weight=2.0f;
    float mag_pop_out=(float)(pop_out_max_amp * GFExp(-GFSqr(height_param_to_use) * pop_out_weight));
    cam_pos += out * mag_pop_out;
    FABLE_RETAIL_ASSERT(!_isnan(cam_pos.X));
    FABLE_RETAIL_ASSERT(!_isnan(cam_pos.Y));
    FABLE_RETAIL_ASSERT(!_isnan(cam_pos.Z));
    C3DVector from = GetObservedThing()->GetPos();
    from.Z = cam_pos.Z;

    C3DVector occlusion_pos;
    C3DVector collision_normal;
    float cam_rad;
    const CThing* phit_thing;
    std::vector<const CThing*> all_creatures;
    GetWorld().PeekThingSearchTools().GetAllThingsInRoughArea<const CThingCreatureBase>(C2DBoxI(base_camera_pos.ToC2DCoordI(), 2), CThingFilter_IsNot(*GetObservedThing()), all_creatures);

    if (!GetCamTools().IsLineOfSight(all_creatures, from, cam_pos, occlusion_pos, collision_normal, cam_rad, &phit_thing, (CTools::ELOSTest)8, false))
    {
        FABLE_RETAIL_ASSERT(!_isnan(occlusion_pos.X));
        FABLE_RETAIL_ASSERT(!_isnan(occlusion_pos.Y));
        FABLE_RETAIL_ASSERT(!_isnan(occlusion_pos.Z));
        cam_pos = occlusion_pos;
    }
    SetPosition(cam_pos);
    SetObservedPos(look_at_pos);
}
} // namespace NCameraModes
