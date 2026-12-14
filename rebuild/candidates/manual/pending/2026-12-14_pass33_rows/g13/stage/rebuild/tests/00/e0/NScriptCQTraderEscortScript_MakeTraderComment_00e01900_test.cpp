#define FABLE_TEST_LINK_SUBJECT
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <string.h>
#include <new>
#include "engine/C3DVector.h"
#define FABLE_RETAIL_CSCRIPTTHING_PROTECTED_NULLSTRING_PASS32
#define FABLE_RETAIL_CLEVELSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CSCRIPTTHING_IMPLICIT_COPY
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_CONCAT_STRING
#define FABLE_RETAIL_CCHARSTRING_FORCEINLINE_TEXT_EQ
#define FABLE_RETAIL_BEARDY_ORIGINAL_TEXT_COMPARISON_PASS27
#define FABLE_RETAIL_CBASICSTRING_COMPARE_BODY
#define FABLE_RETAIL_CBASICSTRING_TEXT_EQ_COMPARE_ZERO
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#include <string.h>
#include "fable_compiler.h"
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#define FABLE_RETAIL_EMPTY_SCRIPT_THING_CLEANUP_PASS31
#include "engine/CScriptThing.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CTimer.h"
#include "engine/fable_script_def_global.h"
#include "engine/TRet.h"
#include "engine/NScript_CQ_TraderEscortScript.h"


