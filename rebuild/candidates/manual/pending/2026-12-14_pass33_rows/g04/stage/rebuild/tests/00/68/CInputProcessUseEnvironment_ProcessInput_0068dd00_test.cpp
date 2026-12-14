#ifdef FABLE_TEST_WITH_ENVIRONMENT_SERVICES
#define FABLE_TEST_WITH_ENVIRONMENT_OWNERS
#endif
#define FABLE_TEST_LINK_SUBJECT

// CInputProcessUseEnvironment::ProcessInput() -- dispatch the requested carried, talk or world interaction.
// Linked target: ?ProcessInput@CInputProcessUseEnvironment@@UAEXABVCInputEvent@@AAVCProcessedInput@@@Z
// Retail: 0x0068DD00, 1471 bytes, thiscall.
// Flags: /GS
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_FORCEINLINE_EQUALSCI
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_EXPRESSION_FRAME
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CPARENTDEFCLASSBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTHING_GETTCOFLEAFTYPE
#define FABLE_RETAIL_TARGETING_PLAYER_SET_PASS27
#define FABLE_RETAIL_CTCACTIONUSEBASE_VSLOT29
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGPLAYERCREATURE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_PLAYER
#define FABLE_RETAIL_PLAYER_ISSPELLMODE
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CWORLD_MAP_TABLE_QUERY
#define FABLE_RETAIL_INPUTPROCESS
#define FABLE_RETAIL_INPUTPROCESS_ZTARGET
#define FABLE_RETAIL_INPUTPROCESS_MOVEMENT
#define FABLE_RETAIL_CINPUTPROCESSUSEENVIRONMENT_PASS24
#define FABLE_RETAIL_CGAMEEVENT_INLINE
#define FABLE_RETAIL_CGAMEEVENT_INLINE_ADDMORE
#define FABLE_RETAIL_CPROCESSEDINPUT_ADDEVENT
#define FABLE_RETAIL_CPROCESSEDINPUT_PERFORMED
#define FABLE_RETAIL_CTCACTIONUSEBASE_VSLOTS
#define FABLE_RETAIL_CTCACTIONUSEBASE_VSLOTS3
#define FABLE_RETAIL_CTCACTIONUSEBASE_TUTORIAL_PASS24
#define FABLE_RETAIL_CTCACTIONUSESCRIPTEDHOOK_ISUSABLE
#define FABLE_RETAIL_CTCACTIONUSEREADABLE_PASS24
#define FABLE_RETAIL_CREADABLEDEF_USEINFO_PASS24
#define FABLE_RETAIL_CTCTARGETINGBASE_OFTYPE
#define FABLE_RETAIL_CTCHERO_TUTORIAL
#define FABLE_RETAIL_CTCSOUNDPLAYER
#define FABLE_RETAIL_NTARGETING_MELEE
#define FABLE_RETAIL_STLP_BITSET_INDEX
#include "rebuild_abi.h"
#include "fable_string.h"
#include "engine/CInputEvent.h"
#include "engine/EGameAction.h"
#include "engine/CInputProcessUseEnvironment.h"
#include "engine/CGameEvent.h"
#include "engine/CProcessedInput.h"
#include "engine/CPlayer.h"
#include "engine/CThingPlayerCreature.h"
#include "engine/CWorld.h"
#include "engine/ThingAlive.h"
#include "engine/CTCCarrying.h"
#include "engine/CTCActionUseBase.h"
#include "engine/CTCActionUseReadable.h"
#include "engine/CTCActionUseScriptedHook.h"
#include "engine/ETargetingType.h"
#include "engine/CTCTargetingBase.h"
#include "engine/NTargeting.h"
#include "engine/CTCHero.h"
#include "engine/CTCSoundPlayer.h"

