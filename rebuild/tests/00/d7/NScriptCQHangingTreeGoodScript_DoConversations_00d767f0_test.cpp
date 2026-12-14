#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <string.h>
#include <new>
#include "fable_compiler.h"
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_SUSPENDABLE_PROCESS
#define FABLE_RETAIL_CQ_HANGINGTREEGOODSCRIPT
#ifdef FABLE_TEST_WITH_ERASE
#define FABLE_RETAIL_STLP_VECTOR_ERASE_RANGE_OUTOFLINE
#endif
#define FABLE_RETAIL_SCRIPTEDTHING_FOLLOW_ROUTE
#include "engine/EScriptAIPriority.h"
#include "engine/TRetVoid.h"
#include "engine/C3DVector.h"
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#define FABLE_RETAIL_CSCRIPTTHING_PROTECTED_NULLSTRING_PASS32
#define FABLE_RETAIL_KRAKEN_THING_MEMBERS_PASS31
#define FABLE_RETAIL_AMBUSH_TRADERS_SPY_INLINES_PASS30
#include "engine/CScriptThing.h"
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CEntityScriptBase.h"
#include "engine/CQ_HangingTreeGoodScript.h"
#include "engine/fable_script_distance.h"
#ifndef FABLE_TEST_WITH_SCRIPT_PORTS
inline bool CScriptThing::MsgIsKilledBy(const CCharString&) const { abort(); }
#endif
// Unused script slots are supplied only in the isolated test.
#ifndef FABLE_TEST_WITH_SCRIPT_SLOTS
inline void CScriptThing::DecrementScriptCounter() { abort(); }
inline bool CScriptThing::GetActivationTriggerStatus() const { abort(); }
inline float CScriptThing::GetAngleXY() const { abort(); }
inline CCharString CScriptThing::GetCurrentMapName() const { abort(); }
#ifndef FABLE_TEST_WITH_SCRIPT_PORTS
inline EScriptAIPriority CScriptThing::GetCurrentScriptPriority() const { abort(); }
#endif
#ifndef FABLE_TEST_WITH_SCRIPT_PORTS
inline EAIStateGroupType CScriptThing::GetCurrentStateGroupType() const { abort(); }
#endif
inline CCharString CScriptThing::GetDefName() const { abort(); }
inline C3DVector CScriptThing::GetFocalPos() const { abort(); }
inline CCharString CScriptThing::GetHomeMapName() const { abort(); }
inline C3DVector CScriptThing::GetHomePos() const { abort(); }
inline const CCharString& CScriptThing::GetName() const { abort(); }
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
inline bool CScriptThing::IsDead() const { abort(); }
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

