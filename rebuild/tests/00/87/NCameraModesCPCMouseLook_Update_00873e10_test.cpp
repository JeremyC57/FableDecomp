// Leaf: ?Update@CPCMouseLook@NCameraModes@@UAEXXZ
// Flags: none
// Retail 00873E10. Sample mouse input, follow the locked target, and place the camera.
#define FABLE_RETAIL_PCMOUSELOOK_PASS24
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_ORIGINAL_VTABLE
#define FABLE_RETAIL_CTHING_MOREACCESS
#define FABLE_RETAIL_CTHING_PEEKTC_ORIGINAL_CHAIN
#define FABLE_RETAIL_CTHING_GETTC_FORCEINLINE
#define FABLE_RETAIL_CTHING_PEEKPLAYER
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE_STATIC_FOCAL
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_DOT_ORIGINAL_SCOPE_PASS23
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_C2DVECTOR_DIVASSIGN_PASS26
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CTCPHYSICSBASE_LASTPOSITION
#define FABLE_RETAIL_FIRE_RANGED_WEAPON
#define FABLE_RETAIL_NCAMERAMODES_CBASE_CYLINDER
#define FABLE_RETAIL_NCAMERAMODES_CBASE_INLINE_ACCESSORS
#define FABLE_RETAIL_CCAMERAMODEDEF_CYLINDER
#define FABLE_RETAIL_CPLAYER
#define FABLE_RETAIL_PLAYER
#define FABLE_RETAIL_CGAMEPLAYERINTERFACE
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT_GETPPLAYERINTERFACE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_C3DVECTOR_ANGLE_BODIES
#define FABLE_RETAIL_C3DVECTOR_CROSS_COMPONENTS_GROUPED
#define FABLE_RETAIL_PCMOUSELOOK_VIRTUAL_ACCESS_PASS26
#define FABLE_RETAIL_C3DVECTOR_ISNONZERO_ORIGINAL_YXZ
#define FABLE_RETAIL_STLP_LIST_SIZE_DISTANCE
#define FABLE_RETAIL_STLP_LIST_CONSTRUCT_HELPER
#define FABLE_RETAIL_C3DVECTOR_CROSS_OPERATOR_PASS29
#define FABLE_RETAIL_C3DVECTOR_ORIGINAL_GROUPED_CROSS_PASS22
#define FABLE_RETAIL_CTHING_IS_THING_ALIVE_PASS30
#define FABLE_RETAIL_NCAMERAMODES_CBASE_SETPOSITION_INLINE
#include "engine/ECollideType.h"
#include "engine/NCameraModes_Types.h"
#include "fable_string.h"
#include "engine/CThingGameObject.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/CTCTargetingBase.h"
#include "engine/NGraphicAppearance_CTCGraphicAppearance.h"
#include "engine/EPlayerMode.h"
#include "engine/CPlayer.h"
#include "engine/EGameAction.h"
#define FABLE_RETAIL_COMBAT_INPUT_PASS26
#include "engine/EInputButtonEventType.h"
#undef FABLE_RETAIL_COMBAT_INPUT_PASS26
#include "engine/CGamePlayerInterface.h"
#include "engine/CMainGameComponent.h"
#include "engine/CUserProfileManager.h"
#include "engine/CCameraModeDef.h"
#include "engine/NCameraModes_CPCMouseLook.h"
#define FABLE_RETAIL_GFANGLES_SIGNED_ROUNDING
#include "engine/GFAngles.h"
#include "engine/GFLimit.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
using NCameraModes::CPCMouseLook;
using NCameraModes::CBase;
template<class T> struct Storage { union { double align; unsigned char bytes[sizeof(T)]; } data; T* ptr() { return reinterpret_cast<T*>(data.bytes); } };
template<class T> static T& field(void* p,unsigned offset) { return *reinterpret_cast<T*>(static_cast<unsigned char*>(p)+offset); }
static Storage<CPCMouseLook> cameraMem;
static Storage<CThingGameObject> thingMem;
static Storage<CCameraModeDef> defMem;
static Storage<CPlayer> playerMem;
static Storage<CTCPhysicsBase> physicsMem;
static Storage<CMainGameComponent> mainMem;
static Storage<CGamePlayerInterface> gpMem;
static Storage<NGraphicAppearance::CTCGraphicAppearance> gfxMem;
static CUserProfileManager profile;
static C3DVector basePos(2,3,5),focalPos(-4,3,8),recorded;
static unsigned pulls,attractors;
static bool bow,selecting;
static unsigned inputReads;
CMainGameComponent* CMainGameComponent::PMainGameComponent=mainMem.ptr();
CUserProfileManager& FABLE_FASTCALL CUserProfileManager::Get() { return profile; }
const CThingGameObject* CBase::GetObservedThing() const { if(this!=cameraMem.ptr())abort(); ++pulls; return thingMem.ptr(); }
const C3DVector& CThing::GetPos() const { if(this!=thingMem.ptr()) abort(); return basePos; }
const CPlayer& CThing::PeekPlayer() const { if(this!=thingMem.ptr()) abort(); return *playerMem.ptr(); }
C3DVector NGraphicAppearance::CTCGraphicAppearance::GetStaticFocalPos() const { if(this!=gfxMem.ptr()) abort(); return focalPos; }
long CPlayer::GetJoystickDeviceNumber() const { if(this!=playerMem.ptr())abort(); return 4; }
EPlayerMode CPlayer::GetCurrentMode() const { if(this!=playerMem.ptr())abort(); return bow?PLAYER_MODE_PC_PROJECTILE_WEAPON_THIRD_PERSON_AIMING:(EPlayerMode)0; }
CGamePlayerInterface* CMainGameComponent::GetPPlayerInterface() { if(this!=mainMem.ptr())abort(); return gpMem.ptr(); }
bool CGamePlayerInterface::IsGameActionEventInQueue(EGameAction action,EInputButtonEventType type,long id) const { if(this!=gpMem.ptr()||id!=4||type!=INPUT_BUTTON_TYPE_HELD||action!=GAME_ACTION_TOGGLE_DEACTIVATE_LOCK_TARGET)abort(); ++inputReads;return selecting; }
void CBase::AddAttractorGoTo(const C3DVector& pos,float weight) { if(this!=cameraMem.ptr()||weight!=1.0f)abort(); ++attractors;recorded=pos; }
extern const float DELTA_NOTIONAL_ZERO=1e-4f;
static bool nearf(float x,float y) { return fabs(x-y)<0.00008; }
static bool nearv(const C3DVector& v,float x,float y,float z){return nearf(v.X,x)&&nearf(v.Y,y)&&nearf(v.Z,z);}
void C3DVector::Rotate(const C3DVector& axis,float t) {
    const double angle=t*6.2831853071795864769,c=cos(angle),s=sin(angle);
    const double d=(X*axis.X+Y*axis.Y+Z*axis.Z)*(1-c),x=X,y=Y,z=Z;
    X=(float)(x*c+(axis.Y*z-axis.Z*y)*s+axis.X*d);
    Y=(float)(y*c+(axis.Z*x-axis.X*z)*s+axis.Y*d);
    Z=(float)(z*c+(axis.X*y-axis.Y*x)*s+axis.Z*d);
}
C3DVector& C3DVector::AccurateNormalise() { double mag=sqrt(X*X+Y*Y+Z*Z); if(mag){X=(float)(X/mag);Y=(float)(Y/mag);Z=(float)(Z/mag);} return *this; }
static Storage<CTCTargetingBase> targetingMem;
static Storage<CThing> targetThing;
static int targetMode;
static unsigned facingReads,targetReads,lockReads,positionReads;
class VirtualCallbacks {
public:
    C3DVector facing() const { if((void*)this!=physicsMem.ptr())abort(); ++facingReads;return C3DVector(-1,0,0); }
    CThing* target() const { if((void*)this!=targetingMem.ptr())abort(); ++targetReads;return targetMode==2?0:targetThing.ptr(); }
    CThing* locked() const { if((void*)this!=targetingMem.ptr())abort(); ++lockReads;return targetMode==4?thingMem.ptr():targetThing.ptr(); }
    bool position(C3DVector& pos,float t) const { if((void*)this!=targetingMem.ptr()||t!=1)abort(); ++positionReads;pos=targetMode==6?C3DVector(2,15,11):C3DVector(-10,3,11);return true; }
};
template<class M> static void* codeAddress(M x) {void* fn;memcpy(&fn,&x,sizeof(fn));return fn;}
template<class M> static unsigned vslot(unsigned retailIndex,M x) {
#ifdef _MSC_VER
    return retailIndex;
#else
    unsigned address;memcpy(&address,&x,sizeof(address));return (address-1)/sizeof(void*);
#endif
}
static unsigned testTargets() {
    unsigned cases=0;
    void* physicsMethods[128]={0};C3DVector (CTCPhysicsBase::*facingMember)() const=&CTCPhysicsBase::GetFacingVector;
    physicsMethods[vslot(0x118/4,facingMember)]=codeAddress(&VirtualCallbacks::facing);field<void**>(physicsMem.ptr(),0)=physicsMethods;
    void* targetingMethods[80]={0};targetingMethods[vslot(0x84/4,&CTCTargetingBase::GetPTargetedThing)]=codeAddress(&VirtualCallbacks::target);targetingMethods[vslot(0x90/4,&CTCTargetingBase::GetPTargetLockedThing)]=codeAddress(&VirtualCallbacks::locked);targetingMethods[vslot(0x94/4,&CTCTargetingBase::GetTargetedPos)]=codeAddress(&VirtualCallbacks::position);field<void**>(targetingMem.ptr(),0)=targetingMethods;
    CCameraModeDef* def=defMem.ptr();def->NumberOfFramesToAverageInputsOver=1;def->PhiRotationCouple=0;def->ThetaRotationCouple=0;def->DollyLength=2;def->DollyLengthBlendResistance=0;
    field<unsigned char>(playerMem.ptr(),0x20a)=1;profile.UseNewProfileValues=false;profile.CameraResetting=false;
    for(targetMode=0;targetMode<7;++targetMode) for(int held=0;held<2;++held) {
        selecting=held!=0;attractors=pulls=inputReads=targetReads=lockReads=positionReads=facingReads=0;
        typedef std::pair<ETCInterfaceType,CTCBase*> Entry;Entry entries[2];entries[0].first=(ETCInterfaceType)8;entries[0].second=targetingMem.ptr();
        field<Entry*>(thingMem.ptr(),0x44)=entries;field<Entry*>(thingMem.ptr(),0x48)=entries+1;
        field<unsigned long>(thingMem.ptr(),0x20)=targetMode?0x100:0;
        field<unsigned char>(targetThing.ptr(),0x91)=targetMode==3?1:0;
        CPCMouseLook* camera=cameraMem.ptr();memset(camera,0,sizeof(*camera));field<CDefPointeeBase*>(camera,0x44)=static_cast<CDefPointeeBase*>(def);
        typedef std::list<C2DVector> History;History* h=new((void*)&field<History>(camera,0xa4)) History;
        field<C3DVector>(camera,0xa8)=C3DVector(1,0,0);field<C3DVector>(camera,0xb4)=C3DVector(0,1,0);field<C3DVector>(camera,0xc0)=C3DVector(0,0,1);field<long>(camera,0xdc)=-1;
        camera->NCameraModes::CPCMouseLook::Update();
        bool valid=targetMode==1||targetMode==5||targetMode==6;float factor=!held&&valid?0.3333f/4:0;
        if(inputReads!=1||facingReads!=1||attractors!=1||targetReads!=(targetMode!=0)||lockReads!=(targetMode!=0&&targetMode!=2&&targetMode!=3)||positionReads!=valid) abort();
        float tx=targetMode==6?2.0f:-10.0f,ty=targetMode==6?15.0f:3.0f;
        if(!nearv(field<C3DVector>(camera,0x10),-4+(tx+4)*factor,3+(ty-3)*factor,8+3*factor))abort();
        if(targetMode==6&&!held){if(!nearf(field<float>(camera,0xcc),-0.375f))abort();}
        else if(!nearv(recorded,4,3,5))abort();
        h->~History();++cases;
    }
    return cases;
}

