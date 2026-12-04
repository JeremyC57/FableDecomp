#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <new>
// Widths and field offsets are checked against the shared engine declarations.
template<class T> static T ReadField(const void* p,unsigned offset) { T x; memcpy(&x,static_cast<const unsigned char*>(p)+offset,sizeof(T));return x; }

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
#include "engine/NEntityEvents_CEventExpressionPerformedTo.h"
#undef private
#undef protected
extern "C" bool __fastcall CallSelected(const CDefinitionManager*,void*,const CCharString&,CDefPointer<const CExpressionDef>*);
#pragma comment(linker, "/alternatename:@CallSelected@16=??$GetDef@VCExpressionDef@@@CDefinitionManager@@QBE_NABVCCharString@@PAV?$CDefPointer@$$CBVCExpressionDef@@@@@Z")


static CDefinitionManager* manager;static const CCharString* query;static CExpressionDef* found;
static CDefPointeeBase* lastRelease;static int lookups,removals;
static void __fastcall Remove(void* self,void*){if(self!=lastRelease)abort();++removals;}
CDefPointer<const CDefClassBase> CDefinitionManager::GetPDefFromInstantiationName(const CCharString& name) const{if(this!=manager || &name!=query)abort();++lookups;CDefPointer<const CDefClassBase> value(NULL_DEF);value.Object=(CDefPointeeBase*)found;if(value.Object)value.Object->AddRef();return value;}
int main(){unsigned long managerStorage[(sizeof(CDefinitionManager)+3)/4];unsigned long objects[2][(sizeof(CExpressionDef)+3)/4];void* methods[2]={0,(void*)&Remove};unsigned long name=0;query=(CCharString*)&name;manager=(CDefinitionManager*)managerStorage;
 for(int state=0;state<12;++state){int in=state%3;bool hit=(state/3)&1;int refs=1+state/6;memset(objects,0,sizeof objects);objects[0][0]=objects[1][0]=(unsigned long)methods;objects[0][1]=refs;objects[1][1]=2;CDefPointeeBase* prior=in==0?0:in==1?(CDefPointeeBase*)objects[0]:(CDefPointeeBase*)objects[1];found=hit?(CExpressionDef*)objects[1]:0;CDefPointeeBase* word=prior;lastRelease=(CDefPointeeBase*)objects[0];removals=lookups=0;
 bool result=CallSelected(manager,0,*query,(CDefPointer<const CExpressionDef>*)&word);if(result!=hit || lookups!=1 || word!=(hit?(CDefPointeeBase*)found:prior) || removals!=int(hit && in==1 && refs==1) || objects[0][1]!=unsigned(refs-int(hit && in==1)) || objects[1][1]!=unsigned(2+int(hit && in!=2)))return 1;
 }puts("00593666_TEST PASS");return 0;}