#include "engine/CExpressionDef.h"
#include "engine/CTCExpression.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
struct Blob{unsigned char bytes[640];};
template<class T> static T& fld(void* p,unsigned offset){return *reinterpret_cast<T*>(static_cast<unsigned char*>(p)+offset);}
struct Entry{ETCInterfaceType key;void* value;};
struct Records {void* item;unsigned refs;};
static Blob source,player,world,hero,heroControl,carried,target,carry,aim,carriedUse,use,hook,ctHero,sound,expression,readDef,input,processed;
static void* targetTable[39], *useTable[30];
static unsigned iteration,serial=0x74100afu,buttons,activation[2],targetClass;
static bool carriedPresent,carriedAlive,carriedSpecial,carriedHasUse,carriedEnabled,targetPresent,targetAlive,vulnerable,talkRange,useRange,hasExpression;
static bool targetHasUse,targetEnabled,tutorial,controlPresent,controlAlive,hasHero,teaches,hasHook,hookEnabled,readable,display,guide,showMap,door,hasSound,spell,correct;
static unsigned performed,eventType,payloadSize,noise,taught,events,expectedCoverage[6],checksDone;
static unsigned char payload[32];
static unsigned rng(){serial=serial*1664525u+1013904223u;return serial;}
static void check(bool b,int line){if(!b){printf("case %u path %u assertion %d checks %u\n",iteration,iteration%6,line,checksDone);exit(1);}++checksDone;}
#define CHECK(x) check((x),__LINE__)
static void prepare(Blob& thing,Entry* list,unsigned count){
    memset(thing.bytes+0x20,0,36);
    for(unsigned i=0;i<count;++i){for(unsigned j=i;j>0&&list[j].key<list[j-1].key;--j){Entry t=list[j];list[j]=list[j-1];list[j-1]=t;} }
    for(unsigned i=0;i<count;++i)fld<unsigned>(&thing,0x20+4*(list[i].key/32))|=1u<<(list[i].key%32);
    fld<Entry*>(&thing,0x44)=list;fld<Entry*>(&thing,0x48)=list+count;
}
static void mark(Blob& thing,ETCInterfaceType key){fld<unsigned>(&thing,0x20+4*(key/32))|=1u<<(key%32);}
long CCharString::NoStrings=0;const char CCharString::NullChar=0;
#ifndef FABLE_TEST_WITH_ENVIRONMENT_OWNERS
inline CCharString::CCharString(const char* text,long length){++NoStrings;PStringData=reinterpret_cast<CCharStringData*>(calloc(1,sizeof(CCharStringData)));fld<const char*>(PStringData,0)=text;fld<unsigned>(PStringData,4)=length<0?strlen(text):length;}
#endif
#ifndef FABLE_TEST_WITH_ENVIRONMENT_OWNERS
inline CCharString::~CCharString(){free(PStringData);--NoStrings;}
#endif
struct CountStrings:CCharString{static long size(){return NoStrings;}};
#ifndef FABLE_TEST_WITH_ENVIRONMENT_OWNERS
template<> inline long FABLE_FASTCALL CBasicString<char>::Compare(const char* a,const char* b){return strcmp(a,b);}
#endif
#ifndef FABLE_TEST_WITH_ENVIRONMENT_SERVICES
inline bool CInputProcessGameBase::IsEventGameAction(EGameAction action,const CInputEvent& e)const{CHECK(this==reinterpret_cast<CInputProcessGameBase*>(&source)&&&e==reinterpret_cast<CInputEvent*>(&input)&&action==GAME_ACTION_INTERACT);return correct;}
#endif
#ifndef FABLE_TEST_WITH_ENVIRONMENT_OWNERS
inline bool CInputProcessGameBase::IsEventButtonPressed(const CInputEvent& e)const{CHECK(&e==reinterpret_cast<CInputEvent*>(&input));return (buttons&1)!=0;}
#endif
#ifndef FABLE_TEST_WITH_ENVIRONMENT_OWNERS
inline bool CInputProcessGameBase::IsEventButtonHeld(const CInputEvent& e)const{CHECK(&e==reinterpret_cast<CInputEvent*>(&input));return (buttons&2)!=0;}
#endif
#ifndef FABLE_TEST_WITH_ENVIRONMENT_OWNERS
inline bool CInputProcessGameBase::IsEventButtonReleased(const CInputEvent& e)const{CHECK(&e==reinterpret_cast<CInputEvent*>(&input));return (buttons&4)!=0;}
#endif
#ifndef FABLE_TEST_WITH_ENVIRONMENT_OWNERS
inline CThing* CTCCarrying::GetThingInPrimarySlot()const{CHECK(this==reinterpret_cast<CTCCarrying*>(&carry));return carriedPresent?reinterpret_cast<CThing*>(&carried):0;}
#endif
#ifndef FABLE_TEST_WITH_ENVIRONMENT_SERVICES
inline bool FABLE_FASTCALL NTargeting::IsThingVulnerableToMeleeStrikesFromThing(const CThing& who,const CThing& from){CHECK(&who==reinterpret_cast<CThing*>(&target)&&&from==reinterpret_cast<CThing*>(&hero));return vulnerable;}
#endif
#ifndef FABLE_TEST_WITH_ENVIRONMENT_OWNERS
inline bool CTCTargetingBase::IsTargetedThingOfType(ETargetingType type)const{CHECK(this==reinterpret_cast<CTCTargetingBase*>(&aim) && (type==TARGETING_USABLE||type==TARGETING_TALKABLE));return (targetClass&type)!=0;}
#endif
static CThing* __fastcall getTarget(void* o,void*){CHECK(o==&aim);return targetPresent?reinterpret_cast<CThing*>(&target):0;}
static bool __fastcall inRange(void* o,void*,unsigned long type){CHECK(o==&aim&&(targetClass&type));return type==TARGETING_TALKABLE?talkRange:useRange;}
static unsigned __fastcall when(void* o,void*){CHECK(o==&carriedUse||o==&use);return activation[o==&use];}
static CCharString* __fastcall className(void* o,void*,CCharString* out){CHECK(o==&use);return new(out) CCharString(readable?"CTCActionUseReadable":"CTCActionUseBaseline");}
#ifndef FABLE_TEST_WITH_ENVIRONMENT_SERVICES
inline ETutorialCategory CTCActionUseBase::GetTutorialCategory()const{CHECK(this==reinterpret_cast<CTCActionUseBase*>(&use));return static_cast<ETutorialCategory>(tutorial?17:0);}
#endif
#ifndef FABLE_TEST_WITH_ENVIRONMENT_OWNERS
inline const CPlayer* CWorld::PeekMyPlayer()const{CHECK(this==reinterpret_cast<CWorld*>(&world));return reinterpret_cast<CPlayer*>(&player);}
#endif
#ifndef FABLE_TEST_WITH_ENVIRONMENT_OWNERS
inline CThingPlayerCreature* CPlayer::GetPControlledCreature()const{CHECK(this==reinterpret_cast<CPlayer*>(&player));return controlPresent?reinterpret_cast<CThingPlayerCreature*>(&heroControl):0;}
#endif
#ifndef FABLE_TEST_WITH_ENVIRONMENT_SERVICES
inline bool CTCHero::GiveTutorialForCategory(ETutorialCategory category,bool force){CHECK(this==reinterpret_cast<CTCHero*>(&ctHero)&&category==17&&!force);++taught;return teaches;}
#endif
#ifndef FABLE_TEST_WITH_ENVIRONMENT_SERVICES
inline unsigned long CTCSoundPlayer::PlayAttachedCriteria(const CCharString& name,bool a,bool b,bool c,long slot){CHECK(this==reinterpret_cast<CTCSoundPlayer*>(&sound)&&!strcmp(name.GetAsCharArray(),"DOOR_OPEN_FAIL")&&!a&&!b&&!c&&slot==-1);++noise;return 77;}
#endif
#ifndef FABLE_TEST_WITH_ENVIRONMENT_OWNERS
inline void CProcessedInput::AddGameEvent(const CGameEvent& e){CHECK(this==reinterpret_cast<CProcessedInput*>(&processed)&&!events&&e.Player==-1&&e.Valid&&!e.Replacement&&e.EndPos<=32);++events;eventType=e.Type;payloadSize=e.EndPos;memcpy(payload,e.Data,e.EndPos);}
#endif
#ifndef FABLE_TEST_WITH_ENVIRONMENT_OWNERS
inline void CProcessedInput::SetAsPerformedEvent(){CHECK(this==reinterpret_cast<CProcessedInput*>(&processed));++performed;}
#endif
struct EnvironmentInputAccess : CInputProcessGameBase {
    using CInputProcessGameBase::IsEventButtonPressed;
    using CInputProcessGameBase::IsEventButtonReleased;
    using CInputProcessGameBase::IsEventButtonHeld;
};
struct EnvironmentStringAccess : CBasicString<char> { using CBasicString<char>::Compare; };
static void checkEnvironmentServices() {
    CCharString criteria("DOOR_OPEN_FAIL");
    CHECK(EnvironmentStringAccess::Compare(criteria.GetAsCharArray(),"DOOR_OPEN_FAIL")==0);
    EnvironmentInputAccess& menu=*reinterpret_cast<EnvironmentInputAccess*>(&source);
    const CInputEvent& sample=*reinterpret_cast<CInputEvent*>(&input);
    CHECK(menu.IsEventGameAction(GAME_ACTION_INTERACT,sample)==correct);
    CHECK(menu.IsEventButtonPressed(sample)==((buttons&1)!=0));
    CHECK(menu.IsEventButtonHeld(sample)==((buttons&2)!=0));
    CHECK(menu.IsEventButtonReleased(sample)==((buttons&4)!=0));
    CHECK(reinterpret_cast<CTCCarrying*>(&carry)->GetThingInPrimarySlot()==0);
    CHECK(!NTargeting::IsThingVulnerableToMeleeStrikesFromThing(*reinterpret_cast<CThing*>(&target),*reinterpret_cast<CThing*>(&hero)));
    CHECK(!reinterpret_cast<CTCTargetingBase*>(&aim)->IsTargetedThingOfType(TARGETING_USABLE));
    CHECK(reinterpret_cast<CTCActionUseBase*>(&use)->GetTutorialCategory()==0);
    CHECK(reinterpret_cast<CWorld*>(&world)->PeekMyPlayer()==reinterpret_cast<CPlayer*>(&player));
    CHECK(reinterpret_cast<CPlayer*>(&player)->GetPControlledCreature()==0);
    CHECK(!reinterpret_cast<CTCHero*>(&ctHero)->GiveTutorialForCategory(static_cast<ETutorialCategory>(17),false));
    CHECK(reinterpret_cast<CTCSoundPlayer*>(&sound)->PlayAttachedCriteria(criteria,false,false,false,-1)==77);
    CProcessedInput& result=*reinterpret_cast<CProcessedInput*>(&processed);Blob eventStorage={0};CGameEvent& event=*reinterpret_cast<CGameEvent*>(&eventStorage);
    event.Type=9;event.Player=-1;event.Valid=true;
    result.AddGameEvent(event);result.SetAsPerformedEvent();
    CHECK(events==1 && eventType==9 && performed==1);
    events=performed=noise=taught=0;
}

