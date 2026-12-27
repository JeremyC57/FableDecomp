#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <new>
// Widths and field offsets are checked against the shared engine declarations.
template<class T> static T ReadField(const void* p,unsigned offset) { T x; memcpy(&x,static_cast<const unsigned char*>(p)+offset,sizeof(T));return x; }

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
#undef private
#undef protected
extern "C" CScriptGameResourceObjectScriptedThing* __fastcall CallSelected(CScriptGameResourceObjectScriptedThing*,void*,CGameScriptInterface&,CThing&,long,EScriptAIPriority);
#pragma comment(linker, "/alternatename:@CallSelected@24=??0CScriptGameResourceObjectScriptedThing@@QAE@AAVCGameScriptInterface@@AAVCThing@@JW4EScriptAIPriority@@@Z")


typedef CScriptGameResourceObjectScriptedThing Resource;
template<class T> struct Slot {union {double align;unsigned char b[sizeof(T)];}; T* get(){return reinterpret_cast<T*>(b);}};
static Slot<Resource> resource;
static Slot<CThingCreatureBase> owner;
static Slot<CThing> target;
static Slot<CTCScriptedControl> control;
static Slot<CScriptThing> watched;
static Slot<CCharString> strings[3];
static std::pair<ETCInterfaceType,CTCBase*> entries[2];
static void* witnesses[76];
static int state,seenAlive,seenTarget,seenCtor,seenQueue,seenClear,seenFinish,seenParent,seenBase,seenConvert;
static void* pending;
static bool live(){return state%3==2;}
static bool receiverAlive(){return (state&4)!=0;}
static bool opt(int bit){return (state&(1<<bit))!=0;}
static void store(void* object,unsigned offset,void* v){memcpy((char*)object+offset,&v,4);}
static void word(void* object,unsigned offset,long v){memcpy((char*)object+offset,&v,4);}
static bool __fastcall IsAlive(const CScriptThing* self,void*){if(self!=watched.get() || !live())abort();++seenAlive;return receiverAlive();}
static CThing* __fastcall GetTarget(const CScriptThing* self,void*){if(self!=watched.get() || !live())abort();++seenTarget;return target.get();}
CBaseObject* CBaseIntelligentPointer::GetPItem() const {if((const void*)this!=resource.b+0x14)abort();++seenParent;return (CBaseObject*)owner.get();}
static void reset(){
 memset(resource.b,0,sizeof resource.b);memset(owner.b,0,sizeof owner.b); memset(target.b,0,sizeof target.b);memset(control.b,0,sizeof control.b);
 seenAlive=seenTarget=seenCtor=seenQueue=seenClear=seenFinish=seenParent=seenBase=seenConvert=0;pending=0;
 witnesses[75]=(void*)&IsAlive;witnesses[11]=(void*)&GetTarget;store(watched.b,0,witnesses);
 entries[0].first=(ETCInterfaceType)0x1f;entries[0].second=(CTCBase*)control.get();
 store(owner.b,0x44,entries);store(owner.b,0x48,entries+1);store(owner.b,0x4c,entries+1);word(owner.b,0x20,1UL<<31);
 owner.b[0x91]=state%3==1;word(owner.b,0x6c,opt(3)?8:0);word(target.b,0x6c,opt(3)?4:0);word(resource.b,0x24,state+12);
}
static void* constructed(void* p){if(!p || pending || seenQueue)abort();++seenCtor;pending=p;return p;}

static unsigned char iface;
static CBaseObject* assigned;
extern "C" void* __fastcall ObjectStart(CBaseObject* self,void*){if((void*)self!=resource.b || seenBase++)abort();return self;}
#pragma comment(linker,"/alternatename:??0CBaseObject@@IAE@XZ=@ObjectStart@8")
CBaseIntelligentPointer::CBaseIntelligentPointer():PData(0){if((void*)this!=resource.b+0x14 || !seenBase)abort();++seenCtor;}
void CBaseIntelligentPointer::SetPItem(CBaseObject* p){if((void*)this!=resource.b+0x14 || !seenCtor || seenTarget++)abort();assigned=p;}

static Slot<CTCCreatureModeManager> modes;static void* modeObject[3];static void* modeSlots[2];
void CTCScriptedControl::SetLocked(Resource& ref,EScriptAIPriority priority){if(this!=control.get() || &ref!=resource.get() || int(priority)!=state%6 || assigned!=(CBaseObject*)owner.get() || seenQueue++)abort();}
CTCCreatureModeManager::CModeBase& CTCCreatureModeManager::GetCurrentMode() const{if(this!=modes.get() || !seenQueue || seenAlive++)abort();return *reinterpret_cast<CTCCreatureModeManager::CModeBase*>(modeObject);}
static long __fastcall Type(void* self,void*){if(self!=modeObject || !seenAlive)abort();return state%4==3?7:3;}
void CTCCreatureModeManager::RemoveMode(unsigned long id){if(this!=modes.get() || id!=7 || seenFinish++)abort();}

int main(){for(state=0;state<24;++state){reset();word(owner.b,0x24,opt(0)?0x20000:0);entries[1].first=(ETCInterfaceType)0x31;entries[1].second=(CTCBase*)modes.get();store(owner.b,0x48,entries+2);store(owner.b,0x4c,entries+2);modeObject[0]=modeSlots;modeSlots[1]=(void*)&Type;
 if(CallSelected(resource.get(),0,*reinterpret_cast<CGameScriptInterface*>(&iface),*owner.get(),state-9,(EScriptAIPriority)(state%6))!=resource.get() || seenBase!=1 || seenCtor!=1 || seenTarget!=1 || seenQueue!=1 || seenAlive!=int(opt(0)) || seenFinish!=int(state%4==3) || ReadField<void*>(resource.b,0x10)!=&iface || ReadField<unsigned char>(resource.b,0x20) || ReadField<long>(resource.b,0x1c)!=state-9 || ReadField<long>(resource.b,0x24))return 1;}puts("009039d0_TEST PASS");return 0;}

