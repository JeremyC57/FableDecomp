// Behaviour test for 0x007D00F0 CTCTavernGameShoveHaPenny::FrameUpdate (C32X, 2026-12-11): links the row object; the
// out-of-line callees (base FrameUpdate, mesh helpers, coin physics, CalcScores, sounds, state changes, the definition manager)
// are recording models. Covers the not-played early return, the POSITION_COIN / AIM_COIN / other arrow arms, the WATCH_COINS
// physics loop (5 steps of 1/FPS/5), the score-change sound, the rest test (last round: win/lose sound and dialogue; otherwise
// next coin at (BoardSize.X/2, PositionCoinDepth, 0), joystick and mouse reset, POSITION_COIN), the quit-mid-game sound stop and
// UpdateMeshes, plus the two sub-def references being released.
#define FABLE_TEST_LINK_SUBJECT
#define FABLE_RETAIL_C2DVECTOR_MAGNITUDE_GFFASTSQRT_PASS26
#define FABLE_RETAIL_C3DVECTOR_MAGNITUDE2D
#define FABLE_RETAIL_ASSERT_DEAD_ARM
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_SHOVE_FRAME_PASS23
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
#include "engine/CTavernGameShoveHaPennyDef.h"
#include "engine/CDefinitionManager.h"
#include "engine/CDefClassBase_GetSubDef.h"
#include "engine/CTCTavernGame.h"
#include "engine/CTCTavernGameCoinBase.h"
#include "engine/CTCTavernGameShoveHaPenny.h"
#include "fable_game.h"
#include "engine/CThingObject.h"
#include "fable_assert.h"

#ifdef _MSC_VER
#pragma intrinsic(sqrt,atan2,fmod)
#endif

#include <stdio.h>
#include <string.h>
#include <math.h>

