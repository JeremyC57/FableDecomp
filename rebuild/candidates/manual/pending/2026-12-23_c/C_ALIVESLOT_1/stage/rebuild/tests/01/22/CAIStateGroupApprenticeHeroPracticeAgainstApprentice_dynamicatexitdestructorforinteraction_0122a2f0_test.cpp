#define FABLE_TEST_LINK_SUBJECT
#include <stdio.h>
#include <stdlib.h>
#define FABLE_RETAIL_CMESSAGEEVENTMANAGER_ORIGINAL_LOCAL
#define FABLE_RETAIL_MINION_GOSSIP_PREDICATES_PASS29
#define FABLE_RETAIL_APPRENTICE_PRACTICE_PASS29
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_DONOR_NAMES_PASS23
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUP_APPRENTICEHERO
#define FABLE_RETAIL_CAISTATEGROUP_APPRENTICEHERO_SCRIPTNAME
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAISTATEGROUPBASE_GOTOBED_WORLD
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEALACTIONS
#define FABLE_RETAIL_CAISTATEGROUPBASE_MOVETOPOSPROXIMITY
#define FABLE_RETAIL_CAISTATEGROUPBASE_INTERACTWITH
#define FABLE_RETAIL_CAIBRAIN
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CWORLD_MESSAGEEVENTMANAGER
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CMESSAGEEVENTMANAGER_FINDRECENT
#define FABLE_RETAIL_CMESSAGEEVENTFILTERS
#define FABLE_RETAIL_CMESSAGEEVENTFILTERS_PAYMENT
#define FABLE_RETAIL_CMESSAGEEVENTFILTERS_TARGETTED_CTOR_DECL
#define FABLE_RETAIL_CMESSAGEEVENT
#define FABLE_RETAIL_FILTER_BIND3_FUNCTION
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/fable_ai_action_enums.h"
#include "engine/CThingAICreature.h"
#include "engine/CAIStateGroup_ApprenticeHero.h"
#include "engine/CAIBrain.h"
#include "engine/CWorld.h"
#include "engine/CMainGameComponent.h"
#include "engine/GFFloatRandom.h"
#include "engine/GFRandom.h"
#include "engine/EMessageEventType.h"
#include "engine/CMessageEventFilters.h"
#include "engine/CMessageEventManager.h"
#include "engine/CFilter_Bind3.h"

// The private destructor thunk is registered with the CRT. Exercise registration
// through the real parent and observe its receiver during normal process exit.
typedef CAIStateGroup_ApprenticeHero Hero;
static CCharString* observed;
static int created, destroyed, reached;
static void verify()
{
    if (!observed || created!=1 || destroyed!=1 || reached!=1) {
        printf("created %d, copied %d, destroyed %d\n",created,reached,destroyed);
        fflush(stdout);
        _exit(2);
    }
    puts("0122a2f0_TEST PASS");
}
inline CCharString::CCharString(const char* str, long)
{
    if (str && !*str) { observed=this; ++created; }
}
inline CCharString::~CCharString()
{
    if (this==observed) ++destroyed;
}
inline const CCharString& CCharString::operator=(const CCharString& value)
{
    if (&value!=observed || !observed || destroyed) exit(3);
    ++reached;
    exit(0);
    return *this;
}
inline CCharString::CCharString(const CCharString& src) : PStringData(0) { if (&src==observed) abort(); }
inline const CCharString& CCharString::operator=(const char*) { abort(); return *this; }

static unsigned long seed;
static unsigned long marker[1024], vectorImage[3];
CThingAICreature* Hero::PracticeOpponent1;
CThingAICreature* Hero::PracticeOpponent2;
long CMainGameComponent::ConstantFPS=30;
inline long CWorld::GetFrame() {return 1;}
#ifndef FABLE_TEST_WITH_APPRENTICE_OWNERS
inline long FABLE_FASTCALL GFROR13(unsigned long) {abort();return 0;}
inline float FABLE_FASTCALL GFFloatRandom(float, unsigned long*) {return 1;}
#endif
inline const C3DVector& CThing::GetPos() const {return *reinterpret_cast<C3DVector*>(vectorImage);}
inline CThingGameObject* Hero::GetObjectWithScriptName(const CCharString&) {return reinterpret_cast<CThingGameObject*>(marker);}
inline unsigned long* CAIStateGroupBase::GetPWorldSeed()const {return &seed;}
inline EAIActionReturn CAIStateGroupBase::AIAction_MoveToPosProximity(EAIActionRepeat,C3DVector,float,bool& reachedFlag,
    EMovementType,bool,bool,bool,const CThing*,bool,float) {reachedFlag=true;return AI_ACTION_FINISHED;}