#ifndef FABLE_TEST_WITH_SCRIPT_PORTS
inline bool CScriptThing::MsgIsKilledBy(const CCharString&) const { abort(); }
#endif
// Unused script slots are supplied only in the isolated test.
#ifndef FABLE_TEST_WITH_SCRIPT_SLOTS
inline void CScriptThing::DecrementScriptCounter() { abort(); }
inline bool CScriptThing::GetActivationTriggerStatus() const { abort(); }
inline float CScriptThing::GetAngleXY() const { abort(); }
#ifndef FABLE_TEST_WITH_STRING_OWNERS
inline CCharString CScriptThing::GetCurrentMapName() const { abort(); }
#endif
#ifndef FABLE_TEST_WITH_SCRIPT_PORTS
inline EScriptAIPriority CScriptThing::GetCurrentScriptPriority() const { abort(); }
#endif
#ifndef FABLE_TEST_WITH_SCRIPT_PORTS
inline EAIStateGroupType CScriptThing::GetCurrentStateGroupType() const { abort(); }
#endif
#ifndef FABLE_TEST_WITH_STRING_OWNERS
inline CCharString CScriptThing::GetDefName() const { abort(); }
#endif
inline C3DVector CScriptThing::GetFocalPos() const { abort(); }
#ifndef FABLE_TEST_WITH_STRING_OWNERS
inline CCharString CScriptThing::GetHomeMapName() const { abort(); }
#endif
inline C3DVector CScriptThing::GetHomePos() const { abort(); }
#ifndef FABLE_TEST_WITH_STRING_OWNERS
inline const CCharString& CScriptThing::GetName() const { abort(); }
#endif
#ifndef FABLE_TEST_WITH_SCRIPT_PORTS
inline CThing* CScriptThing::GetPThing() const { abort(); }
#endif
inline FableNScriptUInt64 CScriptThing::GetPThingUniqueID() const { abort(); }
inline long CScriptThing::GetScriptCounter() { abort(); }
inline void CScriptThing::IncrementScriptCounter() { abort(); }
#ifndef FABLE_TEST_WITH_SCRIPT_PORTS
inline bool CScriptThing::IsAwareOfHero() const { abort(); }
#endif
inline bool CScriptThing::IsBeingCarriedBy(const CCharString&) const { abort(); }
#ifndef FABLE_TEST_WITH_SCRIPT_PORTS
#endif
inline bool CScriptThing::IsNull() const { abort(); }
inline bool CScriptThing::IsOpenDoor() const { abort(); }
#ifndef FABLE_TEST_WITH_SCRIPT_PORTS
inline bool CScriptThing::IsSneaking() const { abort(); }
#endif
inline bool CScriptThing::IsSummonedCreature() const { abort(); }
inline bool CScriptThing::IsUnconscious() const { abort(); }
inline bool CScriptThing::IsUsable() const { abort(); }
inline bool CScriptThing::MsgAttackedWithBareHandsWithoutHittingAnything() const { abort(); }
inline bool CScriptThing::MsgAttackedWithMeleeWeaponWithoutHittingAnything() const { abort(); }
inline bool CScriptThing::MsgExpressionPerformedTo(CCharString&) const { abort(); }
inline bool CScriptThing::MsgGetThingsKilled(std::vector<unsigned long,std::allocator<unsigned long> >&) const { abort(); }
inline bool CScriptThing::MsgHitEnemyWithBareHands() const { abort(); }
inline bool CScriptThing::MsgHitEnemyWithMeleeWeapon() const { abort(); }
inline bool CScriptThing::MsgHitEnemyWithRangedWeapon() const { abort(); }
inline bool CScriptThing::MsgHitFriendWithBareHands() const { abort(); }
inline bool CScriptThing::MsgHitFriendWithMeleeWeapon() const { abort(); }
inline bool CScriptThing::MsgHitFriendWithRangedWeapon() const { abort(); }
#ifndef FABLE_TEST_WITH_SCRIPT_PORTS
inline long CScriptThing::MsgHowLongWasExpressionPerformed() const { abort(); }
#endif
inline bool CScriptThing::MsgIsHitByAnyAggressiveSpecialAbilityFrom(const CCharString&) const { abort(); }
inline bool CScriptThing::MsgIsHitByAnyNonAggressiveSpecialAbilityFrom(const CCharString&) const { abort(); }
inline bool CScriptThing::MsgIsHitByWithDecapitate(const CCharString&) const { abort(); }
inline bool CScriptThing::MsgIsHitByWithFlourish(const CCharString&) const { abort(); }
inline bool CScriptThing::MsgIsHitByWithProjectileWeapon(const CCharString&, float&) const { abort(); }
inline bool CScriptThing::MsgIsHitByWithWeapon(const CCharString&, const CCharString&) const { abort(); }
#ifndef FABLE_TEST_WITH_SCRIPT_PORTS
inline bool CScriptThing::MsgIsKicked() const { abort(); }
#endif
inline bool CScriptThing::MsgIsKnockedOutBy(const CCharString&) const { abort(); }
inline bool CScriptThing::MsgIsPresentedWithItem(CCharString&) const { abort(); }
inline bool CScriptThing::MsgIsTriggeredBy(const CCharString&) const { abort(); }
inline bool CScriptThing::MsgIsUsedBy(const CCharString&) const { abort(); }
inline bool CScriptThing::MsgOnCutSceneAnimEvent(CCharString&) const { abort(); }
inline bool CScriptThing::MsgOnMoralityChanged(long&) const { abort(); }
inline bool CScriptThing::MsgOpenedChest() const { abort(); }
#ifndef FABLE_TEST_WITH_SCRIPT_PORTS
inline bool CScriptThing::MsgPerformedAnyAggressiveSpecialAbility() const { abort(); }
#endif
#ifndef FABLE_TEST_WITH_SCRIPT_PORTS
inline bool CScriptThing::MsgPerformedAnyNonAggressiveSpecialAbility() const { abort(); }
#endif
inline bool CScriptThing::MsgPerformedAnySpecialAbility() const { abort(); }
inline bool CScriptThing::MsgPerformedFlourish() const { abort(); }
inline bool CScriptThing::MsgPerformedSpecialAbility(EHeroAbility) const { abort(); }
inline bool CScriptThing::MsgPerformedSuccessfulFlourish() const { abort(); }
inline bool CScriptThing::MsgReceivedInventoryItem() const { abort(); }
inline bool CScriptThing::MsgReceivedMoney(long&) const { abort(); }
inline bool CScriptThing::MsgTalkedToAnyone() const { abort(); }
inline CScriptThing CScriptThing::MsgWhoExpressedToMe() const { abort(); }
inline CScriptThing CScriptThing::MsgWhoHitMe() const { abort(); }
#ifndef FABLE_TEST_WITH_SCRIPT_PORTS
inline CScriptThing CScriptThing::MsgWhoKilledMe() const { abort(); }
#endif
inline CScriptThing CScriptThing::MsgWhoKnockedMeOut() const { abort(); }
inline CScriptThing CScriptThing::MsgWhoTalkedToMe() const { abort(); }
inline void CScriptThing::SetActivationTriggerStatus(bool) { abort(); }
#ifndef FABLE_TEST_WITH_SCRIPT_PORTS
inline void CScriptThing::SetAsUsable(bool) { abort(); }
#endif
inline void CScriptThing::SetDataString(const CCharString&) { abort(); }
inline void CScriptThing::SetFriendsWithEverythingFlag(bool) { abort(); }
#ifndef FABLE_TEST_WITH_SCRIPT_PORTS
inline void CScriptThing::SetToKillOnLevelUnload(bool) { abort(); }
#endif
inline void CScriptThing::UpdateThingAttachment() { abort(); }
#ifndef FABLE_TEST_WITH_SCRIPT_PORTS
inline bool CScriptThing::IsEqualTo(const CScriptThing&) const { abort(); }
#endif
inline bool CScriptThing::MsgIsHitBy(const CCharString &) const { abort(); }
inline bool CScriptThing::MsgIsHitByAnySpecialAbilityFrom(const CCharString &) const { abort(); }
inline bool CScriptThing::MsgIsHitBySpecialAbilityFrom(EHeroAbility, const CCharString &) const { abort(); }
inline bool CScriptThing::MsgIsTalkedToBy(const CCharString &) const { abort(); }
inline const C3DVector& CScriptThing::GetPos() const { abort(); }
#endif

