// Leaf: ?DealWithCreatureGeneration@CQ_HeroSoulsNostroScript@NScript@@QAEXXZ
// Flags: /d2inlT64
// Inline-budget: /d2inlT64 -- keeps the second minion temporary expanded and the retail deleting destructor. Smallest N that matches: 64. The leaf alone matches
//   from T56 (T55: 903 v 960), but T56..T63 emit a 30-byte ??_GCScriptThing where retail 0x004AB170 is 87 bytes; T64 and T65 emit the retail one. T66..T73 and the
//   default T74 do not match (1264 v 960). Measured by wfm2 P2.
#define FABLE_RETAIL_CLEVELSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_SUSPENDABLE_PROCESS
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CRGBCOLOUR_ORIGINAL_COMPLETE_DECLARATIONS_PASS22
#define FABLE_RETAIL_AMBUSH_TRADERS_SPY_INLINES_PASS30
#define FABLE_RETAIL_HANGING_TIMER_INLINES_PASS30
#define FABLE_RETAIL_SCYTHE_INFO_PASS30
#define FABLE_RETAIL_NOSTRO_CREATURE_GENERATION_PASS30
#define FABLE_RETAIL_STLP_VECTOR_DTOR_OUTOFLINE
#include <stdlib.h>
#include "engine/TRetVoid.h"
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/C3DVector.h"
#include "engine/CRGBColour.h"
#include "engine/CScriptThing.h"
#include "stlport/fable_containers.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CQ_HeroSoulsNostroScript.h"

