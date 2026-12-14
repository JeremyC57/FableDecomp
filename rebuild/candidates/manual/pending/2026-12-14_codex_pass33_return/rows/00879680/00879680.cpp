#include "fable_compiler.h"
#define FABLE_RETAIL_STLP_ORIGINAL_TRUE_UNINIT_COPY_PASS22
#define FABLE_RETAIL_STLP_VECTOR_CLEAR_DECL
#define FABLE_RETAIL_STLP_VECTOR_ALLOCATE_COPY_ORIGINAL_SCOPE_PASS22
#define FABLE_RETAIL_STLP_VECTOR_ULONG_ERASE_COPY_PASS27
#define FABLE_RETAIL_CAMERA_ROOT_ASSIGN_PASS33
#define FABLE_RETAIL_PALETTE_VECTOR_BASE_SIZE_PASS30
#define FABLE_RETAIL_QUICK_MENU_PAIR_ALLOCATE_PASS27
// Leaf: ?GetPhiForPosition@CProjectileWeapon@NCameraModes@@ABEMABVC3DVector@@@Z
// Flags: /Gr
// Inline-budget: scope auto_inline to vector assignment. Its _M_clear must be called there and expanded in growth.
#define FABLE_RETAIL_PROJECTILE_UPDATE_PASS28
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_NCAMERAMODES_CBASE_CYLINDER
#define FABLE_RETAIL_NCAMERAMODES_CBASE_INLINE_ACCESSORS
#define FABLE_RETAIL_CPARENTDEFCLASSBASE
#define FABLE_RETAIL_CCAMERAMODEDEF_CYLINDER
#define FABLE_RETAIL_C3DVECTOR_PACKED
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_SQUARED_MAGNITUDE_ORIGINAL_EXPR_PASS23
#define FABLE_RETAIL_C3DVECTOR_MAGNITUDE_SQRTF

#define FABLE_RETAIL_C3DVECTOR_NORMALISE_SQUARE_HELPER
#define FABLE_RETAIL_C3DVECTOR_SQUARE_GROUPED_PASS23
#define FABLE_RETAIL_C3DVECTOR_ORIGINAL_GROUPED_CROSS_PASS22
#define FABLE_RETAIL_C3DVECTOR_CROSS_GROUP_LEADING_PRODUCTS
#define FABLE_RETAIL_C3DVECTOR_CROSS_OPERATOR_PASS29
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_NCAMERAMODES_CPROJECTILEWEAPON_HEIGHT
#include "engine/CThingGameObject.h"
#include "engine/NCameraModes_CProjectileWeapon.h"
#include "engine/CCameraModeDef.h"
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

namespace {
// Fidelity: scaffolding, not retail. Force the standalone copy of the method
// also visible in Update, without defining a second strong owner.
typedef float (NCameraModes::CProjectileWeapon::*AngleMember)(const C3DVector&) const;
template<AngleMember member> struct ReferenceAngle {
    static AngleMember Get() {return member;}
};
template struct ReferenceAngle<&NCameraModes::CProjectileWeapon::GetPhiForPosition>;
}
