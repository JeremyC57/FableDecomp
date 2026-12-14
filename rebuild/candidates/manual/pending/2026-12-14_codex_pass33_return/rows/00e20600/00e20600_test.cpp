#define FABLE_TEST_ESCORT_SPEECH_PASS33
#define FABLE_TEST_TRADER_FACTORY_OWNER
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTSCRIPTEDTHINGBASE_OUTOFLINE_DTOR
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTSCRIPTEDTHINGBASE_OUTOFLINE_CTOR
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTMOVIEBASE_OUTOFLINE_DTOR
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTMOVIEBASE_OUTOFLINE_CTOR
#ifdef FABLE_TEST_SCYTHE_CLEARS
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#define FABLE_RETAIL_STLP_TREE_CLEAR_OUTOFLINE
#endif
#define FABLE_RETAIL_STLP_MAP_CLEAR_DECL_ONLY
#define FABLE_RETAIL_STLP_MAP_INDEX_DECL_ONLY
#define FABLE_TEST_LINK_SUBJECT
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>
#include <new>
struct TraderProbe;
#define private private: friend struct TraderProbe; private
#define protected protected: friend struct TraderProbe; protected
#define FABLE_RETAIL_HAUNTED_RETURN_OWNER_PASS31
// Leaf: ?Main@CTraderToEscort@CQR_EscortTraderScript@NScript@@EAEXXZ
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_PREDICATE_AND_PRIVATE_PASS25
#define FABLE_RETAIL_CPREDICATEBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_CISTHINGALIVE_ORIGINAL_ACCESS
#define FABLE_RETAIL_CSCRIPTTHING_ORIGINAL_ACCESS
#define FABLE_RETAIL_CTIMER_ORIGINAL_ACCESS
#define FABLE_RETAIL_CLEVELSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_CENTITYSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_CBASEOBJECT_ORIGINAL_ACCESS
#define FABLE_RETAIL_CSCRIPTRESOURCE_ORIGINAL_ACCESS
#define FABLE_RETAIL_NSCRIPT
#include "fable_assert.h"
// Header binding correction: NScript expands the conversion and calls GetString at 0x00415D70.
#define FABLE_RETAIL_CDEFSTRING_OUTOFLINE_GETSTRING
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_CONCAT_STRING
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_SUSPENDABLE_PROCESS
#define FABLE_RETAIL_CWIDESCREENMAGICPAUSEENTITIES_FORCEINLINE_CTOR
#define FABLE_RETAIL_ESCORT_TRADER_INIT_PASS29
#define FABLE_RETAIL_CQR_ESCORTTRADERSCRIPT_TRADERTOESCORT
#include "fable_string.h"
#define FABLE_RETAIL_ORCHARD_FARMER_INLINE_VIRTUAL
#include "engine/CCountedPointer.h"
#undef FABLE_RETAIL_ORCHARD_FARMER_INLINE_VIRTUAL
#include "engine/CScriptThing.h"
#include "engine/C3DVector.h"
#include "engine/CRGBColour.h"
#include "stlport/fable_containers.h"
#include "engine/CQ_SunnyvaleMasterData.h"
#define FABLE_RETAIL_ENTITY_INIT_WATCHERS_PASS33
#include "engine/NScript_CQR_EscortTraderScript.h"
template<> CCountedPointer<CEntityScriptBase>::~CCountedPointer();
#include "engine/CIsThingAlive.h"
#include "engine/CPredicate_And.h"
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"
class CScriptGameResourceObjectMovieBase;
template <> CCountedPointer<CScriptGameResourceObjectMovieBase>::~CCountedPointer(); // 0x006E7AB0
#include "engine/CScriptGameResourceObjectMovieBase.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CWideScreenMagicPauseEntities.h"
#include "engine/CTimer.h"
#include "engine/TRetVoid.h"

#include "engine/CScriptDef.h"
#define FABLE_RETAIL_SCRIPT_GETDISTANCEBETWEENTHINGS
#include "engine/fable_script_distance.h"
#include "engine/fable_script_fade.h"
#include "stlport/fable_map.h"
#define FABLE_RETAIL_SCRIPTEDTHING_FOLLOW_ROUTE
#include "engine/EScriptAIPriority.h"
#undef FABLE_RETAIL_SCRIPTEDTHING_FOLLOW_ROUTE
#include "engine/ETextGroupSelectionMethod.h"
#include "engine/EScriptEntityMoveType.h"
#include <stdlib.h> // rand, MSVCR71 0x00BFEB16

extern CGameScriptInterfaceBase* pDSTGame;                                               // 0x0143E8F8
#include "engine/fable_script_def_global.h"
#define SCRIPT_DEF_VARIABLE(member) (pGlobalScriptDef->member)

#ifdef FABLE_TEST_SCYTHE_CLEARS
#define FABLE_RETAIL_SCYTHE_INFO_CUTSCENE_MEMBER_PASS32
#define FABLE_RETAIL_SCYTHE_INFO_PASS30
#include "engine/CQS_ScytheInfoScript.h"
#endif
#include "engine/fable_script_cutscene.h"
#undef private
#undef protected
#ifndef FABLE_TEST_WITH_SCRIPT_PORTS
// Standalone fixture service. In the full family links 004abe90
// supplies this operation and shares the same counted implementation.
inline CScriptThing::CScriptThing(const CScriptThing& other)
    : CBaseClass(other), PImp(other.PImp) {}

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
inline CCharString CScriptThing::GetDataString() const { abort(); }
#endif

void CScriptGameResourceObjectScriptedThingBase::SummonerLightningOrbAttackTarget(const CScriptThing&) { abort(); }
void CScriptGameResourceObjectScriptedThingBase::FireProjectileWeaponAtTarget(const CScriptThing&) { abort(); }
void CScriptGameResourceObjectScriptedThingBase::MoveToThing(const CScriptThing&, float, EScriptEntityMoveType, bool, bool, bool, bool) { abort(); }
void CScriptGameResourceObjectScriptedThingBase::FollowPreCalculatedRoute(const CScriptThing&, EScriptEntityMoveType, bool, bool) { abort(); }

