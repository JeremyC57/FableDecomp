#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <new>
// Widths and field offsets are checked against the shared engine declarations.
template<class T> static T ReadField(const void* p,unsigned offset) { T x; memcpy(&x,static_cast<const unsigned char*>(p)+offset,sizeof(T));return x; }

#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CWORLD_GAMESCRIPTINTERFACE
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_SUSPENDABLE_PROCESS
#define FABLE_RETAIL_CASUSPENDABLEPROCESS_ACTIVE_PASS27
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
#include "engine/CGameScriptInterface.h"
#include "engine/CWorld.h"
#include "engine/CASuspendableProcess.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/CTCFireheartMinigame.h"
#undef private
#undef protected
extern "C" void __fastcall CallSelected(CTCFireheartMinigame*,void*,long,long,bool);
#pragma comment(linker, "/alternatename:@CallSelected@20=?SetHeroPos@CTCFireheartMinigame@@QAEXJJ_N@Z")


template<class T> struct Slot {union{double alignment;unsigned char b[sizeof(T)];};T* get(){return reinterpret_cast<T*>(b);}};
static Slot<CTCFireheartMinigame> board;
static Slot<CThing> hero,markers[16];
static Slot<CTCScriptedControl> control;
static Slot<CTCPhysicsBase> physics;
static Slot<CWorld> world;
static C3DVector position;
static unsigned char script[sizeof(CGameScriptInterface)];
static void* physicalSlots[31];static void* scriptSlots[9];
static std::pair<ETCInterfaceType,CTCBase*> component[2];
static int index,queries,teleports,starts,handles,destructors,ctors,queued;
static void* pending;static const void* handle;
static void put(void* obj,unsigned off,const void* value){memcpy((char*)obj+off,&value,4);}
static void word(void* obj,unsigned off,unsigned v){memcpy((char*)obj+off,&v,4);}
extern "C" { CASuspendableProcess* Active=0; }
#pragma comment(linker,"/alternatename:?PActiveProcess@CASuspendableProcess@@1PAV1@A=_Active")
const C3DVector& CThing::GetPos() const{if(this!=markers[index].get() || queries++)abort();return position;}
static void __fastcall SetPosition(CTCPhysicsBase* self,void*,const C3DVector& p){if(self!=physics.get() || &p!=&position || teleports++)abort();}
CWorld& CTCBase::GetWorld() const {if((void*)this!=board.b || !Active)abort();return *world.get();}
extern "C" CScriptThing* __fastcall HeroHandle(CThing* self,void*,CScriptThing* out){if(self!=hero.get() || handles++)abort();handle=out;memset(out,0,sizeof(*out));return out;}
#pragma comment(linker,"/alternatename:?GetScriptThing@CThing@@QBE?AVCScriptThing@@XZ=@HeroHandle@12")
extern "C" void __fastcall DropHandle(CScriptThing* self,void*){if(self!=handle || !starts || destructors++)abort();}
#pragma comment(linker,"/alternatename:??1CScriptThing@@UAE@XZ=@DropHandle@8")
static bool __fastcall Start(void* self,void*,const CScriptThing& thing,CScriptGameResourceObjectScriptedThingBase& target,EScriptAIPriority p){if(self!=script || &thing!=handle || (void*)&target!=board.b+0x78 || int(p)!=4 || starts++)abort();return true;}
extern "C" void* __fastcall Move(NTCScriptedControl::CActionMoveTo* self,void*,const C3DVector& p,EMovementType type,float dist,bool face,bool avoid){if(&p!=&position || type!=AI_MOVEMENT_WALKING || dist!=0 || !face || avoid || ctors++)abort();pending=self;return self;}
#pragma comment(linker,"/alternatename:??0CActionMoveTo@NTCScriptedControl@@QAE@ABVC3DVector@@W4EMovementType@@M_N2@Z=@Move@28")
void CTCScriptedControl::AddAction(CActionBase* a){if(this!=control.get() || a!=pending || queued++)abort();::operator delete(a);}
int main(){put(board.b,4,hero.get());put(hero.b,0x60,physics.get());put(physics.b,0,physicalSlots);physicalSlots[30]=(void*)&SetPosition;
 word(hero.b,0x20,1UL<<31);component[0].first=(ETCInterfaceType)0x1f;component[0].second=(CTCBase*)control.get();put(hero.b,0x44,component);put(hero.b,0x48,component+1);put(hero.b,0x4c,component+1);
 put(world.b,0x38,script);put(script,0,scriptSlots);scriptSlots[8]=(void*)&Start;for(int i=0;i<16;++i)put(board.b,12+i*4,markers[i].get());
 for(index=0;index<16;++index)for(int mode=0;mode<8;++mode){long x=index/4,y=index%4;bool same=mode&1,instant=mode&2;
 word(board.b,0x68,same?x:99);word(board.b,0x6c,same?y:98);board.b[0x70]=0;Active=(mode&4)?(CASuspendableProcess*)hero.b:0;
 queries=teleports=starts=handles=destructors=ctors=queued=0;handle=pending=0;CallSelected(board.get(),0,x,y,instant);
 if(ReadField<long>(board.b,0x68)!=x || ReadField<long>(board.b,0x6c)!=y || queries!=int(!same) || teleports!=int(!same && instant) || queued!=int(!same && !instant) || ctors!=queued || board.b[0x70]!=queued || starts!=int(queued && Active) || handles!=starts || destructors!=starts)return 1;
 }puts("007e7760_TEST PASS");return 0;}

// Uncalled sibling service and virtual-table boundaries in this production object.
extern "C" void __cdecl UnusedActionBoundary0(){ printf("Unexpected ?AddAction@CTCScriptedControl@@QAEXPAVCActionBase@1@@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?AddAction@CTCScriptedControl@@QAEXPAVCActionBase@1@@Z=_UnusedActionBoundary0")
extern "C" void __cdecl UnusedActionBoundary1(){ printf("Unexpected ?GetPos@CThing@@QBEABVC3DVector@@XZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?GetPos@CThing@@QBEABVC3DVector@@XZ=_UnusedActionBoundary1")
extern "C" void __cdecl UnusedActionBoundary2(){ printf("Unexpected ?GetWorld@CTCBase@@IBEAAVCWorld@@XZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?GetWorld@CTCBase@@IBEAAVCWorld@@XZ=_UnusedActionBoundary2")