// Uncalled sibling service and virtual-table boundaries in this production object.
extern "C" void __cdecl UnusedActionBoundary0(){ printf("Unexpected ??0CBaseIntelligentPointer@@QAE@XZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:??0CBaseIntelligentPointer@@QAE@XZ=_UnusedActionBoundary0")
extern "C" void __cdecl UnusedActionBoundary1(){ printf("Unexpected ??0CCharString@@QAE@PBDJ@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:??0CCharString@@QAE@PBDJ@Z=_UnusedActionBoundary1")
extern "C" void __cdecl UnusedActionBoundary2(){ printf("Unexpected ??1CBaseIntelligentPointer@@UAE@XZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:??1CBaseIntelligentPointer@@UAE@XZ=_UnusedActionBoundary2")
extern "C" void __cdecl UnusedActionBoundary3(){ printf("Unexpected ??1CCharString@@QAE@XZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:??1CCharString@@QAE@XZ=_UnusedActionBoundary3")
extern "C" void __cdecl UnusedActionBoundary4(){ printf("Unexpected ??_G?$CIntelligentPointer@VCThingCreatureBase@@@@UAEPAXI@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:??_G?$CIntelligentPointer@VCThingCreatureBase@@@@UAEPAXI@Z=_UnusedActionBoundary4")
extern "C" void __cdecl UnusedActionBoundary5(){ printf("Unexpected ??_GCEventBase@NEntityEvents@@UAEPAXI@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:??_GCEventBase@NEntityEvents@@UAEPAXI@Z=_UnusedActionBoundary5")
extern "C" void __cdecl UnusedActionBoundary6(){ printf("Unexpected ??_GCEventExpressionPerformedTo@NEntityEvents@@UAEPAXI@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:??_GCEventExpressionPerformedTo@NEntityEvents@@UAEPAXI@Z=_UnusedActionBoundary6")
extern "C" void __cdecl UnusedActionBoundary7(){ printf("Unexpected ?AddEvent@CTCEntityEvents@@QAEXPAVCEventBase@NEntityEvents@@@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?AddEvent@CTCEntityEvents@@QAEXPAVCEventBase@NEntityEvents@@@Z=_UnusedActionBoundary7")
extern "C" void __cdecl UnusedActionBoundary8(){ printf("Unexpected ?Get@CGameDefinitionManager@@SIAAV1@XZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?Get@CGameDefinitionManager@@SIAAV1@XZ=_UnusedActionBoundary8")
extern "C" void __cdecl UnusedActionBoundary9(){ printf("Unexpected ?GetLifeTime@CEventBase@NEntityEvents@@UBEJXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?GetLifeTime@CEventBase@NEntityEvents@@UBEJXZ=_UnusedActionBoundary9")
extern "C" void __cdecl UnusedActionBoundary10(){ printf("Unexpected ?GetPDefFromInstantiationName@CDefinitionManager@@QBE?AV?$CDefPointer@$$CBVCDefClassBase@@@@ABVCCharString@@@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?GetPDefFromInstantiationName@CDefinitionManager@@QBE?AV?$CDefPointer@$$CBVCDefClassBase@@@@ABVCCharString@@@Z=_UnusedActionBoundary10")
extern "C" void __cdecl UnusedActionBoundary11(){ printf("Unexpected ?GetPItem@CBaseIntelligentPointer@@QBEPAVCBaseObject@@XZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?GetPItem@CBaseIntelligentPointer@@QBEPAVCBaseObject@@XZ=_UnusedActionBoundary11")
extern "C" void __cdecl UnusedActionBoundary12(){ printf("Unexpected ?GetType@CEventExpressionPerformedTo@NEntityEvents@@UBE?AW4EEventType@2@XZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?GetType@CEventExpressionPerformedTo@NEntityEvents@@UBE?AW4EEventType@2@XZ=_UnusedActionBoundary12")
extern "C" void __cdecl UnusedActionBoundary13(){ printf("Unexpected ?IsReadyToDie@CEventBase@NEntityEvents@@UBE_NXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?IsReadyToDie@CEventBase@NEntityEvents@@UBE_NXZ=_UnusedActionBoundary13")
extern "C" void __cdecl UnusedActionBoundary14(){ printf("Unexpected ?OnAdd@CEventBase@NEntityEvents@@UAEXABVCTCEntityEvents@@@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?OnAdd@CEventBase@NEntityEvents@@UAEXABVCTCEntityEvents@@@Z=_UnusedActionBoundary14")
extern "C" void __cdecl UnusedActionBoundary15(){ printf("Unexpected ?SetPItem@CBaseIntelligentPointer@@QAEXPAVCBaseObject@@@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?SetPItem@CBaseIntelligentPointer@@QAEXPAVCBaseObject@@@Z=_UnusedActionBoundary15")
extern "C" void __cdecl UnusedActionBoundary16(){ printf("Unexpected ?TerminateActionByName@CTCScriptedControl@@QAE_NABVCCharString@@@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?TerminateActionByName@CTCScriptedControl@@QAE_NABVCCharString@@@Z=_UnusedActionBoundary16")