typedef NScript::CQ_HangingTreeGoodScript Quest;
typedef std::vector<CScriptThing> Guards;
namespace {
union Script {double align; unsigned char data[sizeof(Quest)];} image;
Quest* quest=reinterpret_cast<Quest*>(image.data);
struct Game {void** table;};
void* slots[367];
Game game={slots};
unsigned char thread[64];
int guards,code,state,refresh,waitFrames,delay,mode,stopAt;
int frames,queries,nearest,checks,distances,created,people,lines,removed,rounds,strings,cases;
int from[3],to[3];
char key[3][96];
const char* text(const CCharString& s){return *reinterpret_cast<const char* const*>(&s);}
struct Actor : CScriptThing {
    int index;
    CCPPointerInfo count;
    Actor():count(1,0,0){count.Data=this;}
    virtual bool IsAlive() const {assert(index==5);return mode!=1;}
    virtual CCharString GetDataString() const {assert(index==5);return CCharString("marker");}
};
Actor* actors;
CScriptThing* hero;
void point(CScriptThing& t,int i){
    assert(!t.PImp.Info && i>=1 && i<=5);
    t.PImp.Data=&actors[i];t.PImp.Info=&actors[i].count;++t.PImp.Info->RefCount;
}
int id(const CScriptThing& t){assert(t.PImp.Data);return static_cast<Actor*>(t.PImp.Data)->index;}
}
inline CBaseClass::CBaseClass(){}
inline CBaseClass::~CBaseClass(){}
inline CCharString::CCharString(const char* k,long n):PStringData(0){assert(n==-1);*reinterpret_cast<const char**>(this)=k;++strings;}
inline CCharString::CCharString(const CCharString& x):PStringData(x.PStringData){++strings;}
inline CCharString::~CCharString(){assert(--strings>=0);}
CCharString CScriptThing::NullString("");
#ifndef FABLE_TEST_WITH_SCRIPT_PORTS
inline CScriptThing::CScriptThing(const CScriptThing& x):CBaseClass(x),PImp(x.PImp){}
#endif
#ifndef FABLE_TEST_WITH_THREAD_OWNER
inline bool CScriptBase::IsActiveThreadTerminating(){assert(this==quest && ++checks<32);return checks==stopAt;}
#endif
inline long FABLE_FASTCALL GFCharStringToInt(const CCharString& s){assert(!strcmp(text(s),"marker"));return code;}
inline bool FABLE_FASTCALL AreAllThingsInVectorAlive(const Guards& v){assert(!v.empty());return refresh==0;}
inline bool FABLE_FASTCALL AreAllThingsInVectorDead(const Guards&){return mode==2 || rounds++!=0;}
inline bool FABLE_FASTCALL IsDistanceBetweenThingsUnder(const CScriptThing& a,const CScriptThing& b,float d){
    assert(id(a)==3 && id(b)==5 && d==7.0f);return distances++>=delay;
}
namespace {
void FABLE_FASTCALL step(Game* g,void*){assert(g==&game && ++frames<=8);quest->PartySuccessfullySetUp=frames>=waitFrames;}
CScriptThing* FABLE_FASTCALL getHero(Game* g,void*){assert(g==&game);return hero;}
CScriptThing* FABLE_FASTCALL prisoner(Game* g,void*,CScriptThing* out,const CCharString& k){
    assert(g==&game && !strcmp(text(k),"HTG_Prisoner"));
    new(out) CScriptThing; point(*out,3);return out;
}
CScriptThing* FABLE_FASTCALL marker(Game* g,void*,CScriptThing* out,const CScriptThing& first,const CCharString& k){
    assert(g==&game && id(first)==1 && !strcmp(text(k),"HTG_TalkingPoint"));
    ++nearest;new(out) CScriptThing;if(mode!=3)point(*out,5);return out;
}
long FABLE_FASTCALL group(Game* g,void*,const CCharString& name,Guards& list){
    assert(g==&game && !strcmp(text(name),"HTG_Guard") && list.empty());
    int size=(++queries==1 && refresh)?3:guards;
    for(int i=0;i<size;++i){CScriptThing t;point(t,i?2:1);list.push_back(t);}
    return size;
}
long FABLE_FASTCALL start(Game* g,void*,const CScriptThing& first,bool a,bool b){
    assert(g==&game && id(first)==1 && !a && !b && !created++);return 308;
}
void FABLE_FASTCALL add(Game* g,void*,long handle,const CScriptThing& t){
    assert(g==&game && handle==308 && id(t)==((!people && guards>=2)?2:3));++people;
}
void FABLE_FASTCALL line(Game* g,void*,long handle,const CCharString& k,bool flag,const CScriptThing& a,const CScriptThing& b){
    assert(g==&game && handle==308 && !flag && lines<3 && strlen(text(k))<sizeof key[0]);
    strcpy(key[lines],text(k));from[lines]=id(a);to[lines]=id(b);++lines;
}
void FABLE_FASTCALL removePoint(Game* g,void*,const CScriptThing& t,bool a,bool b){
    assert(g==&game && id(t)==5 && !a && b);++removed;
}
static const char* prefix[]={"","BSJ","DFO","DFT","GW"};
static const char* pairLines[][3]={{"","",""},{"GUARD1_1","GUARD2_1","GUARD1_2"},{"GUARD1_1","PRISONER_1","GUARD1_2"},{"GUARD1_1","GUARD2_1","GUARD1_2"},{"GUARD2_1","GUARD1_1","GUARD2_2"}};
static int pairActors[][6]={{0,0,0,0,0,0},{1,2,2,1,1,2},{1,4,3,1,1,2},{1,2,2,1,1,2},{2,1,1,2,2,1}};

int exercise(int stop){
    ++cases;
    stopAt=stop;
    frames=queries=nearest=checks=distances=created=people=lines=removed=rounds=0;
    quest->PartySuccessfullySetUp=waitFrames==0;
    quest->HTG_State=state;
    quest->DoConversations();
    assert(strings==1 && quest->HTG_State==state);
    for(int n=1;n<=5;++n)assert(actors[n].count.RefCount==(n==4?2:1));
    if(stop){assert(checks==stop);return checks;}
    bool pair=guards>=2;
    bool valid=mode==0 && code>=1 && code<=4;
    assert(created==int(valid) && lines==(valid?(pair && state!=4?3:2):0));
    assert(people==(valid?(pair?2:1):0));
    assert(removed==(mode==0 && !(valid && pair && state==4)?1:0));
    assert(nearest==1+removed && distances==(mode?0:delay+1));
    assert(queries==1+(mode==0 && refresh) && frames==waitFrames+(mode==2?0:1)+(mode?0:delay));
    for(int i=0;i<lines;++i){
        const char* suffix=pair?pairLines[code][i]:(i==0?"GUARDSOLO_1":code==4?"PRISONER_1":"PRISONERSOLO_1");
        char expected[96];sprintf(expected,"TEXT_QST_030_%s_CONVERSATION_%s",prefix[code],suffix);
        assert(!strcmp(key[i],expected));
        assert(from[i]==(pair?pairActors[code][2*i]:(i?3:1)));
        assert(to[i]==(pair?pairActors[code][2*i+1]:(i?1:(code==2 || code==3?4:3))));
    }
    return checks;
}
template<class T> void require(T p){assert(p!=0);}
}
int main(){
    slots[7]=(void*)step;slots[70]=(void*)getHero;slots[72]=(void*)prisoner;slots[75]=(void*)group;
    slots[77]=(void*)marker;slots[108]=(void*)removePoint;slots[364]=(void*)start;slots[365]=(void*)add;slots[366]=(void*)line;
    *reinterpret_cast<Game**>(image.data+0x40)=&game;*reinterpret_cast<void**>(image.data+0x2c)=thread;
    require(&CScriptBase::IsActiveThreadTerminating);require(&GFCharStringToInt);require(&IsDistanceBetweenThingsUnder);
    require(&AreAllThingsInVectorAlive);require(&AreAllThingsInVectorDead);
    {Guards v;v.clear();CCharString a("");CCharString b(a);}
    Actor population[6];actors=population;
    for(int i=1;i<=5;++i)actors[i].index=i;
    CScriptThing target;hero=&target;point(target,4);
    for(guards=1;guards<=3;++guards)for(code=0;code<=5;++code)for(state=3;state<=4;++state)
    for(refresh=0;refresh<2;++refresh)for(mode=0;mode<4;++mode)
    for(waitFrames=0;waitFrames<3;++waitFrames)for(delay=0;delay<3;++delay){
        int n=exercise(0);
        for(int j=1;j<=n;++j) exercise(j);
    }
    printf("00d767f0_TEST PASS %d conversations, marker and termination cases\n",cases);
    return 0;
}