bool CScriptGameResourceObjectScriptedThingBase::IsFollowActionRunning(const CScriptThing&) const { abort(); }
void CScriptGameResourceObjectScriptedThingBase::ClearCommands() { abort(); }
void CScriptGameResourceObjectScriptedThingBase::WaitWhilePerformingTasks() { abort(); }
void CScriptGameResourceObjectScriptedThingBase::AskHeroQuestion(const CScriptThing&, const char*, const CCharString&, const CCharString&,
                                 const CCharString&, bool, bool) { abort(); }
void CScriptGameResourceObjectScriptedThingBase::Converse(const CScriptGameResourceObjectScriptedThingBase&, const char*) { abort(); }
void CScriptGameResourceObjectScriptedThingBase::PerformExpression(const CScriptThing&, const CCharString&) { abort(); }
void CScriptGameResourceObjectScriptedThingBase::PlayAnimation(const CCharString&, bool, bool, bool, bool, bool, bool, bool) { abort(); }
void CScriptGameResourceObjectScriptedThingBase::PlayCombatAnimation(const CCharString&, bool, bool, bool, bool, bool, bool) { abort(); }
void CScriptGameResourceObjectScriptedThingBase::PlayLoopingAnimation(const CCharString&, long, bool, bool, bool, bool, bool, bool, bool) { abort(); }
void CScriptGameResourceObjectScriptedThingBase::ClearAllActions() { abort(); }
void CScriptGameResourceObjectScriptedThingBase::ClearAllActionsIncludingLoopingAnimations() { abort(); }
void CScriptGameResourceObjectScriptedThingBase::MoveToAndPickUpGenericBox(CScriptThing&, EScriptEntityMoveType, bool) { abort(); }
void CScriptGameResourceObjectScriptedThingBase::DropGenericBox() { abort(); }
void CScriptGameResourceObjectScriptedThingBase::UnsheatheWeapons() { abort(); }
bool CScriptGameResourceObjectScriptedThingBase::IsFollowingThing() const { abort(); }
void CScriptGameResourceObjectScriptedThingBase::WaitForEntityToFinishPerformingTasks(const CScriptGameResourceObjectScriptedThingBase&) { abort(); }
void CScriptGameResourceObjectScriptedThingBase::Wait(float) { abort(); }
void CScriptGameResourceObjectScriptedThingBase::Validate() const { abort(); }

typedef NScript::CQR_EscortTraderScript Quest;
typedef NScript::CQ_SunnyvaleMasterData Master;
typedef Quest::CTraderToEscort Trader;
typedef CScriptGameResourceObjectScriptedThingBase Handle;
typedef CScriptGameResourceObjectMovieBase Movie;
typedef NScript::CIsThingAlive Alive;
typedef NScript::CPredicate_And<Alive,Alive> Both;
typedef std::map<CCharString,Handle> Cast;
typedef std::map<CCharString,CCharString> Arguments;
typedef std::_Rb_tree<CCharString,Cast::value_type,std::_Select1st<Cast::value_type>,std::less<CCharString>,std::allocator<Cast::value_type> > Tree;
CGameScriptInterfaceBase* pDSTGame;
CDefPointer<const CScriptDef> pGlobalScriptDef;
C3DVector CScriptThing::NullCoord;
namespace {
template<class T,int N=1> union Image {
    double align;
    unsigned char data[sizeof(T)*N];
    T* ptr(){return reinterpret_cast<T*>(data);}
};
Image<Quest> image;
Image<Master> masterImage;
Image<CScriptDef> definition;
Image<CDefString,3> rewards;
Quest* parent;
Master* master;
Trader* trader;
CScriptThing *hero,*me;
struct Game{void** table;};
void* slots[691];
Quest::CAttackingBandit* activeGuard;
int enemies, laughs, startsFollowing, endsFollowing;
Game game={slots};
unsigned char process[64];
int route,success,wait,health,bonus,prior,initialDoor,back,missing,skip,detect,hit,enabled,dead;
int stopAt,checks,frames,tests,strings,objects,registered,expired,timers[12],remaining,started,attempts,paused;
int inventory,gold,cash,paid,renown,given,removed,face,look,questions,replies,teleports,opened,closed,walking,fade;
int speech,spoken,resetTime,warnings,detached,found,lost,greetings,randomLines,hits,reminders,movies;
int bars,card,objectives,invited,routeLocks,waited,crossed,asked,stage,offers,followed,disabled,waiting,returns;
bool valid,predicate,finished;
const char* text(const CCharString& s){return *reinterpret_cast<const char* const*>(&s);}
bool eq(const CCharString& s,const char* p){return !strcmp(text(s),p);}
const char* keys[]={"REWARD_0","REWARD_1","REWARD_2"};
const char* markers[]={"","FarmRearEntrance","OrchardFarmGoodHSP","OrchardFarmEvilHSP","M_ET_BlackGateHero","M_ET_BlackGateTrader","M_ET_FrontDoorHero","M_ET_FrontDoorTrader","OFFarmhouseDoor","M_TraderExit","REGION_EXIT_POINT"};
struct Actor:CScriptThing{
    int index;CCPPointerInfo info;C3DVector position;
    Actor():info(1,0,0){info.Data=this;}
    virtual const C3DVector& GetPos() const {return position;}
    virtual bool IsAlive() const;
    virtual bool IsOpenDoor() const {assert(index==8);return initialDoor==1 || opened>wait;}
};
Actor* actors;
}
template<class T> static void require(T p){assert(p!=0);}

