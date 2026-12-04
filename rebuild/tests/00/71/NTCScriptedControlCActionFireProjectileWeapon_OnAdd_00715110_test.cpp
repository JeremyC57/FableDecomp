#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <new>
// Widths and field offsets are checked against the shared engine declarations.
template<class T> static T ReadField(const void* p,unsigned offset) { T x; memcpy(&x,static_cast<const unsigned char*>(p)+offset,sizeof(T));return x; }

#define FABLE_RETAIL_CTCSCRIPTEDCONTROL_CREATURE
#define FABLE_RETAIL_CTCCARRYING
#define FABLE_RETAIL_CTCWEAPON
#define FABLE_RETAIL_CTCWEAPON_LOADING
#define FABLE_RETAIL_CCREATUREACTION_RELOADMISSILEWEAPON
#define FABLE_RETAIL_CCREATUREACTION_AIMMISSILEWEAPON
#define FABLE_RETAIL_CCREATUREACTION_FIREMISSILEWEAPON
#define FABLE_RETAIL_CCOUNTEDPOINTER_CALLED_CTOR
#define FABLE_RETAIL_STLP_LIST_PUSHBACK_DECL_PASS26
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
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCOMBATACTIONBASE_MELEE
#define FABLE_RETAIL_CCREATUREACTION_UNSHEATHEWEAPONS
#define FABLE_RETAIL_CSUBTITLEDMESSAGE_PASS29
#define FABLE_RETAIL_SUBTITLED_MESSAGE_PASS29
#define FABLE_RETAIL_SUBTITLE_GETMESSAGES_PASS30
#define FABLE_RETAIL_CDEFPOINTER_RELEASE_SELFDELETING_POINTEE
#define FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_RELEASE_ORIGINAL_SCOPES_PASS22
#define FABLE_RETAIL_CTCENTITYEVENTS
#define FABLE_RETAIL_CTCENTITYEVENTS_ADDEVENT
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_NAME_BODY
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_NAME_ORIGINAL_PASS26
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
#include "engine/fable_ai_action_enums.h"
#include "engine/CCombatActionBase.h"
#include "engine/EUnsheatheWeaponType.h"
#include "engine/CCreatureAction_UnsheatheWeapons.h"
#include "engine/NTCScriptedControl_CActionDoCreatureAction.h"
#include "engine/NTCScriptedControl_CActionTalkToThing.h"
#include "engine/CExpressionDef.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/CTCEntityEvents.h"
#include "engine/NEntityEvents_CEventExpressionPerformedTo.h"
#include "engine/CTCCarrying.h"
#include "engine/CTCWeapon.h"
#include "engine/CCreatureAction_ReloadMissileWeapon.h"
#include "engine/CCreatureAction_AimMissileWeapon.h"
#include "engine/CCreatureAction_FireMissileWeapon.h"
#undef private
#undef protected
extern "C" void __fastcall CallSelected(NTCScriptedControl::CActionFireProjectileWeapon*,void*);
#pragma comment(linker, "/alternatename:@CallSelected@8=?OnAdd@CActionFireProjectileWeapon@NTCScriptedControl@@UAEXXZ")


