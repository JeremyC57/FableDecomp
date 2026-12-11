#define FABLE_RETAIL_SINGLETON_SET
#ifndef FABLE_TEST_LINK_SUBJECT
#include "008f12d0.cpp"
#else
// Leaf: ?ProcessInput@CTCTavernGameCardBase@@UAEXABVCInputEvent@@AAVCProcessedInput@@PAVCInputProcessTavernGame@@@Z
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CTCPHYSICSBASE_STATTYPE
#define FABLE_RETAIL_ASSERT_DEAD_ARM
#define FABLE_RETAIL_C3DVECTOR_PACKED
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CRIGHTHANDEDSET
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_DONOR_NAMES_PASS23
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGOBJECT
#define FABLE_RETAIL_CTHINGOBJECT_CREATE
#define FABLE_RETAIL_CTCTAVERNGAME
#define FABLE_RETAIL_CTAVERNGAMECARDBASEDEF
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCTAVERNGAME_GETGAMESTATE
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CTCTAVERNGAME_GETDEF_OUTOFLINE
#define FABLE_RETAIL_CTAVERNGAMECARDBASEDEF_TYPENAME
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_NOINLINE
#define FABLE_RETAIL_CGAMECOMPONENT
#define FABLE_RETAIL_CCLASSFACTORY
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_CTCTAVERNGAME_POSITIONMESH
#define FABLE_RETAIL_CPLAYERGUI
#define FABLE_RETAIL_CSUBTITLERENDERER
#define FABLE_RETAIL_CSUBTITLERENDERER_CLEAR
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_INPUTPROCESS
#define FABLE_RETAIL_INPUTPROCESS_ZTARGET
#define FABLE_RETAIL_INPUTPROCESS_MOVEMENT
#define FABLE_RETAIL_CINPUTPROCESSTAVERNGAME_PRESSED_ACCESS
#define FABLE_RETAIL_CPROCESSEDINPUT_PERFORMED
#define FABLE_RETAIL_CTAVERNGAMEDEF
#include "stlport/fable_containers.h"
#include "engine/C3DVector.h"
#include "engine/C2DVector.h"
#include "engine/CRightHandedSet.h"
#include "engine/CTavernGameDef.h"
#include "engine/CDefinitionManager.h"
#include "engine/CTCTavernGame.h"
#include "engine/CPlayerGui.h"
#include "engine/CWorld.h"
#include "fable_game.h"
#include "engine/CRGBColour.h"
#include "engine/EGameAction.h"
#include "engine/CInputEvent.h"
#include "engine/CProcessedInput.h"
#include "engine/CInputProcessGameBase.h"
#include "engine/CInputProcessTavernGame.h"
#include "engine/CThingObject.h"
#include "engine/CTavernGameCardBaseDef.h"
#include "engine/CDefClassBase_GetSubDef.h"
#include "engine/CTCTavernGameCardBase.h"
#include "fable_assert.h"
#include "engine/CTCPhysicsBase.h"


#endif
#include <math.h>
#include <stdio.h>
#include <string.h>

