#define FABLE_TEST_LINK_SUBJECT
#include <stdio.h>
#include <string.h>
#include <math.h>
#define FABLE_RETAIL_CTCLOOK_TEST_ACCESS
#define FABLE_RETAIL_CTCLOOK_RANGE_OWNER_PASS30
#define FABLE_RETAIL_CTCLOOK_SET_HEAD_LOOKING_PASS30
#define FABLE_RETAIL_CLOOKDEF
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_C3DVECTOR_NOT_EQUAL
#define FABLE_RETAIL_C3DVECTOR_ANGLE_BODIES
#define FABLE_RETAIL_C3DVECTOR_ISNONZERO_ORIGINAL_YXZ
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_ORIGINAL_COMPONENT_CTOR
#define FABLE_RETAIL_C3DVECTOR_ORIGINAL_COPY_FORMAL
#define FABLE_RETAIL_C3DVECTOR_NORMALISE_SQUARE_HELPER
#define FABLE_RETAIL_C3DVECTOR_SQUARE_ORIGINAL_FORMAL
#define FABLE_RETAIL_C3DVECTOR_SQUARE_GROUPED_PASS23
#define FABLE_RETAIL_C3DVECTOR_SQUARED_MAGNITUDE_ORIGINAL_EXPR_PASS23
#define FABLE_RETAIL_ASSERT_DEAD_ARM
#define FABLE_RETAIL_CCLASSFACTORY
#define FABLE_RETAIL_THING_TYPE_IDS
#define FABLE_RETAIL_CANIMINIT_CTORS
#define FABLE_RETAIL_CANIMINIT_CTOR_SIZE_BODY
#define FABLE_RETAIL_LOOK_HEAD_ANIM
#define FABLE_RETAIL_CANIMATIONENTRY_ACCESSORS
#define FABLE_RETAIL_CANIMATIONENTRY_BLENDTIMES
#include "engine/CTCLook.h"
#include "fable_assert.h"



#ifndef FABLE_TEST_LINK_SUBJECT
#include "00752b00.cpp"
#endif

extern const float DELTA_NOTIONAL_ZERO=0.0001f;
static float angle_diff(float from,float to)
{
    double v=fmod((double)(to-from),1.0);
    if (v<0) v+=1.0;
    return (float)(v>=.5?v-1.:v);
}
inline float __fastcall GFGetSignedAngleDifference(float from,float to) {return angle_diff(from,to);}
static unsigned long look_store[(sizeof(CTCLook)+3)/4], def_store[(sizeof(CLookDef)+3)/4];
static CTCLook* owner; static float wanted_x,wanted_y,wanted_speed;
static int centre,x_calls,y_calls,faults;
bool __fastcall GFAssertFailed(const char*,const char*,const char*,unsigned long) {++faults;return false;}
static double absolute(double x){return x<0?-x:x;}
static bool near_value(float a,float b) { return absolute(a-b)<.000002; }
inline void CTCLook::CentreHead() { if (this!=owner || x_calls || y_calls) ++faults; ++centre; }
inline void CTCLook::ChangeHeadAngleXY(float a,float speed)
{
    if (this!=owner || !near_value(a,wanted_x) || speed!=wanted_speed || centre || y_calls) ++faults;
    ++x_calls;
}
inline void CTCLook::ChangeHeadAngleYZ(float a,float speed)
{
    if (this!=owner || !near_value(a,wanted_y) || speed!=wanted_speed || centre) ++faults;
    ++y_calls;
}
template<class F> static bool HasMember(F f) {return f!=0;}
struct CHeadLookingTest {
    static bool checkRanges();
 static bool checkServices(){return HasMember(&CTCLook::CentreHead) && HasMember(&CTCLook::ChangeHeadAngleXY) && HasMember(&CTCLook::ChangeHeadAngleYZ) && GFGetSignedAngleDifference(.125f,.25f)==.125f;} static bool run(float x,float y,bool eyes,bool turn,unsigned flags); };