#ifdef FABLE_TEST_WITH_ENVIRONMENT_SERVICES
static unsigned controlInterface[520], controlEntry[3], inputType, bankStub;
static void* inputTable[4];
static unsigned matchedInputs,consultedCriteria,playedSounds;
static bool __fastcall environmentEvent(void* self,void*,const CInputEvent& e) {
    CHECK(self==&inputType&&&e==reinterpret_cast<CInputEvent*>(&input));++matchedInputs;return correct;
}
extern "C" const void* environmentBound(const void* self,long action,bool upper) {
    CHECK(self==controlInterface+0x7a8/4&&action==GAME_ACTION_INTERACT);
    return upper?controlEntry+3:controlEntry;
}
extern "C" bool environmentEnemy(const void* a,const void* b){CHECK(a==&hero&&b==&target);return vulnerable;}
extern "C" bool environmentTeach(int category,bool force){CHECK(category==17&&!force);++taught;return teaches;}
extern "C" void* environmentBank(const void* actor){CHECK(actor==&target);return &bankStub;}
extern "C" void environmentCriteria(const char* tag){CHECK(!strcmp(tag,"DOOR_OPEN_FAIL"));++consultedCriteria;}
extern "C" void environmentPlay(const void* self,const void* bank,const char* name,bool a,bool b,bool c,long slot) {
    CHECK(self==&sound&&bank==&bankStub&&!strcmp(name,"door_failed_scene")&&!a&&!b&&!c&&slot==-1);
    ++noise;++playedSounds;
}
static void setupEnvironmentServiceInputs() {
    fld<void*>(&source,0x24)=controlInterface;
    inputTable[3]=reinterpret_cast<void*>(&environmentEvent);fld<void*>(&inputType,0)=inputTable;
    controlEntry[0]=GAME_ACTION_INTERACT;fld<void*>(controlEntry,4)=&inputType;
    fld<void*>(controlInterface,0x7a8)=controlEntry;fld<void*>(controlInterface,0x7ac)=controlEntry+3;
    fld<void*>(&sound,4)=&target;
}
#endif
static void scenario(){
    unsigned x=rng(),y=rng(),z=rng();
    spell=(x&31)==0;correct=(x&32)==0;buttons=(x>>6)&7;
    carriedPresent=(x&512)!=0;carriedAlive=(x&1024)!=0;carriedSpecial=(x&2048)!=0;carriedHasUse=(x&4096)!=0;carriedEnabled=(x&8192)!=0;
    targetPresent=(x&16384)!=0;targetAlive=(x&32768)!=0;vulnerable=(x&65536)!=0;targetClass=(x>>17)&3;talkRange=(x&(1<<19))!=0;useRange=(x&(1<<20))!=0;hasExpression=(x&(1<<21))!=0;
    targetHasUse=(y&1)!=0;targetEnabled=(y&2)!=0;tutorial=(y&4)!=0;controlPresent=(y&8)!=0;controlAlive=(y&16)!=0;hasHero=(y&32)!=0;teaches=(y&64)!=0;
    hasHook=(y&128)!=0;hookEnabled=(y&256)!=0;readable=(y&512)!=0;display=(y&1024)!=0;guide=(y&2048)!=0;showMap=(y&4096)!=0;door=(y&8192)!=0;hasSound=(y&16384)!=0;
    activation[0]=(z>>8)&7;activation[1]=(z>>16)&7;
    unsigned mode=iteration%6;
    if(mode){spell=false;correct=true;}
    if(mode==1) {carriedPresent=carriedAlive=carriedSpecial=true;}
    if(mode>=2) {carriedPresent=false;targetPresent=true;vulnerable=false;}
    if(mode==2){targetClass=TARGETING_TALKABLE;talkRange=true;}
    if(mode>=3){targetAlive=true;targetClass=TARGETING_USABLE;useRange=true;}
    if(mode==4){targetHasUse=targetEnabled=tutorial=controlPresent=controlAlive=hasHero=true;}
    if(mode==5){targetHasUse=false;door=hasSound=true;}
    Entry heroMap[]={{TCI_TARGETING,&aim},{TCI_CARRYING,&carry}};prepare(hero,heroMap,2);
    Entry carriedMap[1]={{TCI_ON_ACTION_USE,&carriedUse}};prepare(carried,carriedMap,carriedHasUse?1:0);if(carriedSpecial)mark(carried,TCI_CARRIED_ON_ACTION_USE);
    Entry targetMap[5];unsigned nc=0;
#ifdef FABLE_TEST_WITH_ENVIRONMENT_OWNERS
    Blob targeted={0};
    targetMap[nc].key=TCI_TARGETED;targetMap[nc++].value=&targeted;
    fld<unsigned>(&targeted,0xc)=targetClass;
    // The original button predicate identifies one phase per physical event.
    unsigned phase=(x>>26)%4;
    buttons=phase?1u<<(phase-1):0;
    unsigned device=1+(z%3), type=0;
    if(phase) type=device==1?0x12+phase:device==2?phase:3+3*((y>>9)%3)+phase;
    fld<unsigned>(&input,0x20)=device;fld<unsigned>(&input,0x28)=type;
    unsigned long sentinel[4]={0},item[4]={0};
    Records carriedHandle={&carried,5},controlHandle={&heroControl,4};
    fld<void*>(sentinel,0)=carriedPresent?item:sentinel;fld<void*>(sentinel,4)=carriedPresent?item:sentinel;
    fld<void*>(item,0)=sentinel;fld<void*>(item,4)=sentinel;fld<void*>(item,12)=&carriedHandle;
    fld<void*>(&carry,0x24)=sentinel;fld<void*>(&player,0x30)=controlPresent?&controlHandle:0;
    memset(&processed,0,sizeof(processed));fld<long>(&processed,0)=37;
#endif
    if(targetHasUse){targetMap[nc].key=TCI_ON_ACTION_USE;targetMap[nc++].value=&use;}
    if(hasHook){targetMap[nc].key=TCI_ACTION_USE_SCRIPTED_HOOK;targetMap[nc++].value=&hook;}
    if(hasExpression){targetMap[nc].key=TCI_EXPRESSION;targetMap[nc++].value=&expression;}
    if(hasSound){targetMap[nc].key=TCI_SOUND_PLAYER;targetMap[nc++].value=&sound;}
    prepare(target,targetMap,nc);if(door)mark(target,TCI_DOOR);if(guide)mark(target,TCI_HERO_GUIDE);
    Entry ctl[]={{TCI_HERO,&ctHero}};prepare(heroControl,ctl,hasHero?1:0);
    fld<bool>(&heroControl,0x91)=!controlAlive;fld<bool>(&target,0x91)=!targetAlive;fld<bool>(&carried,0x91)=!carriedAlive;
    fld<bool>(&player,0x218)=spell;fld<bool>(&world,0xda)=showMap;fld<bool>(&carriedUse,0x10)=carriedEnabled;fld<bool>(&use,0x10)=targetEnabled;fld<bool>(&hook,0xc)=hookEnabled;fld<bool>(&readDef,0x25)=display;
    unsigned __int64 playerID=(unsigned __int64(x)<<32)|y,carryID=(unsigned __int64(y)<<32)|z,targetID=(unsigned __int64(z)<<32)|x;
    fld<unsigned __int64>(&hero,0x18)=playerID;fld<unsigned __int64>(&carried,0x18)=carryID;fld<unsigned __int64>(&target,0x18)=targetID;
#ifdef FABLE_TEST_WITH_ENVIRONMENT_SERVICES
    unsigned long actionDef[13]={0};actionDef[12]=tutorial?17:0;fld<void*>(&use,0xc)=actionDef;
    matchedInputs=consultedCriteria=playedSounds=0;
#endif
    performed=eventType=payloadSize=noise=taught=events=0;
    reinterpret_cast<CInputProcessUseEnvironment*>(&source)->CInputProcessUseEnvironment::ProcessInput(*reinterpret_cast<CInputEvent*>(&input),*reinterpret_cast<CProcessedInput*>(&processed));
#ifdef FABLE_TEST_WITH_ENVIRONMENT_OWNERS
    unsigned state=fld<unsigned>(&processed,4);
    events=fld<unsigned char>(&processed,0xa8);performed=(state==2);
    CHECK(state<=2 && (events!=0)==(state==1) && events<=1);
    if(events){
        const CGameEvent& received=fld<CGameEvent>(&processed,8);
        CHECK(received.Player==37 && received.Valid && !received.Replacement && received.EndPos<=32);
        eventType=received.Type;payloadSize=received.EndPos;memcpy(payload,received.Data,received.EndPos);
    }
#endif
    unsigned wanted=0,wantedSound=0,wantedHandled=0,wantedTutorial=0;unsigned __int64 otherID=0;
    if(!spell&&correct&&buttons){
        if(carriedPresent&&carriedAlive&&carriedSpecial){if(carriedHasUse&&carriedEnabled&&(buttons&activation[0])){wanted=0x11;otherID=carryID;}}
        else if(!(targetPresent&&targetAlive&&vulnerable)){
            if(targetPresent&&(targetClass&TARGETING_TALKABLE)&&talkRange){if(buttons&1)wanted=hasExpression?0x13:0x23;}
            else if(targetPresent&&targetAlive&&(targetClass&TARGETING_USABLE)&&useRange){
                wantedTutorial=targetHasUse&&targetEnabled&&tutorial&&controlPresent&&controlAlive&&hasHero;
                if(wantedTutorial&&teaches)wantedHandled=1;
                else {bool act=(targetHasUse&&targetEnabled&&(buttons&activation[1])) || ((buttons&1)&&hasHook&&hookEnabled);
                    if(targetHasUse&&readable&&display)act=false;if(guide&&!showMap)act=false;
                    if(act){wanted=0x11;otherID=targetID;}else if(door&&(buttons&1)&&hasSound){wantedSound=wantedHandled=1;}
                }
            }
        }
    }
#ifdef FABLE_TEST_WITH_ENVIRONMENT_SERVICES
    CHECK(matchedInputs==unsigned(!spell)&&consultedCriteria==wantedSound&&playedSounds==wantedSound);
#endif
    CHECK(events==unsigned(wanted!=0)&&eventType==wanted&&noise==wantedSound&&performed==wantedHandled&&taught==wantedTutorial&&CountStrings::size()==0);
    CHECK(payloadSize==(wanted==0x11?16u:wanted==0x23?1u:0u));if(wanted==0x11){CHECK(fld<unsigned __int64>(payload,0)==playerID && fld<unsigned __int64>(payload,8)==otherID);}if(wanted==0x23)CHECK(!payload[0]);
    expectedCoverage[0]+=!wanted&&!wantedHandled;expectedCoverage[1]+=wanted==0x11;expectedCoverage[2]+=wanted==0x13;expectedCoverage[3]+=wanted==0x23;expectedCoverage[4]+=wantedTutorial&&teaches;expectedCoverage[5]+=wantedSound;
}
int main(){
#ifdef FABLE_TEST_WITH_ENVIRONMENT_OWNERS
    unsigned long playerManager[16]={0};void* players[]={&player};
    fld<void*>(&world,0xc)=playerManager;fld<void*>(playerManager,0xc)=players;fld<void*>(playerManager,0x10)=players+1;
#endif
    Records rec={&hero,5};fld<void*>(&player,0x38)=&rec;fld<void*>(&source,0x14)=&world;fld<void*>(&source,0x18)=&player;
    fld<void*>(&aim,0)=targetTable;fld<void*>(&use,0)=fld<void*>(&carriedUse,0)=useTable;fld<void*>(&use,0x14)=&readDef;
    targetTable[33]=reinterpret_cast<void*>(&getTarget);targetTable[38]=reinterpret_cast<void*>(&inRange);
    useTable[29]=reinterpret_cast<void*>(&when);useTable[22]=reinterpret_cast<void*>(&className);
#ifndef FABLE_TEST_WITH_ENVIRONMENT_OWNERS
    checkEnvironmentServices();
#elif defined(FABLE_TEST_WITH_ENVIRONMENT_SERVICES)
    setupEnvironmentServiceInputs();
#else
    {
        CCharString criteria("DOOR_OPEN_FAIL");
        EnvironmentInputAccess& menu=*reinterpret_cast<EnvironmentInputAccess*>(&source);
        CHECK(!menu.IsEventGameAction(GAME_ACTION_INTERACT,*reinterpret_cast<CInputEvent*>(&input)));
        CHECK(!NTargeting::IsThingVulnerableToMeleeStrikesFromThing(*reinterpret_cast<CThing*>(&target),*reinterpret_cast<CThing*>(&hero)));
        CHECK(reinterpret_cast<CTCActionUseBase*>(&use)->GetTutorialCategory()==0);
        CHECK(!reinterpret_cast<CTCHero*>(&ctHero)->GiveTutorialForCategory(static_cast<ETutorialCategory>(17),false));
        CHECK(reinterpret_cast<CTCSoundPlayer*>(&sound)->PlayAttachedCriteria(criteria,false,false,false,-1)==77);
        taught=noise=0;
    }
#endif
    for(iteration=0;iteration<131072;++iteration)scenario();
    for(int i=0;i<6;++i)CHECK(expectedCoverage[i]>0);
    printf("131072 optimized interaction scenarios, %u use events, %u expressions, %u conversations, %u tutorials, %u failed-door sounds\n0068dd00_TEST PASS\n",expectedCoverage[1],expectedCoverage[2],expectedCoverage[3],expectedCoverage[4],expectedCoverage[5]);return 0;
}

#include <string.h>
// Controller: CGameEvent::AddData (?AddData@CGameEvent@@QAEXJPBX@Z, landed row 0x009F1760 (its catalog row; self_symbols spells it otherwise)) is no longer defined by the row object; the
//   test links this plain copy of its body.
void CGameEvent::AddData(long count, const void* bytes)
{
    memcpy(Data + EndPos, bytes, count);
    EndPos += static_cast<unsigned char>(count);
}