static unsigned long rawTable[(sizeof(CTCTavernGameCardBase)+3)/4],rawInput[(sizeof(CInputProcessTavernGame)+3)/4];
static unsigned long rawEvent[(sizeof(CInputEvent)+3)/4],rawProcessed[(sizeof(CProcessedInput)+3)/4];
static unsigned long rawCursor[(sizeof(CThingObject)+3)/4],rawCardDef[(sizeof(CTavernGameCardBaseDef)+3)/4];
static unsigned long rawGameDef[(sizeof(CTavernGameDef)+3)/4],rawGui[(sizeof(CPlayerGui)+3)/4];
static unsigned long rawBase[(sizeof(CThingBaseDef)+3)/4],rawManager[(sizeof(CDefinitionManager)+3)/4];
static CCard card;
static C3DVector position,placed;
static int buttons,pressed,selectResult,errors,baseCalls,performed,cardTurns,yesNo,ok,clears,gameDefGets,cardGets,posReads,placements;
static int inputCalls[4],soundCount,sounds[3],selected,joyX,joyY;
static bool same(const void* a,const void* b) { if(a==b)return true;++errors;return false; }
template<> CCountedPointer<CPlayerGui> CTBaseSingletonNoDefaultAlloc<CPlayerGui>::PClass = CCountedPointer<CPlayerGui>();
template<> void CCountedPointer<CPlayerGui>::Reset(CPlayerGui* data) { Data=data;Info=0; }
template<> void CCountedPointer<CPlayerGui>::ReleaseData() {Data=0;Info=0;}
bool __fastcall GFAssertFailed(const char*,const char*,const char*,unsigned long) {return false;}
CCharString::CCharString(const char* text,long length) { if(length!=-1)++errors;*(const char**)this=text; }
CCharString::~CCharString() {}
CWideString::CWideString() { *(unsigned long*)this=0; }
CWideString::CWideString(const CWideString& src) {*(unsigned long*)this=*(const unsigned long*)&src;}
CWideString::~CWideString() {}
static CWideString text(unsigned long value){CWideString result;*(unsigned long*)&result=value;return result;}
CWideString CTCTavernGame::GetText(unsigned long value){same(this,rawTable);return text(value);}
CWideString CTCTavernGame::GetTextWithNarrator(unsigned long value){same(this,rawTable);return text(value+1000);}
void CTCTavernGame::SetStateAfterOK(CWideString message,CWideString next,ETavernGameStates state){
    same(this,rawTable);++ok;
    if(*(unsigned long*)&message!=(GameWon?31u:32u)||*(unsigned long*)&next!=33||state!=ETGS_TURN_CARDS_BACK)++errors;
}
void CTCTavernGame::SetStateAfterYesNo(CWideString message,CWideString yes,ETavernGameStates onYes,CWideString no,ETavernGameStates onNo){
    same(this,rawTable);++yesNo;
    if(*(unsigned long*)&message!=1034||*(unsigned long*)&yes!=35||*(unsigned long*)&no!=36||onYes!=ETGS_QUIT_MID_GAME||onNo!=GetGameState())++errors;
}
unsigned long CTCTavernGame::PlaySoundW(const CCharString& name){
    const char* sound=*(const char* const*)&name;
    static const char* names[]={"TAVERN_GAME_WIN_GAME","TAVERN_GAME_LOSE_GAME","TAVERN_GAME_CARD_PICK","TAVERN_GAME_CARD_FLIP"};
    int id=0;while(id<4&&strcmp(sound,names[id]))++id;
    same(this,rawTable);if(soundCount>=3||id==4){++errors;return 0;}sounds[soundCount++]=id;return 1;
}
const C3DVector& CThing::GetPos() const {same(this,rawCursor);++posReads;return position;}
void __fastcall CTCTavernGame::PositionMesh(CThing* thing,const C3DVector& origin,const CRightHandedSet& basis,
                                           const C3DVector& offset,float ax,float ay){
    CTCTavernGameCardBase* table=(CTCTavernGameCardBase*)rawTable;
    same(thing,rawCursor);same(&origin,&table->GamePositionPos);same(&basis,&table->GamePositionRHSet);
    if(ax||ay)++errors;placed=offset;++placements;
}
static const long subInfo[]={67,17};
static const void* __fastcall getSub(const CDefClassBase* self,void*,const CCharString& type) {
    same(self,rawBase);if(strcmp(*(const char* const*)&type,"CTavernGameCardBaseDef"))++errors;return subInfo;
}
CDefPointer<CDefClassBase> CDefinitionManager::GetPDefFromGlobalIndex(long index){
    same(this,rawManager);if(index!=67)++errors;++cardGets;CDefPointer<CDefClassBase> result;
    *(CDefClassBase**)&result=(CDefClassBase*)rawCardDef;++rawCardDef[1];return result;
}
void CTCTavernGame::GetDef(CDefPointer<const CTavernGameDef>* out){
    same(this,rawTable);++gameDefGets;*(const CTavernGameDef**)out=(const CTavernGameDef*)rawGameDef;++rawGameDef[1];
}
bool CInputProcessGameBase::IsEventButtonPressed(const CInputEvent& event) const {same(&event,rawEvent);same(this,rawInput);return pressed!=0;}
bool CInputProcessGameBase::IsEventGameAction(EGameAction action,const CInputEvent& event) const {
    same(&event,rawEvent);same(this,rawInput);
    int k=action==GAME_ACTION_ANSWER_QUESTION_YES?0:action==GAME_ACTION_ANSWER_QUESTION_THIRD?1:
          action==GAME_ACTION_TAVERN_GAME_QUIT?2:action==GAME_ACTION_TAVERN_GAME_MOVEMENT?3:-1;
    if(k<0){++errors;return false;}++inputCalls[k];return (buttons&(1<<k))!=0;
}
bool CInputProcessGameBase::GetControlMovementFromGameActionEvent(EGameAction a,const CInputEvent& event,C2DVector& out) const{
    same(&event,rawEvent);same(this,rawInput);if(a!=GAME_ACTION_TAVERN_GAME_MOVEMENT)++errors;
    out.X=float(joyX);out.Y=float(joyY);return true;
}
void CProcessedInput::SetAsPerformedEvent(){same(this,rawProcessed);++performed;}
void CSubtitleRenderer::Clear(bool keep){same(this,(const char*)rawGui+0x18);if(keep)++errors;++clears;}
void CCard::Turn(){same(this,&card);++cardTurns;}
void CTCTavernGame::ProcessInput(const CInputEvent& event,CProcessedInput& processed,CInputProcessTavernGame* input) {
    same(&event,rawEvent);same(&processed,rawProcessed);same(input,rawInput);same(this,rawTable);++baseCalls;
}
static bool __fastcall selectCard(CTCTavernGameCardBase* self,void*){same(self,rawTable);++selected;return selectResult!=0;}
static float clampValue(float v,float minVal,float maxVal){return v<minVal?minVal:v>maxVal?maxVal:v;}
int main(){
    CTCTavernGameCardBase* table=(CTCTavernGameCardBase*)rawTable;
    static void* tableVtable[62];tableVtable[59]=(void*)selectCard;rawTable[0]=(unsigned long)tableVtable;
    static unsigned long owner[(sizeof(CThing)+3)/4];static void* defVtable[15];defVtable[14]=(void*)getSub;
    rawTable[1]=(unsigned long)owner;owner[0x70/4]=(unsigned long)rawBase;rawBase[0]=(unsigned long)defVtable;rawBase[0x1c/4]=(unsigned long)rawManager;
    rawGameDef[0xa4/4]=31;rawGameDef[0xa8/4]=32;rawGameDef[0xf8/4]=33;
    rawGameDef[0xfc/4]=34;rawGameDef[0x100/4]=35;rawGameDef[0x104/4]=36;
    CPlayerGui::Set((CPlayerGui*)rawGui);table->Pointer=(CThingObject*)rawCursor;table->GamePositionPos=C3DVector(4,7,1);
    table->MinX=-2;table->MaxX=12;table->MinY=-3;table->MaxY=9;
    position=C3DVector(10,9,17);unsigned cases=0;
    static const int states[]={19,20,21,22,23,24,25,26,27};
    for(int si=0;si<9;++si)for(pressed=0;pressed<2;++pressed)for(buttons=0;buttons<16;++buttons)
     for(selectResult=0;selectResult<2;++selectResult)for(int sc=0;sc<4;++sc)for(int flip=0;flip<2;++flip){
        int state=states[si];rawTable[0xc0/4]=state;
        table->SelectedCard=sc?&card:0;card.Turning=sc==2;card.FaceDown=sc==3;
        bool won=flip!=0;rawTable[0x20/4]=won?0x100:0;
        rawCardDef[1]=3;rawGameDef[1]=4;*(float*)(rawCardDef+0x38/4)=2.5f;*(float*)(rawCardDef+0x48/4)=7.5f;
        C3DVector* v=(C3DVector*)&table->GamePositionRHSet;v[0]=C3DVector(0,0,1);v[1]=flip?C3DVector(1,0,0):C3DVector(0,1,0);
        joyX=sc*4-5;joyY=selectResult*8-4;
        errors=baseCalls=performed=cardTurns=yesNo=ok=clears=gameDefGets=cardGets=posReads=placements=soundCount=selected=0;
        memset(inputCalls,0,sizeof(inputCalls));
        table->CTCTavernGameCardBase::ProcessInput(*(CInputEvent*)rawEvent,*(CProcessedInput*)rawProcessed,(CInputProcessTavernGame*)rawInput);
        int mainState=state==23,movable=mainState||state==20||state==22||state==25||state==26;
        int choose=mainState&&pressed&&(buttons&1),query=mainState&&pressed&&(buttons&6),move=movable&&(buttons&8);
        int outcome=choose&&!selectResult,turn=choose&&selectResult&&sc==1;
        if(baseCalls!=int(!movable)||selected!=choose||performed!=choose+query+move||clears!=query||yesNo!=query||ok!=outcome||
           gameDefGets!=outcome+query||posReads!=move||placements!=move||cardGets!=move||cardTurns!=turn||rawCardDef[1]!=3||rawGameDef[1]!=4||
           soundCount!=(outcome?1:turn?2:0)||outcome&&sounds[0]!=(won?0:1)||turn&&(sounds[0]!=2||sounds[1]!=3)||
           inputCalls[0]!=int(mainState&&pressed)||inputCalls[1]!=int(mainState&&pressed)||inputCalls[2]!=int(mainState&&pressed&&!(buttons&2))||
           inputCalls[3]!=movable||move&&(placed.X!=clampValue((flip?-2.f:6.f)+joyX*2.5f,-2,12)||
           placed.Y!=clampValue((flip?6.f:2.f)+joyY*2.5f,-3,9)||placed.Z!=7.5f)||errors) {
             printf("case %u state %d mask %d select %d errors %d\n",cases,state,buttons,selectResult,errors);return 1;
        }
        ++cases;
     }
    printf("008F12D0_TEST PASS %u cases\n",cases);return 0;
}
