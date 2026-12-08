// Behaviour test for 0x00879070 NCameraModes::CProjectileWeapon::GetHeightParamForPostionWithPhi (mock types; the row body is copied below).
#include <math.h>
#include <stdio.h>
#ifndef _MSC_VER
#define __fastcall
#endif

const double TWO_PI = 6.2831853071795864769;
inline float __fastcall GFSqr(float n){return (n*n);}
inline double __fastcall GFSin(float angle){return sin(angle*TWO_PI);}
inline double __fastcall GFCos(float angle){return cos(angle*TWO_PI);}
inline float __fastcall GFRoot(float n){return (float)sqrt(n);}
const float DELTA_NOTIONAL_ZERO = 0.0001f;
class C3DVector { public:
    float X, Y, Z;
    C3DVector(float x = 0, float y = 0, float z = 0) : X(x), Y(y), Z(z) {}
    C3DVector operator-(const C3DVector& other) const { return C3DVector(X-other.X,Y-other.Y,Z-other.Z); }
    C3DVector operator+(const C3DVector& other) const { return C3DVector(X+other.X,Y+other.Y,Z+other.Z); }
    float Dot(const C3DVector& other) const { float dot=Z*other.Z;dot+=Y*other.Y;dot+=X*other.X;return dot; }
    float GetSquaredMagnitude() const { return (X*X)+(Y*Y)+(Z*Z); }
    void AccurateNormalise()
    {
        float length = (float)sqrt(GetSquaredMagnitude());
        X /= length; Y /= length; Z /= length;
    }
    C3DVector Cross(const C3DVector& v) const { return C3DVector(Y*v.Z-Z*v.Y,Z*v.X-X*v.Z,X*v.Y-Y*v.X); }
};
class CThing { public:
    C3DVector Pos;
    const C3DVector& GetPos() const { return Pos; }
};
class CCameraModeDef { public:
    float ProjectileCameraInitialPhiOffsetForCamera;
    CCameraModeDef() : ProjectileCameraInitialPhiOffsetForCamera(0) {}
};
namespace NCameraModes {
class CProjectileWeapon { public:
    C3DVector XAxis, YAxis, ZAxis, ScenarioTarget;
    CThing Observed;
    CCameraModeDef Def;
    float HeightParam, Phi;
    mutable int Positions;
    bool PreferTall;
    CProjectileWeapon()
        : XAxis(1,0,0),YAxis(0,1,0),ZAxis(0,0,1),HeightParam(0.375f),Phi(0),Positions(0),PreferTall(true) {}
    const CThing* GetObservedThing() const { return &Observed; }
    const CCameraModeDef* GetCameraModeDef() const { return &Def; }
    C3DVector GetLookDirectionFromParams(float, float) const { return C3DVector(1,0,0); }
    C3DVector GetPosFromParams(float, float height) const
    {
        ++Positions;
        return ScenarioTarget - (((height > 0.5f) == PreferTall) ? C3DVector(1,0,0) : C3DVector(0,1,0));
    }
    float GetHeightParamForPostionWithPhi(const C3DVector&,float) const;
};
}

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

int main()
{
    NCameraModes::CProjectileWeapon camera;
    if (camera.GetHeightParamForPostionWithPhi(C3DVector(2,0,0),0) != 0.375f || camera.Positions)
        return 1;
    if (camera.GetHeightParamForPostionWithPhi(C3DVector(0,2,0),0) != 0.375f || camera.Positions)
        return 2;
    camera.ScenarioTarget = C3DVector(0,1,1.5f);
    if (fabs(camera.GetHeightParamForPostionWithPhi(camera.ScenarioTarget,0) - 0.5f) > 0.001f || camera.Positions != 2)
        return 3;
    camera.ScenarioTarget = C3DVector(0,2.5f,0);
    if (camera.GetHeightParamForPostionWithPhi(camera.ScenarioTarget,0) != 1.0f || camera.Positions != 4)
        return 4;
    camera.PreferTall = false;
    if (fabs(camera.GetHeightParamForPostionWithPhi(camera.ScenarioTarget,0) - 0.23f) > 0.001f || camera.Positions != 6)
        return 5;
    puts("00879070_TEST PASS");
    return 0;
}