void NScript::CQ_HeroSoulsNostroScript::DealWithCreatureGeneration()
{
    TRetVoid _Fail_Val;
    while (!KickedOffQuestStartScreen) {
        Game.NewScriptFrame();
        if (IsActiveThreadTerminating())
            return _Fail_Val.Return();
    }
    if (IsActiveThreadTerminating())
        return _Fail_Val.Return();
    CScriptThing Generator = Game.GetThingWithScriptName("HS_UndeadGenerator");
    CScriptThing Nostro = Game.CreateCreature("CREATURE_NOSTRO_01", Generator.GetPos(), "Nostro", true);
    Game.DisplayQuestInfo(true);
    Game.AddQuestInfoBarHealth(Nostro, CRGBColour(0, 255, 0), "HUD_QUEST_ICON_UNDEAD_GENERAL", 1.0f);
    std::vector<CScriptThing> Graves;
    Game.GetAllThingsWithScriptName("HSUndeadHere", Graves);
    for (long i = 0; i < 8; ++i) {
        if (IsActiveThreadTerminating())
            return _Fail_Val.Return();
        Game.CreateCreature("CREATURE_UNDEAD_NOSTRO_MINION", Graves[rand() % Graves.size()].GetPos(), "SUMMONED_CREATURE", true);
    }
    if (IsActiveThreadTerminating())
        return _Fail_Val.Return();
    CTimer CreateMoreUndeadDelay;
    while (Nostro.IsAlive()) {
        Game.NewScriptFrame();
        if (IsActiveThreadTerminating())
            return _Fail_Val.Return();
        if (CreateMoreUndeadDelay == 0 && UndeadAlive < 8) {
            if (IsActiveThreadTerminating())
                return _Fail_Val.Return();
            Game.CreateCreature("CREATURE_UNDEAD_NOSTRO_MINION", Graves[rand() % Graves.size()].GetPos(), "SUMMONED_CREATURE", true);
            CreateMoreUndeadDelay = 3;
        }
    }
    if (IsActiveThreadTerminating())
        return _Fail_Val.Return();
}
#include <stdio.h>
#include <string.h>
#include <new>
static int live_strings;
static const char* chars(const CCharString& str) {
    CCharStringData* data;memcpy(&data,&str,sizeof(data));return data?data->Data.PeekData():"";
}
CCharString::CCharString(const char* text,long length) : PStringData(0) {
    if (!text) return;
    if (length<0) length=(long)strlen(text);
    PStringData=(CCharStringData*)malloc(sizeof(CCharStringData));memset(PStringData,0,sizeof(CCharStringData));
    char* copy=(char*)malloc(length+1);memcpy(copy,text,length);copy[length]=0;
    memcpy(PStringData,&copy,sizeof(copy));memcpy((char*)PStringData+4,&length,sizeof(length));
    long one=1;memcpy((char*)PStringData+sizeof(CBasicString<char>),&one,sizeof(one));++live_strings;
}
static long change_references(CCharStringData* p,long delta) {
    char* field=(char*)p+sizeof(CBasicString<char>);long n;memcpy(&n,field,sizeof(n));n+=delta;memcpy(field,&n,sizeof(n));return n;
}
CCharString::CCharString(const CCharString& rhs) : PStringData(rhs.PStringData) { if(PStringData) change_references(PStringData,1); }
CCharString::~CCharString() {
    if (PStringData && change_references(PStringData,-1)==0) { free((void*)PStringData->Data.PeekData());free(PStringData);--live_strings; }
}
const CCharString& CScriptThing::GetName() const { abort(); }
CCharString CScriptThing::GetDefName() const { abort(); }
CCharString CScriptThing::GetDataString() const { abort(); }
void CScriptThing::SetDataString(const CCharString&) { abort(); }
C3DVector CScriptThing::GetFocalPos() const { abort(); }
C3DVector CScriptThing::GetHomePos() const { abort(); }
CCharString CScriptThing::GetCurrentMapName() const { abort(); }
CCharString CScriptThing::GetHomeMapName() const { abort(); }
float CScriptThing::GetAngleXY() const { abort(); }
CThing* CScriptThing::GetPThing() const { abort(); }
FableNScriptUInt64 CScriptThing::GetPThingUniqueID() const { abort(); }
EAIStateGroupType CScriptThing::GetCurrentStateGroupType() const { abort(); }
EScriptAIPriority CScriptThing::GetCurrentScriptPriority() const { abort(); }
bool CScriptThing::IsSneaking() const { abort(); }
bool CScriptThing::IsAwareOfHero() const { abort(); }
bool CScriptThing::MsgIsTriggeredBy(const CCharString&) const { abort(); }
bool CScriptThing::MsgIsKilledBy(const CCharString&) const { abort(); }
CScriptThing CScriptThing::MsgWhoKilledMe() const { abort(); }
bool CScriptThing::MsgIsUsedBy(const CCharString&) const { abort(); }
bool CScriptThing::MsgIsHitBy(const CCharString&) const { abort(); }
bool CScriptThing::MsgIsHitByWithFlourish(const CCharString&) const { abort(); }
bool CScriptThing::MsgIsHitByWithDecapitate(const CCharString&) const { abort(); }
bool CScriptThing::MsgIsHitByWithWeapon(const CCharString&, const CCharString&) const { abort(); }
bool CScriptThing::MsgIsHitByWithProjectileWeapon(const CCharString&, float&) const { abort(); }
CScriptThing CScriptThing::MsgWhoHitMe() const { abort(); }
bool CScriptThing::MsgIsTalkedToBy(const CCharString&) const { abort(); }
CScriptThing CScriptThing::MsgWhoTalkedToMe() const { abort(); }
bool CScriptThing::MsgExpressionPerformedTo(CCharString&) const { abort(); }
CScriptThing CScriptThing::MsgWhoExpressedToMe() const { abort(); }
long CScriptThing::MsgHowLongWasExpressionPerformed() const { abort(); }
bool CScriptThing::MsgIsKnockedOutBy(const CCharString&) const { abort(); }
CScriptThing CScriptThing::MsgWhoKnockedMeOut() const { abort(); }
bool CScriptThing::MsgReceivedMoney(long&) const { abort(); }
bool CScriptThing::MsgIsPresentedWithItem(CCharString&) const { abort(); }
bool CScriptThing::MsgReceivedInventoryItem() const { abort(); }
bool CScriptThing::MsgPerformedSpecialAbility(EHeroAbility) const { abort(); }
bool CScriptThing::MsgPerformedAnySpecialAbility() const { abort(); }
bool CScriptThing::MsgPerformedAnyAggressiveSpecialAbility() const { abort(); }
bool CScriptThing::MsgPerformedAnyNonAggressiveSpecialAbility() const { abort(); }
bool CScriptThing::MsgIsHitBySpecialAbilityFrom(EHeroAbility, const CCharString&) const { abort(); }
bool CScriptThing::MsgIsHitByAnySpecialAbilityFrom(const CCharString&) const { abort(); }
bool CScriptThing::MsgIsHitByAnyAggressiveSpecialAbilityFrom(const CCharString&) const { abort(); }
bool CScriptThing::MsgIsHitByAnyNonAggressiveSpecialAbilityFrom(const CCharString&) const { abort(); }
bool CScriptThing::MsgOpenedChest() const { abort(); }
bool CScriptThing::MsgHitEnemyWithMeleeWeapon() const { abort(); }
bool CScriptThing::MsgHitFriendWithMeleeWeapon() const { abort(); }
bool CScriptThing::MsgHitEnemyWithRangedWeapon() const { abort(); }
bool CScriptThing::MsgHitFriendWithRangedWeapon() const { abort(); }
bool CScriptThing::MsgHitEnemyWithBareHands() const { abort(); }
bool CScriptThing::MsgHitFriendWithBareHands() const { abort(); }
bool CScriptThing::MsgAttackedWithMeleeWeaponWithoutHittingAnything() const { abort(); }
bool CScriptThing::MsgAttackedWithBareHandsWithoutHittingAnything() const { abort(); }
bool CScriptThing::MsgTalkedToAnyone() const { abort(); }
bool CScriptThing::MsgGetThingsKilled(std::vector<unsigned long,std::allocator<unsigned long> >&) const { abort(); }
bool CScriptThing::MsgPerformedFlourish() const { abort(); }
bool CScriptThing::MsgPerformedSuccessfulFlourish() const { abort(); }
bool CScriptThing::MsgOnMoralityChanged(long&) const { abort(); }
bool CScriptThing::MsgOnCutSceneAnimEvent(CCharString&) const { abort(); }
bool CScriptThing::MsgIsKicked() const { abort(); }
bool CScriptThing::IsUnconscious() const { abort(); }
bool CScriptThing::IsUsable() const { abort(); }
bool CScriptThing::IsBeingCarriedBy(const CCharString&) const { abort(); }
bool CScriptThing::IsOpenDoor() const { abort(); }
bool CScriptThing::IsSummonedCreature() const { abort(); }
void CScriptThing::SetAsUsable(bool) { abort(); }
void CScriptThing::SetFriendsWithEverythingFlag(bool) { abort(); }
bool CScriptThing::GetActivationTriggerStatus() const { abort(); }
void CScriptThing::SetActivationTriggerStatus(bool) { abort(); }
void CScriptThing::SetToKillOnLevelUnload(bool) { abort(); }
void CScriptThing::UpdateThingAttachment() { abort(); }
void CScriptThing::IncrementScriptCounter() { abort(); }
void CScriptThing::DecrementScriptCounter() { abort(); }
long CScriptThing::GetScriptCounter() { abort(); }
bool CScriptThing::IsDead() const { abort(); }
bool CScriptThing::IsNull() const { abort(); }
bool CScriptThing::IsEqualTo(const CScriptThing&) const { abort(); }

