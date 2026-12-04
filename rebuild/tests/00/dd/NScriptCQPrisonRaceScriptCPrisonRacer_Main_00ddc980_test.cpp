#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <new>
// Widths and field offsets are checked against the shared engine declarations.
template<class T> static T ReadField(const void* p,unsigned offset) { T x; memcpy(&x,static_cast<const unsigned char*>(p)+offset,sizeof(T));return x; }

#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTSCRIPTEDTHINGBASE_OUTOFLINE_DTOR
#define FABLE_RETAIL_SCRIPTEDTHING_FOLLOW_ROUTE
#define FABLE_RETAIL_SCRIPT_MOVE_ENUM
#define FABLE_RETAIL_PRISONRACER_MAIN
#define FABLE_RETAIL_CQ_PRISONRACESCRIPT_MAIN
#define FABLE_RETAIL_STLP_VECTOR_DTOR_OUTOFLINE
#include "fable_compiler.h"
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"
#include "engine/CGameScriptInterface.h"
#include "engine/CQ_PrisonRaceScript.h"
#include "engine/EScriptEntityMoveType.h"
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/fable_script_def_global.h"          // pGlobalScriptDef 0x0143E90C (CDefPointer<const CScriptDef>; agentNF60: was a local CScriptDef model and `CScriptDef* pGlobalScriptDef`)
#include "engine/CTimer.h"
#undef private
#undef protected
extern "C" void __fastcall CallSelected(NScript::CQ_PrisonRaceScript::CPrisonRacer*,void*);
#pragma comment(linker, "/alternatename:@CallSelected@8=?Main@CPrisonRacer@CQ_PrisonRaceScript@NScript@@EAEXXZ")