bool CHeadLookingTest::run(float x,float y,bool eyes,bool turn,unsigned flags)
{
    memset(look_store,0,sizeof(look_store));memset(def_store,0,sizeof(def_store));
    owner=(CTCLook*)look_store; CLookDef* def=(CLookDef*)def_store;
    owner->PDef.Object=def;
    def->EyesTurnRangeXY=18; def->EyesTurnRangeYZ=9;
    def->HeadTurnRangeXY=144; def->HeadTurnRangeYZUp=45; def->HeadTurnRangeYZDown=27;
    float hx=def->HeadTurnRangeXY/360.f,ex=def->EyesTurnRangeXY/360.f,ey=def->EyesTurnRangeYZ/360.f;
    float rise=def->HeadTurnRangeYZUp/360.f,fall=def->HeadTurnRangeYZDown/360.f;
    wanted_speed=(flags%4)*0.375f;
    owner->HeadAngleRelToBodyXY=(flags&1)?0.25f:(flags&2)?0.0f:-.175f;
    owner->HeadAngleRelToBodyYZ=(flags&4)?y:0.0f;
    owner->HeadTurnState=(flags&8)?11:3; owner->OneFrameDelay=(flags&16)!=0;
    owner->TargetAcquired=(flags&4)!=0; owner->TimeToStopLooking=12;
    owner->HeadVelocityXY=9;owner->HeadVelocityYZ=-4;
    bool beyond_x=absolute(x)*2.>hx,beyond_y=y>rise||y<-fall;
    bool recenter=beyond_x && !turn && !(absolute(x)<hx*.55f && owner->HeadAngleRelToBodyXY>hx*.45f);
    float sign_x=x<0?-1.f:1.f,sign_y=y<0?-1.f:1.f;
    wanted_x=beyond_x?sign_x*hx*.5f:
        eyes?(absolute(x)*2.<=ex?0.f:x-sign_x*ex*.5f):x;
    wanted_y=beyond_y?(y>0?rise:-fall):
        eyes?(absolute(y)*2.<=ey?0.f:y-sign_y*ey*.5f):y;
    bool move_x=!recenter && absolute(angle_diff(wanted_x,owner->HeadAngleRelToBodyXY))*2.>DELTA_NOTIONAL_ZERO;
    bool move_y=!recenter && absolute(angle_diff(wanted_y,owner->HeadAngleRelToBodyYZ))*2.>DELTA_NOTIONAL_ZERO;
    bool settled=!recenter && !move_x && !move_y;
    int old_state=owner->HeadTurnState;
    bool old_delay=owner->OneFrameDelay,old_acquired=owner->TargetAcquired;
    centre=x_calls=y_calls=faults=0;
    owner->SetHeadLooking(wanted_speed,eyes,turn,x,y);
    return faults==0 && centre==(int)recenter && x_calls==(int)move_x && y_calls==(int)move_y &&
           owner->TargetAcquired==(old_acquired||settled) &&
           owner->HeadTurnState==(settled?(old_state|8):old_state) &&
           owner->OneFrameDelay==(old_delay||(settled&&!(old_state&8))) &&
           owner->TimeToStopLooking==(settled?-1:12) &&
           owner->HeadVelocityXY==(settled?0.f:9.f) && owner->HeadVelocityYZ==(settled?0.f:-4.f);
}
// Direct access through the shared test friend. The main subject
// supplies the private range function in all three links.
bool CHeadLookingTest::checkRanges()
{
    CTCLook* subject = (CTCLook*)look_store;
    CLookDef* definition = (CLookDef*)def_store;
    unsigned count = 0;
    memset(look_store, 0, sizeof(look_store));
    memset(def_store, 0, sizeof(def_store));
    subject->PDef.Object = definition;
    for (unsigned up = 0; up < 5; ++up) {
        for (unsigned down = 0; down < 5; ++down) {
            definition->HeadTurnRangeYZUp = 45.f * up;
            definition->HeadTurnRangeYZDown = 45.f * down;
            for (int step = -40; step <= 40; ++step) {
                const float angle = step / 64.f;
                const bool expected = step <= (int)up * 8 && step >= -(int)down * 8;
                if (subject->IsWithinYZHeadRange(angle) != expected) return false;
                ++count;
            }
            if (subject->PDef.Object != definition ||
                definition->HeadTurnRangeYZUp != 45.f * up ||
                definition->HeadTurnRangeYZDown != 45.f * down) return false;
        }
    }
    printf("%u cases\n00751fc0_TEST PASS\n", count);
    return count == 2025;
}

int main()
{
    if (!CHeadLookingTest::checkRanges()) return 2;
    if (!CHeadLookingTest::checkServices()) return 1;
    const float xs[]={-.45f,-.215f,-.21f,-.15f,-.006f,0,.00001f,.00006f,.01f,.075f,.19f,.205f,.215f,.23f,.46f};
    const float ys[]={-.17f,-.09f,-.061f,-.03f,-.004f,0,.00001f,.006f,.055f,.11f,.13f,.28f};
    unsigned count=0;
    for (unsigned i=0;i<sizeof(xs)/sizeof(*xs);++i)
    for (unsigned j=0;j<sizeof(ys)/sizeof(*ys);++j)
    for (unsigned mode=0;mode<4;++mode)
    for (unsigned flags=0;flags<32;++flags) {
        if (!CHeadLookingTest::run(xs[i],ys[j],(mode&1)!=0,(mode&2)!=0,flags)) {printf("x=%u y=%u mode=%u flags=%u faults=%d centre=%d xcalls=%d ycalls=%d\n",i,j,mode,flags,faults,centre,x_calls,y_calls);return 1;}
        ++count;
    }
    printf("%u cases\n00752b00_TEST PASS\n",count);return 0;
}
