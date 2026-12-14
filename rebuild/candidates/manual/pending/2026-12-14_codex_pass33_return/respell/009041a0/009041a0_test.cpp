#define FABLE_TEST_LINK_SUBJECT
// Leaf: ?StopFollowingThing@CScriptGameResourceObjectScriptedThing@@UAEXABVCScriptThing@@@Z
#define FABLE_RETAIL_SCRIPTEDTHING_STOP_INLINE_SIZE
#define FABLE_RETAIL_STLP_BITSET_TEST_SPEED_BODY
#define FABLE_RETAIL_CVECTORMAP_LOWERBOUND_SPEED_OWNER
#define FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD
#define FABLE_RETAIL_CDEFPOINTER_RELEASE_SELFDELETING_POINTEE
#define FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_RELEASE_ORIGINAL_SCOPES_PASS22
#define FABLE_RETAIL_CTCENTITYEVENTS
#define FABLE_RETAIL_CTCENTITYEVENTS_ADDEVENT
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CTHINGCREATUREBASE_FINISHACTION
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CASUSPENDABLEPROCESS_ACTIVE_PASS27
#define FABLE_RETAIL_SUSPENDABLE_PROCESS
#define FABLE_RETAIL_CTCSCRIPTEDCONTROL_ISACTIONLISTEMPTY
#define FABLE_RETAIL_CTHING_PEEKTC_ORIGINAL_CHAIN
#define FABLE_RETAIL_CACTIONSUMMONERLIGHTNINGATTACKTARGET_PTARGET
// CScriptGameResourceObjectScriptedThing::FollowPreCalculatedRoute at 0x00903F30.
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTSCRIPTEDTHING_VIRTUALS
#define FABLE_RETAIL_SCRIPTEDTHING_ACTION_OWNERS
#define FABLE_RETAIL_CTCSCRIPTEDCONTROL_ISLOCKED
#define FABLE_RETAIL_CTCSCRIPTEDCONTROL_CLEANUPALLACTIONS
#define FABLE_RETAIL_CACTIONMOVETO_CONSTRUCTORS
#define FABLE_RETAIL_CTCSCRIPTEDCONTROL_ACTIONBASE_INLINE_CTOR
#define FABLE_RETAIL_CTCCREATUREMODEMANAGER
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_ORIGINAL_CHAIN
#define FABLE_RETAIL_CVECTORMAP_ORIGINAL_FIND
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_GET_ORIGINAL_CHAIN
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTSCRIPTEDTHING
#define FABLE_RETAIL_SCRIPTEDTHING_FOLLOW_ROUTE
#define FABLE_RETAIL_SCRIPT_MOVE_ENUM
#define FABLE_RETAIL_CTCSCRIPTEDCONTROL_ACTIONBASE
#define FABLE_RETAIL_CTCSCRIPTEDCONTROL_ADD_ACTION
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CScriptGameResourceObjectScriptedThing.h"
#include "engine/NTCScriptedControl_CActionMoveTo.h"
#include "engine/ThingAlive.h"

#include "engine/NTCScriptedControl_CActionTurnToFacePosition.h"
#include "engine/NTCScriptedControl_CActionPickUpGenericBox.h"
#include "engine/NTCScriptedControl_CActionStopScripting.h"
#include "engine/CTCCreatureModeManager.h"
#include "stlport/fable_containers.h"
#include "engine/EAIStateGroupType.h"
#include "engine/CThingAICreature.h"
#include "engine/CMainGameComponent.h"
#include "engine/CASuspendableProcess.h"
#include "engine/NTCScriptedControl_CActionPerformExpression.h"
#include "engine/NTCScriptedControl_CActionWaitForThingToFinishPerformingTasks.h"
#include "engine/NTCScriptedControl_CActionFireProjectileWeapon.h"
#include "engine/NTCScriptedControl_CActionWait.h"
#include "engine/NTCScriptedControl_CActionPlayAnimation.h"
#include "engine/NTCScriptedControl_CActionPlayCombatAnimation.h"
#include "engine/NTCScriptedControl_CActionDropGenericBox.h"
#include "engine/NTCScriptedControl_CActionSummonerLightningAttackTarget.h"
#include "engine/CExpressionDef.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/CTCEntityEvents.h"
#define FABLE_RETAIL_CEVENTEXPRESSIONPERFORMEDTO_GETTERS
#include "engine/NEntityEvents_CEventExpressionPerformedTo.h"

#include <stdio.h>
#include <string.h>