typedef NScript::CQ_PrisonRaceScript Race;
typedef Race::CPrisonRacer Racer;
template<class T> struct Slot {union{double align;unsigned char b[sizeof(T)];};T* get(){return reinterpret_cast<T*>(b);}};
static Slot<Race> race;static Slot<Racer> racer;static Slot<CScriptDef> definition;
static unsigned char game[12],markerImp[8],checkA[8],checkB[8],wardenImp[8];
static void* handleTable[4];static void* slots[656];static void* impSlots[76];
static int mode,frames,tries,checks,speeds,registered,deregistered,times[2],moves,clears,sprints,slows,distances,started,resourceEnds,objectStarts,strings,strEnds,casts;
static void* racerHandle;static void* warden;
static const char* text(const CCharString& s){return ReadField<const char*>(&s,0);}
static void put(void* self,unsigned off,const void* p){memcpy((char*)self+off,&p,4);}
static void word(void* self,unsigned off,long n){memcpy((char*)self+off,&n,4);}
static void num(void* self,unsigned off,float n){memcpy((char*)self+off,&n,4);}
extern "C" {CGameScriptInterfaceBase* TimerInterface=0;const CScriptDef* ScriptDefinition=0;}
#pragma comment(linker,"/alternatename:?pDSTGame@@3PAVCGameScriptInterfaceBase@@A=_TimerInterface")
#pragma comment(linker,"/alternatename:?pGlobalScriptDef@@3V?$CDefPointer@$$CBVCScriptDef@@@@A=_ScriptDefinition")
static CScriptThing* handle(CScriptThing* out,void* tag){memset(out,0,sizeof(*out));put(out,0,handleTable);put(out,4,tag);return out;}
static void requireGame(void* self){if(self!=game)abort();}
static void __fastcall Frame(void* self,void*){requireGame(self);if(++frames>9)abort();if(mode==1 && frames==2)race.b[0x49]=1;for(int i=0;i<2;++i)if(times[i]>0)--times[i];}
static bool __fastcall Start(void* self,void*,const CScriptThing& me,CScriptGameResourceObjectScriptedThingBase& res,EScriptAIPriority pr){requireGame(self);if((void*)&me!=racer.b+8 || int(pr)!=4 || &res!=racerHandle)abort();++tries;return mode==2?false:(mode==3?tries>=2:true);}
bool CEntityScriptBase::IsActiveThreadTerminating() const {if((void*)this!=racer.b || ++checks>100)abort();if(mode==0)return frames>=2;if(mode==1)return frames>=2 && checks>=3;if(mode==2)return frames>=2;if(mode==3)return tries>=2;return frames>=3;}
extern "C" void* __fastcall ObjectStart(CBaseObject* p,void*){++objectStarts;return p;}
#pragma comment(linker,"/alternatename:??0CBaseObject@@IAE@XZ=@ObjectStart@8")
bool CScriptGameResourceObjectScriptedThingBase::IsValid() const{racerHandle=(void*)this;return mode&1;}
void CScriptGameResourceObjectScriptedThingBase::Release(){if(this!=racerHandle)abort();++started;}
extern "C" void __fastcall EndResource(CScriptGameResourceObjectScriptedThingBase* p,void*){if(p!=racerHandle)abort();++resourceEnds;}
#pragma comment(linker,"/alternatename:??1CScriptGameResourceObjectScriptedThingBase@@UAE@XZ=@EndResource@8")
CCharString::CCharString(const char* s,long n){if(!s || n!=-1)abort();put(this,0,s);++strings;}
CCharString::~CCharString(){++strEnds;}
static void __fastcall Speed(void* self,void*,const CScriptThing& me,float actual){requireGame(self);if((void*)&me!=racer.b+8)abort();const int prev=ReadField<long>(race.b,0x4c);const float base=(speeds && sprints==slows)?12.0f:10.0f;float exp=base-float(prev)*0.02f;if(actual-exp>0.0001f || exp-actual>0.0001f)abort();++speeds;}
static CScriptThing* __fastcall Find(void* self,void*,CScriptThing* dst,const CCharString& name){requireGame(self);if(strcmp(text(name),"PrisonRaceWarden"))abort();warden=dst;return handle(dst,wardenImp);}
static CScriptThing* __fastcall Nearest(void* self,void*,CScriptThing* dst,const CScriptThing& me,const CCharString& name){requireGame(self);if((void*)&me!=racer.b+8)abort();if(!strcmp(text(name),"RaceMarker"))return handle(dst,markerImp);if(!strcmp(text(name),"WaypointSpeedCheck"))return handle(dst,checkB);abort();return 0;}
static void __fastcall All(void* self,void*,const CCharString& name,std::vector<CScriptThing>& out){requireGame(self);if(strcmp(text(name),"WaypointSpeedCheck") || out.size())abort();CScriptThing* items=(CScriptThing*)malloc(sizeof(CScriptThing)*2);handle(items,checkA);handle(items+1,checkB);put(&out,0,items);put(&out,4,items+2);put(&out,8,items+2);}
static long __fastcall WorldFrame(void* self,void*){requireGame(self);return frames;}
static long __fastcall Register(void* self,void*){requireGame(self);if(registered>=2)abort();return registered++;}
static void __fastcall Deregister(void* self,void*,long index){requireGame(self);if(index!=1-deregistered)abort();++deregistered;}
static void __fastcall TimerSet(void* self,void*,long index,long amount){requireGame(self);if(index<0 || index>1 || (index==0 && amount!=1) || (index==1 && amount!=5 && amount!=3))abort();times[index]=amount;}
static long __fastcall TimerGet(void* self,void*,long index){requireGame(self);if(index<0 || index>1)abort();return times[index];}
static bool __fastcall Alive(void* self,void*){if(self!=markerImp)abort();return !(mode&1);}
float __fastcall GetDistanceBetweenThings(const CScriptThing& m,const CScriptThing& check){if((void*)&m!=racer.b+8)abort();++distances;void* id=ReadField<void*>(&check,4);return id==checkA?10.0f:2.0f;}
bool __fastcall IsDistanceBetweenThingsUnder(const CScriptThing& w,const CScriptThing& me,float d){if(&w!=warden || (void*)&me!=racer.b+8 || d!=5.0f)abort();return (mode&1)!=0;}
extern "C" CCharString* __fastcall Data(const CScriptThing* self,void*,CCharString* s){void* p=ReadField<void*>(self,4);const char* id=p==checkA?"2":p==checkB?"7":0;if(!id)abort();put(s,0,id);++strings;return s;}
#pragma comment(linker,"/alternatename:?GetDataString@CScriptThing@@UBE?AVCCharString@@XZ=@Data@12")
long __fastcall GFCharStringToInt(const CCharString& s){++casts;return atoi(text(s));}
bool Race::MakeRacerComment(const CScriptThing& me,const CCharString& comment){if((void*)this!=race.b || (void*)&me!=racer.b+8)abort();if(!strcmp(text(comment),"SPRINT"))++sprints;else if(!strcmp(text(comment),"SLOW"))++slows;else abort();return true;}
bool CScriptGameResourceObjectScriptedThingBase::IsPerformingScriptTask() const{if(this!=racerHandle)abort();return mode&2;}
void CScriptGameResourceObjectScriptedThingBase::FollowPreCalculatedRoute(const CScriptThing& marker,EScriptEntityMoveType m,bool a,bool b){if(this!=racerHandle || ReadField<void*>(&marker,4)!=markerImp || m!=ENTITY_MOVE_RUN || a || !b)abort();++moves;}
void CScriptGameResourceObjectScriptedThingBase::ClearCommands(){if(this!=racerHandle)abort();++clears;}
extern "C" CScriptThing* __fastcall Assign(CScriptThing* a,void*,const CScriptThing& b){memcpy(a,&b,sizeof(*a));return a;}
#pragma comment(linker,"/alternatename:??4CScriptThing@@QAEAAV0@ABV0@@Z=@Assign@12")
extern "C" void __fastcall EndThing(CScriptThing*,void*){}
#pragma comment(linker,"/alternatename:??1CScriptThing@@UAE@XZ=@EndThing@8")
extern "C" void __fastcall EndVector(std::vector<CScriptThing>* v,void*){if(v->size()!=2)abort();free(v->begin());}
#pragma comment(linker,"/alternatename:??1?$vector@VCScriptThing@@V?$allocator@VCScriptThing@@@std@@@std@@QAE@XZ=@EndVector@8")
int main(){
 handleTable[3]=(void*)&Data;put(game,0,slots);slots[7]=(void*)&Frame;slots[8]=(void*)&Start;slots[0x7a0/4]=(void*)&Speed;slots[0x120/4]=(void*)&Find;slots[0x134/4]=(void*)&Nearest;slots[0x12c/4]=(void*)&All;slots[0xa34/4]=(void*)&WorldFrame;slots[0x15c/4]=(void*)&Register;slots[0x160/4]=(void*)&Deregister;slots[0x164/4]=(void*)&TimerSet;slots[0x168/4]=(void*)&TimerGet;
 put(markerImp,0,impSlots);impSlots[75]=(void*)&Alive;TimerInterface=(CGameScriptInterfaceBase*)game;ScriptDefinition=definition.get();num(definition.b,0xdc8,10);num(definition.b,0xdcc,12);word(definition.b,0xdd0,1);word(definition.b,0xdd4,3);
 for(mode=0;mode<12;++mode){memset(racer.b,0,sizeof racer.b);memset(race.b,0,sizeof race.b);put(racer.b,4,game);put(racer.b,0x14,race.b);race.b[0x49]=mode>=2;race.b[0x48]=mode>=8;word(race.b,0x4c,mode-3);word(race.b,0x58,mode&2?1:9);
 frames=tries=checks=speeds=registered=deregistered=moves=clears=sprints=slows=distances=started=resourceEnds=objectStarts=strings=strEnds=casts=0;times[0]=times[1]=0;racerHandle=warden=0;CallSelected(racer.get(),0);
 if(mode<2){if(tries || resourceEnds || frames!=2)return 1;continue;}if(!tries || objectStarts!=1 || resourceEnds!=1 || started!=int((mode&1)!=0))return 2;
 if(mode<4){if(registered || speeds || tries!=2)return 3;continue;}
 if(frames!=3 || registered!=2 || deregistered!=2 || ReadField<long>(race.b,0x4c)!=mode-2 || strings!=strEnds || casts<2 || distances!=2 || ReadField<long>(racer.b,0x1c)!=7 || speeds!=1+sprints+slows || (sprints!=0)!=(int(!(mode&2))) || clears!=int(mode>=8) || bool(race.b[0x4a])!=bool(mode<8 && (mode&1)) || (moves!=0)!=bool(!(mode&1) && !(mode&2)))return 4;
 }puts("00ddc980_TEST PASS");return 0;}

