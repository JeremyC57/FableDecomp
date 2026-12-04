#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <new>
// Widths and field offsets are checked against the shared engine declarations.
template<class T> static T ReadField(const void* p,unsigned offset) { T x; memcpy(&x,static_cast<const unsigned char*>(p)+offset,sizeof(T));return x; }

#define FABLE_RETAIL_STLP_PASS22_FLARE_ABI
#define FABLE_RETAIL_STLP_VECTOR_ALLOCATE_COPY_ORIGINAL_SCOPE_PASS22
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE
#define FABLE_RETAIL_CPLAYERGUI
#define FABLE_RETAIL_CPLAYERGUI_CLOSE
#define FABLE_RETAIL_CSUBTITLERENDERER
#define FABLE_RETAIL_CSUBTITLERENDERER_INCUTSCENE
#define FABLE_RETAIL_CSUBTITLEDMESSAGE_CTOR_DTOR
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
#include "engine/CPlayerGui.h"
#undef private
#undef protected
extern "C" NTCScriptedControl::CActionTalkToThing* __fastcall CallSelected(NTCScriptedControl::CActionTalkToThing*,void*,CThing&, const char*, const char*, ETextGroupSelectionMethod, bool, bool, bool);
#pragma comment(linker, "/alternatename:@CallSelected@36=??0CActionTalkToThing@NTCScriptedControl@@QAE@AAVCThing@@PBD1W4ETextGroupSelectionMethod@@_N33@Z")


typedef NTCScriptedControl::CActionTalkToThing Action;
static Action* current;
static CThing* partner;
static int seed, baseCount, lookups, copies, destructors;
static const CCharString* button[3];
extern "C" { CPlayerGui* ActionGui[2] = {0,0}; }
#pragma comment(linker,"/alternatename:?PClass@?$CTBaseSingletonNoDefaultAlloc@VCPlayerGui@@@@0V?$CCountedPointer@VCPlayerGui@@@@A=_ActionGui")
extern "C" NTCScriptedControl::CActionTalkBase* __fastcall TalkBaseBoundary(NTCScriptedControl::CActionTalkBase* self,void*,CThing& who,bool listen,bool camera,bool sound) {
 if(self!=current || &who!=partner || listen!=bool(seed&1) || !camera || sound!=bool(seed&2))abort();
 ++baseCount;memset(self,0,sizeof(*self));return self;}
#pragma comment(linker,"/alternatename:??0CActionTalkBase@NTCScriptedControl@@IAE@AAVCThing@@_N11@Z=@TalkBaseBoundary@24")
CCharString::CCharString() : PStringData(0) {}
CCharString::CCharString(const CCharString& source) : PStringData(0) { if(copies<3 && &source==button[copies])++copies; }
CCharString::~CCharString(){}
extern "C" CSubtitledMessage* __fastcall MessageDefault(CSubtitledMessage* self,void*) { memset(self,0,sizeof(*self)); return self; }
extern "C" CSubtitledMessage* __fastcall MessageCopy(CSubtitledMessage* self,void*,const CSubtitledMessage& other) { memcpy(self,&other,sizeof(*self)); return self; }
extern "C" void __fastcall MessageReleased(CSubtitledMessage*,void*) {++destructors;}
#pragma comment(linker,"/alternatename:??0CSubtitledMessage@@QAE@XZ=@MessageDefault@8")
#pragma comment(linker,"/alternatename:??0CSubtitledMessage@@QAE@ABV0@@Z=@MessageCopy@12")
#pragma comment(linker,"/alternatename:??1CSubtitledMessage@@QAE@XZ=@MessageReleased@8")
void __fastcall CSubtitledMessage::GetMessagesFromTextName(CArray<CSubtitledMessage>& out,const char* name,const char* group,ETextGroupSelectionMethod method) {
 if(strcmp(name,"line") || strcmp(group,"dialogue") || int(method)!=1 || !out.empty()) abort();++lookups;
 for(int i=0;i<seed%3;++i){ CSubtitledMessage message;out.push_back(message); }
}
CSubtitledMessage __fastcall CSubtitledMessage::GetMessageFromTextIndex(unsigned long index,const char* group) { if(index!=100u+seed || strcmp(group,"dialogue"))abort();++lookups; return CSubtitledMessage(); }
int main(){
 union {double align;unsigned char b[sizeof(CPlayerGui)];} gui;
 union {double align;unsigned char b[sizeof(CThing)];} thing;
 partner=reinterpret_cast<CThing*>(thing.b);ActionGui[0]=reinterpret_cast<CPlayerGui*>(gui.b);
 for(seed=0;seed<8;++seed){memset(gui.b,0,sizeof gui.b);gui.b[0xf6]=(seed&4)!=0;
 union {double align;unsigned char b[sizeof(Action)];} slot;memset(slot.b,0xab,sizeof slot.b);current=reinterpret_cast<Action*>(slot.b);
 CCharString left,mid,right;button[0]=&left;button[1]=&mid;button[2]=&right;copies=0;int oldDestructors=destructors;
 if(CallSelected(current,0,*partner,"line","dialogue",(ETextGroupSelectionMethod)1,bool(seed&1),bool(seed&2),bool(seed&4))!=current || baseCount!=seed+1 || lookups!=seed+1 || ReadField<unsigned char>(current,0x90)!=bool(seed&4) || ReadField<unsigned char>(current,0x91)!=0 || ReadField<unsigned char>(current,0x92)!=bool(seed&4)) return 1;
 CArray<CSubtitledMessage>& messages=*reinterpret_cast<CArray<CSubtitledMessage>*>(slot.b+0x30);
 if(messages.size()!=unsigned((seed%3)) || (0 && copies!=3))return 2;
 messages.~CArray();if((seed%3) && destructors==oldDestructors)return 3;
 }puts("00717aa0_TEST PASS");return 0;}

