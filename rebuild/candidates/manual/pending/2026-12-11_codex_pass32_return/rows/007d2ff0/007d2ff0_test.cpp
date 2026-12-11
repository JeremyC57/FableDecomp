#ifndef FABLE_TEST_LINK_SUBJECT
#include "007d2ff0.cpp"
#else
#define FABLE_RETAIL_CSYSTEMMANAGER
#define FABLE_RETAIL_LANDSCAPE_DEBUG_REPORT_PASS32
#define FABLE_RETAIL_CARRAY_DEBUG_MESSAGE_PASS29
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_SHOVE_FRAME_PASS23
#define FABLE_RETAIL_CTAVERNGAMECOINGOLFDEF_SUBDEF
#define FABLE_RETAIL_ASSERT_DEAD_ARM
#define FABLE_RETAIL_CTCTAVERNGAME_POSITIONMESH
#define FABLE_RETAIL_CTCTAVERNGAME_HIDEMESH
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCTAVERNGAME
#define FABLE_RETAIL_CTCTAVERNGAME_GETGAMESTATE
#define FABLE_RETAIL_CGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_ORIGINAL_COMPONENT_CTOR
#define FABLE_RETAIL_C3DVECTOR_PACKED
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_C2DVECTOR_NORMALISE
#define FABLE_RETAIL_CRIGHTHANDEDSET
#include "stlport/fable_containers.h"
#include "engine/C3DVector.h"
#include "engine/C2DVector.h"
#include "engine/CRightHandedSet.h"
#include "engine/CTavernGameDef.h"
#include "engine/CTavernGameCoinGolfDef.h"
#include "engine/CDefinitionManager.h"
#include "engine/CDefClassBase_GetSubDef.h"
#include "engine/CTCTavernGame.h"
#include "engine/CTCTavernGameCoinBase.h"
#include "engine/CTCTavernGameCoinGolf.h"
#include "fable_game.h"
#include "engine/CThingObject.h"
#include "engine/CDebugManager.h"
#include "engine/CSystemManager.h"
#include "fable_assert.h"
#ifdef _MSC_VER
#pragma intrinsic(sqrt, atan2, fmod)
#endif

#endif
#include <stdio.h>
#include <string.h>
#include <math.h>