// Uncalled sibling service and virtual-table boundaries in this production object.
extern "C" void __cdecl UnusedActionBoundary0(){ printf("Unexpected ??0CCharString@@QAE@PBDJ@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:??0CCharString@@QAE@PBDJ@Z=_UnusedActionBoundary0")
extern "C" void __cdecl UnusedActionBoundary1(){ printf("Unexpected ??1CBaseObject@@MAE@XZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:??1CBaseObject@@MAE@XZ=_UnusedActionBoundary1")
extern "C" void __cdecl UnusedActionBoundary2(){ printf("Unexpected ??1CCharString@@QAE@XZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:??1CCharString@@QAE@XZ=_UnusedActionBoundary2")
extern "C" void __cdecl UnusedActionBoundary3(){ printf("Unexpected ??_GCScriptGameResourceObjectBase@@UAEPAXI@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:??_GCScriptGameResourceObjectBase@@UAEPAXI@Z=_UnusedActionBoundary3")
extern "C" void __cdecl UnusedActionBoundary4(){ printf("Unexpected ??_GCScriptGameResourceObjectScriptedThingBase@@UAEPAXI@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:??_GCScriptGameResourceObjectScriptedThingBase@@UAEPAXI@Z=_UnusedActionBoundary4")
extern "C" void __cdecl UnusedActionBoundary5(){ printf("Unexpected ?AskHeroQuestion@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCScriptThing@@PBDABVCCharString@@22_N3@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?AskHeroQuestion@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCScriptThing@@PBDABVCCharString@@22_N3@Z=_UnusedActionBoundary5")
extern "C" void __cdecl UnusedActionBoundary6(){ printf("Unexpected ?ClearAllActions@CScriptGameResourceObjectScriptedThingBase@@UAEXXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?ClearAllActions@CScriptGameResourceObjectScriptedThingBase@@UAEXXZ=_UnusedActionBoundary6")
extern "C" void __cdecl UnusedActionBoundary7(){ printf("Unexpected ?ClearAllActionsIncludingLoopingAnimations@CScriptGameResourceObjectScriptedThingBase@@UAEXXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?ClearAllActionsIncludingLoopingAnimations@CScriptGameResourceObjectScriptedThingBase@@UAEXXZ=_UnusedActionBoundary7")
extern "C" void __cdecl UnusedActionBoundary8(){ printf("Unexpected ?ClearCommands@CScriptGameResourceObjectScriptedThingBase@@UAEXXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?ClearCommands@CScriptGameResourceObjectScriptedThingBase@@UAEXXZ=_UnusedActionBoundary8")
extern "C" void __cdecl UnusedActionBoundary9(){ printf("Unexpected ?Converse@CScriptGameResourceObjectScriptedThingBase@@UAEXABV1@PBD@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?Converse@CScriptGameResourceObjectScriptedThingBase@@UAEXABV1@PBD@Z=_UnusedActionBoundary9")
extern "C" void __cdecl UnusedActionBoundary10(){ printf("Unexpected ?DropGenericBox@CScriptGameResourceObjectScriptedThingBase@@UAEXXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?DropGenericBox@CScriptGameResourceObjectScriptedThingBase@@UAEXXZ=_UnusedActionBoundary10")
extern "C" void __cdecl UnusedActionBoundary11(){ printf("Unexpected ?FireProjectileWeaponAtTarget@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCScriptThing@@@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?FireProjectileWeaponAtTarget@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCScriptThing@@@Z=_UnusedActionBoundary11")
extern "C" void __cdecl UnusedActionBoundary12(){ printf("Unexpected ?FollowPreCalculatedRoute@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCScriptThing@@W4EScriptEntityMoveType@@_N2@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?FollowPreCalculatedRoute@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCScriptThing@@W4EScriptEntityMoveType@@_N2@Z=_UnusedActionBoundary12")
extern "C" void __cdecl UnusedActionBoundary13(){ printf("Unexpected ?FollowThing@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCScriptThing@@M_N@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?FollowThing@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCScriptThing@@M_N@Z=_UnusedActionBoundary13")
extern "C" void __cdecl UnusedActionBoundary14(){ printf("Unexpected ?GFCharStringToInt@@YIJABVCCharString@@@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?GFCharStringToInt@@YIJABVCCharString@@@Z=_UnusedActionBoundary14")
extern "C" void __cdecl UnusedActionBoundary15(){ printf("Unexpected ?GetDistanceBetweenThings@@YIMABVCScriptThing@@0@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?GetDistanceBetweenThings@@YIMABVCScriptThing@@0@Z=_UnusedActionBoundary15")
extern "C" void __cdecl UnusedActionBoundary16(){ printf("Unexpected ?GetScriptThing@CScriptGameResourceObjectScriptedThingBase@@UBE?AVCScriptThing@@XZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?GetScriptThing@CScriptGameResourceObjectScriptedThingBase@@UBE?AVCScriptThing@@XZ=_UnusedActionBoundary16")
extern "C" void __cdecl UnusedActionBoundary17(){ printf("Unexpected ?IsActiveThreadTerminating@CEntityScriptBase@@QBE_NXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?IsActiveThreadTerminating@CEntityScriptBase@@QBE_NXZ=_UnusedActionBoundary17")
extern "C" void __cdecl UnusedActionBoundary18(){ printf("Unexpected ?IsDistanceBetweenThingsUnder@@YI_NABVCScriptThing@@0M@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?IsDistanceBetweenThingsUnder@@YI_NABVCScriptThing@@0M@Z=_UnusedActionBoundary18")
extern "C" void __cdecl UnusedActionBoundary19(){ printf("Unexpected ?IsFollowActionRunning@CScriptGameResourceObjectScriptedThingBase@@UBE_NABVCScriptThing@@@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?IsFollowActionRunning@CScriptGameResourceObjectScriptedThingBase@@UBE_NABVCScriptThing@@@Z=_UnusedActionBoundary19")
extern "C" void __cdecl UnusedActionBoundary20(){ printf("Unexpected ?IsFollowingThing@CScriptGameResourceObjectScriptedThingBase@@UBE_NXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?IsFollowingThing@CScriptGameResourceObjectScriptedThingBase@@UBE_NXZ=_UnusedActionBoundary20")
extern "C" void __cdecl UnusedActionBoundary21(){ printf("Unexpected ?IsPerformingScriptTask@CScriptGameResourceObjectScriptedThingBase@@UBE_NXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?IsPerformingScriptTask@CScriptGameResourceObjectScriptedThingBase@@UBE_NXZ=_UnusedActionBoundary21")
extern "C" void __cdecl UnusedActionBoundary22(){ printf("Unexpected ?IsValid@CScriptGameResourceObjectScriptedThingBase@@QBE_NXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?IsValid@CScriptGameResourceObjectScriptedThingBase@@QBE_NXZ=_UnusedActionBoundary22")
extern "C" void __cdecl UnusedActionBoundary23(){ printf("Unexpected ?MakeRacerComment@CQ_PrisonRaceScript@NScript@@QAE_NABVCScriptThing@@ABVCCharString@@@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?MakeRacerComment@CQ_PrisonRaceScript@NScript@@QAE_NABVCScriptThing@@ABVCCharString@@@Z=_UnusedActionBoundary23")
extern "C" void __cdecl UnusedActionBoundary24(){ printf("Unexpected ?MoveToAndPickUpGenericBox@CScriptGameResourceObjectScriptedThingBase@@UAEXAAVCScriptThing@@W4EScriptEntityMoveType@@_N@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?MoveToAndPickUpGenericBox@CScriptGameResourceObjectScriptedThingBase@@UAEXAAVCScriptThing@@W4EScriptEntityMoveType@@_N@Z=_UnusedActionBoundary24")
extern "C" void __cdecl UnusedActionBoundary25(){ printf("Unexpected ?MoveToPosition@CScriptGameResourceObjectScriptedThingBase@@UAEXABVC3DVector@@MW4EScriptEntityMoveType@@_N2@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?MoveToPosition@CScriptGameResourceObjectScriptedThingBase@@UAEXABVC3DVector@@MW4EScriptEntityMoveType@@_N2@Z=_UnusedActionBoundary25")
extern "C" void __cdecl UnusedActionBoundary26(){ printf("Unexpected ?MoveToThing@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCScriptThing@@MW4EScriptEntityMoveType@@_N222@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?MoveToThing@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCScriptThing@@MW4EScriptEntityMoveType@@_N222@Z=_UnusedActionBoundary26")
extern "C" void __cdecl UnusedActionBoundary27(){ printf("Unexpected ?PerformExpression@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCScriptThing@@ABVCCharString@@@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?PerformExpression@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCScriptThing@@ABVCCharString@@@Z=_UnusedActionBoundary27")
extern "C" void __cdecl UnusedActionBoundary28(){ printf("Unexpected ?PlayAnimation@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCCharString@@_N111111@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?PlayAnimation@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCCharString@@_N111111@Z=_UnusedActionBoundary28")
extern "C" void __cdecl UnusedActionBoundary29(){ printf("Unexpected ?PlayCombatAnimation@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCCharString@@_N11111@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?PlayCombatAnimation@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCCharString@@_N11111@Z=_UnusedActionBoundary29")
extern "C" void __cdecl UnusedActionBoundary30(){ printf("Unexpected ?PlayLoopingAnimation@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCCharString@@J_N111111@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?PlayLoopingAnimation@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCCharString@@J_N111111@Z=_UnusedActionBoundary30")
extern "C" void __cdecl UnusedActionBoundary31(){ printf("Unexpected ?Release@CScriptGameResourceObjectScriptedThingBase@@QAEXXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?Release@CScriptGameResourceObjectScriptedThingBase@@QAEXXZ=_UnusedActionBoundary31")
extern "C" void __cdecl UnusedActionBoundary32(){ printf("Unexpected ?Speak@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCScriptThing@@KW4ETextGroupSelectionMethod@@_N22@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?Speak@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCScriptThing@@KW4ETextGroupSelectionMethod@@_N22@Z=_UnusedActionBoundary32")
extern "C" void __cdecl UnusedActionBoundary33(){ printf("Unexpected ?Speak@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCScriptThing@@PBDW4ETextGroupSelectionMethod@@_N33@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?Speak@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCScriptThing@@PBDW4ETextGroupSelectionMethod@@_N33@Z=_UnusedActionBoundary33")
extern "C" void __cdecl UnusedActionBoundary34(){ printf("Unexpected ?StopFollowingThing@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCScriptThing@@@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?StopFollowingThing@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCScriptThing@@@Z=_UnusedActionBoundary34")
extern "C" void __cdecl UnusedActionBoundary35(){ printf("Unexpected ?SummonerLightningOrbAttackTarget@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCScriptThing@@@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?SummonerLightningOrbAttackTarget@CScriptGameResourceObjectScriptedThingBase@@UAEXABVCScriptThing@@@Z=_UnusedActionBoundary35")
extern "C" void __cdecl UnusedActionBoundary36(){ printf("Unexpected ?UnsheatheWeapons@CScriptGameResourceObjectScriptedThingBase@@UAEXXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?UnsheatheWeapons@CScriptGameResourceObjectScriptedThingBase@@UAEXXZ=_UnusedActionBoundary36")
extern "C" void __cdecl UnusedActionBoundary37(){ printf("Unexpected ?Validate@CBaseObject@@UBEXXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?Validate@CBaseObject@@UBEXXZ=_UnusedActionBoundary37")
extern "C" void __cdecl UnusedActionBoundary38(){ printf("Unexpected ?Validate@CScriptGameResourceObjectScriptedThingBase@@MBEXXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?Validate@CScriptGameResourceObjectScriptedThingBase@@MBEXXZ=_UnusedActionBoundary38")
extern "C" void __cdecl UnusedActionBoundary39(){ printf("Unexpected ?Wait@CScriptGameResourceObjectScriptedThingBase@@UAEXM@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?Wait@CScriptGameResourceObjectScriptedThingBase@@UAEXM@Z=_UnusedActionBoundary39")
extern "C" void __cdecl UnusedActionBoundary40(){ printf("Unexpected ?WaitForEntityToFinishPerformingTasks@CScriptGameResourceObjectScriptedThingBase@@UAEXABV1@@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?WaitForEntityToFinishPerformingTasks@CScriptGameResourceObjectScriptedThingBase@@UAEXABV1@@Z=_UnusedActionBoundary40")
extern "C" void __cdecl UnusedActionBoundary41(){ printf("Unexpected ?WaitWhilePerformingTasks@CScriptGameResourceObjectScriptedThingBase@@UAEXXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?WaitWhilePerformingTasks@CScriptGameResourceObjectScriptedThingBase@@UAEXXZ=_UnusedActionBoundary41")