#ifdef FABLE_TEST_SCYTHE_CLEARS
typedef NScript::CQS_ScytheInfoScript Scythe;
typedef std::_Rb_tree<CCharString,Arguments::value_type,std::_Select1st<Arguments::value_type>,std::less<CCharString>,std::allocator<Arguments::value_type> > ArgTree;
typedef std::_Rb_tree_node<Arguments::value_type> ArgNode;
typedef std::_Rb_tree_node<Cast::value_type> ActorNode;
namespace {
    Scythe* scene;
    Handle *heldActor, *fromGame;
    bool sequence;
    unsigned phase;
    unsigned clears;
    const char* title;
    Image<ArgNode> argStorage;
    Image<ActorNode> actorStorage;
}
template<> inline void Tree::_M_erase(ActorNode* node) {
    assert(phase==7 && clears==1 && node==actorStorage.ptr() && _M_node_count==1);
    ++clears;
}
template<> inline void ArgTree::_M_erase(ArgNode* node) {
    assert(phase==7 && !clears && node==argStorage.ptr() && _M_node_count==1);
    ++clears;
}
#endif
struct TraderProbe{
#ifdef FABLE_TEST_SCYTHE_CLEARS
    static void cutscene(bool asMovie, const char* name) {
        require(&CBaseObject::operator=);
        require(&Tree::_M_erase);
        require(&ArgTree::_M_erase);
        Image<Scythe> image;
        scene=image.ptr();
        *reinterpret_cast<Game**>(image.data+0x40)=&game;
        Cast& characters=*new(&scene->cs_chars) Cast;
        Arguments& names=*new(&scene->cs_args) Arguments;
        names._M_t._M_node_count=1;
        names._M_t._M_header._M_data->_M_parent=argStorage.ptr();
        characters._M_t._M_node_count=1;
        characters._M_t._M_header._M_data->_M_parent=actorStorage.ptr();
        title=name;
        sequence=asMovie;
        phase=clears=0;
        fromGame=0;
        Handle target;
        heldActor=&target;
        int stringBase=strings, objectBase=objects;
        scene->PlayCutscene(CCharString(name),asMovie);
        assert(phase==7 && clears==2 && strings==stringBase && objects==objectBase);
        assert(!names._M_t.size() && !characters._M_t.size());
        assert(!names._M_t._M_header._M_data->_M_parent);
        assert(!characters._M_t._M_header._M_data->_M_parent);
        names.~Arguments();
        characters.~Cast();
        scene=0;
    }
#endif

    static void checkFailure(Trader* entity) {
        const unsigned char* bytes = reinterpret_cast<const unsigned char*>(entity);
        unsigned char initial[sizeof(*entity)];
        memcpy(initial,bytes,sizeof initial);
        entity->Trader::OnPredicateFail();
        entity->OnPredicateFail();
        assert(memcmp(initial,bytes,sizeof initial)==0);
    }
    static void checkFailure(Quest::CAttackingBandit* entity) {
        const unsigned char* bytes = reinterpret_cast<const unsigned char*>(entity);
        unsigned char initial[sizeof(*entity)];
        memcpy(initial,bytes,sizeof initial);
        entity->Quest::CAttackingBandit::OnPredicateFail();
        entity->OnPredicateFail();
        assert(memcmp(initial,bytes,sizeof initial)==0);
    }

    static void attack(Quest::CAttackingBandit* guard, bool already) {
        guard->Screamed = already;
        activeGuard=guard;
        me=&guard->Me;
        guard->Quest::CAttackingBandit::Main();
        assert(guard->Screamed==(already || laughs==1));
        activeGuard=0;
    }
    static void run(){trader->Trader::Main();}
    static void bind(){
        require(&Trader::GetRandomSpeech);require(&CBaseObject::operator=);

    }
    static int id(const CScriptThing& t){return t.PImp.Data?static_cast<Actor*>(t.PImp.Data)->index:0;}
    static CScriptThing* make(CScriptThing* out,int n){
        new(out) CScriptThing;
        if(n){out->PImp.Data=actors+n;out->PImp.Info=&actors[n].info;++out->PImp.Info->RefCount;}
        return out;
    }
};

// Service boundaries for the live parent script factory.
static bool testingParent;
static unsigned createdParents, destroyedParents;
CBaseClassNonCopyable::CBaseClassNonCopyable() {}
CBaseClassNonCopyable::~CBaseClassNonCopyable() {}
CScriptBase::CScriptBase() { assert(testingParent); ++createdParents; }
CScriptBase::~CScriptBase() { assert(testingParent); ++destroyedParents; }
void CScriptBase::RegisterMain() { assert(false); }
void CScriptBase::Init() { assert(false); }
void CScriptBase::Main() { assert(false); }
void CScriptBase::OnPersist(CPersistContext&) { assert(false); }
void Quest::RegisterMain() { assert(false); }
void Quest::Init() { assert(false); }
void Quest::Main() { assert(false); }
void Quest::OnPersist(CPersistContext&) { assert(false); }
CCharString::CCharString() : PStringData(0) { ++strings; }

inline CBaseClass::CBaseClass(){}
inline CBaseClass::~CBaseClass(){}
CBaseObject::CBaseObject():IntelligentPointer(0){++objects;}
inline CBaseObject::CBaseObject(const CBaseObject&):IntelligentPointer(0){++objects;}
inline CBaseObject::~CBaseObject(){assert(--objects>=0);}
inline CBaseObject& CBaseObject::operator=(const CBaseObject& other){
#ifdef FABLE_TEST_SCYTHE_CLEARS
    assert(this==heldActor && &other==fromGame && phase++==3);
    return *this;
#else
    abort();
#endif
}
inline void CBaseObject::Validate() const {abort();}

#ifndef FABLE_TEST_WITH_SCRIPT_PORTS

#endif
inline CScriptThing& CScriptThing::operator=(const CScriptThing& t){PImp.ReleaseData();PImp.Data=t.PImp.Data;PImp.Info=t.PImp.Info;if(PImp.Info)++PImp.Info->RefCount;return *this;}
inline const C3DVector& CScriptThing::GetPos() const{return PImp.IsNull()?NullCoord:PImp->GetPos();}
inline bool CScriptThing::IsOpenDoor() const{return !PImp.IsNull() && PImp->IsOpenDoor();}

