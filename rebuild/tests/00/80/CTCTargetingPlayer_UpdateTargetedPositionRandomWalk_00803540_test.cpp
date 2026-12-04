#define FABLE_RETAIL_SHIELD_CTOR_PASS29
#define FABLE_RETAIL_CDEFPOINTER_POINTER_CTOR_ADOPT
#define FABLE_RETAIL_GFDEBUGDYNAMICCAST
// Leaf: ?UpdateTargetedPositionRandomWalk@CTCTargetingPlayer@@IAEXXZ
#define FABLE_RETAIL_GFARCTAN_CUTSCENE_PASS30
#define FABLE_RETAIL_C3DVECTOR_TO2D
#define FABLE_RETAIL_C3DVECTOR_ISNONZERO
#define FABLE_RETAIL_C3DVECTOR_ACCURATE_MAGNITUDE
#define FABLE_RETAIL_C3DVECTOR_ORIGINAL_GROUPED_CROSS_PASS22
#define FABLE_RETAIL_C3DVECTOR_CROSS_OPERATOR_PASS29
#define FABLE_RETAIL_C3DVECTOR_ORIGINAL_COMPONENT_CTOR
#define FABLE_RETAIL_C3DVECTOR_ORIGINAL_COPY_FORMAL
#define FABLE_RETAIL_MATH_TRIG_TWO_PI
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CAIGAMECAMERABASE
#define FABLE_RETAIL_CGAMECAMERAMANAGER
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGCREATUREBASE_HEROCOMBATDEF
#define FABLE_RETAIL_CTCHEROEXPERIENCE
#define FABLE_RETAIL_CHEROCOMBATDEF_RANGED
#define FABLE_RETAIL_CTCHERORANGEDATTACKS
#define FABLE_RETAIL_CTCTARGETINGPLAYER
#include "fable_string.h"
#include "engine/GFSin.h"
#include "engine/GFCos.h"
#include "engine/CThing.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CDefPointer.h"
#include "engine/CCountedPointer.h"
#include "stlport/fable_containers.h"
#include "engine/CTCBase.h"
#include "engine/C2DVector.h"
#include "engine/C3DVector.h"
#include "engine/CWorld.h"
#include "engine/CAIGameCameraBase.h"
#include "engine/CCamera.h"
#include "engine/CGameCameraManager.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CHeroCombatDef.h"
#include "engine/CTCHeroExperience.h"
#include "engine/CTCHeroRangedAttacks.h"
#include "engine/CTCTargetingPlayer.h"

#include "engine/GFFloatRandom.h"
#include "engine/GFAngles.h"

#include <assert.h>
#include <math.h>
#include <stdio.h>
#include <string.h>

