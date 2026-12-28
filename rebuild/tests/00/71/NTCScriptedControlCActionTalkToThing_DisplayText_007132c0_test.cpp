#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <new>
// Widths and field offsets are checked against the shared engine declarations.
template<class T> static T ReadField(const void* p,unsigned offset) { T x; memcpy(&x,static_cast<const unsigned char*>(p)+offset,sizeof(T));return x; }

#define FABLE_RETAIL_CTHING_MOREACCESS
#define FABLE_RETAIL_CMAINGAMECOMPONENT_TEXTBANK
#define FABLE_RETAIL_CSUBTITLERENDERER_CLEAR
#define FABLE_RETAIL_CSUBTITLERENDERER_CLICKPAST
#define FABLE_RETAIL_CSUBTITLERENDERER_SETTEXT
#define FABLE_RETAIL_CSUBTITLERENDERER_SETTEXT_CHAR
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
extern "C" void __fastcall CallSelected(NTCScriptedControl::CActionTalkToThing*,void*);
#pragma comment(linker, "/alternatename:@CallSelected@8=?DisplayText@CActionTalkToThing@NTCScriptedControl@@MAEXXZ")


typedef NTCScriptedControl::CActionTalkToThing Action;
template<class T> struct Slot {union {double alignment;unsigned char b[sizeof(T)];};T* get(){return reinterpret_cast<T*>(b);}};
static Slot<Action> action;
static Slot<CPlayerGui> gui;
static Slot<CTCScriptedControl> script;
static Slot<CThing> owner;
static Slot<CMainGameComponent> game;
static union { double align; unsigned char bytes[2*sizeof(CSubtitledMessage)]; } messages;
static unsigned char fontAddress, payload[6],thirdButtonData[64];
static int state, cleared, displayed, copied, destroyed, created, converted, compared;
static CWideString* expectedSource;
static void store(void* dest,unsigned offset,void* value){memcpy((char*)dest+offset,&value,sizeof value);}
extern "C" {CPlayerGui* ActiveGui[2]={0,0};long SubtitleFPS=25;}
#pragma comment(linker,"/alternatename:?PClass@?$CTBaseSingletonNoDefaultAlloc@VCPlayerGui@@@@0V?$CCountedPointer@VCPlayerGui@@@@A=_ActiveGui")
#pragma comment(linker,"/alternatename:?ConstantFPS@CMainGameComponent@@1JA=_SubtitleFPS")
const CMainGameComponent& CThing::PeekComponent() const {if(this!=owner.get() || !cleared || displayed)abort();return *game.get();}
static int kind(){return state/4;}
static int token(const CWideString& s){for(int i=0;i<6;++i)if(ReadField<void*>(&s,0)==&payload[i])return i;abort();return -1;}
CWideString::CWideString(const wchar_t* s){if(!s || s[0]!=0 && s[1]!=0)abort();int id=*s==0?1:(int)(*s-L'0');if(id<1 || id>4)abort();PStringData=(CWideStringData*)&payload[id];++created;}
CWideString::CWideString(const CWideString& other){if(&other==expectedSource)++copied;PStringData=other.PStringData;++created;}
CWideString::~CWideString(){if(token(*this)<0)abort();++destroyed;}
CWideString CCharString::ToWideString() const {int i;for(i=0;i<3;++i)if((const void*)this==(void*)(action.b+0x94+i*4))break;if(i>=3)abort();++converted;wchar_t t[2]={(wchar_t)(L'2'+i),0};return CWideString(t);}
extern "C" bool __fastcall EmptyButton(const void* self,void*,const char* what){if(self!=thirdButtonData || !what || *what)abort();++compared;return kind()==2;}
#pragma comment(linker,"/alternatename:??8?$CBasicString@D@@QBE_NPBD@Z=@EmptyButton@12")
void CSubtitleRenderer::Clear(bool now){if((void*)this!=gui.b+0x18 || now || cleared || displayed)abort();++cleared;}
static void display(const CSubtitleRenderer* self,const CFontBank& font,const CWideString& text,unsigned long flags,float time,bool click,bool pause,int choices){
 if((const void*)self!=gui.b+0x18 || (const void*)&font!=&fontAddress || token(text)!=0 || cleared!=1 || copied!=1 || displayed || click || !pause)abort();
 if(choices){if(flags!=4 || time!=0 || choices!=(kind()==3?3:2))abort();}else{long duration=ReadField<long>(action.b,0x48);if(kind() || time!=float(duration)/SubtitleFPS || flags!=unsigned((state&1)?0x813:0x13))abort();}++displayed;
}
void CSubtitleRenderer::SetText(const CFontBank& f,const CWideString& t,unsigned long flags,float time,bool click,bool pause){display(this,f,t,flags,time,click,pause,0);}
void CSubtitleRenderer::SetText(const CFontBank& f,const CWideString& t,const CWideString& name,const CWideString& b1,const CWideString& b2,unsigned long flags,float time,bool click,bool pause){if(token(name)!=1 || token(b1)!=2 || token(b2)!=3)abort();display(this,f,t,flags,time,click,pause,2);}
void CSubtitleRenderer::SetText(const CFontBank& f,const CWideString& t,const CWideString& name,const CWideString& b1,const CWideString& b2,const CWideString& b3,unsigned long flags,float time,bool click,bool pause){if(token(name)!=1 || token(b1)!=2 || token(b2)!=3 || token(b3)!=4)abort();display(this,f,t,flags,time,click,pause,3);}
int main(){ActiveGui[0]=gui.get();store(script.b,4,owner.get());store(game.b,0x1614c,&fontAddress);
 for(state=0;state<16;++state){memset(action.b,0,sizeof action.b);memset(gui.b,0,sizeof gui.b);cleared=displayed=copied=destroyed=created=converted=compared=0;
 store(action.b,4,script.get());store(action.b,0x30,messages.bytes);int current=state&1;memcpy(action.b+0x3c,&current,4);expectedSource=(CWideString*)(messages.bytes+sizeof(CSubtitledMessage)*current+0xc);store(expectedSource,0,&payload[0]);long duration=(state&2)?-125:175;memcpy(action.b+0x48,&duration,4);
 action.b[0x73]=(state&2)!=0;action.b[0x91]=kind()!=0;action.b[0x92]=(state&1)!=0;gui.b[0xff]=1;if(kind()>=2)store(action.b,0x9c,thirdButtonData);
 CallSelected(action.get(),0);
 if(displayed!=1 || cleared!=1 || gui.b[0xff]!=(kind()!=0 || (state&2)!=0) || copied!=1 || created!=destroyed || converted!=(kind()==0?0:kind()==3?3:2) || compared!=int(kind()>=2))return 1;
 }puts("007132c0_TEST PASS");return 0;}