typedef NScript::CQ_TraderEscortScript Quest;
CGameScriptInterfaceBase* pDSTGame;
CDefPointer<const CScriptDef> pGlobalScriptDef;
namespace {
union Memory {double align;unsigned char bytes[sizeof(Quest)];} image;
Quest* script=reinterpret_cast<Quest*>(image.bytes);
union Def {double align;unsigned char bytes[sizeof(CScriptDef)];} cfg;
CScriptDef* settings=reinterpret_cast<CScriptDef*>(cfg.bytes);
struct Game {void** methods;};
void* slots[690];
Game game={slots};
unsigned char thread[64];
int live,checks,cancel,cases;
struct Block {char* value;unsigned char reserve[20];char text[150];};
const char* text(const CCharString& s){
    Block* p=*reinterpret_cast<Block* const*>(&s);
    return p?p->value:"";
}
struct Person : CScriptThing {
    int id;
    bool alive;
    const char* mood;
    CCPPointerInfo count;
    Person():count(1,0,0){count.Data=this;}
    virtual bool IsEqualTo(const CScriptThing& other) const {return this==&other;}
    virtual CCharString GetDataString() const {return CCharString(mood);}
};
Person* actors;
int who(const CScriptThing& t){return t.PImp.Data?static_cast<Person*>(t.PImp.Data)->id:0;}
void set(CScriptThing& t,int n){
    assert(t.PImp.Info==0 && n>=0 && n<6);
    if(n){t.PImp.Data=actors+n;t.PImp.Info=&actors[n].count;++t.PImp.Info->RefCount;}
}
CScriptThing* hero;
int speaker,backup,first,last,type,timer,delay,conversations,center;
int people[3],participants,sound,paused,spoken[5],lines,starts,sets,reads,asked;
bool exists;
char linesText[5][150],candidate[150];
const char* comment;
}
inline CBaseClass::CBaseClass(){}
inline CBaseClass::~CBaseClass(){}
inline CScriptThing::CScriptThing(){}
inline bool CScriptThing::IsAlive() const {return actors[who(*this)].alive;}
inline CCharString::CCharString(const char* value,long length):PStringData(0){
    assert(value && length==-1 && strlen(value)<150);
    if(*value){
        Block* b=new Block; b->value=b->text; strcpy(b->value,value);
        PStringData=reinterpret_cast<CCharStringData*>(b);++live;
    }
}
inline CCharString::CCharString(const CCharString& other):PStringData(0){
    if(*text(other)){
        Block* b=new Block;b->value=b->text;strcpy(b->value,text(other));
        PStringData=reinterpret_cast<CCharStringData*>(b);++live;
    }
}
inline CCharString::~CCharString(){
    if(PStringData){delete reinterpret_cast<Block*>(PStringData);assert(--live>=0);}
}
inline bool CCharString::operator!=(const char* rhs) const {return strcmp(text(*this),rhs)!=0;}
#ifndef FABLE_TEST_WITH_STRING_OWNERS
CCharString CScriptThing::NullString("");
#endif
namespace {
CCharString cat(const char* l,const char* r){
    char buf[150];assert(strlen(l)+strlen(r)<sizeof(buf));strcpy(buf,l);strcat(buf,r);return CCharString(buf);
}
}
inline CCharString FABLE_FASTCALL operator+(const CCharString& a,const CCharString& b){return cat(text(a),text(b));}
inline CCharString FABLE_FASTCALL operator+(const CCharString& a,const char* b){return cat(text(a),b);}
inline CCharString FABLE_FASTCALL operator+(const char* a,const CCharString& b){return cat(a,text(b));}
#ifndef FABLE_TEST_WITH_THREAD_OWNER
inline bool CScriptBase::IsActiveThreadTerminating(){assert(this==script);return ++checks==cancel;}
#endif
namespace {
CScriptThing* FABLE_FASTCALL getHero(Game* g,void*){assert(g==&game);return hero;}
CScriptThing* FABLE_FASTCALL nearest(Game* g,void*,CScriptThing* out,const CScriptThing& from,const CCharString& key){
    assert(g==&game && !strcmp(text(key),"DarkwoodTrader"));++starts;
    new(out) CScriptThing;set(*out,&from==hero?backup:first);return out;
}
CScriptThing* FABLE_FASTCALL furthest(Game* g,void*,CScriptThing* out,const CScriptThing&,const CCharString& key){
    assert(g==&game && !strcmp(text(key),"DarkwoodTrader") && type==2);
    new(out) CScriptThing;set(*out,last);return out;
}
CScriptThing* FABLE_FASTCALL trigger(Game* g,void*,CScriptThing* out,const CCharString& key){
    assert(g==&game && !strcmp(text(key),"RockTrollTrigger"));return new(out) CScriptThing;
}
unsigned long FABLE_FASTCALL roar(Game* g,void*,const CScriptThing&,const CCharString& key){
    assert(g==&game && !strcmp(text(key),"EARTH_TROLL_OFFSCREEN_ROAR") && !sound++);return 31;
}
void FABLE_FASTCALL wait(Game* g,void*,float f){assert(g==&game && sound && f==1 && !paused++);}
void FABLE_FASTCALL update(Game* g,void*,long id,long time){
    assert(g==&game && !id && time==delay && !sets++);timer=time;
}
long FABLE_FASTCALL readTimer(Game* g,void*,long id){assert(g==&game && !id && !reads++);return timer;}
bool FABLE_FASTCALL available(Game* g,void*,const CCharString& key){
    assert(g==&game && !asked++);strcpy(candidate,text(key));return exists;
}
long FABLE_FASTCALL begin(Game* g,void*,const CScriptThing& t,bool a,bool b){
    assert(g==&game && !a && !b && !conversations++);center=who(t);return 37;
}
void FABLE_FASTCALL add(Game* g,void*,long id,const CScriptThing& t){
    assert(g==&game && id==37 && participants<3);people[participants++]=who(t);
}
void FABLE_FASTCALL speak(Game* g,void*,long id,const CCharString& key,bool b,const CScriptThing& t,const CScriptThing& listen){
    assert(g==&game && id==37 && !b && &listen==hero && lines<5);spoken[lines]=who(t);strcpy(linesText[lines++],text(key));
}
void line(int j,int n,const char* tail){
    char expected[150];sprintf(expected,"TEXT_QST_067_%s_%s",actors[n].mood,tail);
    assert(j<lines && spoken[j]==n && !strcmp(expected,linesText[j]));
}
void verify(int initial,bool success){
    int trader=actors[speaker].alive?speaker:backup;
    bool ready=actors[trader].alive && (type==2 || initial<=0);
    assert(success==ready && conversations==int(ready) && sets==int(ready) && timer==(ready?delay:initial));
    assert(reads==(actors[trader].alive && type!=2));
    assert(starts==int(!actors[speaker].alive)+(ready && type!=0));
    assert(sound==(ready && type==2 && !strcmp(comment,"ROCK_TROLL_CLOSE")) && paused==sound);
    if(!ready){assert(!participants && !lines && !asked);return;}
    assert(center==(type==2?speaker:trader) && people[0]==5);
    if(type==2){
        int other=first==last?0:last;
        bool swap=strcmp(actors[first].mood,"SCARED")!=0;
        int a=swap?other:first,b=swap?first:other;
        if(!actors[a].alive){assert(participants==1 && !lines);return;}
        assert(people[1]==a && participants==2+actors[b].alive);
        line(0,trader,comment);line(1,a,"INTRO_RESPONSE_NO");
        if(actors[b].alive){
            assert(lines==5 && people[2]==b);
            line(2,b,"INTRO_RESPONSE_OATH");line(3,a,"INTRO_RESPONSE_BAD_NEWS");
        }else assert(lines==3);
        line(lines-1,trader,"INTRO_RESPONSE_REWARD");
    }else{
        bool request=type==1 && actors[first].alive && first!=trader;
        assert(asked==int(request) && lines==1+(request && exists) && participants==lines);
        line(0,trader,comment);
        if(request){
            char tail[100],key[150];sprintf(tail,"%s_RESPONSE",comment);sprintf(key,"TEXT_QST_067_%s_%s",actors[first].mood,tail);
            assert(!strcmp(candidate,key));if(exists){assert(people[1]==first);line(1,first,tail);}
        }
    }
}
int one(int initial,int stop){
    checks=sets=starts=reads=asked=lines=participants=sound=paused=conversations=0;
    cancel=stop;timer=initial;thread[5]=stop!=0;
    {
        CScriptThing subject;set(subject,speaker);CCharString key(comment);
        bool ok=script->MakeTraderComment(key,subject,static_cast<Quest::ETraderComment>(type));
        assert(who(subject)==speaker && !strcmp(text(key),comment));
        if(!stop)verify(initial,ok);
        else {
#ifndef FABLE_TEST_WITH_THREAD_OWNER
            assert(checks==stop);
#endif
            assert(!ok && !sets && timer==initial);
        }
    }
    assert(!live);
    for(int i=0;i<6;++i)assert(actors[i].count.RefCount==1u+(i==5));
    ++cases;return checks;
}
}
int main(){
    Person population[6];actors=population;
    CScriptThing target;set(target,5);hero=&target;
    {CCharString a("A"),b(a);assert(a!="B");assert(!strcmp(text(a+b),"AA"));assert(!strcmp(text(a+"C"),"AC"));assert(!strcmp(text("D"+a),"DA"));}
    slots[70]=(void*)getHero;slots[72]=(void*)trigger;slots[77]=(void*)nearest;slots[78]=(void*)furthest;
    slots[89]=(void*)update;slots[90]=(void*)readTimer;slots[358]=(void*)available;slots[364]=(void*)begin;
    slots[365]=(void*)add;slots[366]=(void*)speak;slots[376]=(void*)wait;slots[689]=(void*)roar;
    pDSTGame=reinterpret_cast<CGameScriptInterfaceBase*>(&game);
    *reinterpret_cast<Game**>(image.bytes+0x40)=&game;
    *reinterpret_cast<void**>(image.bytes+0x2c)=thread;
    assert(!script->IsActiveThreadTerminating());
    *reinterpret_cast<const CScriptDef**>(&pGlobalScriptDef)=settings;
    for(int j=0;j<6;++j)population[j].id=j;
    population[0].alive=false;population[0].mood="";
    for(int k=0;k<3072;++k){
        for(int i=1;i<=4;++i){population[i].alive=(k&(1<<(i-1)))!=0;population[i].mood=(k&(1<<(i+2)))?"SCARED":"BOLD";}
        speaker=k%17?1:0;type=k%3;backup=k%19?2:0;
        first=k&128?(actors[speaker].alive?speaker:backup):3;last=k&64?first:4;
        exists=(k&512)!=0;comment=(k&256)?"ROCK_TROLL_CLOSE":k%7?"BANTER":"";
        settings->TE_TraderCommentDelay=delay=k%5-1;
        int initial=(k/3)%3;initial=initial==2?7:initial-1;
        int n=one(initial,0);
#ifndef FABLE_TEST_WITH_THREAD_OWNER
        for(int c=1;c<=n;++c)one(initial,c);
#else
        if(!actors[speaker].alive || type==2 || initial>0 || type==1)one(initial,1);
#endif
    }
    *reinterpret_cast<const CScriptDef**>(&pGlobalScriptDef)=0;
    printf("00e01900_TEST PASS %d dialogue, timing and cancellation cases\n",cases);return 0;
}