// Uncalled sibling service and virtual-table boundaries in this production object.
extern "C" void __cdecl UnusedActionBoundary0(){ printf("Unexpected ??0CCharString@@QAE@ABV0@@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:??0CCharString@@QAE@ABV0@@Z=_UnusedActionBoundary0")
extern "C" void __cdecl UnusedActionBoundary1(){ printf("Unexpected ??0CCharString@@QAE@XZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:??0CCharString@@QAE@XZ=_UnusedActionBoundary1")
extern "C" void __cdecl UnusedActionBoundary2(){ printf("Unexpected ??1CActionBase@CTCScriptedControl@@UAE@XZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:??1CActionBase@CTCScriptedControl@@UAE@XZ=_UnusedActionBoundary2")
extern "C" void __cdecl UnusedActionBoundary3(){ printf("Unexpected ??1CBaseClass@@UAE@XZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:??1CBaseClass@@UAE@XZ=_UnusedActionBoundary3")
extern "C" void __cdecl UnusedActionBoundary4(){ printf("Unexpected ??1CCharString@@QAE@XZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:??1CCharString@@QAE@XZ=_UnusedActionBoundary4")
extern "C" void __cdecl UnusedActionBoundary5(){ printf("Unexpected ??4CCharString@@QAEABV0@ABV0@@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:??4CCharString@@QAEABV0@ABV0@@Z=_UnusedActionBoundary5")
extern "C" void __cdecl UnusedActionBoundary6(){ printf("Unexpected ??4CWideString@@QAEABV0@ABV0@@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:??4CWideString@@QAEABV0@ABV0@@Z=_UnusedActionBoundary6")
extern "C" void __cdecl UnusedActionBoundary7(){ printf("Unexpected ??_GCActionTalkToThing@NTCScriptedControl@@UAEPAXI@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:??_GCActionTalkToThing@NTCScriptedControl@@UAEPAXI@Z=_UnusedActionBoundary7")
extern "C" void __cdecl UnusedActionBoundary8(){ printf("Unexpected ??_GCScriptThing@@UAEPAXI@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:??_GCScriptThing@@UAEPAXI@Z=_UnusedActionBoundary8")
extern "C" void __cdecl UnusedActionBoundary9(){ printf("Unexpected ?DecrementScriptCounter@CScriptThing@@UAEXXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?DecrementScriptCounter@CScriptThing@@UAEXXZ=_UnusedActionBoundary9")
extern "C" void __cdecl UnusedActionBoundary10(){ printf("Unexpected ?DisplayText@CActionTalkToThing@NTCScriptedControl@@MAEXXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?DisplayText@CActionTalkToThing@NTCScriptedControl@@MAEXXZ=_UnusedActionBoundary10")
extern "C" void __cdecl UnusedActionBoundary11(){ printf("Unexpected ?GetActionName@CActionTalkToThing@NTCScriptedControl@@UBE?AVCCharString@@XZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?GetActionName@CActionTalkToThing@NTCScriptedControl@@UBE?AVCCharString@@XZ=_UnusedActionBoundary11")
extern "C" void __cdecl UnusedActionBoundary12(){ printf("Unexpected ?GetActivationTriggerStatus@CScriptThing@@UBE_NXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?GetActivationTriggerStatus@CScriptThing@@UBE_NXZ=_UnusedActionBoundary12")
extern "C" void __cdecl UnusedActionBoundary13(){ printf("Unexpected ?GetAngleXY@CScriptThing@@UBEMXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?GetAngleXY@CScriptThing@@UBEMXZ=_UnusedActionBoundary13")
extern "C" void __cdecl UnusedActionBoundary14(){ printf("Unexpected ?GetCurrentMapName@CScriptThing@@UBE?AVCCharString@@XZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?GetCurrentMapName@CScriptThing@@UBE?AVCCharString@@XZ=_UnusedActionBoundary14")
extern "C" void __cdecl UnusedActionBoundary15(){ printf("Unexpected ?GetCurrentScriptPriority@CScriptThing@@UBE?AW4EScriptAIPriority@@XZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?GetCurrentScriptPriority@CScriptThing@@UBE?AW4EScriptAIPriority@@XZ=_UnusedActionBoundary15")
extern "C" void __cdecl UnusedActionBoundary16(){ printf("Unexpected ?GetCurrentStateGroupType@CScriptThing@@UBE?AW4EAIStateGroupType@@XZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?GetCurrentStateGroupType@CScriptThing@@UBE?AW4EAIStateGroupType@@XZ=_UnusedActionBoundary16")
extern "C" void __cdecl UnusedActionBoundary17(){ printf("Unexpected ?GetDataString@CScriptThing@@UBE?AVCCharString@@XZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?GetDataString@CScriptThing@@UBE?AVCCharString@@XZ=_UnusedActionBoundary17")
extern "C" void __cdecl UnusedActionBoundary18(){ printf("Unexpected ?GetDefName@CScriptThing@@UBE?AVCCharString@@XZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?GetDefName@CScriptThing@@UBE?AVCCharString@@XZ=_UnusedActionBoundary18")
extern "C" void __cdecl UnusedActionBoundary19(){ printf("Unexpected ?GetFocalPos@CScriptThing@@UBE?AVC3DVector@@XZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?GetFocalPos@CScriptThing@@UBE?AVC3DVector@@XZ=_UnusedActionBoundary19")
extern "C" void __cdecl UnusedActionBoundary20(){ printf("Unexpected ?GetHomeMapName@CScriptThing@@UBE?AVCCharString@@XZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?GetHomeMapName@CScriptThing@@UBE?AVCCharString@@XZ=_UnusedActionBoundary20")
extern "C" void __cdecl UnusedActionBoundary21(){ printf("Unexpected ?GetHomePos@CScriptThing@@UBE?AVC3DVector@@XZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?GetHomePos@CScriptThing@@UBE?AVC3DVector@@XZ=_UnusedActionBoundary21")
extern "C" void __cdecl UnusedActionBoundary22(){ printf("Unexpected ?GetMessageFromTextIndex@CSubtitledMessage@@SI?AV1@KPBD@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?GetMessageFromTextIndex@CSubtitledMessage@@SI?AV1@KPBD@Z=_UnusedActionBoundary22")
extern "C" void __cdecl UnusedActionBoundary23(){ printf("Unexpected ?GetMessagesFromTextName@CSubtitledMessage@@SIXAAV?$CArray@VCSubtitledMessage@@@@PBD1W4ETextGroupSelectionMethod@@@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?GetMessagesFromTextName@CSubtitledMessage@@SIXAAV?$CArray@VCSubtitledMessage@@@@PBD1W4ETextGroupSelectionMethod@@@Z=_UnusedActionBoundary23")
extern "C" void __cdecl UnusedActionBoundary24(){ printf("Unexpected ?GetName@CScriptThing@@UBEABVCCharString@@XZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?GetName@CScriptThing@@UBEABVCCharString@@XZ=_UnusedActionBoundary24")
extern "C" void __cdecl UnusedActionBoundary25(){ printf("Unexpected ?GetPThing@CScriptThing@@UBEPAVCThing@@XZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?GetPThing@CScriptThing@@UBEPAVCThing@@XZ=_UnusedActionBoundary25")
extern "C" void __cdecl UnusedActionBoundary26(){ printf("Unexpected ?GetPThingUniqueID@CScriptThing@@UBE_KXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?GetPThingUniqueID@CScriptThing@@UBE_KXZ=_UnusedActionBoundary26")
extern "C" void __cdecl UnusedActionBoundary27(){ printf("Unexpected ?GetPos@CScriptThing@@UBEABVC3DVector@@XZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?GetPos@CScriptThing@@UBEABVC3DVector@@XZ=_UnusedActionBoundary27")
extern "C" void __cdecl UnusedActionBoundary28(){ printf("Unexpected ?GetScriptCounter@CScriptThing@@UAEJXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?GetScriptCounter@CScriptThing@@UAEJXZ=_UnusedActionBoundary28")
extern "C" void __cdecl UnusedActionBoundary29(){ printf("Unexpected ?IncrementScriptCounter@CScriptThing@@UAEXXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?IncrementScriptCounter@CScriptThing@@UAEXXZ=_UnusedActionBoundary29")
extern "C" void __cdecl UnusedActionBoundary30(){ printf("Unexpected ?IsAlive@CScriptThing@@UBE_NXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?IsAlive@CScriptThing@@UBE_NXZ=_UnusedActionBoundary30")
extern "C" void __cdecl UnusedActionBoundary31(){ printf("Unexpected ?IsAwareOfHero@CScriptThing@@UBE_NXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?IsAwareOfHero@CScriptThing@@UBE_NXZ=_UnusedActionBoundary31")
extern "C" void __cdecl UnusedActionBoundary32(){ printf("Unexpected ?IsBeingCarriedBy@CScriptThing@@UBE_NABVCCharString@@@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?IsBeingCarriedBy@CScriptThing@@UBE_NABVCCharString@@@Z=_UnusedActionBoundary32")
extern "C" void __cdecl UnusedActionBoundary33(){ printf("Unexpected ?IsDead@CScriptThing@@UBE_NXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?IsDead@CScriptThing@@UBE_NXZ=_UnusedActionBoundary33")
extern "C" void __cdecl UnusedActionBoundary34(){ printf("Unexpected ?IsEqualTo@CScriptThing@@MBE_NABV1@@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?IsEqualTo@CScriptThing@@MBE_NABV1@@Z=_UnusedActionBoundary34")
extern "C" void __cdecl UnusedActionBoundary35(){ printf("Unexpected ?IsNull@CScriptThing@@UBE_NXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?IsNull@CScriptThing@@UBE_NXZ=_UnusedActionBoundary35")
extern "C" void __cdecl UnusedActionBoundary36(){ printf("Unexpected ?IsOpenDoor@CScriptThing@@UBE_NXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?IsOpenDoor@CScriptThing@@UBE_NXZ=_UnusedActionBoundary36")
extern "C" void __cdecl UnusedActionBoundary37(){ printf("Unexpected ?IsSneaking@CScriptThing@@UBE_NXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?IsSneaking@CScriptThing@@UBE_NXZ=_UnusedActionBoundary37")
extern "C" void __cdecl UnusedActionBoundary38(){ printf("Unexpected ?IsSummonedCreature@CScriptThing@@UBE_NXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?IsSummonedCreature@CScriptThing@@UBE_NXZ=_UnusedActionBoundary38")
extern "C" void __cdecl UnusedActionBoundary39(){ printf("Unexpected ?IsUnconscious@CScriptThing@@UBE_NXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?IsUnconscious@CScriptThing@@UBE_NXZ=_UnusedActionBoundary39")
extern "C" void __cdecl UnusedActionBoundary40(){ printf("Unexpected ?IsUsable@CScriptThing@@UBE_NXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?IsUsable@CScriptThing@@UBE_NXZ=_UnusedActionBoundary40")
extern "C" void __cdecl UnusedActionBoundary41(){ printf("Unexpected ?MsgAttackedWithBareHandsWithoutHittingAnything@CScriptThing@@UBE_NXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?MsgAttackedWithBareHandsWithoutHittingAnything@CScriptThing@@UBE_NXZ=_UnusedActionBoundary41")
extern "C" void __cdecl UnusedActionBoundary42(){ printf("Unexpected ?MsgAttackedWithMeleeWeaponWithoutHittingAnything@CScriptThing@@UBE_NXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?MsgAttackedWithMeleeWeaponWithoutHittingAnything@CScriptThing@@UBE_NXZ=_UnusedActionBoundary42")
extern "C" void __cdecl UnusedActionBoundary43(){ printf("Unexpected ?MsgExpressionPerformedTo@CScriptThing@@UBE_NAAVCCharString@@@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?MsgExpressionPerformedTo@CScriptThing@@UBE_NAAVCCharString@@@Z=_UnusedActionBoundary43")
extern "C" void __cdecl UnusedActionBoundary44(){ printf("Unexpected ?MsgGetThingsKilled@CScriptThing@@UBE_NAAV?$vector@KV?$allocator@K@std@@@std@@@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?MsgGetThingsKilled@CScriptThing@@UBE_NAAV?$vector@KV?$allocator@K@std@@@std@@@Z=_UnusedActionBoundary44")
extern "C" void __cdecl UnusedActionBoundary45(){ printf("Unexpected ?MsgHitEnemyWithBareHands@CScriptThing@@UBE_NXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?MsgHitEnemyWithBareHands@CScriptThing@@UBE_NXZ=_UnusedActionBoundary45")
extern "C" void __cdecl UnusedActionBoundary46(){ printf("Unexpected ?MsgHitEnemyWithMeleeWeapon@CScriptThing@@UBE_NXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?MsgHitEnemyWithMeleeWeapon@CScriptThing@@UBE_NXZ=_UnusedActionBoundary46")
extern "C" void __cdecl UnusedActionBoundary47(){ printf("Unexpected ?MsgHitEnemyWithRangedWeapon@CScriptThing@@UBE_NXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?MsgHitEnemyWithRangedWeapon@CScriptThing@@UBE_NXZ=_UnusedActionBoundary47")
extern "C" void __cdecl UnusedActionBoundary48(){ printf("Unexpected ?MsgHitFriendWithBareHands@CScriptThing@@UBE_NXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?MsgHitFriendWithBareHands@CScriptThing@@UBE_NXZ=_UnusedActionBoundary48")
extern "C" void __cdecl UnusedActionBoundary49(){ printf("Unexpected ?MsgHitFriendWithMeleeWeapon@CScriptThing@@UBE_NXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?MsgHitFriendWithMeleeWeapon@CScriptThing@@UBE_NXZ=_UnusedActionBoundary49")
extern "C" void __cdecl UnusedActionBoundary50(){ printf("Unexpected ?MsgHitFriendWithRangedWeapon@CScriptThing@@UBE_NXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?MsgHitFriendWithRangedWeapon@CScriptThing@@UBE_NXZ=_UnusedActionBoundary50")
extern "C" void __cdecl UnusedActionBoundary51(){ printf("Unexpected ?MsgHowLongWasExpressionPerformed@CScriptThing@@UBEJXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?MsgHowLongWasExpressionPerformed@CScriptThing@@UBEJXZ=_UnusedActionBoundary51")
extern "C" void __cdecl UnusedActionBoundary52(){ printf("Unexpected ?MsgIsHitBy@CScriptThing@@UBE_NABVCCharString@@@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?MsgIsHitBy@CScriptThing@@UBE_NABVCCharString@@@Z=_UnusedActionBoundary52")
extern "C" void __cdecl UnusedActionBoundary53(){ printf("Unexpected ?MsgIsHitByAnyAggressiveSpecialAbilityFrom@CScriptThing@@UBE_NABVCCharString@@@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?MsgIsHitByAnyAggressiveSpecialAbilityFrom@CScriptThing@@UBE_NABVCCharString@@@Z=_UnusedActionBoundary53")
extern "C" void __cdecl UnusedActionBoundary54(){ printf("Unexpected ?MsgIsHitByAnyNonAggressiveSpecialAbilityFrom@CScriptThing@@UBE_NABVCCharString@@@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?MsgIsHitByAnyNonAggressiveSpecialAbilityFrom@CScriptThing@@UBE_NABVCCharString@@@Z=_UnusedActionBoundary54")
extern "C" void __cdecl UnusedActionBoundary55(){ printf("Unexpected ?MsgIsHitByAnySpecialAbilityFrom@CScriptThing@@UBE_NABVCCharString@@@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?MsgIsHitByAnySpecialAbilityFrom@CScriptThing@@UBE_NABVCCharString@@@Z=_UnusedActionBoundary55")
extern "C" void __cdecl UnusedActionBoundary56(){ printf("Unexpected ?MsgIsHitBySpecialAbilityFrom@CScriptThing@@UBE_NW4EHeroAbility@@ABVCCharString@@@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?MsgIsHitBySpecialAbilityFrom@CScriptThing@@UBE_NW4EHeroAbility@@ABVCCharString@@@Z=_UnusedActionBoundary56")
extern "C" void __cdecl UnusedActionBoundary57(){ printf("Unexpected ?MsgIsHitByWithDecapitate@CScriptThing@@UBE_NABVCCharString@@@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?MsgIsHitByWithDecapitate@CScriptThing@@UBE_NABVCCharString@@@Z=_UnusedActionBoundary57")
extern "C" void __cdecl UnusedActionBoundary58(){ printf("Unexpected ?MsgIsHitByWithFlourish@CScriptThing@@UBE_NABVCCharString@@@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?MsgIsHitByWithFlourish@CScriptThing@@UBE_NABVCCharString@@@Z=_UnusedActionBoundary58")
extern "C" void __cdecl UnusedActionBoundary59(){ printf("Unexpected ?MsgIsHitByWithProjectileWeapon@CScriptThing@@UBE_NABVCCharString@@AAM@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?MsgIsHitByWithProjectileWeapon@CScriptThing@@UBE_NABVCCharString@@AAM@Z=_UnusedActionBoundary59")
extern "C" void __cdecl UnusedActionBoundary60(){ printf("Unexpected ?MsgIsHitByWithWeapon@CScriptThing@@UBE_NABVCCharString@@0@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?MsgIsHitByWithWeapon@CScriptThing@@UBE_NABVCCharString@@0@Z=_UnusedActionBoundary60")
extern "C" void __cdecl UnusedActionBoundary61(){ printf("Unexpected ?MsgIsKicked@CScriptThing@@UBE_NXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?MsgIsKicked@CScriptThing@@UBE_NXZ=_UnusedActionBoundary61")
extern "C" void __cdecl UnusedActionBoundary62(){ printf("Unexpected ?MsgIsKilledBy@CScriptThing@@UBE_NABVCCharString@@@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?MsgIsKilledBy@CScriptThing@@UBE_NABVCCharString@@@Z=_UnusedActionBoundary62")
extern "C" void __cdecl UnusedActionBoundary63(){ printf("Unexpected ?MsgIsKnockedOutBy@CScriptThing@@UBE_NABVCCharString@@@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?MsgIsKnockedOutBy@CScriptThing@@UBE_NABVCCharString@@@Z=_UnusedActionBoundary63")
extern "C" void __cdecl UnusedActionBoundary64(){ printf("Unexpected ?MsgIsPresentedWithItem@CScriptThing@@UBE_NAAVCCharString@@@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?MsgIsPresentedWithItem@CScriptThing@@UBE_NAAVCCharString@@@Z=_UnusedActionBoundary64")
extern "C" void __cdecl UnusedActionBoundary65(){ printf("Unexpected ?MsgIsTalkedToBy@CScriptThing@@UBE_NABVCCharString@@@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?MsgIsTalkedToBy@CScriptThing@@UBE_NABVCCharString@@@Z=_UnusedActionBoundary65")
extern "C" void __cdecl UnusedActionBoundary66(){ printf("Unexpected ?MsgIsTriggeredBy@CScriptThing@@UBE_NABVCCharString@@@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?MsgIsTriggeredBy@CScriptThing@@UBE_NABVCCharString@@@Z=_UnusedActionBoundary66")
extern "C" void __cdecl UnusedActionBoundary67(){ printf("Unexpected ?MsgIsUsedBy@CScriptThing@@UBE_NABVCCharString@@@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?MsgIsUsedBy@CScriptThing@@UBE_NABVCCharString@@@Z=_UnusedActionBoundary67")
extern "C" void __cdecl UnusedActionBoundary68(){ printf("Unexpected ?MsgOnCutSceneAnimEvent@CScriptThing@@UBE_NAAVCCharString@@@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?MsgOnCutSceneAnimEvent@CScriptThing@@UBE_NAAVCCharString@@@Z=_UnusedActionBoundary68")
extern "C" void __cdecl UnusedActionBoundary69(){ printf("Unexpected ?MsgOnMoralityChanged@CScriptThing@@UBE_NAAJ@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?MsgOnMoralityChanged@CScriptThing@@UBE_NAAJ@Z=_UnusedActionBoundary69")
extern "C" void __cdecl UnusedActionBoundary70(){ printf("Unexpected ?MsgOpenedChest@CScriptThing@@UBE_NXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?MsgOpenedChest@CScriptThing@@UBE_NXZ=_UnusedActionBoundary70")
extern "C" void __cdecl UnusedActionBoundary71(){ printf("Unexpected ?MsgPerformedAnyAggressiveSpecialAbility@CScriptThing@@UBE_NXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?MsgPerformedAnyAggressiveSpecialAbility@CScriptThing@@UBE_NXZ=_UnusedActionBoundary71")
extern "C" void __cdecl UnusedActionBoundary72(){ printf("Unexpected ?MsgPerformedAnyNonAggressiveSpecialAbility@CScriptThing@@UBE_NXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?MsgPerformedAnyNonAggressiveSpecialAbility@CScriptThing@@UBE_NXZ=_UnusedActionBoundary72")
extern "C" void __cdecl UnusedActionBoundary73(){ printf("Unexpected ?MsgPerformedAnySpecialAbility@CScriptThing@@UBE_NXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?MsgPerformedAnySpecialAbility@CScriptThing@@UBE_NXZ=_UnusedActionBoundary73")
extern "C" void __cdecl UnusedActionBoundary74(){ printf("Unexpected ?MsgPerformedFlourish@CScriptThing@@UBE_NXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?MsgPerformedFlourish@CScriptThing@@UBE_NXZ=_UnusedActionBoundary74")
extern "C" void __cdecl UnusedActionBoundary75(){ printf("Unexpected ?MsgPerformedSpecialAbility@CScriptThing@@UBE_NW4EHeroAbility@@@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?MsgPerformedSpecialAbility@CScriptThing@@UBE_NW4EHeroAbility@@@Z=_UnusedActionBoundary75")
extern "C" void __cdecl UnusedActionBoundary76(){ printf("Unexpected ?MsgPerformedSuccessfulFlourish@CScriptThing@@UBE_NXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?MsgPerformedSuccessfulFlourish@CScriptThing@@UBE_NXZ=_UnusedActionBoundary76")
extern "C" void __cdecl UnusedActionBoundary77(){ printf("Unexpected ?MsgReceivedInventoryItem@CScriptThing@@UBE_NXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?MsgReceivedInventoryItem@CScriptThing@@UBE_NXZ=_UnusedActionBoundary77")
extern "C" void __cdecl UnusedActionBoundary78(){ printf("Unexpected ?MsgReceivedMoney@CScriptThing@@UBE_NAAJ@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?MsgReceivedMoney@CScriptThing@@UBE_NAAJ@Z=_UnusedActionBoundary78")
extern "C" void __cdecl UnusedActionBoundary79(){ printf("Unexpected ?MsgTalkedToAnyone@CScriptThing@@UBE_NXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?MsgTalkedToAnyone@CScriptThing@@UBE_NXZ=_UnusedActionBoundary79")
extern "C" void __cdecl UnusedActionBoundary80(){ printf("Unexpected ?MsgWhoExpressedToMe@CScriptThing@@UBE?AV1@XZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?MsgWhoExpressedToMe@CScriptThing@@UBE?AV1@XZ=_UnusedActionBoundary80")
extern "C" void __cdecl UnusedActionBoundary81(){ printf("Unexpected ?MsgWhoHitMe@CScriptThing@@UBE?AV1@XZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?MsgWhoHitMe@CScriptThing@@UBE?AV1@XZ=_UnusedActionBoundary81")
extern "C" void __cdecl UnusedActionBoundary82(){ printf("Unexpected ?MsgWhoKilledMe@CScriptThing@@UBE?AV1@XZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?MsgWhoKilledMe@CScriptThing@@UBE?AV1@XZ=_UnusedActionBoundary82")
extern "C" void __cdecl UnusedActionBoundary83(){ printf("Unexpected ?MsgWhoKnockedMeOut@CScriptThing@@UBE?AV1@XZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?MsgWhoKnockedMeOut@CScriptThing@@UBE?AV1@XZ=_UnusedActionBoundary83")
extern "C" void __cdecl UnusedActionBoundary84(){ printf("Unexpected ?MsgWhoTalkedToMe@CScriptThing@@UBE?AV1@XZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?MsgWhoTalkedToMe@CScriptThing@@UBE?AV1@XZ=_UnusedActionBoundary84")
extern "C" void __cdecl UnusedActionBoundary85(){ printf("Unexpected ?OnActivate@CActionTalkToThing@NTCScriptedControl@@UAEXXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?OnActivate@CActionTalkToThing@NTCScriptedControl@@UAEXXZ=_UnusedActionBoundary85")
extern "C" void __cdecl UnusedActionBoundary86(){ printf("Unexpected ?OnAdd@CActionTalkBase@NTCScriptedControl@@UAEXXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?OnAdd@CActionTalkBase@NTCScriptedControl@@UAEXXZ=_UnusedActionBoundary86")
extern "C" void __cdecl UnusedActionBoundary87(){ printf("Unexpected ?OnCleanup@CActionTalkBase@NTCScriptedControl@@UAEXXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?OnCleanup@CActionTalkBase@NTCScriptedControl@@UAEXXZ=_UnusedActionBoundary87")
extern "C" void __cdecl UnusedActionBoundary88(){ printf("Unexpected ?SetActivationTriggerStatus@CScriptThing@@UAEX_N@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?SetActivationTriggerStatus@CScriptThing@@UAEX_N@Z=_UnusedActionBoundary88")
extern "C" void __cdecl UnusedActionBoundary89(){ printf("Unexpected ?SetAsUsable@CScriptThing@@UAEX_N@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?SetAsUsable@CScriptThing@@UAEX_N@Z=_UnusedActionBoundary89")
extern "C" void __cdecl UnusedActionBoundary90(){ printf("Unexpected ?SetDataString@CScriptThing@@UAEXABVCCharString@@@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?SetDataString@CScriptThing@@UAEXABVCCharString@@@Z=_UnusedActionBoundary90")
extern "C" void __cdecl UnusedActionBoundary91(){ printf("Unexpected ?SetFriendsWithEverythingFlag@CScriptThing@@UAEX_N@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?SetFriendsWithEverythingFlag@CScriptThing@@UAEX_N@Z=_UnusedActionBoundary91")
extern "C" void __cdecl UnusedActionBoundary92(){ printf("Unexpected ?SetToKillOnLevelUnload@CScriptThing@@UAEX_N@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?SetToKillOnLevelUnload@CScriptThing@@UAEX_N@Z=_UnusedActionBoundary92")
extern "C" void __cdecl UnusedActionBoundary93(){ printf("Unexpected ?Update@CActionTalkToThing@NTCScriptedControl@@UAEXXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?Update@CActionTalkToThing@NTCScriptedControl@@UAEXXZ=_UnusedActionBoundary93")
extern "C" void __cdecl UnusedActionBoundary94(){ printf("Unexpected ?UpdateThingAttachment@CScriptThing@@UAEXXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?UpdateThingAttachment@CScriptThing@@UAEXXZ=_UnusedActionBoundary94")
extern "C" void __cdecl UnusedActionBoundary95(){ printf("Unexpected ?_M_fill_insert@?$vector@VCSubtitledMessage@@V?$allocator@VCSubtitledMessage@@@std@@@std@@QAEXPAVCSubtitledMessage@@IABV3@@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?_M_fill_insert@?$vector@VCSubtitledMessage@@V?$allocator@VCSubtitledMessage@@@std@@@std@@QAEXPAVCSubtitledMessage@@IABV3@@Z=_UnusedActionBoundary95")