// Uncalled sibling service and virtual-table boundaries in this production object.
extern "C" void __cdecl UnusedActionBoundary0(){ printf("Unexpected ??0CWideString@@QAE@ABV0@@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:??0CWideString@@QAE@ABV0@@Z=_UnusedActionBoundary0")
extern "C" void __cdecl UnusedActionBoundary1(){ printf("Unexpected ??0CWideString@@QAE@PBG@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:??0CWideString@@QAE@PBG@Z=_UnusedActionBoundary1")
extern "C" void __cdecl UnusedActionBoundary2(){ printf("Unexpected ??1CWideString@@QAE@XZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:??1CWideString@@QAE@XZ=_UnusedActionBoundary2")
extern "C" void __cdecl UnusedActionBoundary3(){ printf("Unexpected ?Clear@CSubtitleRenderer@@QAEX_N@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?Clear@CSubtitleRenderer@@QAEX_N@Z=_UnusedActionBoundary3")
extern "C" void __cdecl UnusedActionBoundary4(){ printf("Unexpected ?PeekComponent@CThing@@QBEABVCMainGameComponent@@XZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?PeekComponent@CThing@@QBEABVCMainGameComponent@@XZ=_UnusedActionBoundary4")
extern "C" void __cdecl UnusedActionBoundary5(){ printf("Unexpected ?SetText@CSubtitleRenderer@@QAEXABVCFontBank@@ABVCWideString@@1111KM_N2@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?SetText@CSubtitleRenderer@@QAEXABVCFontBank@@ABVCWideString@@1111KM_N2@Z=_UnusedActionBoundary5")
extern "C" void __cdecl UnusedActionBoundary6(){ printf("Unexpected ?SetText@CSubtitleRenderer@@QAEXABVCFontBank@@ABVCWideString@@111KM_N2@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?SetText@CSubtitleRenderer@@QAEXABVCFontBank@@ABVCWideString@@111KM_N2@Z=_UnusedActionBoundary6")
extern "C" void __cdecl UnusedActionBoundary7(){ printf("Unexpected ?SetText@CSubtitleRenderer@@QAEXABVCFontBank@@ABVCWideString@@KM_N2@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?SetText@CSubtitleRenderer@@QAEXABVCFontBank@@ABVCWideString@@KM_N2@Z=_UnusedActionBoundary7")
extern "C" void __cdecl UnusedActionBoundary8(){ printf("Unexpected ?ToWideString@CCharString@@QBE?AVCWideString@@XZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?ToWideString@CCharString@@QBE?AVCWideString@@XZ=_UnusedActionBoundary8")
// The other functions of the unit: DisplayText and Update of CActionOverheadTalkToThing. Neither runs here.
extern "C" void __cdecl UnusedActionBoundary9(){ printf("Unexpected ?\?4CWideString@@QAEABV0@ABV0@@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:??4CWideString@@QAEABV0@ABV0@@Z=_UnusedActionBoundary9")
extern "C" void __cdecl UnusedActionBoundary10(){ printf("Unexpected ?GetAsCharArray@CWideString@@QBEPBGXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?GetAsCharArray@CWideString@@QBEPBGXZ=_UnusedActionBoundary10")
extern "C" void __cdecl UnusedActionBoundary11(){ printf("Unexpected ?GetLength@CWideString@@QBEJXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?GetLength@CWideString@@QBEJXZ=_UnusedActionBoundary11")
extern "C" void __cdecl UnusedActionBoundary12(){ printf("Unexpected ?SetAsSubString@CWideString@@QAEXPBGJ@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?SetAsSubString@CWideString@@QAEXPBGJ@Z=_UnusedActionBoundary12")
extern "C" void __cdecl UnusedActionBoundary13(){ printf("Unexpected ?SetEmoteText@CTCEmoteIcon@@QAEXW4EEmotePriority@1@ABVCWideString@@MM@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?SetEmoteText@CTCEmoteIcon@@QAEXW4EEmotePriority@1@ABVCWideString@@MM@Z=_UnusedActionBoundary13")
extern "C" void __cdecl UnusedActionBoundary14(){ printf("Unexpected ?\?0CWideString@@QAE@XZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:??0CWideString@@QAE@XZ=_UnusedActionBoundary14")
extern "C" void __cdecl UnusedActionBoundary15(){ printf("Unexpected ?Update@CActionTalkBase@NTCScriptedControl@@UAEXXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?Update@CActionTalkBase@NTCScriptedControl@@UAEXXZ=_UnusedActionBoundary15")