static unsigned long script[16], thing[128], target[8], targetThing[128], control[32], events[16];
static unsigned long manager[(sizeof(CGameDefinitionManager)+3)/4], definition[(sizeof(CExpressionDef)+3)/4];
static unsigned long pairs[4];
static void* slots[76];
static const char* literal;
static bool ownerPresent, targetAlive, foundDef, valid;
static unsigned aliveCalls, thingCalls, terminations, lookups, submissions;
CCharString::CCharString(const char* s, long n) : PStringData(0) { literal=s; valid &= n==-1; }
CCharString::~CCharString() {}
CBaseIntelligentPointer::CBaseIntelligentPointer() : PData(0) {}
CBaseIntelligentPointer::~CBaseIntelligentPointer() {}
CBaseObject* CBaseIntelligentPointer::GetPItem() const {
    if (this==reinterpret_cast<const CBaseIntelligentPointer*>(reinterpret_cast<char*>(script)+0x14))
        return ownerPresent ? reinterpret_cast<CBaseObject*>(thing) : 0;
    return reinterpret_cast<CBaseObject*>(PData);
}
void CBaseIntelligentPointer::SetPItem(CBaseObject* p) { PData=reinterpret_cast<CBaseObjectPointer*>(p); }
bool CTCScriptedControl::TerminateActionByName(const CCharString&) {
    valid &= this==reinterpret_cast<CTCScriptedControl*>(control) && literal && strcmp(literal,"CActionFollowCreature")==0;
    ++terminations; return true;
}
CGameDefinitionManager& __fastcall CGameDefinitionManager::Get() { return *reinterpret_cast<CGameDefinitionManager*>(manager); }
#ifdef CHECK_QUERY_AND_ACTION
CDefPointer<const CDefClassBase> QueryLookup(const CDefinitionManager*, const CCharString&);
int QueryTests();
#endif
#ifdef CHECK_OUTPUT_HANDLE
CDefPointer<const CDefClassBase> HandleLookup(const CDefinitionManager*, const CCharString&);
int HandleTests();
#endif
CDefPointer<const CDefClassBase> CDefinitionManager::GetPDefFromInstantiationName(const CCharString& name) const {
    if (this!=static_cast<CDefinitionManager*>(reinterpret_cast<CGameDefinitionManager*>(manager))) {
#ifdef CHECK_QUERY_AND_ACTION
        return QueryLookup(this,name);
#elif defined(CHECK_OUTPUT_HANDLE)
        return HandleLookup(this,name);
#else
        abort();
#endif
    }
    valid &= this==static_cast<CDefinitionManager*>(reinterpret_cast<CGameDefinitionManager*>(manager)) && literal && strcmp(literal,"EXPRESSION_WAIT")==0;
    ++lookups;
    CDefPointer<const CDefClassBase> result(NULL_DEF);
    if(foundDef) { result.Object=reinterpret_cast<CDefPointeeBase*>(definition); result.Object->AddRef(); }
    return result;
}
void NEntityEvents::CEventBase::OnAdd(const CTCEntityEvents&) {}
long NEntityEvents::CEventBase::GetLifeTime() const {return 0;}
bool NEntityEvents::CEventBase::IsReadyToDie() const {return false;}
NEntityEvents::EEventType NEntityEvents::CEventExpressionPerformedTo::GetType() const {return StatGetType();}
static NEntityEvents::CEventExpressionPerformedTo* submitted;
void CTCEntityEvents::AddEvent(NEntityEvents::CEventBase* event) {
    valid &= this==reinterpret_cast<CTCEntityEvents*>(events); ++submissions;
    submitted=static_cast<NEntityEvents::CEventExpressionPerformedTo*>(event);
    if(!submitted){valid=false;return;}
    valid &= submitted->GetPPerformedBy()==reinterpret_cast<CThingCreatureBase*>(targetThing)
        && submitted->GetPExpressionDef().Get()==(foundDef ? reinterpret_cast<CExpressionDef*>(definition) : 0)
        && submitted->GetDurationInFrames()==0 && submitted->GetExtraData1()==-1 && submitted->GetExtraData2()==-1;
}
static bool __fastcall isAlive(const void* p,void*) {valid &= p==target; ++aliveCalls; return targetAlive;}
static CThing* __fastcall getThing(const void* p,void*) {valid &= p==target; ++thingCalls; return reinterpret_cast<CThing*>(targetThing);}
int main() {
#ifdef CHECK_QUERY_AND_ACTION
    if (QueryTests()) return 1;
#endif
#ifdef CHECK_OUTPUT_HANDLE
    if (HandleTests()) return 1;
#endif
    slots[75]=reinterpret_cast<void*>(&isAlive); slots[11]=reinterpret_cast<void*>(&getThing); target[0]=reinterpret_cast<unsigned long>(slots);
    pairs[0]=0x1f; pairs[1]=reinterpret_cast<unsigned long>(control); pairs[2]=0x42; pairs[3]=reinterpret_cast<unsigned long>(events);
    unsigned cases=0;
    for(unsigned owner=0;owner<3;++owner) for(unsigned live=0;live<2;++live)
    for(unsigned priority=0;priority<6;++priority) for(unsigned hasEvents=0;hasEvents<2;++hasEvents)
    for(unsigned def=0;def<2;++def) {
        ownerPresent=owner!=0; targetAlive=live!=0; foundDef=def!=0; valid=true; submitted=0; literal=0;
        aliveCalls=thingCalls=terminations=lookups=submissions=0; definition[1]=1;
        reinterpret_cast<unsigned char*>(thing)[0x91]=owner==1; thing[0x20/4]=1UL<<31; thing[0x28/4]=hasEvents<<2;
        thing[0x44/4]=reinterpret_cast<unsigned long>(pairs); thing[0x48/4]=reinterpret_cast<unsigned long>(pairs+(hasEvents?4:2));
        thing[0x4c/4]=thing[0x48/4]; control[0x1c/4]=priority;
        reinterpret_cast<CScriptGameResourceObjectScriptedThing*>(script)->CScriptGameResourceObjectScriptedThing::StopFollowingThing(*reinterpret_cast<CScriptThing*>(target));
        const bool active=owner==2 && live; const bool expression=active && priority!=4;
        if(submitted) delete submitted;
        if(!valid || aliveCalls!=(owner==2) || thingCalls!=expression || terminations!=(active && priority==4)
           || lookups!=expression || submissions!=(expression && hasEvents) || definition[1]!=1) {
            printf("FAIL owner=%u live=%u priority=%u events=%u def=%u valid=%u calls=%u/%u/%u/%u/%u ref=%lu\n",owner,live,priority,hasEvents,def,valid,aliveCalls,thingCalls,terminations,lookups,submissions,definition[1]);return 1;
        }
        ++cases;
    }
    printf("009041a0_TEST PASS %u\n",cases);return 0;
}
