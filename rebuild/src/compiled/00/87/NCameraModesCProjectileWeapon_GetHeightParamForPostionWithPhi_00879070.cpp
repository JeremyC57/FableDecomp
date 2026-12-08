// NCameraModes::CProjectileWeapon::GetHeightParamForPostionWithPhi(C3DVector const &,float) const -- choose the camera height from the two projected solutions.
// Grade: RELOCATION_MATCH (B12F 2026-12-08)
// Retail: 0x00879070, 1251 bytes.
// Leaf: ?GetHeightParamForPostionWithPhi@CProjectileWeapon@NCameraModes@@ABEMABVC3DVector@@M@Z
// Source shape, local names and the file constants follow FableWin.pdb (cm_projectile_weapon.obj, debug copy 0x029C9E90):
// GFSqr / GFSin / GFCos / GFRoot / C3DVector::Dot calls, the anonymous-namespace helpers GetRadiusFromHeight,
// GetHeightParamFromHeightOffset, GetObservedPositionOnThing (Ego_r + FableWin name sets) and HEIGHT_OFFSET / HEIGHT_MIN / HEIGHT_MAX.
// The debug copy also asserts IsNonZero on the four lines; retail has no asserts.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_NCAMERAMODES_CBASE_CYLINDER
#define FABLE_RETAIL_NCAMERAMODES_CBASE_INLINE_ACCESSORS
#define FABLE_RETAIL_CPARENTDEFCLASSBASE
#define FABLE_RETAIL_CCAMERAMODEDEF_CYLINDER
#define FABLE_RETAIL_C3DVECTOR_PACKED
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_SQUARED_MAGNITUDE_ORIGINAL_EXPR_PASS23
#define FABLE_RETAIL_MATH_TRIG_TWO_PI
#define FABLE_RETAIL_C3DVECTOR_MAGNITUDE_SQRTF
#define FABLE_RETAIL_C3DVECTOR_DOT_ORDERED_ZYX
#define FABLE_RETAIL_C3DVECTOR_NORMALISE_SQUARE_HELPER
#define FABLE_RETAIL_C3DVECTOR_SQUARE_GROUPED_PASS23
#define FABLE_RETAIL_C3DVECTOR_CROSS_MEMBER_ALL_GROUP_PASS23
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_NCAMERAMODES_CPROJECTILEWEAPON_HEIGHT
#include "engine/NCameraModes_CProjectileWeapon.h"
#include "engine/CCameraModeDef.h"
#include "engine/CThingGameObject.h"
#include "engine/GFSin.h"
#include "engine/GFCos.h"
extern const float DELTA_NOTIONAL_ZERO;
namespace {
const float HEIGHT_OFFSET=1.6f;
const float HEIGHT_MIN=0.5f;
const float HEIGHT_MAX=2.5f;
float __fastcall GetRadiusFromHeight(float height){const float min_rad=1.0f;const float max_rad=1.0f;float height_var=(height-HEIGHT_MIN)/(HEIGHT_MAX-HEIGHT_MIN);return (max_rad-min_rad)*height_var+min_rad;}
float __fastcall GetHeightParamFromHeightOffset(float height_offset){return (height_offset-HEIGHT_MIN)/(HEIGHT_MAX-HEIGHT_MIN);}
C3DVector __fastcall GetObservedPositionOnThing(const CThing& thing){C3DVector look_pos=thing.GetPos()+C3DVector(0.0f,0.0f,HEIGHT_OFFSET);return look_pos;}
}
float NCameraModes::CProjectileWeapon::GetHeightParamForPostionWithPhi(const C3DVector& pos,float target_phi)const {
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
   C3DVector vec_compare_1=target_line_1.Cross(view_line_1);
   C3DVector vec_compare_2=target_line_2.Cross(view_line_2);
   if(vec_compare_1.GetSquaredMagnitude()<vec_compare_2.GetSquaredMagnitude())target_height_param=height_param_1;
   else target_height_param=height_param_2;
  }
 }
 return target_height_param;
}