typedef NTCScriptedControl::CActionFireProjectileWeapon Action;
typedef CCountedPointer<CCreatureActionBase> ActionPtr;
typedef std::pair<ETCInterfaceType,CTCBase*> ComponentEntry;
template<class T> struct Slot {union{double alignment;unsigned char b[sizeof(T)];};T* get(){return reinterpret_cast<T*>(b);}};
static Slot<Action> action;
static Slot<CTCScriptedControl> script;
static Slot<CThingCreatureBase> creature;
static Slot<CThing> weapon,target;
static Slot<CTCCarrying> carrying;
static Slot<CTCWeapon> component;
static ComponentEntry carryingMap[2],weaponMap[2];
static void* targetVtable[76];
static int state,liveQueries,targetQueries,carryingCalls,projectileQueries,loadedQueries,queued,freed,constructed;
static int kinds[3];static void* objects[3];
static void put(void* dst,unsigned off,const void* value){memcpy((char*)dst+off,&value,4);}
static bool __fastcall TargetAlive(CScriptThing* self,void*){if((void*)self!=action.b+0xc || liveQueries++)abort();return state!=5;}
static CThing* __fastcall TargetThing(CScriptThing* self,void*){if((void*)self!=action.b+0xc || !liveQueries || targetQueries++)abort();return target.get();}
CThing* CTCCarrying::GetThingInPrimarySlot() const {if(this!=carrying.get() || carryingCalls++)abort();return state==1?0:weapon.get();}
bool CTCWeapon::IsProjectileWeapon() const {if(this!=component.get() || projectileQueries++)abort();return state!=4;}
bool CTCWeapon::IsProjectileWeaponLoaded() const {if(this!=component.get() || loadedQueries++)abort();return state==6;}
static void* construct(void* p,const CThingCreatureBase& who,int kind){if(&who!=creature.get() || !liveQueries || !p || constructed>=3 || queued!=constructed)abort();kinds[constructed]=kind;objects[constructed++]=p;return p;}
extern "C" void* __fastcall Reload(CCreatureAction_ReloadMissileWeapon* p,void*,CThingCreatureBase& who){return construct(p,who,1);}
extern "C" void* __fastcall Aim(CCreatureAction_AimMissileWeapon* p,void*,CThingCreatureBase& who){return construct(p,who,2);}
extern "C" void* __fastcall Fire(CCreatureAction_FireMissileWeapon* p,void*,CThingCreatureBase& who,const CThing* aim){if(aim!=target.get())abort();return construct(p,who,3);}
#pragma comment(linker,"/alternatename:??0CCreatureAction_ReloadMissileWeapon@@QAE@AAVCThingCreatureBase@@@Z=@Reload@12")
#pragma comment(linker,"/alternatename:??0CCreatureAction_AimMissileWeapon@@QAE@AAVCThingCreatureBase@@@Z=@Aim@12")
#pragma comment(linker,"/alternatename:??0CCreatureAction_FireMissileWeapon@@QAE@AAVCThingCreatureBase@@PBVCThing@@@Z=@Fire@16")
static void __fastcall Release(void* object){if(freed>=queued || object!=objects[freed])abort();++freed;::operator delete(object);}
extern "C" ActionPtr* __fastcall Wrap(ActionPtr* ptr,void*,CCreatureActionBase* value){
 if(!value || !constructed || objects[constructed-1]!=value)abort();put(ptr,0,value);put(ptr,4,new CCPPointerInfo(1,Release,value));return ptr;
}
#pragma comment(linker,"/alternatename:??0?$CCountedPointer@VCCreatureActionBase@@@@QAE@PAVCCreatureActionBase@@@Z=@Wrap@12")
extern "C" void __fastcall Enqueue(std::list<ActionPtr>* self,void*,const ActionPtr& ptr){
 if((void*)self!=action.b+0x18 || queued>=constructed || ReadField<void*>(&ptr,0)!=objects[queued] || ReadField<CCPPointerInfo*>(&ptr,4)->RefCount!=1 || freed!=queued)abort();++queued;
}
#pragma comment(linker,"/alternatename:?push_back@?$list@V?$CCountedPointer@VCCreatureActionBase@@@@V?$allocator@V?$CCountedPointer@VCCreatureActionBase@@@@@std@@@std@@QAEXABV?$CCountedPointer@VCCreatureActionBase@@@@@Z=@Enqueue@12")
static void map(void* obj,ComponentEntry* entry,int id,void* part){
 entry[0].first=(ETCInterfaceType)id;entry[0].second=(CTCBase*)part;
 put(obj,0x44,entry);put(obj,0x48,entry+1);put(obj,0x4c,entry+1);
}
int main(){put(action.b,4,script.get());put(script.b,4,creature.get());targetVtable[75]=(void*)&TargetAlive;targetVtable[11]=(void*)&TargetThing;put(action.b,0xc,targetVtable);
 for(state=0;state<8;++state){liveQueries=targetQueries=carryingCalls=projectileQueries=loadedQueries=queued=freed=constructed=0;
 memset(creature.b,0,sizeof creature.b);memset(weapon.b,0,sizeof weapon.b);
 if(state){creature.b[0x28]=0x40;map(creature.b,carryingMap,0x46,carrying.get());}
 if(state==2)weapon.b[0x91]=1;
 if(state>=4){weapon.b[0x29]=1;map(weapon.b,weaponMap,0x48,component.get());}
 CallSelected(action.get(),0);int want=state==6?2:state==7?3:0;
 if(liveQueries!=1 || targetQueries!=int(want!=0) || carryingCalls!=int(state!=0) || projectileQueries!=int(state>=4) || loadedQueries!=int(state>=5) || queued!=want || freed!=want || constructed!=want)return 1;
 for(int i=0;i<want;++i)if(kinds[i]!=i+4-want)return 2;
 }puts("00715110_TEST PASS");return 0;}

// Uncalled sibling service and virtual-table boundaries in this production object.
extern "C" void __cdecl UnusedActionBoundary0(){ printf("Unexpected ?GetThingInPrimarySlot@CTCCarrying@@QBEPAVCThing@@XZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?GetThingInPrimarySlot@CTCCarrying@@QBEPAVCThing@@XZ=_UnusedActionBoundary0")
extern "C" void __cdecl UnusedActionBoundary1(){ printf("Unexpected ?IsProjectileWeapon@CTCWeapon@@QBE_NXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?IsProjectileWeapon@CTCWeapon@@QBE_NXZ=_UnusedActionBoundary1")
extern "C" void __cdecl UnusedActionBoundary2(){ printf("Unexpected ?IsProjectileWeaponLoaded@CTCWeapon@@QBE_NXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?IsProjectileWeaponLoaded@CTCWeapon@@QBE_NXZ=_UnusedActionBoundary2")