static unsigned long tableData[(sizeof(CTCTavernGameCoinGolf)+3)/4];
static unsigned long coinData[(sizeof(Coin)+3)/4], arrowData[(sizeof(CThingObject)+3)/4];
static unsigned long golfDef[(sizeof(CTavernGameCoinGolfDef)+3)/4], baseDef[(sizeof(CTavernGameDef)+3)/4];
static unsigned long parent[50], lookupBase[(sizeof(CThingBaseDef)+3)/4], managerData[(sizeof(CDefinitionManager)+3)/4];
static const long golfInfo[]={51,0}, baseInfo[]={52,0};
static int errors, calls, updates, hidden, positioned, meshes, quiet, stopped, golfGets, baseGets, soundId, dialogue, setup, stateChanges, resting, restCalls;
static float posX,posY,velX,velY,winAngle;
static CTCTavernGameCoinGolf* game() { return reinterpret_cast<CTCTavernGameCoinGolf*>(tableData); }
static bool nearFloat(float x,float y) {return fabs(x-y)<0.00001;}
static void expect(bool condition) {if(!condition)++errors;}
long CMainGameComponent::ConstantFPS=40;
bool __fastcall GFAssertFailed(const char*, const char*, const char*, unsigned long) {return false;}
CCharString::CCharString(const char* text,long length) { expect(length==-1);*(const char**)this=text; }
CCharString::~CCharString() {}
CWideString::CWideString() {*(unsigned long*)this=0;}
CWideString::CWideString(const CWideString& other) {*(unsigned long*)this=*(const unsigned long*)&other;}
CWideString::~CWideString() {}
static const void* __fastcall lookup(const CDefClassBase* base,void*,const CCharString& name) {
    expect(base==(CDefClassBase*)lookupBase);const char* str=*(const char* const*)&name;
    if(!strcmp(str,"CTavernGameCoinGolfDef"))return golfInfo;
    expect(!strcmp(str,"CTavernGameDef"));return baseInfo;
}
CDefPointer<CDefClassBase> CDefinitionManager::GetPDefFromGlobalIndex(long index) {
    expect(this==(CDefinitionManager*)managerData);expect(index==51||index==52);
    unsigned long* data=index==51?golfDef:baseDef;
    if(index==51)++golfGets;else ++baseGets;
    CDefPointer<CDefClassBase> result;*(CDefClassBase**)&result=(CDefClassBase*)data;++data[1];return result;
}
void CTCTavernGame::FrameUpdate(){expect(this==game());++calls;}
void __fastcall CTCTavernGame::HideMesh(CThing* a){expect(a==(CThing*)arrowData);++hidden;}
void __fastcall CTCTavernGame::PositionMesh(CThing* a,const C3DVector& b,const CRightHandedSet& basis,const C3DVector& p,float ax,float ay){
    CTCTavernGameCoinGolf* g=game();expect(a==(CThing*)arrowData&&&b==&g->BoardPos&&&basis==&g->BoardRHSet);
    float mag=sqrtf(velX*velX+velY*velY);
    expect(nearFloat(p.X,posX+velX*(1.5f+0.082499996f/mag)));
    expect(nearFloat(p.Y,posY+velY*(1.5f+0.082499996f/mag)));
    expect(p.Z==0&&ax==0&&nearFloat(ay,winAngle));++positioned;
}
void CTCTavernGameCoinBase::UpdateCoins(float dt){expect(this==game()&&nearFloat(dt,0.005f));++updates;}
bool CTCTavernGameCoinBase::AtRest(float speed){expect(this==game()&&speed==0.125f);++restCalls;return resting!=0;}
void CTCTavernGameCoinBase::UpdateCoinSounds(bool stop){expect(this==game());if(stop)++stopped;else ++quiet;}
void CTCTavernGameCoinBase::UpdateMeshes(){expect(this==game());++meshes;}
void CTCTavernGameCoinGolf::SetupForNewRound(){expect(this==game());++setup;}
void CTCTavernGame::SetState(ETavernGameStates state){expect(this==game()&&state==ETGS_AIM_COIN);TavernGameState=state;++stateChanges;}
CWideString CTCTavernGame::GetText(unsigned long value){expect(this==game());CWideString str;*(unsigned long*)&str=value;return str;}
unsigned long CTCTavernGame::PlaySoundW(const CCharString& name) {
    expect(this==game()&&!soundId);const char* str=*(const char* const*)&name;
    if(!strcmp(str,"TAVERN_GAME_WIN_GAME"))soundId=1;
    else if(!strcmp(str,"TAVERN_GAME_LOSE_GAME"))soundId=2;
    else {expect(!strcmp(str,"TAVERN_GAME_CORRECT"));soundId=3;}return 1;
}
void CTCTavernGame::SetStateAfterOK(CWideString msg,CWideString next,ETavernGameStates state) {
    expect(this==game()&&state==ETGS_END_ROUND&&*(unsigned long*)&msg==(GameWon?31u:32u)&&*(unsigned long*)&next==33u);
    ++dialogue;
}
int main() {
    CTCTavernGameCoinGolf* g=game();Coin* coin=(Coin*)coinData;static void* vtable[15];
    vtable[14]=(void*)&lookup;tableData[1]=(unsigned long)parent;parent[0x70/4]=(unsigned long)lookupBase;
    lookupBase[0]=(unsigned long)vtable;lookupBase[0x1c/4]=(unsigned long)managerData;
    g->Arrow=(CThingObject*)arrowData;
    CTavernGameCoinGolfDef* gd=(CTavernGameCoinGolfDef*)golfDef;
    gd->JoystickMagBelow=1.0f;gd->TargetDistanceScale=1.5f;gd->RestSpeed=0.125f;gd->Courses=2;
    baseDef[0xa4/4]=31;baseDef[0xa8/4]=32;baseDef[0xf8/4]=33;
    static const int states[]={0,16,17,45};static const float positions[]={0,0.25f,0.9f,1.0f};
    unsigned count=0;
    for(int playing=0;playing<2;++playing)for(int stateIdx=0;stateIdx<4;++stateIdx)
    for(int hasCoin=0;hasCoin<2;++hasCoin)for(int loc=0;loc<4;++loc)for(int speed=0;speed<4;++speed)
    for(resting=0;resting<2;++resting)for(int course=0;course<2;++course)
    for(int target=1;target<=2;++target)for(int quit=0;quit<2;++quit) {
        int state=states[stateIdx];if(playing&&state==16&&!hasCoin)continue;
        errors=calls=updates=hidden=positioned=meshes=quiet=stopped=golfGets=baseGets=soundId=dialogue=setup=stateChanges=restCalls=0;
        g->IsBeingPlayed=playing!=0;g->TavernGameState=(CTCTavernGame::ETavernGameStates)state;
        g->YesState=quit?CTCTavernGame::ETGS_QUIT_MID_GAME:CTCTavernGame::ETGS_NONE;
        g->GameWon=true;g->Score=0;g->GoalRadius=0.25f;g->GoalPos=C2DVector(0,0);g->CurrentCourse=course;g->TargetRound=target;
        g->Held=hasCoin?coin:0;g->AverageJoystickPos=C2DVector(7,8);g->MousePosEffect=C2DVector(9,10);
        posX=positions[loc];posY=0;velX=speed==0?0:speed==1?1:speed==2?0:-1;velY=speed==2?-2:0;
        winAngle=speed==1?0.75f:speed==2?1.0f:1.25f;
        coin->Pos=C2DVector(posX,posY);coin->Vel=C2DVector(velX,velY);baseDef[1]=3;golfDef[1]=4;
        g->CTCTavernGameCoinGolf::FrameUpdate();
        int watch=playing&&state==17,show=playing&&state==16&&speed!=0;
        int out=watch&&hasCoin&&loc==3,score=watch&&!out&&resting;
        int goal=score&&hasCoin&&loc==0,win=goal&&course==1,advance=goal&&!win;
        int lose=out||(score&&!goal&&target==1),reset=score&&!goal&&!lose;
        expect(calls==1&&golfGets==playing&&baseGets==watch&&updates==watch*5&&restCalls==watch-out);
        expect(hidden==playing-show&&positioned==show&&meshes==playing&&quiet==watch&&stopped==int(playing&&state==45&&quit));
        expect(dialogue==win+lose&&soundId==(win?1:lose?2:advance?3:0)&&setup==advance&&stateChanges==advance+reset);
        expect(g->GameWon==(lose==0)&&g->Score==score&&g->CurrentCourse==course+advance);
        expect(g->AverageJoystickPos.X==(reset?0.f:7.f)&&g->AverageJoystickPos.Y==(reset?0.f:8.f));
        expect(g->MousePosEffect.X==(reset?0.f:9.f)&&g->MousePosEffect.Y==(reset?0.f:10.f));
        expect(coin->Vel.X==(out?0:velX)&&coin->Vel.Y==(out?0:velY)&&baseDef[1]==3&&golfDef[1]==4);
        if(errors){printf("case %u: %d %d %d %d %d %d %d %d %d -> %d errors\n",count,playing,state,hasCoin,loc,speed,resting,course,target,quit,errors);return 1;}
        ++count;
    }
    printf("007D2FF0_TEST PASS %u cases\n",count);return 0;
}