inline bool Actor::IsAlive() const {
    int n=index;
    if(activeGuard && n==2)return !missing && frames<8;
    if(n==1)return back==1;
    if(n==8)return initialDoor!=2;
    if(n==10)return !missing;
    return dead==0 && n!=0;
}
inline bool CScriptThing::MsgIsTalkedToBy(const CCharString& k) const{
    assert(this==me && eq(k,"SCRIPT_NAME_HERO"));
    ++asked;
    if(parent->QuestStage==Quest::QUEST_STAGE_NONE)return asked>wait;
    if(parent->QuestStage==Quest::QUEST_STAGE_SETUP && !parent->DoneExpressions)return asked>wait+1;
    return true;
}
inline CCharString::CCharString(const char* k,long n):PStringData(0){assert(n==-1);*reinterpret_cast<const char**>(this)=k;++strings;}
inline CCharString::CCharString(const CCharString& k):PStringData(0){*reinterpret_cast<const char**>(this)=text(k);++strings;}
inline CCharString::~CCharString(){assert(--strings>=0);}
inline const CCharString& CCharString::operator=(const CCharString& k){*reinterpret_cast<const char**>(this)=text(k);return *this;}
inline bool CCharString::operator<(const CCharString&) const {abort();}
inline CCharString CDefString::GetString() const {int n=this-rewards.ptr();assert(n>=0 && n<3);return CCharString(keys[n]);}


bool Alive::operator()() const{return Thing.IsAlive();}
NScript::CPredicateBase* Alive::Clone() const{abort();}
void CEntityScriptBase::SetPredicate(const NScript::CPredicateBase& p){assert(this==trader || this==activeGuard);predicate=p();}
void CEntityScriptBase::Init(){abort();}
void CEntityScriptBase::OnInterrupted(){abort();}
void CEntityScriptBase::OnPredicateFail(){abort();}
void CEntityScriptBase::OnPersist(CPersistContext&){abort();}
CEntityScriptBase::~CEntityScriptBase(){}
typedef Quest::CAttackingBandit Bandit;
void Bandit::Init() { abort(); }

CCharString FABLE_FASTCALL GFIntToCharString(long i) { assert(i==0); return CCharString("0"); }
const CCharString& CCharString::operator+=(const CCharString& s) {
    assert(eq(*this,"SND_MAN_05_NONSPEECH_AMBUSHLAUGH_0") && eq(s,"0"));
    *reinterpret_cast<const char**>(this)="SND_MAN_05_NONSPEECH_AMBUSHLAUGH_00";
    return *this;
}
void Trader::Init(){abort();}

inline CCharString Trader::GetRandomSpeech(){return CCharString("RANDOM");}
inline bool Quest::GetTraderRandomSpeechEnabled(){return enabled && !randomLines;}
inline void Quest::ResetTraderRandomSpeechTime(){++resetTime;}
inline void Quest::ExpressionEnableFollow(const CScriptThing& t,Handle&){
    assert(this==parent && &t==me);++followed;TraderFollowing=true;QuestStage=QUEST_STAGE_HIRED_FOLLOWING;ExpressionDetectedFollow=false;
}
inline void Quest::ExpressionEnableWait(const CScriptThing& t,Handle&){
    assert(this==parent && &t==me);++waiting;TraderFollowing=false;QuestStage=QUEST_STAGE_HIRED_WAITING;ExpressionDetectedWait=false;
}
inline void Quest::ForceDisableFollow(const CScriptThing& t){assert(this==parent && &t==me);ExpressionDetectedFollow=false;++disabled;}
inline void Quest::ForceEnableWait(const CScriptThing& t){assert(this==parent && &t==me);TraderFollowing=false;QuestStage=QUEST_STAGE_HIRED_WAITING;++detached;}
inline Quest::EscortTraderSuccessType Quest::GetSuccessType(const CScriptThing& t){assert(&t==me);return (EscortTraderSuccessType)success;}
inline bool Quest::TravellingWrongPath(){return route==5 || route==6;}
inline bool Quest::InFinalRegion(){return route==0;}
void Handle::FollowThing(const CScriptThing& t, float distance, bool follow){
    assert(activeGuard && enemies==2 && TraderProbe::id(t)==2 && distance==1 && follow && !startsFollowing++);
}
void Handle::StopFollowingThing(const CScriptThing& t){
    assert(activeGuard && &t==hero && startsFollowing && laughs && !endsFollowing++);
}
void Handle::Speak(const CScriptThing&,unsigned long,ETextGroupSelectionMethod,bool,bool,bool){abort();}
void Handle::Speak(const CScriptThing& target,const char* key,ETextGroupSelectionMethod mode,bool a,bool b,bool c){
    assert(&target==hero && mode==GROUP_SELECT_NONE && !a && b && !c && health && paused && valid && !remaining);
    assert(!strncmp(key,"TEXT_QST_053_",13));++speech;remaining=wait;
    if(strstr(key,"SUCCESS_")){
        const char* level[]={"LOW","MEDIUM","HIGH","PERFECT"};assert(success<4 && strstr(key,level[success]));++spoken;
    }
}
bool Handle::IsPerformingScriptTask() const{if(remaining){--remaining;return true;}return false;}
bool Handle::IsValid() const{return valid;}
void Handle::Release(){assert(valid);valid=false;}
CScriptThing Handle::GetScriptThing() const {assert(valid);return *me;}
void Handle::MoveToPosition(const C3DVector& p,float f,EScriptEntityMoveType m,bool a,bool b){
    assert(valid && f==1 && m==ENTITY_MOVE_RUN && !a && b && (p.X==9 || p.X==10));++walking;
}