// Uncalled sibling service and virtual-table boundaries in this production object.
extern "C" void __cdecl UnusedActionBoundary0(){ printf("Unexpected ??0CActionDoCreatureAction@NTCScriptedControl@@QAE@ABVCCreatureActionBase@@@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:??0CActionDoCreatureAction@NTCScriptedControl@@QAE@ABVCCreatureActionBase@@@Z=_UnusedActionBoundary0")
extern "C" void __cdecl UnusedActionBoundary1(){ printf("Unexpected ??0CActionFireProjectileWeapon@NTCScriptedControl@@QAE@ABVCThing@@@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:??0CActionFireProjectileWeapon@NTCScriptedControl@@QAE@ABVCThing@@@Z=_UnusedActionBoundary1")
extern "C" void __cdecl UnusedActionBoundary2(){ printf("Unexpected ??0CActionPerformExpression@NTCScriptedControl@@QAE@PAVCThing@@ABVCCharString@@JJ@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:??0CActionPerformExpression@NTCScriptedControl@@QAE@PAVCThing@@ABVCCharString@@JJ@Z=_UnusedActionBoundary2")
extern "C" void __cdecl UnusedActionBoundary3(){ printf("Unexpected ??0CActionPlayAnimation@NTCScriptedControl@@QAE@ABVCCharString@@_N1J1J11111@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:??0CActionPlayAnimation@NTCScriptedControl@@QAE@ABVCCharString@@_N1J1J11111@Z=_UnusedActionBoundary3")
extern "C" void __cdecl UnusedActionBoundary4(){ printf("Unexpected ??0CActionPlayCombatAnimation@NTCScriptedControl@@QAE@ABVCCharString@@_N1111@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:??0CActionPlayCombatAnimation@NTCScriptedControl@@QAE@ABVCCharString@@_N1111@Z=_UnusedActionBoundary4")
extern "C" void __cdecl UnusedActionBoundary5(){ printf("Unexpected ??0CActionSummonerLightningAttackTarget@NTCScriptedControl@@QAE@ABVCThing@@@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:??0CActionSummonerLightningAttackTarget@NTCScriptedControl@@QAE@ABVCThing@@@Z=_UnusedActionBoundary5")
extern "C" void __cdecl UnusedActionBoundary6(){ printf("Unexpected ??0CActionTalkToThing@NTCScriptedControl@@QAE@AAVCThing@@KPBDW4ETextGroupSelectionMethod@@_N33@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:??0CActionTalkToThing@NTCScriptedControl@@QAE@AAVCThing@@KPBDW4ETextGroupSelectionMethod@@_N33@Z=_UnusedActionBoundary6")
extern "C" void __cdecl UnusedActionBoundary7(){ printf("Unexpected ??0CActionTalkToThing@NTCScriptedControl@@QAE@AAVCThing@@PBD1ABVCCharString@@22_N3@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:??0CActionTalkToThing@NTCScriptedControl@@QAE@AAVCThing@@PBD1ABVCCharString@@22_N3@Z=_UnusedActionBoundary7")
extern "C" void __cdecl UnusedActionBoundary8(){ printf("Unexpected ??0CActionTalkToThing@NTCScriptedControl@@QAE@AAVCThing@@PBD1W4ETextGroupSelectionMethod@@_N33@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:??0CActionTalkToThing@NTCScriptedControl@@QAE@AAVCThing@@PBD1W4ETextGroupSelectionMethod@@_N33@Z=_UnusedActionBoundary8")
extern "C" void __cdecl UnusedActionBoundary9(){ printf("Unexpected ??0CBaseClassNonCopyable@@IAE@XZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:??0CBaseClassNonCopyable@@IAE@XZ=_UnusedActionBoundary9")
extern "C" void __cdecl UnusedActionBoundary10(){ printf("Unexpected ??0CBaseIntelligentPointer@@QAE@XZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:??0CBaseIntelligentPointer@@QAE@XZ=_UnusedActionBoundary10")
extern "C" void __cdecl UnusedActionBoundary11(){ printf("Unexpected ??0CCharString@@QAE@PBDJ@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:??0CCharString@@QAE@PBDJ@Z=_UnusedActionBoundary11")
extern "C" void __cdecl UnusedActionBoundary12(){ printf("Unexpected ??0CCreatureAction_UnsheatheWeapons@@QAE@AAVCThingCreatureBase@@@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:??0CCreatureAction_UnsheatheWeapons@@QAE@AAVCThingCreatureBase@@@Z=_UnusedActionBoundary12")
extern "C" void __cdecl UnusedActionBoundary13(){ printf("Unexpected ??1CActionBase@CTCScriptedControl@@UAE@XZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:??1CActionBase@CTCScriptedControl@@UAE@XZ=_UnusedActionBoundary13")
extern "C" void __cdecl UnusedActionBoundary14(){ printf("Unexpected ??1CActionDropGenericBox@NTCScriptedControl@@UAE@XZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:??1CActionDropGenericBox@NTCScriptedControl@@UAE@XZ=_UnusedActionBoundary14")
extern "C" void __cdecl UnusedActionBoundary15(){ printf("Unexpected ??1CBaseClass@@UAE@XZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:??1CBaseClass@@UAE@XZ=_UnusedActionBoundary15")
extern "C" void __cdecl UnusedActionBoundary16(){ printf("Unexpected ??1CBaseIntelligentPointer@@UAE@XZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:??1CBaseIntelligentPointer@@UAE@XZ=_UnusedActionBoundary16")
extern "C" void __cdecl UnusedActionBoundary17(){ printf("Unexpected ??1CBaseObject@@MAE@XZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:??1CBaseObject@@MAE@XZ=_UnusedActionBoundary17")
extern "C" void __cdecl UnusedActionBoundary18(){ printf("Unexpected ??1CCharString@@QAE@XZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:??1CCharString@@QAE@XZ=_UnusedActionBoundary18")
extern "C" void __cdecl UnusedActionBoundary19(){ printf("Unexpected ??1CCombatActionBase@@UAE@XZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:??1CCombatActionBase@@UAE@XZ=_UnusedActionBoundary19")
extern "C" void __cdecl UnusedActionBoundary20(){ printf("Unexpected ??_G?$CIntelligentPointer@VCThing@@@@UAEPAXI@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:??_G?$CIntelligentPointer@VCThing@@@@UAEPAXI@Z=_UnusedActionBoundary20")
extern "C" void __cdecl UnusedActionBoundary21(){ printf("Unexpected ??_GCActionDropGenericBox@NTCScriptedControl@@UAEPAXI@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:??_GCActionDropGenericBox@NTCScriptedControl@@UAEPAXI@Z=_UnusedActionBoundary21")
extern "C" void __cdecl UnusedActionBoundary22(){ printf("Unexpected ??_GCActionStopScripting@NTCScriptedControl@@UAEPAXI@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:??_GCActionStopScripting@NTCScriptedControl@@UAEPAXI@Z=_UnusedActionBoundary22")
extern "C" void __cdecl UnusedActionBoundary23(){ printf("Unexpected ??_GCActionWait@NTCScriptedControl@@UAEPAXI@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:??_GCActionWait@NTCScriptedControl@@UAEPAXI@Z=_UnusedActionBoundary23")
extern "C" void __cdecl UnusedActionBoundary24(){ printf("Unexpected ??_GCActionWaitForThingToFinishPerformingTasks@NTCScriptedControl@@UAEPAXI@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:??_GCActionWaitForThingToFinishPerformingTasks@NTCScriptedControl@@UAEPAXI@Z=_UnusedActionBoundary24")
extern "C" void __cdecl UnusedActionBoundary25(){ printf("Unexpected ??_GCScriptGameResourceObjectBase@@UAEPAXI@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:??_GCScriptGameResourceObjectBase@@UAEPAXI@Z=_UnusedActionBoundary25")
extern "C" void __cdecl UnusedActionBoundary26(){ printf("Unexpected ??_GCScriptGameResourceObjectScriptedThing@@UAEPAXI@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:??_GCScriptGameResourceObjectScriptedThing@@UAEPAXI@Z=_UnusedActionBoundary26")
extern "C" void __cdecl UnusedActionBoundary27(){ printf("Unexpected ??_GCScriptGameResourceObjectScriptedThingBase@@UAEPAXI@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:??_GCScriptGameResourceObjectScriptedThingBase@@UAEPAXI@Z=_UnusedActionBoundary27")
extern "C" void __cdecl UnusedActionBoundary28(){ printf("Unexpected ??_GCScriptThing@@UAEPAXI@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:??_GCScriptThing@@UAEPAXI@Z=_UnusedActionBoundary28")
extern "C" void __cdecl UnusedActionBoundary29(){ printf("Unexpected ?AddAction@CTCScriptedControl@@QAEXPAVCActionBase@1@@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?AddAction@CTCScriptedControl@@QAEXPAVCActionBase@1@@Z=_UnusedActionBoundary29")
extern "C" void __cdecl UnusedActionBoundary30(){ printf("Unexpected ?AskHeroQuestion@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCScriptThing@@PBDABVCCharString@@22_N3@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?AskHeroQuestion@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCScriptThing@@PBDABVCCharString@@22_N3@Z=_UnusedActionBoundary30")
extern "C" void __cdecl UnusedActionBoundary31(){ printf("Unexpected ?CleanupAllActions@CTCScriptedControl@@QAEXXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?CleanupAllActions@CTCScriptedControl@@QAEXXZ=_UnusedActionBoundary31")
extern "C" void __cdecl UnusedActionBoundary32(){ printf("Unexpected ?ClearAllActions@CScriptGameResourceObjectScriptedThing@@UAEXXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?ClearAllActions@CScriptGameResourceObjectScriptedThing@@UAEXXZ=_UnusedActionBoundary32")
extern "C" void __cdecl UnusedActionBoundary33(){ printf("Unexpected ?ClearAllActions@CScriptGameResourceObjectScriptedThingBase@@UAEXXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?ClearAllActions@CScriptGameResourceObjectScriptedThingBase@@UAEXXZ=_UnusedActionBoundary33")
extern "C" void __cdecl UnusedActionBoundary34(){ printf("Unexpected ?ClearAllActionsIncludingLoopingAnimations@CScriptGameResourceObjectScriptedThing@@UAEXXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?ClearAllActionsIncludingLoopingAnimations@CScriptGameResourceObjectScriptedThing@@UAEXXZ=_UnusedActionBoundary34")
extern "C" void __cdecl UnusedActionBoundary35(){ printf("Unexpected ?ClearAllActionsIncludingLoopingAnimations@CScriptGameResourceObjectScriptedThingBase@@UAEXXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?ClearAllActionsIncludingLoopingAnimations@CScriptGameResourceObjectScriptedThingBase@@UAEXXZ=_UnusedActionBoundary35")
extern "C" void __cdecl UnusedActionBoundary36(){ printf("Unexpected ?ClearCommands@CScriptGameResourceObjectScriptedThingBase@@UAEXXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?ClearCommands@CScriptGameResourceObjectScriptedThingBase@@UAEXXZ=_UnusedActionBoundary36")
extern "C" void __cdecl UnusedActionBoundary37(){ printf("Unexpected ?ClearLocked@CTCScriptedControl@@QAEXXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?ClearLocked@CTCScriptedControl@@QAEXXZ=_UnusedActionBoundary37")
extern "C" void __cdecl UnusedActionBoundary38(){ printf("Unexpected ?Converse@CScriptGameResourceObjectScriptedThing@@UAEXABVCScriptGameResourceObjectScriptedThingBase@@PBD@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?Converse@CScriptGameResourceObjectScriptedThing@@UAEXABVCScriptGameResourceObjectScriptedThingBase@@PBD@Z=_UnusedActionBoundary38")
extern "C" void __cdecl UnusedActionBoundary39(){ printf("Unexpected ?Converse@CScriptGameResourceObjectScriptedThingBase@@UAEXABV1@PBD@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?Converse@CScriptGameResourceObjectScriptedThingBase@@UAEXABV1@PBD@Z=_UnusedActionBoundary39")
extern "C" void __cdecl UnusedActionBoundary40(){ printf("Unexpected ?ConvertSecondsToWF@CMainGameComponent@@SIJM@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?ConvertSecondsToWF@CMainGameComponent@@SIJM@Z=_UnusedActionBoundary40")
extern "C" void __cdecl UnusedActionBoundary41(){ printf("Unexpected ?DecrementScriptCounter@CScriptThing@@UAEXXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?DecrementScriptCounter@CScriptThing@@UAEXXZ=_UnusedActionBoundary41")
extern "C" void __cdecl UnusedActionBoundary42(){ printf("Unexpected ?DropGenericBox@CScriptGameResourceObjectScriptedThingBase@@UAEXXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?DropGenericBox@CScriptGameResourceObjectScriptedThingBase@@UAEXXZ=_UnusedActionBoundary42")
extern "C" void __cdecl UnusedActionBoundary43(){ printf("Unexpected ?FinishCurrentAction@CThingCreatureBase@@QAEXXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?FinishCurrentAction@CThingCreatureBase@@QAEXXZ=_UnusedActionBoundary43")
extern "C" void __cdecl UnusedActionBoundary44(){ printf("Unexpected ?FireProjectileWeaponAtTarget@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCScriptThing@@@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?FireProjectileWeaponAtTarget@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCScriptThing@@@Z=_UnusedActionBoundary44")
extern "C" void __cdecl UnusedActionBoundary45(){ printf("Unexpected ?FollowPreCalculatedRoute@CScriptGameResourceObjectScriptedThing@@UAEXABVCScriptThing@@W4EScriptEntityMoveType@@_N2@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?FollowPreCalculatedRoute@CScriptGameResourceObjectScriptedThing@@UAEXABVCScriptThing@@W4EScriptEntityMoveType@@_N2@Z=_UnusedActionBoundary45")
extern "C" void __cdecl UnusedActionBoundary46(){ printf("Unexpected ?FollowPreCalculatedRoute@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCScriptThing@@W4EScriptEntityMoveType@@_N2@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?FollowPreCalculatedRoute@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCScriptThing@@W4EScriptEntityMoveType@@_N2@Z=_UnusedActionBoundary46")
extern "C" void __cdecl UnusedActionBoundary47(){ printf("Unexpected ?FollowThing@CScriptGameResourceObjectScriptedThing@@UAEXABVCScriptThing@@M_N@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?FollowThing@CScriptGameResourceObjectScriptedThing@@UAEXABVCScriptThing@@M_N@Z=_UnusedActionBoundary47")
extern "C" void __cdecl UnusedActionBoundary48(){ printf("Unexpected ?FollowThing@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCScriptThing@@M_N@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?FollowThing@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCScriptThing@@M_N@Z=_UnusedActionBoundary48")
extern "C" void __cdecl UnusedActionBoundary49(){ printf("Unexpected ?GetActionName@CActionDropGenericBox@NTCScriptedControl@@UBE?AVCCharString@@XZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?GetActionName@CActionDropGenericBox@NTCScriptedControl@@UBE?AVCCharString@@XZ=_UnusedActionBoundary49")
extern "C" void __cdecl UnusedActionBoundary50(){ printf("Unexpected ?GetActionName@CActionStopScripting@NTCScriptedControl@@UBE?AVCCharString@@XZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?GetActionName@CActionStopScripting@NTCScriptedControl@@UBE?AVCCharString@@XZ=_UnusedActionBoundary50")
extern "C" void __cdecl UnusedActionBoundary51(){ printf("Unexpected ?GetActionName@CActionWait@NTCScriptedControl@@UBE?AVCCharString@@XZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?GetActionName@CActionWait@NTCScriptedControl@@UBE?AVCCharString@@XZ=_UnusedActionBoundary51")
extern "C" void __cdecl UnusedActionBoundary52(){ printf("Unexpected ?GetActionName@CActionWaitForThingToFinishPerformingTasks@NTCScriptedControl@@UBE?AVCCharString@@XZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?GetActionName@CActionWaitForThingToFinishPerformingTasks@NTCScriptedControl@@UBE?AVCCharString@@XZ=_UnusedActionBoundary52")
extern "C" void __cdecl UnusedActionBoundary53(){ printf("Unexpected ?GetActivationTriggerStatus@CScriptThing@@UBE_NXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?GetActivationTriggerStatus@CScriptThing@@UBE_NXZ=_UnusedActionBoundary53")
extern "C" void __cdecl UnusedActionBoundary54(){ printf("Unexpected ?GetAngleXY@CScriptThing@@UBEMXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?GetAngleXY@CScriptThing@@UBEMXZ=_UnusedActionBoundary54")
extern "C" void __cdecl UnusedActionBoundary55(){ printf("Unexpected ?GetCurrentMapName@CScriptThing@@UBE?AVCCharString@@XZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?GetCurrentMapName@CScriptThing@@UBE?AVCCharString@@XZ=_UnusedActionBoundary55")
extern "C" void __cdecl UnusedActionBoundary56(){ printf("Unexpected ?GetCurrentMode@CTCCreatureModeManager@@QBEAAVCModeBase@1@XZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?GetCurrentMode@CTCCreatureModeManager@@QBEAAVCModeBase@1@XZ=_UnusedActionBoundary56")
extern "C" void __cdecl UnusedActionBoundary57(){ printf("Unexpected ?GetCurrentScriptPriority@CScriptThing@@UBE?AW4EScriptAIPriority@@XZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?GetCurrentScriptPriority@CScriptThing@@UBE?AW4EScriptAIPriority@@XZ=_UnusedActionBoundary57")
extern "C" void __cdecl UnusedActionBoundary58(){ printf("Unexpected ?GetCurrentStateGroupType@CScriptThing@@UBE?AW4EAIStateGroupType@@XZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?GetCurrentStateGroupType@CScriptThing@@UBE?AW4EAIStateGroupType@@XZ=_UnusedActionBoundary58")
extern "C" void __cdecl UnusedActionBoundary59(){ printf("Unexpected ?GetCurrentStateGroupType@CThingAICreature@@QBE?AW4EAIStateGroupType@@XZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?GetCurrentStateGroupType@CThingAICreature@@QBE?AW4EAIStateGroupType@@XZ=_UnusedActionBoundary59")
extern "C" void __cdecl UnusedActionBoundary60(){ printf("Unexpected ?GetDataString@CScriptThing@@UBE?AVCCharString@@XZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?GetDataString@CScriptThing@@UBE?AVCCharString@@XZ=_UnusedActionBoundary60")
extern "C" void __cdecl UnusedActionBoundary61(){ printf("Unexpected ?GetDefName@CScriptThing@@UBE?AVCCharString@@XZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?GetDefName@CScriptThing@@UBE?AVCCharString@@XZ=_UnusedActionBoundary61")
extern "C" void __cdecl UnusedActionBoundary62(){ printf("Unexpected ?GetFocalPos@CScriptThing@@UBE?AVC3DVector@@XZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?GetFocalPos@CScriptThing@@UBE?AVC3DVector@@XZ=_UnusedActionBoundary62")
extern "C" void __cdecl UnusedActionBoundary63(){ printf("Unexpected ?GetHomeMapName@CScriptThing@@UBE?AVCCharString@@XZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?GetHomeMapName@CScriptThing@@UBE?AVCCharString@@XZ=_UnusedActionBoundary63")
extern "C" void __cdecl UnusedActionBoundary64(){ printf("Unexpected ?GetHomePos@CScriptThing@@UBE?AVC3DVector@@XZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?GetHomePos@CScriptThing@@UBE?AVC3DVector@@XZ=_UnusedActionBoundary64")
extern "C" void __cdecl UnusedActionBoundary65(){ printf("Unexpected ?GetName@CScriptThing@@UBEABVCCharString@@XZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?GetName@CScriptThing@@UBEABVCCharString@@XZ=_UnusedActionBoundary65")
extern "C" void __cdecl UnusedActionBoundary66(){ printf("Unexpected ?GetPItem@CBaseIntelligentPointer@@QBEPAVCBaseObject@@XZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?GetPItem@CBaseIntelligentPointer@@QBEPAVCBaseObject@@XZ=_UnusedActionBoundary66")
extern "C" void __cdecl UnusedActionBoundary67(){ printf("Unexpected ?GetPThing@CScriptThing@@UBEPAVCThing@@XZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?GetPThing@CScriptThing@@UBEPAVCThing@@XZ=_UnusedActionBoundary67")
extern "C" void __cdecl UnusedActionBoundary68(){ printf("Unexpected ?GetPThingUniqueID@CScriptThing@@UBE_KXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?GetPThingUniqueID@CScriptThing@@UBE_KXZ=_UnusedActionBoundary68")
extern "C" void __cdecl UnusedActionBoundary69(){ printf("Unexpected ?GetPos@CScriptThing@@UBEABVC3DVector@@XZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?GetPos@CScriptThing@@UBEABVC3DVector@@XZ=_UnusedActionBoundary69")
extern "C" void __cdecl UnusedActionBoundary70(){ printf("Unexpected ?GetScriptCounter@CScriptThing@@UAEJXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?GetScriptCounter@CScriptThing@@UAEJXZ=_UnusedActionBoundary70")
extern "C" void __cdecl UnusedActionBoundary71(){ printf("Unexpected ?GetScriptThing@CScriptGameResourceObjectScriptedThing@@UBE?AVCScriptThing@@XZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?GetScriptThing@CScriptGameResourceObjectScriptedThing@@UBE?AVCScriptThing@@XZ=_UnusedActionBoundary71")
extern "C" void __cdecl UnusedActionBoundary72(){ printf("Unexpected ?GetScriptThing@CScriptGameResourceObjectScriptedThingBase@@UBE?AVCScriptThing@@XZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?GetScriptThing@CScriptGameResourceObjectScriptedThingBase@@UBE?AVCScriptThing@@XZ=_UnusedActionBoundary72")
extern "C" void __cdecl UnusedActionBoundary73(){ printf("Unexpected ?GetScriptThing@CThing@@QBE?AVCScriptThing@@XZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?GetScriptThing@CThing@@QBE?AVCScriptThing@@XZ=_UnusedActionBoundary73")
extern "C" void __cdecl UnusedActionBoundary74(){ printf("Unexpected ?IncrementScriptCounter@CScriptThing@@UAEXXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?IncrementScriptCounter@CScriptThing@@UAEXXZ=_UnusedActionBoundary74")
extern "C" void __cdecl UnusedActionBoundary75(){ printf("Unexpected ?IsActionListEmpty@CTCScriptedControl@@QBE_NXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?IsActionListEmpty@CTCScriptedControl@@QBE_NXZ=_UnusedActionBoundary75")
extern "C" void __cdecl UnusedActionBoundary76(){ printf("Unexpected ?IsActionRunning@CTCScriptedControl@@QBE_NABVCCharString@@@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?IsActionRunning@CTCScriptedControl@@QBE_NABVCCharString@@@Z=_UnusedActionBoundary76")
extern "C" void __cdecl UnusedActionBoundary77(){ printf("Unexpected ?IsAlive@CScriptThing@@UBE_NXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?IsAlive@CScriptThing@@UBE_NXZ=_UnusedActionBoundary77")
extern "C" void __cdecl UnusedActionBoundary78(){ printf("Unexpected ?IsAwareOfHero@CScriptThing@@UBE_NXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?IsAwareOfHero@CScriptThing@@UBE_NXZ=_UnusedActionBoundary78")
extern "C" void __cdecl UnusedActionBoundary79(){ printf("Unexpected ?IsBeingCarriedBy@CScriptThing@@UBE_NABVCCharString@@@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?IsBeingCarriedBy@CScriptThing@@UBE_NABVCCharString@@@Z=_UnusedActionBoundary79")
extern "C" void __cdecl UnusedActionBoundary80(){ printf("Unexpected ?IsDead@CScriptThing@@UBE_NXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?IsDead@CScriptThing@@UBE_NXZ=_UnusedActionBoundary80")
extern "C" void __cdecl UnusedActionBoundary81(){ printf("Unexpected ?IsEqualTo@CScriptThing@@MBE_NABV1@@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?IsEqualTo@CScriptThing@@MBE_NABV1@@Z=_UnusedActionBoundary81")
extern "C" void __cdecl UnusedActionBoundary82(){ printf("Unexpected ?IsFollowActionRunning@CScriptGameResourceObjectScriptedThingBase@@UBE_NABVCScriptThing@@@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?IsFollowActionRunning@CScriptGameResourceObjectScriptedThingBase@@UBE_NABVCScriptThing@@@Z=_UnusedActionBoundary82")
extern "C" void __cdecl UnusedActionBoundary83(){ printf("Unexpected ?IsFollowingThing@CScriptGameResourceObjectScriptedThingBase@@UBE_NXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?IsFollowingThing@CScriptGameResourceObjectScriptedThingBase@@UBE_NXZ=_UnusedActionBoundary83")
extern "C" void __cdecl UnusedActionBoundary84(){ printf("Unexpected ?IsNull@CScriptThing@@UBE_NXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?IsNull@CScriptThing@@UBE_NXZ=_UnusedActionBoundary84")
extern "C" void __cdecl UnusedActionBoundary85(){ printf("Unexpected ?IsOpenDoor@CScriptThing@@UBE_NXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?IsOpenDoor@CScriptThing@@UBE_NXZ=_UnusedActionBoundary85")
extern "C" void __cdecl UnusedActionBoundary86(){ printf("Unexpected ?IsPerformingScriptTask@CScriptGameResourceObjectScriptedThingBase@@UBE_NXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?IsPerformingScriptTask@CScriptGameResourceObjectScriptedThingBase@@UBE_NXZ=_UnusedActionBoundary86")
extern "C" void __cdecl UnusedActionBoundary87(){ printf("Unexpected ?IsSneaking@CScriptThing@@UBE_NXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?IsSneaking@CScriptThing@@UBE_NXZ=_UnusedActionBoundary87")
extern "C" void __cdecl UnusedActionBoundary88(){ printf("Unexpected ?IsSummonedCreature@CScriptThing@@UBE_NXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?IsSummonedCreature@CScriptThing@@UBE_NXZ=_UnusedActionBoundary88")
extern "C" void __cdecl UnusedActionBoundary89(){ printf("Unexpected ?IsUnconscious@CScriptThing@@UBE_NXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?IsUnconscious@CScriptThing@@UBE_NXZ=_UnusedActionBoundary89")
extern "C" void __cdecl UnusedActionBoundary90(){ printf("Unexpected ?IsUsable@CScriptThing@@UBE_NXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?IsUsable@CScriptThing@@UBE_NXZ=_UnusedActionBoundary90")
extern "C" void __cdecl UnusedActionBoundary91(){ printf("Unexpected ?MoveToAndPickUpGenericBox@CScriptGameResourceObjectScriptedThing@@UAEXAAVCScriptThing@@W4EScriptEntityMoveType@@_N@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?MoveToAndPickUpGenericBox@CScriptGameResourceObjectScriptedThing@@UAEXAAVCScriptThing@@W4EScriptEntityMoveType@@_N@Z=_UnusedActionBoundary91")
extern "C" void __cdecl UnusedActionBoundary92(){ printf("Unexpected ?MoveToAndPickUpGenericBox@CScriptGameResourceObjectScriptedThingBase@@UAEXAAVCScriptThing@@W4EScriptEntityMoveType@@_N@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?MoveToAndPickUpGenericBox@CScriptGameResourceObjectScriptedThingBase@@UAEXAAVCScriptThing@@W4EScriptEntityMoveType@@_N@Z=_UnusedActionBoundary92")
extern "C" void __cdecl UnusedActionBoundary93(){ printf("Unexpected ?MoveToPosition@CScriptGameResourceObjectScriptedThing@@UAEXABVC3DVector@@MW4EScriptEntityMoveType@@_N2@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?MoveToPosition@CScriptGameResourceObjectScriptedThing@@UAEXABVC3DVector@@MW4EScriptEntityMoveType@@_N2@Z=_UnusedActionBoundary93")
extern "C" void __cdecl UnusedActionBoundary94(){ printf("Unexpected ?MoveToPosition@CScriptGameResourceObjectScriptedThingBase@@UAEXABVC3DVector@@MW4EScriptEntityMoveType@@_N2@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?MoveToPosition@CScriptGameResourceObjectScriptedThingBase@@UAEXABVC3DVector@@MW4EScriptEntityMoveType@@_N2@Z=_UnusedActionBoundary94")
extern "C" void __cdecl UnusedActionBoundary95(){ printf("Unexpected ?MoveToThing@CScriptGameResourceObjectScriptedThing@@UAEXABVCScriptThing@@MW4EScriptEntityMoveType@@_N222@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?MoveToThing@CScriptGameResourceObjectScriptedThing@@UAEXABVCScriptThing@@MW4EScriptEntityMoveType@@_N222@Z=_UnusedActionBoundary95")
extern "C" void __cdecl UnusedActionBoundary96(){ printf("Unexpected ?MoveToThing@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCScriptThing@@MW4EScriptEntityMoveType@@_N222@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?MoveToThing@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCScriptThing@@MW4EScriptEntityMoveType@@_N222@Z=_UnusedActionBoundary96")
extern "C" void __cdecl UnusedActionBoundary97(){ printf("Unexpected ?MsgAttackedWithBareHandsWithoutHittingAnything@CScriptThing@@UBE_NXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?MsgAttackedWithBareHandsWithoutHittingAnything@CScriptThing@@UBE_NXZ=_UnusedActionBoundary97")
extern "C" void __cdecl UnusedActionBoundary98(){ printf("Unexpected ?MsgAttackedWithMeleeWeaponWithoutHittingAnything@CScriptThing@@UBE_NXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?MsgAttackedWithMeleeWeaponWithoutHittingAnything@CScriptThing@@UBE_NXZ=_UnusedActionBoundary98")
extern "C" void __cdecl UnusedActionBoundary99(){ printf("Unexpected ?MsgExpressionPerformedTo@CScriptThing@@UBE_NAAVCCharString@@@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?MsgExpressionPerformedTo@CScriptThing@@UBE_NAAVCCharString@@@Z=_UnusedActionBoundary99")
extern "C" void __cdecl UnusedActionBoundary100(){ printf("Unexpected ?MsgGetThingsKilled@CScriptThing@@UBE_NAAV?$vector@KV?$allocator@K@std@@@std@@@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?MsgGetThingsKilled@CScriptThing@@UBE_NAAV?$vector@KV?$allocator@K@std@@@std@@@Z=_UnusedActionBoundary100")
extern "C" void __cdecl UnusedActionBoundary101(){ printf("Unexpected ?MsgHitEnemyWithBareHands@CScriptThing@@UBE_NXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?MsgHitEnemyWithBareHands@CScriptThing@@UBE_NXZ=_UnusedActionBoundary101")
extern "C" void __cdecl UnusedActionBoundary102(){ printf("Unexpected ?MsgHitEnemyWithMeleeWeapon@CScriptThing@@UBE_NXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?MsgHitEnemyWithMeleeWeapon@CScriptThing@@UBE_NXZ=_UnusedActionBoundary102")
extern "C" void __cdecl UnusedActionBoundary103(){ printf("Unexpected ?MsgHitEnemyWithRangedWeapon@CScriptThing@@UBE_NXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?MsgHitEnemyWithRangedWeapon@CScriptThing@@UBE_NXZ=_UnusedActionBoundary103")
extern "C" void __cdecl UnusedActionBoundary104(){ printf("Unexpected ?MsgHitFriendWithBareHands@CScriptThing@@UBE_NXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?MsgHitFriendWithBareHands@CScriptThing@@UBE_NXZ=_UnusedActionBoundary104")
extern "C" void __cdecl UnusedActionBoundary105(){ printf("Unexpected ?MsgHitFriendWithMeleeWeapon@CScriptThing@@UBE_NXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?MsgHitFriendWithMeleeWeapon@CScriptThing@@UBE_NXZ=_UnusedActionBoundary105")
extern "C" void __cdecl UnusedActionBoundary106(){ printf("Unexpected ?MsgHitFriendWithRangedWeapon@CScriptThing@@UBE_NXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?MsgHitFriendWithRangedWeapon@CScriptThing@@UBE_NXZ=_UnusedActionBoundary106")
extern "C" void __cdecl UnusedActionBoundary107(){ printf("Unexpected ?MsgHowLongWasExpressionPerformed@CScriptThing@@UBEJXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?MsgHowLongWasExpressionPerformed@CScriptThing@@UBEJXZ=_UnusedActionBoundary107")
extern "C" void __cdecl UnusedActionBoundary108(){ printf("Unexpected ?MsgIsHitBy@CScriptThing@@UBE_NABVCCharString@@@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?MsgIsHitBy@CScriptThing@@UBE_NABVCCharString@@@Z=_UnusedActionBoundary108")
extern "C" void __cdecl UnusedActionBoundary109(){ printf("Unexpected ?MsgIsHitByAnyAggressiveSpecialAbilityFrom@CScriptThing@@UBE_NABVCCharString@@@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?MsgIsHitByAnyAggressiveSpecialAbilityFrom@CScriptThing@@UBE_NABVCCharString@@@Z=_UnusedActionBoundary109")
extern "C" void __cdecl UnusedActionBoundary110(){ printf("Unexpected ?MsgIsHitByAnyNonAggressiveSpecialAbilityFrom@CScriptThing@@UBE_NABVCCharString@@@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?MsgIsHitByAnyNonAggressiveSpecialAbilityFrom@CScriptThing@@UBE_NABVCCharString@@@Z=_UnusedActionBoundary110")
extern "C" void __cdecl UnusedActionBoundary111(){ printf("Unexpected ?MsgIsHitByAnySpecialAbilityFrom@CScriptThing@@UBE_NABVCCharString@@@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?MsgIsHitByAnySpecialAbilityFrom@CScriptThing@@UBE_NABVCCharString@@@Z=_UnusedActionBoundary111")
extern "C" void __cdecl UnusedActionBoundary112(){ printf("Unexpected ?MsgIsHitBySpecialAbilityFrom@CScriptThing@@UBE_NW4EHeroAbility@@ABVCCharString@@@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?MsgIsHitBySpecialAbilityFrom@CScriptThing@@UBE_NW4EHeroAbility@@ABVCCharString@@@Z=_UnusedActionBoundary112")
extern "C" void __cdecl UnusedActionBoundary113(){ printf("Unexpected ?MsgIsHitByWithDecapitate@CScriptThing@@UBE_NABVCCharString@@@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?MsgIsHitByWithDecapitate@CScriptThing@@UBE_NABVCCharString@@@Z=_UnusedActionBoundary113")
extern "C" void __cdecl UnusedActionBoundary114(){ printf("Unexpected ?MsgIsHitByWithFlourish@CScriptThing@@UBE_NABVCCharString@@@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?MsgIsHitByWithFlourish@CScriptThing@@UBE_NABVCCharString@@@Z=_UnusedActionBoundary114")
extern "C" void __cdecl UnusedActionBoundary115(){ printf("Unexpected ?MsgIsHitByWithProjectileWeapon@CScriptThing@@UBE_NABVCCharString@@AAM@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?MsgIsHitByWithProjectileWeapon@CScriptThing@@UBE_NABVCCharString@@AAM@Z=_UnusedActionBoundary115")
extern "C" void __cdecl UnusedActionBoundary116(){ printf("Unexpected ?MsgIsHitByWithWeapon@CScriptThing@@UBE_NABVCCharString@@0@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?MsgIsHitByWithWeapon@CScriptThing@@UBE_NABVCCharString@@0@Z=_UnusedActionBoundary116")
extern "C" void __cdecl UnusedActionBoundary117(){ printf("Unexpected ?MsgIsKicked@CScriptThing@@UBE_NXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?MsgIsKicked@CScriptThing@@UBE_NXZ=_UnusedActionBoundary117")
extern "C" void __cdecl UnusedActionBoundary118(){ printf("Unexpected ?MsgIsKilledBy@CScriptThing@@UBE_NABVCCharString@@@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?MsgIsKilledBy@CScriptThing@@UBE_NABVCCharString@@@Z=_UnusedActionBoundary118")
extern "C" void __cdecl UnusedActionBoundary119(){ printf("Unexpected ?MsgIsKnockedOutBy@CScriptThing@@UBE_NABVCCharString@@@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?MsgIsKnockedOutBy@CScriptThing@@UBE_NABVCCharString@@@Z=_UnusedActionBoundary119")
extern "C" void __cdecl UnusedActionBoundary120(){ printf("Unexpected ?MsgIsPresentedWithItem@CScriptThing@@UBE_NAAVCCharString@@@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?MsgIsPresentedWithItem@CScriptThing@@UBE_NAAVCCharString@@@Z=_UnusedActionBoundary120")
extern "C" void __cdecl UnusedActionBoundary121(){ printf("Unexpected ?MsgIsTalkedToBy@CScriptThing@@UBE_NABVCCharString@@@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?MsgIsTalkedToBy@CScriptThing@@UBE_NABVCCharString@@@Z=_UnusedActionBoundary121")
extern "C" void __cdecl UnusedActionBoundary122(){ printf("Unexpected ?MsgIsTriggeredBy@CScriptThing@@UBE_NABVCCharString@@@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?MsgIsTriggeredBy@CScriptThing@@UBE_NABVCCharString@@@Z=_UnusedActionBoundary122")
extern "C" void __cdecl UnusedActionBoundary123(){ printf("Unexpected ?MsgIsUsedBy@CScriptThing@@UBE_NABVCCharString@@@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?MsgIsUsedBy@CScriptThing@@UBE_NABVCCharString@@@Z=_UnusedActionBoundary123")
extern "C" void __cdecl UnusedActionBoundary124(){ printf("Unexpected ?MsgOnCutSceneAnimEvent@CScriptThing@@UBE_NAAVCCharString@@@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?MsgOnCutSceneAnimEvent@CScriptThing@@UBE_NAAVCCharString@@@Z=_UnusedActionBoundary124")
extern "C" void __cdecl UnusedActionBoundary125(){ printf("Unexpected ?MsgOnMoralityChanged@CScriptThing@@UBE_NAAJ@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?MsgOnMoralityChanged@CScriptThing@@UBE_NAAJ@Z=_UnusedActionBoundary125")
extern "C" void __cdecl UnusedActionBoundary126(){ printf("Unexpected ?MsgOpenedChest@CScriptThing@@UBE_NXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?MsgOpenedChest@CScriptThing@@UBE_NXZ=_UnusedActionBoundary126")
extern "C" void __cdecl UnusedActionBoundary127(){ printf("Unexpected ?MsgPerformedAnyAggressiveSpecialAbility@CScriptThing@@UBE_NXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?MsgPerformedAnyAggressiveSpecialAbility@CScriptThing@@UBE_NXZ=_UnusedActionBoundary127")
extern "C" void __cdecl UnusedActionBoundary128(){ printf("Unexpected ?MsgPerformedAnyNonAggressiveSpecialAbility@CScriptThing@@UBE_NXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?MsgPerformedAnyNonAggressiveSpecialAbility@CScriptThing@@UBE_NXZ=_UnusedActionBoundary128")
extern "C" void __cdecl UnusedActionBoundary129(){ printf("Unexpected ?MsgPerformedAnySpecialAbility@CScriptThing@@UBE_NXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?MsgPerformedAnySpecialAbility@CScriptThing@@UBE_NXZ=_UnusedActionBoundary129")
extern "C" void __cdecl UnusedActionBoundary130(){ printf("Unexpected ?MsgPerformedFlourish@CScriptThing@@UBE_NXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?MsgPerformedFlourish@CScriptThing@@UBE_NXZ=_UnusedActionBoundary130")
extern "C" void __cdecl UnusedActionBoundary131(){ printf("Unexpected ?MsgPerformedSpecialAbility@CScriptThing@@UBE_NW4EHeroAbility@@@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?MsgPerformedSpecialAbility@CScriptThing@@UBE_NW4EHeroAbility@@@Z=_UnusedActionBoundary131")
extern "C" void __cdecl UnusedActionBoundary132(){ printf("Unexpected ?MsgPerformedSuccessfulFlourish@CScriptThing@@UBE_NXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?MsgPerformedSuccessfulFlourish@CScriptThing@@UBE_NXZ=_UnusedActionBoundary132")
extern "C" void __cdecl UnusedActionBoundary133(){ printf("Unexpected ?MsgReceivedInventoryItem@CScriptThing@@UBE_NXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?MsgReceivedInventoryItem@CScriptThing@@UBE_NXZ=_UnusedActionBoundary133")
extern "C" void __cdecl UnusedActionBoundary134(){ printf("Unexpected ?MsgReceivedMoney@CScriptThing@@UBE_NAAJ@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?MsgReceivedMoney@CScriptThing@@UBE_NAAJ@Z=_UnusedActionBoundary134")
extern "C" void __cdecl UnusedActionBoundary135(){ printf("Unexpected ?MsgTalkedToAnyone@CScriptThing@@UBE_NXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?MsgTalkedToAnyone@CScriptThing@@UBE_NXZ=_UnusedActionBoundary135")
extern "C" void __cdecl UnusedActionBoundary136(){ printf("Unexpected ?MsgWhoExpressedToMe@CScriptThing@@UBE?AV1@XZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?MsgWhoExpressedToMe@CScriptThing@@UBE?AV1@XZ=_UnusedActionBoundary136")
extern "C" void __cdecl UnusedActionBoundary137(){ printf("Unexpected ?MsgWhoHitMe@CScriptThing@@UBE?AV1@XZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?MsgWhoHitMe@CScriptThing@@UBE?AV1@XZ=_UnusedActionBoundary137")
extern "C" void __cdecl UnusedActionBoundary138(){ printf("Unexpected ?MsgWhoKilledMe@CScriptThing@@UBE?AV1@XZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?MsgWhoKilledMe@CScriptThing@@UBE?AV1@XZ=_UnusedActionBoundary138")
extern "C" void __cdecl UnusedActionBoundary139(){ printf("Unexpected ?MsgWhoKnockedMeOut@CScriptThing@@UBE?AV1@XZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?MsgWhoKnockedMeOut@CScriptThing@@UBE?AV1@XZ=_UnusedActionBoundary139")
extern "C" void __cdecl UnusedActionBoundary140(){ printf("Unexpected ?MsgWhoTalkedToMe@CScriptThing@@UBE?AV1@XZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?MsgWhoTalkedToMe@CScriptThing@@UBE?AV1@XZ=_UnusedActionBoundary140")
extern "C" void __cdecl UnusedActionBoundary141(){ printf("Unexpected ?OnAdd@CActionBase@CTCScriptedControl@@UAEXXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?OnAdd@CActionBase@CTCScriptedControl@@UAEXXZ=_UnusedActionBoundary141")
extern "C" void __cdecl UnusedActionBoundary142(){ printf("Unexpected ?OnCleanup@CActionBase@CTCScriptedControl@@UAEXXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?OnCleanup@CActionBase@CTCScriptedControl@@UAEXXZ=_UnusedActionBoundary142")
extern "C" void __cdecl UnusedActionBoundary143(){ printf("Unexpected ?PActiveProcess@CASuspendableProcess@@1PAV1@A\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?PActiveProcess@CASuspendableProcess@@1PAV1@A=_UnusedActionBoundary143")
extern "C" void __cdecl UnusedActionBoundary144(){ printf("Unexpected ?PerformExpression@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCScriptThing@@ABVCCharString@@@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?PerformExpression@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCScriptThing@@ABVCCharString@@@Z=_UnusedActionBoundary144")
extern "C" void __cdecl UnusedActionBoundary145(){ printf("Unexpected ?PlayAnimation@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCCharString@@_N111111@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?PlayAnimation@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCCharString@@_N111111@Z=_UnusedActionBoundary145")
extern "C" void __cdecl UnusedActionBoundary146(){ printf("Unexpected ?PlayCombatAnimation@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCCharString@@_N11111@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?PlayCombatAnimation@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCCharString@@_N11111@Z=_UnusedActionBoundary146")
extern "C" void __cdecl UnusedActionBoundary147(){ printf("Unexpected ?PlayLoopingAnimation@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCCharString@@J_N111111@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?PlayLoopingAnimation@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCCharString@@J_N111111@Z=_UnusedActionBoundary147")
extern "C" void __cdecl UnusedActionBoundary148(){ printf("Unexpected ?RemoveMode@CTCCreatureModeManager@@QAEXK@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?RemoveMode@CTCCreatureModeManager@@QAEXK@Z=_UnusedActionBoundary148")
extern "C" void __cdecl UnusedActionBoundary149(){ printf("Unexpected ?SetActivationTriggerStatus@CScriptThing@@UAEX_N@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?SetActivationTriggerStatus@CScriptThing@@UAEX_N@Z=_UnusedActionBoundary149")
extern "C" void __cdecl UnusedActionBoundary150(){ printf("Unexpected ?SetAsUsable@CScriptThing@@UAEX_N@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?SetAsUsable@CScriptThing@@UAEX_N@Z=_UnusedActionBoundary150")
extern "C" void __cdecl UnusedActionBoundary151(){ printf("Unexpected ?SetDataString@CScriptThing@@UAEXABVCCharString@@@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?SetDataString@CScriptThing@@UAEXABVCCharString@@@Z=_UnusedActionBoundary151")
extern "C" void __cdecl UnusedActionBoundary152(){ printf("Unexpected ?SetFriendsWithEverythingFlag@CScriptThing@@UAEX_N@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?SetFriendsWithEverythingFlag@CScriptThing@@UAEX_N@Z=_UnusedActionBoundary152")
extern "C" void __cdecl UnusedActionBoundary153(){ printf("Unexpected ?SetLocked@CTCScriptedControl@@QAEXAAVCScriptGameResourceObjectScriptedThing@@W4EScriptAIPriority@@@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?SetLocked@CTCScriptedControl@@QAEXAAVCScriptGameResourceObjectScriptedThing@@W4EScriptAIPriority@@@Z=_UnusedActionBoundary153")
extern "C" void __cdecl UnusedActionBoundary154(){ printf("Unexpected ?SetPItem@CBaseIntelligentPointer@@QAEXPAVCBaseObject@@@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?SetPItem@CBaseIntelligentPointer@@QAEXPAVCBaseObject@@@Z=_UnusedActionBoundary154")
extern "C" void __cdecl UnusedActionBoundary155(){ printf("Unexpected ?SetToKillOnLevelUnload@CScriptThing@@UAEX_N@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?SetToKillOnLevelUnload@CScriptThing@@UAEX_N@Z=_UnusedActionBoundary155")
extern "C" void __cdecl UnusedActionBoundary156(){ printf("Unexpected ?Speak@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCScriptThing@@KW4ETextGroupSelectionMethod@@_N22@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?Speak@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCScriptThing@@KW4ETextGroupSelectionMethod@@_N22@Z=_UnusedActionBoundary156")
extern "C" void __cdecl UnusedActionBoundary157(){ printf("Unexpected ?Speak@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCScriptThing@@PBDW4ETextGroupSelectionMethod@@_N33@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?Speak@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCScriptThing@@PBDW4ETextGroupSelectionMethod@@_N33@Z=_UnusedActionBoundary157")
extern "C" void __cdecl UnusedActionBoundary158(){ printf("Unexpected ?StopFollowingThing@CScriptGameResourceObjectScriptedThing@@UAEXABVCScriptThing@@@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?StopFollowingThing@CScriptGameResourceObjectScriptedThing@@UAEXABVCScriptThing@@@Z=_UnusedActionBoundary158")
extern "C" void __cdecl UnusedActionBoundary159(){ printf("Unexpected ?StopFollowingThing@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCScriptThing@@@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?StopFollowingThing@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCScriptThing@@@Z=_UnusedActionBoundary159")
extern "C" void __cdecl UnusedActionBoundary160(){ printf("Unexpected ?SummonerLightningOrbAttackTarget@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCScriptThing@@@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?SummonerLightningOrbAttackTarget@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCScriptThing@@@Z=_UnusedActionBoundary160")
extern "C" void __cdecl UnusedActionBoundary161(){ printf("Unexpected ?UnsheatheWeapons@CScriptGameResourceObjectScriptedThingBase@@UAEXXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?UnsheatheWeapons@CScriptGameResourceObjectScriptedThingBase@@UAEXXZ=_UnusedActionBoundary161")
extern "C" void __cdecl UnusedActionBoundary162(){ printf("Unexpected ?Update@CActionDropGenericBox@NTCScriptedControl@@UAEXXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?Update@CActionDropGenericBox@NTCScriptedControl@@UAEXXZ=_UnusedActionBoundary162")
extern "C" void __cdecl UnusedActionBoundary163(){ printf("Unexpected ?Update@CActionStopScripting@NTCScriptedControl@@UAEXXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?Update@CActionStopScripting@NTCScriptedControl@@UAEXXZ=_UnusedActionBoundary163")
extern "C" void __cdecl UnusedActionBoundary164(){ printf("Unexpected ?Update@CActionWait@NTCScriptedControl@@UAEXXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?Update@CActionWait@NTCScriptedControl@@UAEXXZ=_UnusedActionBoundary164")
extern "C" void __cdecl UnusedActionBoundary165(){ printf("Unexpected ?Update@CActionWaitForThingToFinishPerformingTasks@NTCScriptedControl@@UAEXXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?Update@CActionWaitForThingToFinishPerformingTasks@NTCScriptedControl@@UAEXXZ=_UnusedActionBoundary165")
extern "C" void __cdecl UnusedActionBoundary166(){ printf("Unexpected ?UpdateThingAttachment@CScriptThing@@UAEXXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?UpdateThingAttachment@CScriptThing@@UAEXXZ=_UnusedActionBoundary166")
extern "C" void __cdecl UnusedActionBoundary167(){ printf("Unexpected ?Validate@CBaseObject@@UBEXXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?Validate@CBaseObject@@UBEXXZ=_UnusedActionBoundary167")
extern "C" void __cdecl UnusedActionBoundary168(){ printf("Unexpected ?Validate@CScriptGameResourceObjectScriptedThingBase@@MBEXXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?Validate@CScriptGameResourceObjectScriptedThingBase@@MBEXXZ=_UnusedActionBoundary168")
extern "C" void __cdecl UnusedActionBoundary169(){ printf("Unexpected ?Wait@CScriptGameResourceObjectScriptedThingBase@@UAEXM@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?Wait@CScriptGameResourceObjectScriptedThingBase@@UAEXM@Z=_UnusedActionBoundary169")
extern "C" void __cdecl UnusedActionBoundary170(){ printf("Unexpected ?WaitForEntityToFinishPerformingTasks@CScriptGameResourceObjectScriptedThingBase@@UAEXABV1@@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?WaitForEntityToFinishPerformingTasks@CScriptGameResourceObjectScriptedThingBase@@UAEXABV1@@Z=_UnusedActionBoundary170")
extern "C" void __cdecl UnusedActionBoundary171(){ printf("Unexpected ?WaitWhilePerformingTasks@CScriptGameResourceObjectScriptedThingBase@@UAEXXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?WaitWhilePerformingTasks@CScriptGameResourceObjectScriptedThingBase@@UAEXXZ=_UnusedActionBoundary171")
extern "C" void __cdecl UnusedActionBoundary172(){ printf("Unexpected ??_GCBaseIntelligentPointer@@UAEPAXI@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:??_GCBaseIntelligentPointer@@UAEPAXI@Z=_UnusedActionBoundary172")
CBaseClassNonCopyable::~CBaseClassNonCopyable() { }                          // stand-in: the actions of this file have the compiler's destructors now