static unsigned long actor[80], target[80], ranged[16], experience[16], definition[80], world[128], camera[16], managerWords[128];
static unsigned long entries[4], seed;
static void* cameraTable[32];
static int currentCase, pull, accuracy, cameras, worlds, seeds, randoms, normalisations, combatLookups, parameters;
static const float builds[]={0,1,.8f,.8f,.5f};
static const float distances[]={0,0,7,14,7};
static const float angles[]={0,0,0,.5f,.25f};
extern const double TWO_PI=6.283185482025146484375;
extern const float DELTA_NOTIONAL_ZERO=0.0001f;
static bool nearValue(float a,float b){return fabs(a-b)<0.00001;}
static bool vectorIs(const C3DVector& v,float x,float y,float z){return nearValue(v.X,x)&&nearValue(v.Y,y)&&nearValue(v.Z,z);}
struct TargetAccess : CTCTargetingPlayer {
    void update(){UpdateTargetedPositionRandomWalk();}
    C3DVector& targetPosition(){return TargetedPos;}
    C3DVector& worldOffset(){return TargetedPosOffset3D;}
    C2DVector& offset(){return TargetedPosOffset;}
    C2DVector& delta(){return DeltaTargetedPosOffset;}
    C2DVector& desired(){return DesiredTargetedPosOffset;}
    C2DVector& secondary(){return TargetedPosOffsetSecondOrder;}
};
float CTCHeroRangedAttacks::GetPullBackAmount() const {
    assert(this==reinterpret_cast<CTCHeroRangedAttacks*>(ranged) && !pull++);
    return builds[currentCase];
}
float CTCHeroRangedAttacks::GetShotAccuracyFraction() const {
    assert(this==reinterpret_cast<CTCHeroRangedAttacks*>(ranged) && pull==1 && !accuracy++);
    return .8125f;
}
CWorld& CTCBase::GetWorld() const {
    assert(this==reinterpret_cast<CTCBase*>(target));++worlds;return *reinterpret_cast<CWorld*>(world);
}
unsigned long* CWorld::GetWorldSeed() const {
    assert(this==reinterpret_cast<CWorld*>(world));++seeds;return &seed;
}
float FABLE_FASTCALL GFFloatRandom(float maximum,unsigned long* state) {
    assert(state==&seed && randoms<2 && seeds==randoms+1);
    ++randoms;
    if(randoms==1){assert(maximum==1);return angles[currentCase];}
    const float expected=currentCase==3 ? .5f : distances[currentCase]/7*.1f;
    assert(nearValue(maximum,expected));return maximum*.5f;
}
C3DVector& C3DVector::AccurateNormalise() {
    ++normalisations;
    float length=float(sqrt(X*X+Y*Y+Z*Z));assert(length>0);
    X/=length;Y/=length;Z/=length;return *this;
}
float CHeroAbilityStatWeight::GetParameter(const CTCHeroExperience& exp) const {
    assert(this==reinterpret_cast<CHeroAbilityStatWeight*>(definition+0x68/4) && &exp==reinterpret_cast<CTCHeroExperience*>(experience));
    assert(combatLookups==2 && !parameters++);return .25f;
}
CDefPointer<const CHeroCombatDef> CThingCreatureBase::GetPHeroCombatDef() const {
    assert(this==reinterpret_cast<CThingCreatureBase*>(actor));++combatLookups;
    if(currentCase==4)return CDefPointer<const CHeroCombatDef>();
    ++definition[1];
    return CDefPointer<const CHeroCombatDef>(reinterpret_cast<CHeroCombatDef*>(definition));
}
#ifdef _MSC_VER
static bool __fastcall getCamera(void* p,void*,const CGameCameraManager** out) {
#else
static bool getCamera(void* p,const CGameCameraManager** out) {
#endif
    assert(p==camera && !cameras++);*out=reinterpret_cast<CGameCameraManager*>(managerWords);return true;
}
int main() {
#ifdef _MSC_VER
    const int cameraSlot=10;
#else
    typedef bool (CAIGameCameraBase::*Getter)(const CGameCameraManager**) const;
    Getter member=static_cast<Getter>(&CAIGameCameraBase::GetCameraManager);
    long words[2];memcpy(words,&member,sizeof(words));assert((words[0]&1) && words[1]==0);
    const int cameraSlot=(words[0]-1)/sizeof(void*);
#endif
    cameraTable[cameraSlot]=reinterpret_cast<void*>(&getCamera);camera[0]=reinterpret_cast<unsigned long>(cameraTable);
    world[0x34/4]=reinterpret_cast<unsigned long>(camera);
    entries[0]=104;entries[1]=reinterpret_cast<unsigned long>(experience);
    entries[2]=129;entries[3]=reinterpret_cast<unsigned long>(ranged);
    actor[0x44/4]=reinterpret_cast<unsigned long>(entries);actor[0x48/4]=reinterpret_cast<unsigned long>(entries+4);actor[0x4c/4]=actor[0x48/4];
    target[1]=reinterpret_cast<unsigned long>(actor);definition[1]=6;
    float* def=reinterpret_cast<float*>(definition);def[0x60/4]=3;def[0x64/4]=1;def[0x74/4]=.25f;
    C3DVector* cameraPosition=reinterpret_cast<C3DVector*>(managerWords+1);
    *cameraPosition=C3DVector(3,2,5);
    for(currentCase=0;currentCase<5;++currentCase) {
        pull=accuracy=cameras=worlds=seeds=randoms=normalisations=combatLookups=parameters=0;
        actor[0x30/4]=currentCase?2:0;actor[0x2c/4]=currentCase>=3?0x100:0;actor[0x6c/4]=currentCase>=3?8:0;
        TargetAccess* player=reinterpret_cast<TargetAccess*>(target);
        C3DVector* end=&player->targetPosition();
        *end=*cameraPosition;
        if(currentCase==3) end->Y+=distances[currentCase];else end->X+=distances[currentCase];
        C3DVector* offset=&player->worldOffset();*offset=C3DVector(11,12,13);
        player->offset().X=1;player->offset().Y=2;player->delta().X=.5f;player->delta().Y=-.25f;
        player->desired().X=9;player->desired().Y=10;player->secondary().X=8;player->secondary().Y=7;
        player->update();
        assert(pull==(currentCase>0) && accuracy==pull && cameras==pull && definition[1]==6);
        assert(combatLookups==(currentCase==3?2:currentCase==4?1:0) && parameters==(currentCase==3));
        if(currentCase<2) {
            assert(!normalisations && !seeds && !randoms && worlds==pull);
            assert(vectorIs(*offset,11,12,13) && player->offset().X==1 && player->secondary().X==8);
        } else {
            assert(normalisations==2 && seeds==2 && randoms==2 && worlds==3);
            assert(nearValue(player->offset().X,1.5f)&&nearValue(player->offset().Y,1.75f));
            assert(player->desired().X==9 && player->desired().Y==10);
            const float wantSin=currentCase==4?1.0f:0.0f;
            const float wantCos=currentCase==2?1.0f:currentCase==3?-1.0f:0.0f;
            assert(nearValue(player->secondary().X,wantSin) && nearValue(player->secondary().Y,wantCos));
            assert(vectorIs(*offset,0,0,currentCase==2?-.04f:currentCase==3?-.3f:0.0f));
        }
    }
    puts("00803540_TEST PASS");return 0;
}