inline bool CAIStateGroupBase::IsStopping() const {return false;}
inline void CAIStateGroupBase::Terminate(){abort();}
inline EAIActionReturn CAIStateGroupBase::AIAction_DoNothing(){abort();return AI_ACTION_FAILED;}
inline CWorld& CAIStateGroupBase::GetWorld() const {abort();return *reinterpret_cast<CWorld*>(marker);}
inline void CAIStateGroupBase::CreateItem(const CCharString&,const CCharString&){abort();}
inline void CAIStateGroupBase::DestroyItem(const CCharString&){abort();}
inline EAIActionReturn CAIStateGroupBase::AIAction_InteractWith(EAIActionRepeat,CIntelligentPointer<CThingAICreature>,CCharString,int,bool){abort();return AI_ACTION_FAILED;}
inline CMessageEvent* CMessageEventManager::AddMessage(EMessageEventType,unsigned long,const C3DVector&,CThing*,CThing*,float,float,long){abort();return 0;}
inline bool CMessageEventFilter_IsOfType::operator()(const CMessageEvent&) const {abort();return false;}
inline bool CMessageEventFilter_IsOriginatedByThing::operator()(const CMessageEvent&) const {abort();return false;}
inline bool CMessageEventFilter_IsTargettedAtThing::operator()(const CMessageEvent&) const {abort();return false;}
CMessageEventFilter_IsTargettedAtThing::CMessageEventFilter_IsTargettedAtThing(const CThing&) {abort();}   // 0x006AF290, only declared in the row
#ifndef FABLE_TEST_WITH_APPRENTICE_OWNERS
inline CBaseIntelligentPointer::CBaseIntelligentPointer() : PData(0) {}
#endif
inline CBaseIntelligentPointer::~CBaseIntelligentPointer(){}
inline void CBaseIntelligentPointer::SetPItem(CBaseObject*){abort();}
struct Client : Hero {
    template<class T> static void require(T method) { if (!method) abort(); }
    static void dependencies() {
        CBaseIntelligentPointer empty;
        CCharString sample("fixture"), copy(sample);
        require(static_cast<const CCharString& (CCharString::*)(const CCharString&)>(&CCharString::operator=));
        require(static_cast<const CCharString& (CCharString::*)(const char*)>(&CCharString::operator=));
        require(&CWorld::GetFrame);
        require(&GFROR13);
        require(&GFFloatRandom);
        require(&CThing::GetPos);
        require(&Client::GetObjectWithScriptName);
        require(&Client::GetPWorldSeed);
        require(&Client::AIAction_MoveToPosProximity);
        require(&Client::IsStopping);
        require(&Client::Terminate);
        require(&Client::AIAction_DoNothing);
        require(&Client::GetWorld);
        require(&Client::CreateItem);
        require(&Client::DestroyItem);
        require(&Client::AIAction_InteractWith);
        require(&CMessageEventManager::AddMessage);
        require(&CMessageEventFilter_IsOfType::operator());
        require(&CMessageEventFilter_IsOriginatedByThing::operator());
        require(&CMessageEventFilter_IsTargettedAtThing::operator());
        require(&CBaseIntelligentPointer::SetPItem);
    }
    void run() {
        // The second participant is already waiting, so there is no idle loop.
        static unsigned long brain[256];
        brain[6]=reinterpret_cast<unsigned long>(marker);
        PBrain=reinterpret_cast<CAIBrain*>(brain);
        PracticeOpponent2=reinterpret_cast<CThingAICreature*>(marker);
        PracticeAgainstApprentice();
    }
};
int main()
{
    static unsigned long image[sizeof(Client)/sizeof(unsigned long)+1];
    Client::dependencies();
    if (atexit(verify)) return 1;
    reinterpret_cast<Client*>(image)->run();
    return 4;
}