static unsigned long tableData[(sizeof(CTCTavernGameShoveHaPenny)+3)/4];
static unsigned long coinData[(sizeof(Coin)+3)/4], arrowData[3][(sizeof(CThingObject)+3)/4];
static unsigned long shoveDef[(sizeof(CTavernGameShoveHaPennyDef)+3)/4], baseDef[(sizeof(CTavernGameDef)+3)/4];
static unsigned long parent[50], lookupBase[(sizeof(CThingBaseDef)+3)/4], managerData[(sizeof(CDefinitionManager)+3)/4];
static const long shoveInfo[]={61,0}, baseInfo[]={62,0};
static int errors, calls, updates, hidden[3], positioned[3], meshes, quiet, stopped, shoveGets, baseGets, sounds, dialogue, coinsAdded, stateChanges, resting, restCalls, scoreCalls;
static float posX,posY,velX,velY,aimAngle,newScore;
static CTCTavernGameShoveHaPenny* game() { return reinterpret_cast<CTCTavernGameShoveHaPenny*>(tableData); }
static bool nearFloat(float x,float y) {return fabs(x-y)<0.00001;}
static void expect(bool condition) {if(!condition)++errors;}
static int arrowIndex(const CThing* a) {for(int i=0;i<3;++i)if(a==(const CThing*)arrowData[i])return i;++errors;return 0;}
long CMainGameComponent::ConstantFPS=40;
bool __fastcall GFAssertFailed(const char*, const char*, const char*, unsigned long) {return false;}
CCharString::CCharString(const char* text,long length) { expect(length==-1);*(const char**)this=text; }
CCharString::~CCharString() {}
CWideString::CWideString() {*(unsigned long*)this=0;}
CWideString::CWideString(const CWideString& other) {*(unsigned long*)this=*(const unsigned long*)&other;}
CWideString::~CWideString() {}
static const void* __fastcall lookup(const CDefClassBase* base,void*,const CCharString& name) {
    expect(base==(CDefClassBase*)lookupBase);const char* str=*(const char* const*)&name;
    if(!strcmp(str,"CTavernGameShoveHaPennyDef"))return shoveInfo;
    expect(!strcmp(str,"CTavernGameDef"));return baseInfo;
}
CDefPointer<CDefClassBase> CDefinitionManager::GetPDefFromGlobalIndex(long index) {
    expect(this==(CDefinitionManager*)managerData);expect(index==61||index==62);
    unsigned long* data=index==61?shoveDef:baseDef;
    if(index==61)++shoveGets;else ++baseGets;
    CDefPointer<CDefClassBase> result;*(CDefClassBase**)&result=(CDefClassBase*)data;++data[1];return result;
}
void CTCTavernGame::FrameUpdate(){expect(this==game());++calls;}
void __fastcall CTCTavernGame::HideMesh(CThing* a){++hidden[arrowIndex(a)];}
void __fastcall CTCTavernGame::PositionMesh(CThing* a,const C3DVector& b,const CRightHandedSet& basis,const C3DVector& p,float ax,float ay){
    CTCTavernGameShoveHaPenny* g=game();int i=arrowIndex(a);expect(&b==&g->BoardPos&&&basis==&g->BoardRHSet&&ax==0);
    if(i==0){
        float scale=((CTavernGameShoveHaPennyDef*)shoveDef)->TargetDistanceScale;
        expect(nearFloat(p.X,velX*scale+posX)&&nearFloat(p.Y,velY*scale+posY)&&nearFloat(p.Z,0.001f)&&nearFloat(ay,aimAngle));
    } else {
        expect(nearFloat(p.X,i==1?posX-0.05f:posX+0.05f)&&p.Y==posY&&nearFloat(p.Z,0.03f)&&ay==(i==1?0.25f:0.75f));
    }
    ++positioned[i];
}
void CTCTavernGameCoinBase::UpdateCoins(float dt){expect(this==game()&&nearFloat(dt,0.005f));++updates;}
bool CTCTavernGameCoinBase::AtRest(float speed){expect(this==game()&&speed==0.125f);++restCalls;return resting!=0;}
void CTCTavernGameCoinBase::UpdateCoinSounds(bool stop){expect(this==game());if(stop)++stopped;else ++quiet;}
void CTCTavernGameCoinBase::UpdateMeshes(){expect(this==game());++meshes;}
void CTCTavernGameCoinBase::AddNewCoin(const C3DVector& p){
    CTCTavernGameShoveHaPenny* g=game();expect(this==g);
    expect(p.X==g->BoardSize.X*0.5f&&p.Y==((CTavernGameShoveHaPennyDef*)shoveDef)->PositionCoinDepth&&p.Z==0);++coinsAdded;
}
void CTCTavernGameShoveHaPenny::CalcScores(){expect(this==game());Score=newScore;++scoreCalls;}
void CTCTavernGame::SetState(ETavernGameStates state){expect(this==game()&&state==ETGS_POSITION_COIN);TavernGameState=state;++stateChanges;}
CWideString CTCTavernGame::GetText(unsigned long value){expect(this==game());CWideString str;*(unsigned long*)&str=value;return str;}
unsigned long CTCTavernGame::PlaySoundW(const CCharString& name) {
    expect(this==game());const char* str=*(const char* const*)&name;
    if(!strcmp(str,"TAVERN_GAME_OBJECT_SELECTION_CHANGE")){expect(!sounds);sounds|=1;}
    else if(!strcmp(str,"TAVERN_GAME_WIN_GAME")){expect(!(sounds&6));sounds|=2;}
    else {expect(!strcmp(str,"TAVERN_GAME_LOSE_GAME")&&!(sounds&6));sounds|=4;}
    return 1;
}
void CTCTavernGame::SetStateAfterOK(CWideString msg,CWideString next,ETavernGameStates state) {
    expect(this==game()&&state==ETGS_END_ROUND&&*(unsigned long*)&msg==(GameWon?31u:32u)&&*(unsigned long*)&next==33u);
    ++dialogue;
}
int main() {
    CTCTavernGameShoveHaPenny* g=game();Coin* coin=(Coin*)coinData;static void* vtable[15];
    vtable[14]=(void*)&lookup;tableData[1]=(unsigned long)parent;parent[0x70/4]=(unsigned long)lookupBase;
    lookupBase[0]=(unsigned long)vtable;lookupBase[0x1c/4]=(unsigned long)managerData;
    g->Arrow=(CThingObject*)arrowData[0];g->Arrow1=(CThingObject*)arrowData[1];g->Arrow2=(CThingObject*)arrowData[2];
    g->BoardSize=C3DVector(3.0f,5.0f,0.5f);
    CTavernGameShoveHaPennyDef* sd=(CTavernGameShoveHaPennyDef*)shoveDef;
    sd->TargetDistanceScale=1.5f;sd->RestSpeed=0.125f;sd->Rounds=3;sd->PositionCoinDepth=0.375f;
    CTavernGameDef* bd=(CTavernGameDef*)baseDef;bd->WinPhrase=31;bd->LosePhrase=32;bd->Continue=33;
    static const int states[]={0,15,16,17,45};static const float positions[]={0,0.25f,-0.5f};
    unsigned count=0;
    for(int playing=0;playing<2;++playing)for(int stateIdx=0;stateIdx<5;++stateIdx)
    for(int hasCoin=0;hasCoin<2;++hasCoin)for(int loc=0;loc<3;++loc)for(int speed=0;speed<4;++speed)
    for(resting=0;resting<2;++resting)for(int round=1;round<=2;++round)for(int scored=0;scored<2;++scored)
    for(int target=1;target<=2;++target)for(int quit=0;quit<2;++quit) {
        int state=states[stateIdx];if(playing&&(state==15||state==16)&&!hasCoin)continue;
        errors=calls=updates=meshes=quiet=stopped=shoveGets=baseGets=sounds=dialogue=coinsAdded=stateChanges=restCalls=scoreCalls=0;
        for(int i=0;i<3;++i)hidden[i]=positioned[i]=0;
        g->IsBeingPlayed=playing!=0;g->TavernGameState=(CTCTavernGame::ETavernGameStates)state;
        g->YesState=quit?CTCTavernGame::ETGS_QUIT_MID_GAME:CTCTavernGame::ETGS_NONE;
        g->GameWon=false;g->Score=1;newScore=scored?2.0f:1.0f;g->TargetRound=target;g->RoundsPlayed=round;
        g->Held=hasCoin?coin:0;g->AverageJoystickPos=C2DVector(7,8);g->MousePosEffect=C2DVector(9,10);
        posX=positions[loc];posY=0.5f+loc;velX=speed==0?0:speed==1?1:speed==2?0:-1;velY=speed==2?-2:0;
        aimAngle=speed==1?0.75f:speed==2?1.0f:1.25f;
        coin->Pos=C2DVector(posX,posY);coin->Vel=C2DVector(velX,velY);baseDef[1]=3;shoveDef[1]=4;
        g->CTCTavernGameShoveHaPenny::FrameUpdate();
        int place=playing&&state==15,aim=playing&&state==16,show=aim&&speed!=0,watch=playing&&state==17;
        int rest=watch&&resting,last=rest&&round+1==3,next=rest&&!last;
        int won=last&&target<=(scored?2:1);
        expect(calls==1&&shoveGets==playing&&baseGets==last&&updates==watch*5&&restCalls==watch&&scoreCalls==watch&&quiet==watch);
        expect(hidden[0]==playing-show-0&&positioned[0]==show);
        expect(hidden[1]==(playing&&!place)&&hidden[2]==(playing&&!place)&&positioned[1]==place&&positioned[2]==place);
        expect(meshes==playing&&stopped==int(playing&&state==45&&quit));
        expect(sounds==((watch&&scored)?1:0)+(last?(won?2:4):0)&&dialogue==last&&coinsAdded==next&&stateChanges==next);
        expect(g->GameWon==(won!=0)&&g->Score==(watch?newScore:1.0f)&&g->RoundsPlayed==round+next);
        expect(g->TavernGameState==(next?CTCTavernGame::ETGS_POSITION_COIN:(CTCTavernGame::ETavernGameStates)state));
        expect(g->AverageJoystickPos.X==(next?0.f:7.f)&&g->AverageJoystickPos.Y==(next?0.f:8.f));
        expect(g->MousePosEffect.X==(next?0.f:9.f)&&g->MousePosEffect.Y==(next?0.f:10.f));
        expect(baseDef[1]==3&&shoveDef[1]==4);
        if(errors){printf("case %u: %d %d %d %d %d %d %d %d %d %d -> %d errors\n",count,playing,state,hasCoin,loc,speed,resting,round,scored,target,quit,errors);return 1;}
        ++count;
    }
    printf("007d00f0_TEST PASS %u cases\n",count);return 0;
}