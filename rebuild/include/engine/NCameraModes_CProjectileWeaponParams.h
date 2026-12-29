// NCameraModes::CProjectileWeapon: the inline bodies of the camera-parameter solvers GetPhiForPosition,
// GetHeightParamForPostionWithPhi and GetLookDirectionFromParams, with the file-scope helpers they use (cm_projectile_weapon.cpp).
// Ego_r.pdb / FableWin.pdb: ?GetHeightParamForPostionWithPhi@CProjectileWeapon@NCameraModes@@ABEMABVC3DVector@@M@Z (private const) and
// ?GetLookDirectionFromParams@CProjectileWeapon@NCameraModes@@ABE?AVC3DVector@@MM@Z (private const). Retail 0x00879070 (1251 B) and
// 0x00878DB0 (408 B) are their out-of-line copies; GetPhiForPosition has none of its own (expanded in Update).
// Users (route R-LNK2005-HEADER, pass 33 rows kit g41, 2026-12-14): Codex pass 33 row 0x00879900 NCameraModes::CProjectileWeapon::Update,
// which expands these bodies and emits the two copies as pick-any COMDATs (its row-local copy of this text moved here verbatim), and the
// owner rows 0x00879070 / 0x00878DB0, which now emit the same pick-any copies (they defined them strongly: LNK2005 in the real link).
// Not a stand-alone header: include it after the 0x00879900 prelude (its FABLE_RETAIL_* configuration and engine includes, through
// engine/NCameraModes_CProjectileWeapon.h, engine/CCameraModeDef.h and the C3DVector / CThing headers), in place of that text.
#ifndef FABLE_ENGINE_NCAMERAMODES_CPROJECTILEWEAPONPARAMS_H
#define FABLE_ENGINE_NCAMERAMODES_CPROJECTILEWEAPONPARAMS_H
#include "engine/GFExp.h"
#include "engine/GFSin.h"
#include "engine/GFCos.h"
extern const float DELTA_NOTIONAL_ZERO;
#ifdef FABLE_RETAIL_MATH_TRIG_TWO_PI
// As in engine/GFSin.h and engine/GFCos.h: the double scale at 0x0124F2B8 by its name.
inline double FABLE_FASTCALL GFTan(float angle){return tan(angle * TWO_PI);}
#else
inline double FABLE_FASTCALL GFTan(float angle){return tan(angle * static_cast<double>(6.2831855f));}
#endif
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
#ifndef FABLE_RETAIL_PROJECTILE_ROOT_METHODS_ONLY   // Opt-in (rows 0x0087AA10, 0x0087AFF0): only the function objects above; then the header stands alone.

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

#endif // FABLE_RETAIL_PROJECTILE_ROOT_METHODS_ONLY
#endif // FABLE_ENGINE_NCAMERAMODES_CPROJECTILEWEAPONPARAMS_H