#ifdef FABLE_TEST_SCYTHE_CLEARS
template<> inline Handle& Cast::operator[](const CCharString& key) {
    assert(this==&scene->cs_chars && eq(key,"HERO") && phase++==2);
    return *heldActor;
}
inline void FABLE_FASTCALL RunCutsceneMacro(const CCharString& key, Cast& set,
        std::map<CCharString,bool>* flags, Arguments* args,bool setup,bool skippable) {
    assert(eq(key,title) && &set==&scene->cs_chars && args==&scene->cs_args);
    assert(!flags && !setup && skippable && phase++==5);
    assert((paused != 0)==sequence);
}
namespace {
CScriptThing& FABLE_FASTCALL sceneHero(Game* g,void*) {
    assert(g==&game && phase++==0);
    return *hero;
}
bool FABLE_FASTCALL sceneStart(Game* g,void*,const CScriptThing& t,Handle& out,EScriptAIPriority p) {
    assert(g==&game && &t==hero && p==4 && phase++==1);
    fromGame=&out;
    return true;
}
void FABLE_FASTCALL camera(Game* g,void*,bool enable) {
    assert(g==&game && !paused && phase++==(enable ? 4u : 6u));
}
}
#else
template<> inline Handle& Cast::operator[](const CCharString&) { abort(); }
template<> inline void Cast::clear() { abort(); }
template<> inline void Arguments::clear(){abort();}
inline void FABLE_FASTCALL RunCutsceneMacro(const CCharString&,Cast&,std::map<CCharString,bool>*,Arguments*,bool,bool){abort();}
#endif
inline bool FABLE_FASTCALL IsDistanceBetweenThingsUnder(const CScriptThing& t,const CScriptThing& other,float r){
    if(activeGuard) {assert(&t==me && &other==hero && r==10);return frames>=4;}
    assert(&t==me && (r==2 || r==3));if(&other==hero)return frames>wait;return ++crossed>wait;
}
inline bool FABLE_FASTCALL IsDistanceBetweenThingsOver(const CScriptThing& t,const CScriptThing& other,float r){
    assert(&t==me && &other==hero && r==5);return asked==1;
}
inline float FABLE_FASTCALL GetDistanceBetweenThings(const CScriptThing& t,const CScriptThing& other){
    if(&t==hero)return route==1?1.f:20.f;
    assert(&other==hero);if(&t==me)return route==1 || route==2?45.f:2.f;
    return (TraderProbe::id(t)==3)==(back!=0)?2.f:5.f;
}
inline void FABLE_FASTCALL FadeOutAndKillEntity(const CScriptThing& t,float f,bool a,bool b){assert(&t==me && f==1 && a && b);++fade;}
#ifndef FABLE_TEST_WITH_TRADER_THREAD
inline bool CEntityScriptBase::IsActiveThreadTerminating() const {assert((this==trader || this==activeGuard) && ++checks<500);return checks==stopAt || !predicate || finished;}
#endif
namespace {
void FABLE_FASTCALL step(Game* g,void*){
    assert(g==&game && ++frames<150);
    if(activeGuard)return;
    for(int i=1;i<12;++i)if(timers[i]>0)--timers[i];
    if(opened)++opened;
    if(frames>1 && parent->QuestStage==Quest::QUEST_STAGE_SETUP && parent->DoneExpressions && !paused)
        parent->ExpressionDetectedFollow=true;
    if(!paused && frames>1){
        if(route==0)finished=parent->TheBlackGateIsClosed || (skip==2 && !parent->RegionChangeDetected);
        if(route==1 || route==2)finished=detached!=0;
        if(route==3)finished=waiting!=0;
        if(route==4)finished=parent->TraderFollowing;
        if(route==5)finished=detached!=0;
        if(route==6 || route==7)finished=parent->TraderDepartedLost || (missing && renown!=0);
        if(route==8 || route==9)finished=found!=0;
        if(route==10 || route==11)finished=parent->TraderFollowing;
        if(route==12)finished=frames>3;
    }
#ifdef FABLE_TEST_WITH_TRADER_THREAD
    process[5]=!predicate || finished;
#endif
}
CScriptThing* FABLE_FASTCALL getHero(Game* g,void*){assert(g==&game);return hero;}
CScriptThing* FABLE_FASTCALL find(Game* g,void*,CScriptThing* out,const CCharString& k){
    assert(g==&game);
    if (activeGuard){assert(eq(k,"TraderToEscort"));return TraderProbe::make(out,2);}
    for(int i=1;i<=9;++i)if(eq(k,markers[i]))return TraderProbe::make(out,i);
    abort();
}
CScriptThing* FABLE_FASTCALL nearest(Game* g,void*,CScriptThing* out,const CScriptThing& t,const CCharString& k){
    assert(g==&game && (&t==me || &t==hero) && eq(k,markers[10]));return TraderProbe::make(out,10);
}
long FABLE_FASTCALL acquire(Game* g,void*){assert(g==&game && ++registered<=(testingParent ? 4 : 2));return registered;}
void FABLE_FASTCALL closeTimer(Game* g,void*,long i){assert(g==&game && i==registered-expired);++expired;}
void FABLE_FASTCALL set(Game* g,void*,long i,long v){assert(g==&game && i>0 && i<12 && v>=0);timers[i]=v;}
long FABLE_FASTCALL get(Game* g,void*,long i){assert(g==&game && i>0 && i<12);return timers[i];}
long FABLE_FASTCALL beginChat(Game* g,void*,const CScriptThing& t,bool a,bool b){
    assert(g==&game && &t==me && !a && !b);invited=0;return 72;
}
void FABLE_FASTCALL invite(Game* g,void*,long i,const CScriptThing& t){assert(g==&game && i==72 && &t==hero && !invited++);}
void FABLE_FASTCALL say(Game* g,void*,long i,const CCharString& k,bool b,const CScriptThing& t,const CScriptThing& other){
    assert(g==&game && i==72 && !b && &t==me && &other==hero && invited);
    const char* s=text(k);
    if(!strcmp(s,"RANDOM"))++randomLines;
    else{
        assert(!strncmp(s,"TEXT_QST_053_",13));
        if(strstr(s,"WARNING"))++warnings;
        if(strstr(s,"_FOUND"))++found;
        if(strstr(s,"_LOST"))++lost;
        if(strstr(s,"_GREETING"))++greetings;
        if(strstr(s,"_HIT"))++hits;
        if(strstr(s,"_REMINDER"))++reminders;
    }
}
void FABLE_FASTCALL begin(Game* g,void*,const CCharString& key,Movie&){assert(g==&game && !*text(key) && !paused);++movies;}
void FABLE_FASTCALL freeze(Game* g,void*,bool b){assert(g==&game && int(b)!=paused);paused=b;}
void FABLE_FASTCALL enemy(Game* g,void*,const CScriptThing& t,const CScriptThing& target) {
    assert(g==&game && activeGuard && &t==me && enemies<2);
    if (!enemies++)assert(&target==hero);else assert(TraderProbe::id(target)==2);
}
unsigned long FABLE_FASTCALL laugh(Game* g,void*,const CScriptThing& t,const CCharString& name) {
    assert(g==&game && activeGuard && &t==me && !laughs++ && eq(name,"SND_MAN_05_NONSPEECH_AMBUSHLAUGH_00"));
    return 0;
}
bool FABLE_FASTCALL start(Game* g,void*,const CScriptThing& t,Handle&,EScriptAIPriority p){
    if(activeGuard) {
        assert(g==&game && &t==me && !valid && int(p)==3);
        if (attempts++<wait)return false;
        return valid=true;
    }
    assert(g==&game && &t==me && !valid && (p==SCRIPT_AI_PRIORITY_HIGHEST || p==SCRIPT_AI_PRIORITY_HIGH));
    if(attempts++<wait)return false;
    attempts=0;++started;return valid=true;
}
float FABLE_FASTCALL life(Game* g,void*,const CScriptThing& t){assert(g==&game && TraderProbe::id(t)==11);return health?31.f:0.f;}
void FABLE_FASTCALL ask(Game* g,void*,const CCharString& q,const CCharString& yes,const CCharString& no,const CCharString& blank,bool flag){
    assert(g==&game && flag && eq(q,"TEXT_QST_053_QUEST_ON_QUESTION") && eq(blank,""));
    assert(eq(yes,"TEXT_OBJECT_HERO_ANSWER_YES") && eq(no,"TEXT_OBJECT_HERO_ANSWER_NO"));++questions;replies=0;
}
long FABLE_FASTCALL reply(Game* g,void*){assert(g==&game && questions);return replies++<wait?-1:questions>wait;}
void FABLE_FASTCALL pay(Game* g,void*,long n){assert(g==&game && n>0);gold+=n;}
void FABLE_FASTCALL traderGold(Game* g,void*,const CScriptThing& t,long n){assert(g==&game && &t==me);cash+=n;}
void FABLE_FASTCALL failure(Game* g,void*,long n){assert(g==&game && n==-5);++renown;}
void FABLE_FASTCALL give(Game* g,void*,const CCharString& k,long n,bool b){assert(g==&game && !b && n==-1 && eq(k,text(parent->BonusObject)));++given;}
void FABLE_FASTCALL take(Game* g,void*,const CScriptThing& t,const CCharString& k){assert(g==&game && &t==me && eq(k,text(parent->BonusObject)));++removed;}
void FABLE_FASTCALL put(Game* g,void*,const CScriptThing& t,const CCharString& k){
    assert(g==&game && &t==me && !inventory++ && (eq(k,keys[0]) || eq(k,keys[1]) || eq(k,keys[2])));
    if(bonus<3)assert(eq(k,keys[bonus]));
}
void FABLE_FASTCALL stopFollowing(Game* g,void*,const CScriptThing& t){assert(g==&game && &t==me);}
void FABLE_FASTCALL allow(Game* g,void*,const CScriptThing& t,bool b){assert(g==&game && &t==me && b);}
CCharString* FABLE_FASTCALL current(Game* g,void*,CCharString* out){assert(g==&game);return new(out) CCharString("ACTIVE");}
void FABLE_FASTCALL acceptCard(Game* g,void*,const CCharString& k,const CCharString& q,bool b){
    assert(g==&game && eq(k,"OBJECT_QUEST_ORCHARD_FARM_ESCORT") && eq(q,"ACTIVE") && b && !card++);
}
void FABLE_FASTCALL objective(Game* g,void*,const CCharString& q,const CCharString& k,const CCharString& a,const CCharString& b){
    assert(g==&game && eq(q,"ACTIVE") && eq(k,"TEXT_QUEST_ORCHARD_FARM_ESCORT_OBJECTIVE_02") && !objectives++);
    assert(eq(a,"OrchardFarm") && eq(b,"Greatwood"));
}
void FABLE_FASTCALL display(Game* g,void*,bool v){assert(g==&game && v && bars);}
long FABLE_FASTCALL bar(Game* g,void*,const CScriptThing& t,const CRGBColour&,const CCharString& k,float scale){
    assert(g==&game && &t==me && eq(k,"HUD_QUEST_ICON_TRADER") && scale==1 && !bars++);return 74;
}
void FABLE_FASTCALL hide(Game* g,void*,long i){assert(g==&game && i==74);}
void FABLE_FASTCALL lock(Game* g,void*,const CCharString& a,const CCharString& b,bool on){
    assert(g==&game && !on && eq(a,"GreatwoodEntrance") && eq(b,"OrchardFarm") && !routeLocks++);
}
void FABLE_FASTCALL openDoor(Game* g,void*,const CScriptThing& t){assert(g==&game && TraderProbe::id(t)==8 && !opened++);}
void FABLE_FASTCALL closeDoor(Game* g,void*,const CScriptThing& t){assert(g==&game && TraderProbe::id(t)==8 && opened && !closed++);}
void FABLE_FASTCALL teleport(Game* g,void*,const CScriptThing& t,const CScriptThing& to,bool b){
    assert(g==&game && !b && TraderProbe::id(to)==(back?4:6)+(&t==me));++teleports;
}
void FABLE_FASTCALL facing(Game* g,void*,const CScriptThing& t,const CScriptThing& other,bool b){
    assert(g==&game && !b && ((&t==me && &other==hero) || (&t==hero && &other==me)));++face;
}
void FABLE_FASTCALL persist(Game* g,void*,const CScriptThing& t,bool b){assert(g==&game && !b && &t==me);}
void FABLE_FASTCALL watch(Game* g,void*,const CScriptThing& t,const CScriptThing& other){assert(g==&game && &t==me && &other==hero);++look;}
int one(int cancel){
    checks=frames=registered=expired=remaining=started=attempts=paused=inventory=gold=cash=paid=renown=given=removed=face=look=0;
    questions=replies=teleports=opened=closed=walking=fade=speech=spoken=resetTime=warnings=detached=found=lost=greetings=0;
    randomLines=hits=reminders=movies=bars=card=objectives=invited=routeLocks=waited=crossed=asked=stage=offers=followed=disabled=waiting=returns=0;
    stopAt=cancel;valid=predicate=finished=false;process[5]=0;
    memset(image.data,0,sizeof(image.data));memset(timers,0,sizeof(timers));
    *reinterpret_cast<Game**>(image.data+0x40)=&game;
    *reinterpret_cast<void**>(image.data+0x2c)=process;
    *reinterpret_cast<long*>(&parent->TraderRandomSpeechTimer)=3;
    *reinterpret_cast<long*>(&parent->TraderHitDetectTimer)=4;
    *reinterpret_cast<long*>(&parent->TraderExpressionDetectTimer)=5;
    timers[5]=detect?0:20;timers[4]=hit==2?20:0;timers[3]=enabled==2?20:0;
    parent->AddedBonusObject=prior!=0;parent->HiredByTrader=route<10;
    parent->TraderHealthBarID=74;parent->TraderHit=hit!=0;
    parent->QuestStage=route==10?Quest::QUEST_STAGE_NONE:route==11?Quest::QUEST_STAGE_SETUP:route==4 || route==7 || route==12?Quest::QUEST_STAGE_HIRED_WAITING:Quest::QUEST_STAGE_HIRED_FOLLOWING;
    parent->TotallyLost=route==7;parent->ExpressionDetectedWait=route==3;
    parent->ExpressionDetectedFollow=route==4 || route==10 || route==11;
    parent->RegionChangeDetected=route==0 || route==5 || route==6 || route==8 || route==9;
    parent->GoneWrongWay=route==6 || route==8 || route==9;
    parent->TheBlackGateIsClosed=route==8;
    parent->TraderDeparted=skip==1;parent->TraderAtDestination=skip==2;
    parent->GreetedHero=prior!=0;parent->TraderIntroDone=prior!=0;parent->DoneExpressions=route==11 && prior;
    parent->AddedQuestInfo=prior!=0;
    master->OrchardFarmTraderEscortCounter=bonus;
    new(&parent->BonusObject) CCharString("PRIOR");
    int live=strings;
    srand(73);
    TraderProbe::run();
    assert(!paused && !objects && strings==live && expired==registered);
    parent->BonusObject.~CCharString();
    for(int i=1;i<11;++i)assert(actors[i].info.RefCount==1);
    if(cancel)assert(checks==cancel);
    else if(dead)assert(!registered && !inventory);
    else{
        assert(inventory==1-prior && predicate);
        if(route==0){
            assert(teleports==2);
            if(back==1)assert(routeLocks==1 && !parent->MissionSucceeded);
            else if(skip!=2 && initialDoor!=2){
                assert(parent->MissionSucceeded && parent->TraderAtDestination && fade==1);
                assert(closed==(initialDoor==0) && walking==1);
                int reward=skip || success==4?0:success;
                assert(gold==10*reward && cash==30-gold && given==(reward==3) && removed==given);
                assert(spoken==(!skip && health && success<4?2:0));
            }
        }
        if(route==1 || route==2)assert(warnings && detached);
        if(route==3)assert(waiting);
        if(route==4)assert(followed);
        if(route==5)assert(lost==2 && parent->GoneWrongWay);
        if(route==6 || route==7)assert(renown && (missing || (fade && parent->TraderDepartedLost)));
        if(route==8 || route==9)assert(found && !parent->GoneWrongWay);
        if(route==10 || route==11){
            assert(parent->TraderFollowing && parent->DoneExpressions && questions==wait+1);
            assert(card==objectives && gold==card*10 && bars==1-prior);
            if(route==10)assert(greetings==1-prior && look);
        }
        if(route==12)assert(!questions && !started);
    }
    ++tests;return checks;
}
}
int main(){
    TraderProbe::bind();require(&CEntityScriptBase::SetPredicate);require(&CEntityScriptBase::IsActiveThreadTerminating);
    require(&CScriptThing::operator=);const CCharString& (CCharString::*assign)(const CCharString&)=&CCharString::operator=;require(assign);require(&CCharString::operator<);
    require(&Quest::GetTraderRandomSpeechEnabled);require(&Quest::ResetTraderRandomSpeechTime);require(&Quest::ExpressionEnableFollow);
    require(&Quest::ExpressionEnableWait);require(&Quest::ForceDisableFollow);require(&Quest::ForceEnableWait);
    require(&Quest::GetSuccessType);require(&Quest::TravellingWrongPath);require(&Quest::InFinalRegion);
    require(&Handle::IsValid);require(&Handle::Release);require(&CDefString::GetString);require(&FadeOutAndKillEntity);
    require(&IsDistanceBetweenThingsUnder);require(&IsDistanceBetweenThingsOver);require(&GetDistanceBetweenThings);
    require(&RunCutsceneMacro);require(&Arguments::clear);
    require(&Cast::clear);require(&Cast::operator[]);
    slots[7]=(void*)step;slots[8]=(void*)start;slots[39]=(void*)reply;slots[70]=(void*)getHero;
    slots[72]=(void*)find;slots[81]=(void*)nearest;
    slots[87]=(void*)acquire;slots[88]=(void*)closeTimer;slots[89]=(void*)set;slots[90]=(void*)get;
    slots[114]=(void*)ask;slots[121]=(void*)give;slots[126]=(void*)pay;slots[161]=(void*)failure;
    slots[230]=(void*)stopFollowing;slots[235]=(void*)allow;slots[264]=(void*)life;
    slots[295]=(void*)acceptCard;slots[296]=(void*)objective;slots[321]=(void*)display;slots[325]=(void*)bar;
    slots[338]=(void*)hide;slots[352]=(void*)stopFollowing;slots[354]=(void*)lock;
    slots[364]=(void*)beginChat;slots[365]=(void*)invite;slots[366]=(void*)say;
    slots[370]=(void*)begin;slots[379]=(void*)freeze;slots[425]=(void*)openDoor;slots[426]=(void*)closeDoor;
    slots[472]=(void*)teleport;slots[475]=(void*)facing;slots[477]=(void*)persist;
    slots[498]=(void*)watch;slots[500]=(void*)stopFollowing;slots[520]=(void*)traderGold;
    slots[585]=(void*)put;slots[586]=(void*)take;slots[655]=(void*)current;
    parent=image.ptr();master=masterImage.ptr();
    *reinterpret_cast<Game**>(image.data+0x40)=&game;
    pDSTGame=reinterpret_cast<CGameScriptInterfaceBase*>(&game);

    testingParent=true;
    const int liveStrings = strings;
    CScriptBase* script = Quest::Alloc(master, *pDSTGame);
    assert(script && createdParents == 1 && destroyedParents == 0);
    assert(registered == 4 && expired == 0 && strings == liveStrings + 18);
    delete script;
    assert(destroyedParents == 1 && expired == 4 && strings == liveStrings);
    testingParent=false;
    puts("00e24c30_TEST PASS allocation, four timer lifetimes and eighteen string lifetimes");
    CScriptDef* def=definition.ptr();*reinterpret_cast<const CScriptDef**>(&pGlobalScriptDef)=def;
    CDefString** f=reinterpret_cast<CDefString**>(&def->EscortTraderRewardObjectPerfect);
    f[0]=rewards.ptr();f[1]=f[2]=f[0]+3;
    def->EscortTraderRewardDownpayment=10;def->EscortTraderRegionExitWait=5;def->EscortTraderRegionExitStop=2;def->EscortTraderRegionExitDist=8;
    def->EscortTraderFollowProximity1=20;def->EscortTraderFollowProximity2=40;def->EscortTraderProximityTimer=12;
    def->EscortTraderHitDetectTimer=9;def->EscortTraderFailureRenown=-5;
    Actor all[13];actors=all;
    for(int i=0;i<13;++i){all[i].index=i;all[i].position.X=float(i);}
    Image<CScriptThing> subject,player;
    hero=TraderProbe::make(player.ptr(),12);CScriptThing* who=TraderProbe::make(subject.ptr(),11);
#ifdef FABLE_TEST_SCYTHE_CLEARS
    slots[8]=(void*)sceneStart;slots[70]=(void*)sceneHero;slots[371]=(void*)camera;
    for(int trial=0;trial<64;++trial) {
        movies=0;
        TraderProbe::cutscene((trial&1)!=0,keys[(trial/2)%3]);
        assert(movies==(trial&1) && !paused);
    }
    puts("00e2a900_TEST PASS 64 Scythe sequences with both map clear owners");
    slots[8]=(void*)start;slots[70]=(void*)getHero;slots[371]=0;
#endif
#ifdef FABLE_TEST_TRADER_FACTORY_OWNER
    for (int variant=0;variant<2;++variant) {
        CScriptDataBase* data=variant ? master : 0;
        CCountedPointer<CEntityScriptBase> allocated=Trader::Alloc(*parent,data,*who);
        Trader* product=static_cast<Trader*>(allocated.Get());
        assert(product && product->GetParentScript()==parent && product->GetMasterData()==data);
        assert(allocated.GetReferenceCount()==1);
        TraderProbe::checkFailure(product);
    }
    puts("00e1e7a0_TEST PASS 2 master data variants");
#endif
    for (int v=0;v<2;++v) {
        CScriptDataBase* data=v ? master : 0;
        CCountedPointer<CEntityScriptBase> held=Bandit::Alloc(*parent,data,*who);
        Bandit* product=static_cast<Bandit*>(held.Get());
        assert(product && product->GetParentScript()==parent && held.GetReferenceCount()==1);
        TraderProbe::checkFailure(product);
    }
    puts("00e1ee00_TEST PASS direct and virtual bandit callbacks");
    puts("00e1e850_TEST PASS direct and virtual trader callbacks");
    puts("00e1ed50_TEST PASS 2 master data variants");
    slots[597]=(void*)enemy;slots[690]=(void*)laugh;
    for (int already=0;already<2;++already)
    for (missing=0;missing<2;++missing)
    for (wait=0;wait<3;++wait)
    for (stopAt=0;stopAt<14;++stopAt) {
        enemies=laughs=startsFollowing=endsFollowing=0;
        attempts=frames=checks=0;
        valid=predicate=finished=false;
        int startStrings=strings, startObjects=objects;
        CCountedPointer<CEntityScriptBase> guard=Bandit::Alloc(*parent,master,*who);
        TraderProbe::attack(static_cast<Bandit*>(guard.Get()),already!=0);
        assert(strings==startStrings && objects==startObjects && actors[2].info.RefCount==1);
        if (stopAt==0) {
            assert(enemies==(missing?0:2) && startsFollowing==!missing);
            assert(laughs==(!already && !missing) && endsFollowing==laughs);
        }
    }
    puts("00e1ee30_TEST PASS 168 entry, retry, lifetime and cancellation scenarios");
    valid=predicate=finished=false;missing=wait=stopAt=0;
    CCountedPointer<CEntityScriptBase> traderOwner = Trader::Alloc(*parent,master,*who);
    trader=static_cast<Trader*>(traderOwner.Get());
    me=reinterpret_cast<CScriptThing*>(reinterpret_cast<char*>(trader)+8);
    {CCharString s(""),t(s);Movie m;}
    for(route=0;route<=12;++route)for(int scenario=0;scenario<(route==0?180:36);++scenario){
        success=scenario%5;wait=(scenario/5)%3;health=scenario%4!=0;bonus=scenario%5;prior=(scenario/3)%2;
        initialDoor=(scenario/7)%2;back=(scenario/15)%3;missing=scenario%3==2;skip=route==0?(scenario/45)%3:0;
        detect=(scenario/2)%2;hit=scenario%3;enabled=(scenario/4)%3;dead=scenario==35;
        int n=one(0);
#ifndef FABLE_TEST_WITH_TRADER_THREAD
        for(int j=1;j<=n;++j)one(j);
#endif
    }
    hero->~CScriptThing();who->~CScriptThing();
    *reinterpret_cast<const CScriptDef**>(&pGlobalScriptDef)=0;
    printf("00e20600_TEST PASS %d trader, dialogue, route and cancellation cases\n",tests);return 0;
}