CGameScriptInterfaceBase* pDSTGame;
CBaseClass::CBaseClass() { }
CBaseClass::~CBaseClass() { }
CScriptThing::CScriptThing() { }
CScriptThing::CScriptThing(const CScriptThing& other) : CBaseClass(other), PImp(other.PImp) { }
C3DVector CScriptThing::NullCoord(0,0,0);
template<> std::vector<CScriptThing>::~vector() {
    for (iterator it=begin();it!=end();++it) it->~CScriptThing();
}

typedef NScript::CQ_HeroSoulsNostroScript Quest;
static Quest* quest;
static long guards,stop_at,wait_frames,ticks,wait_limit,tick_limit;
static long spawned,released,owned,timer_live,failures,cases,events[120],event_count;
static int grave_count,seed;
static bool null_generator,null_nostro;
static const long timers[]={0,1,0,0,-1,0};
static const long undead[]={7,7,8,6,2,1};
static void check(bool ok) {
    if (!ok) {
        if (failures<5) printf("case %ld event %ld guard %ld failed\n",cases,event_count,guards);
        ++failures;
    }
}
static void event(long code) { if(event_count>=120)abort(); events[event_count++]=code; }
bool CScriptBase::IsActiveThreadTerminating() {
    check(this==(CScriptBase*)quest); event(1);return ++guards==stop_at;
}
struct Entity : CScriptThing {
    C3DVector coordinate;
    int role;
    virtual const C3DVector& GetPos() const { event(100+role);return coordinate; }
    virtual bool IsAlive() const { check(role==2);event(2);return ticks<tick_limit; }
};
static Entity generator,boss,grave[4],minion;
static void FABLE_FASTCALL release_entity(void* raw) {
    check(raw==&generator || raw==&boss || raw==&minion || raw==&grave[0] || raw==&grave[1] || raw==&grave[2] || raw==&grave[3]);++released;
}
static void attach(CScriptThing& out,Entity* thing) {
    if (thing) {
        out.PImp.Data=thing;
        out.PImp.Info=new CCPPointerInfo(1,release_entity,thing);
        ++owned;
    }
}
struct GameFixture {
    void** dispatch;
    void frame() const {
        event(3);
        if (!quest->KickedOffQuestStartScreen) {
            if (++wait_frames==wait_limit) quest->KickedOffQuestStartScreen=true;
        } else {
            if(ticks>=tick_limit)abort();
            quest->UndeadAlive=undead[ticks++];
        }
    }
    CScriptThing find(const CCharString& name) const {
        check(!strcmp(chars(name),"HS_UndeadGenerator")); event(4);
        CScriptThing out;attach(out,null_generator?0:&generator);return out;
    }
    CScriptThing create(const CCharString& type,const C3DVector& coord,const CCharString& name,bool active) const {
        CScriptThing out;check(active);
        if(!strcmp(chars(name),"Nostro")) {
            check(!strcmp(chars(type),"CREATURE_NOSTRO_01"));
            check(null_generator?(coord.X==0 && coord.Y==0 && coord.Z==0): &coord==&generator.coordinate);
            event(5);attach(out,null_nostro?0:&boss);
        } else {
            check(!strcmp(chars(name),"SUMMONED_CREATURE") && !strcmp(chars(type),"CREATURE_UNDEAD_NOSTRO_MINION"));
            long index=0;while(index<grave_count && &coord!=&grave[index].coordinate)++index;
            check(index<grave_count);event(200+index);++spawned;attach(out,&minion);
        }
        return out;
    }
    void display(bool value) const { check(value);event(6); }
    long health(const CScriptThing& who,const CRGBColour& color,const CCharString& icon,float scale) const {
        check(who.PImp.Data==(null_nostro?0:&boss));
        check(color.R==0 && color.G==255 && color.B==0 && color.A==255 && scale==1.0f);
        check(!strcmp(chars(icon),"HUD_QUEST_ICON_UNDEAD_GENERAL"));event(7);return 123;
    }
    long find_all(const CCharString& name,std::vector<CScriptThing>& out) const {
        check(!strcmp(chars(name),"HSUndeadHere") && out.size()==0);event(8);
        CScriptThing* start=(CScriptThing*)malloc(grave_count*sizeof(CScriptThing));
        for(int i=0;i<grave_count;i++) {new(start+i) CScriptThing();attach(start[i],&grave[i]);}
        CScriptThing* layout[]={start,start+grave_count,start+grave_count};memcpy(&out,layout,sizeof(layout));
        return grave_count;
    }
    long register_timer() {check(!timer_live);timer_live=1;event(9);return 853;}
    void deregister_timer(long index){check(timer_live==1 && index==853);timer_live=0;event(10);}
    void set_timer(long index,long value){check(timer_live==1 && index==853 && value==3);event(11);}
    long get_timer(long index) const {check(timer_live==1 && index==853);event(12);return timers[ticks-1];}
};
template<class M> static void install(void** table,int slot,M method) {
    typedef char OnePointer[sizeof(method)==sizeof(void*)?1:-1];(void)sizeof(OnePointer);
    memcpy(table+slot,&method,sizeof(method));
}
static int expected[120], expected_count; static unsigned long oracle_rng;
static void expect(int code) {expected[expected_count++]=code;}
static void expect_spawn() {
    oracle_rng=oracle_rng*214013UL+2531011UL;
    int index=((oracle_rng>>16)&32767)%grave_count;
    expect(110+index);expect(200+index);
}
static void oracle() {
    expected_count=0;oracle_rng=seed;
    for(int w=0;w<wait_limit;++w){expect(3);expect(1);}
    expect(1);expect(4);if(!null_generator)expect(101);expect(5);expect(6);expect(7);expect(8);
    for(int i=0;i<8;++i){expect(1);expect_spawn();}
    expect(1);expect(9);
    if(!null_nostro) {
        expect(2);
        for(int t=0;t<tick_limit;++t) {
            expect(3);expect(1);expect(12);
            if(t==0 || t==3 || t==5){expect(1);expect_spawn();expect(11);}
            expect(2);
        }
    }
    expect(1);expect(10);
}
static void run(long stop) {
    static union {double align;unsigned char bytes[sizeof(Quest)];} script;
    memset(script.bytes,0,sizeof(script));memcpy(script.bytes+0x40,&pDSTGame,sizeof(pDSTGame));
    quest=(Quest*)script.bytes;quest->KickedOffQuestStartScreen=(wait_limit==0);
    guards=ticks=wait_frames=spawned=owned=released=event_count=timer_live=0;stop_at=stop;
    srand(seed);++cases;quest->DealWithCreatureGeneration();
    int reached=0,elapsed_guards=0;bool running_timer=false;
    for(;reached<expected_count;++reached) {
        int e=expected[reached];
        if(e==9)running_timer=true;if(e==10)running_timer=false;
        check(reached<event_count && events[reached]==e);
        if(e==1 && ++elapsed_guards==stop){++reached;break;}
    }
    if(running_timer){check(reached<event_count && events[reached]==10);++reached;}
    check(event_count==reached && timer_live==0 && released==owned && live_strings==0);
}
int main() {
    void* table[326]={0};GameFixture game={table};
    install(table,7,&GameFixture::frame);install(table,72,&GameFixture::find);install(table,75,&GameFixture::find_all);
    install(table,87,&GameFixture::register_timer);install(table,88,&GameFixture::deregister_timer);
    install(table,89,&GameFixture::set_timer);install(table,90,&GameFixture::get_timer);
    install(table,91,&GameFixture::create);install(table,321,&GameFixture::display);install(table,325,&GameFixture::health);
    pDSTGame=(CGameScriptInterfaceBase*)&game;generator.role=1;boss.role=2;
    generator.coordinate.X=47;generator.coordinate.Y=18;generator.coordinate.Z=-2;
    for(int i=0;i<4;++i)grave[i].role=10+i;
    for(int variant=0;variant<8;++variant) {
        wait_limit=variant&1?2:0;null_nostro=(variant&2)!=0;null_generator=(variant&4)!=0;
        tick_limit=(variant==0?0:6);grave_count=variant&1?4:1;seed=501+variant;
        oracle();int guard_total=0;
        for(int i=0;i<expected_count;++i)if(expected[i]==1)++guard_total;
        for(int stop=1;stop<=guard_total+1;++stop)run(stop);
    }
    if(failures)return 1;puts("00d89710_TEST PASS");return 0;
}