int main() {
    CPCMouseLook* camera=cameraMem.ptr();CCameraModeDef* def=defMem.ptr();
    def->PhiRotationCouple=0.125f;def->ThetaRotationCouple=0.25f;def->DollyLength=6;def->DollyLengthBlendResistance=1;def->ThetaAngleLimitUp=45;def->ThetaAngleLimitDown=45;
    field<CTCPhysicsBase*>(thingMem.ptr(),0x60)=physicsMem.ptr(); field<NGraphicAppearance::CTCGraphicAppearance*>(thingMem.ptr(),0x64)=gfxMem.ptr();
    unsigned cases=0;
    for(int profileSet=0;profileSet<2;++profileSet) for(int inv=0;inv<4;++inv) for(int aiming=0;aiming<2;++aiming) for(int sensitivity=0;sensitivity<3;++sensitivity) for(int avg=1;avg<=3;++avg) for(int recenter=0;recenter<2;++recenter) for(int reset=0;reset<2;++reset) {
        memset(camera,0,sizeof(*camera));field<CDefPointeeBase*>(camera,0x44)=static_cast<CDefPointeeBase*>(def);
        typedef std::list<C2DVector> History; History* h=new((void*)&field<History>(camera,0xa4)) History;
        field<C3DVector>(camera,0xa8)=C3DVector(1,0,0);field<C3DVector>(camera,0xb4)=C3DVector(0,1,0);field<C3DVector>(camera,0xc0)=C3DVector(0,0,1);
        field<float>(camera,0xd4)=2.0f;field<float>(camera,0xd8)=0.0625f;field<long>(camera,0xdc)=recenter?1:-1;field<C3DVector>(camera,0xe0)=C3DVector(1,2,3);
        profile.UseNewProfileValues=profileSet!=0;float val=sensitivity==0?-1.0f:sensitivity==1?0.5f:2.0f;profile.CameraSensitivity=profileSet?12.0f:val;profile.CameraSensitivityNewProfile=profileSet?val:-12.0f;
        bow=aiming!=0;bool ix=(inv&1)!=0,iy=(inv&2)!=0;
        profile.CameraXYInverted=ix^bow^bool(profileSet);profile.CameraYZInverted=iy^bow^bool(profileSet);
        profile.CameraPCBowXYInverted=!profile.CameraXYInverted;profile.CameraPCBowYZInverted=!profile.CameraYZInverted;
        profile.CameraXYInvertedNewProfile=!profile.CameraXYInverted;profile.CameraYZInvertedNewProfile=!profile.CameraYZInverted;
        profile.CameraPCBowXYInvertedNewProfile=profile.CameraXYInverted;profile.CameraPCBowYZInvertedNewProfile=profile.CameraYZInverted;
        profile.CameraResetting=bool(reset)^bool(profileSet);profile.CameraResettingNewProfile=!profile.CameraResetting;
        field<C3DVector>(physicsMem.ptr(),0x0c)=C3DVector(-3,0,0);field<C3DVector>(physicsMem.ptr(),0x18)=C3DVector(0,0,0);
        def->NumberOfFramesToAverageInputsOver=avg;float yaw=0,pitch=0,len=2,decay=1;long timer=recenter?1:-1;float xs[4],ys[4];
        for(int frame=0;frame<4;++frame) {
            unsigned char previous[32];memcpy(previous,&field<float>(camera,0xcc),32);float sx=frame==0?0.125f:frame==1?-0.25f:0.5f,sy=frame==0?0.5f:frame==1?-0.25f:0.25f;
            field<C2DVector>(camera,0x90)=C2DVector(sx,sy);xs[frame]=ix?-sx:sx;ys[frame]=iy?-sy:sy;float ax=0,ay=0;
            for(int j=frame-avg+1;j<=frame;++j) if(j>=0){ax+=xs[j];ay+=ys[j];}ax/=avg;ay/=avg;
            const float cp=sensitivity==0?0.5f:sensitivity==1?1.0f:1.5f;
            len=(len+6.0f)*0.5f;yaw+=ax*0.125f*cp;if(timer>=0){yaw+=0.0625f;--timer;}
            const double turn=6.2831853071795864769;float ry=(float)cos(yaw*turn),rx=(float)sin(yaw*turn);
            if(reset&&-3*ry<-DELTA_NOTIONAL_ZERO)pitch=(pitch*10+0.125f)/11.0f;
            pitch+=ay*0.25f*cp/((float)fabs(ax)*8+1);if(pitch<-0.125f)pitch=-0.125f;if(pitch>0.125f)pitch=0.125f;decay*=0.75f;
            attractors=pulls=0;camera->NCameraModes::CPCMouseLook::Update();
            if(memcmp(previous,&field<float>(camera,0xec),32)||attractors!=1||!pulls)return 1;
            if(!nearf(field<float>(camera,0xcc),yaw)||!nearf(field<float>(camera,0xd0),pitch)||!nearf(field<float>(camera,0xd4),len)||field<long>(camera,0xdc)!=timer)return 2;
            if(!nearv(field<C3DVector>(camera,0x10),-4+decay,3+2*decay,8+3*decay))return 3;
            if(!nearv(recorded,2+len*ry*(float)cos(pitch*turn),3+len*rx*(float)cos(pitch*turn),5-len*(float)sin(pitch*turn)))return 4;
            if(h->size()!=(unsigned)(frame+1<avg?frame+1:avg))return 5;
            ++cases;
        }
        h->~History();
    }
    cases+=testTargets();
    printf("00873e10_TEST PASS %u\n",cases);return 0;
}