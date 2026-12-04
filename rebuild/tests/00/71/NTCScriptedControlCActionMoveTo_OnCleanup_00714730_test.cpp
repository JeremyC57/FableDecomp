#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <new>
// Widths and field offsets are checked against the shared engine declarations.
template<class T> static T ReadField(const void* p,unsigned offset) { T x; memcpy(&x,static_cast<const unsigned char*>(p)+offset,sizeof(T));return x; }

#define FABLE_RETAIL_CACTIONMOVETO_CONSTRUCTORS
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTCSCRIPTEDCONTROL_ACTIONBASE
#define FABLE_RETAIL_CACTIONMOVETO_ONACTIVATE
#define FABLE_RETAIL_CTCPARAMSPHYSICSBASE_INLINE_CTOR
#define FABLE_RETAIL_CTCUSERACTIONPOINTBASE
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CTCBASE_REGISTRY
#define FABLE_RETAIL_CTCBASE_REGISTRY_LOOKUP
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CTCCREATURENAVIGATION
#define FABLE_RETAIL_CTCCREATURENAVIGATION_NAVIGABLE
#define FABLE_RETAIL_CTCSCRIPTEDCONTROL_CLEANUPALLACTIONS
#define FABLE_RETAIL_CTCCARRYABLE_ISCARRIED
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/C2DVector.h"
#include "stlport/fable_containers.h"
#include "engine/CRightHandedSet.h"
#include "engine/CCountedPointer.h"
#include "engine/CThing.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/CTCParamsPhysicsBase.h"
#include "engine/CTCCarryable.h"
#include "engine/CTCUserActionPointBase.h"
#include "engine/CTCCreatureNavigation.h"
#include "engine/NTCScriptedControl_CActionMoveTo.h"
#undef private
#undef protected
extern "C" void __fastcall CallSelected(NTCScriptedControl::CActionMoveTo*,void*);
#pragma comment(linker, "/alternatename:@CallSelected@8=?OnCleanup@CActionMoveTo@NTCScriptedControl@@UAEXXZ")


typedef NTCScriptedControl::CActionMoveTo Move;
template<class T> struct Slot{union{double align;unsigned char bytes[sizeof(T)];};T* get(){return (T*)bytes;}};
static Slot<Move> act;static Slot<CTCScriptedControl> script;static Slot<CThing> owner,actor;
static Slot<CTCPhysicsBase> phy;static Slot<CTCBase> oldPhysics;
static Slot<CTCCreatureNavigation> nav;static Slot<CTCUserActionPointBase> points;
static Slot<CRightHandedSet> rhs;
static std::pair<ETCInterfaceType,CTCBase*> ownerTypes[1],actorTypes[1];
static void* targetSlots[76],*physicsSlots[85],*oldSlots[23];static unsigned char typeName;
static int state,alive,target,freed,rh,params,typed,added,destroyed,ended,pushable,interrupted;
static bool bit(int n){return (state&(1<<n))!=0;}
static void ptr(void* dst,unsigned off,const void* p){memcpy((char*)dst+off,&p,4);}
static void word(void* dst,unsigned off,long n){memcpy((char*)dst+off,&n,4);}
static bool __fastcall TargetAlive(const CScriptThing* p,void*){if((void*)p!=act.bytes+0x24 || alive++)abort();return bit(1);}
static CThing* __fastcall GetThing(const CScriptThing* p,void*){if((void*)p!=act.bytes+0x24 || !alive || target++)abort();return actor.get();}
void CTCUserActionPointBase::SetActionPointAsFree(long id){if(this!=points.get() || !target || freed++ || id!=state-27)abort();}
static const CRightHandedSet& __fastcall Orientation(CTCPhysicsBase* p,void*){if(p!=phy.get() || rh++)abort();return *rhs.get();}
static CCharString* __fastcall Name(const CTCBase* p,void*,CCharString* out){if(p!=oldPhysics.get() || !rh || typed++)abort();ptr(out,0,&typeName);return out;}
static void* __fastcall OldDelete(CTCBase* p,void*,unsigned flag){if(p!=oldPhysics.get() || !added || flag!=1 || destroyed++)abort();return p;}
static void __fastcall Pushable(CTCPhysicsBase* p,void*,bool enable){if(p!=phy.get() || enable!=bit(4) || pushable++)abort();}
CBaseClass::CBaseClass(){}
CBaseClassNonCopyable::CBaseClassNonCopyable(){++params;}
CCharString::~CCharString(){if(ReadField<void*>(this,0)!=&typeName || !added)abort();}
extern "C" void __fastcall ParamsEnd(CBaseClassNonCopyable* self,void*){if(!destroyed || ended++)abort();}
#pragma comment(linker,"/alternatename:??1CBaseClassNonCopyable@@MAE@XZ=@ParamsEnd@8")
CTCBase* CThing::AddTC(const CCharString& name,bool init,const CTCParamsBase* par){if(this!=owner.get() || !init || ReadField<void*>(&name,0)!=&typeName || !typed || !par || !params || added++ || memcmp((char*)par+4,phy.bytes+0xc,12) || memcmp((char*)par+0x10,rhs.bytes,24))abort();return oldPhysics.get();}
void CTCCreatureNavigation::InterruptNavigation(){if(this!=nav.get() || interrupted++)abort();}
static void map(CThing* who,std::pair<ETCInterfaceType,CTCBase*>* entries,int id,CTCBase* object){entries[0].first=(ETCInterfaceType)id;entries[0].second=object;ptr(who,0x44,entries);ptr(who,0x48,entries+1);ptr(who,0x4c,entries+1);}
int main(){ptr(act.bytes,4,script.get());ptr(script.bytes,4,owner.get());ptr(owner.bytes,0x60,phy.get());ptr(phy.bytes,0,physicsSlots);physicsSlots[72]=(void*)&Orientation;physicsSlots[84]=(void*)&Pushable;oldSlots[0]=(void*)&OldDelete;oldSlots[22]=(void*)&Name;ptr(oldPhysics.bytes,0,oldSlots);
 targetSlots[75]=(void*)&TargetAlive;targetSlots[11]=(void*)&GetThing;ptr(act.bytes,0x24,targetSlots);map(actor.get(),actorTypes,0x2d,(CTCBase*)points.get());word(actor.bytes,0x24,0x2000);map(owner.get(),ownerTypes,7,(CTCBase*)nav.get());
 for(state=0;state<128;++state){alive=target=freed=rh=params=typed=added=destroyed=ended=pushable=interrupted=0;word(owner.bytes,0x20,bit(6)?0x80:0);owner.bytes[0x91]=bit(5);
 act.bytes[0x4c]=bit(0);act.bytes[0x45]=bit(3);act.bytes[0x46]=bit(4);word(act.bytes,0x48,state-27);ptr(act.bytes,0x34,bit(2)?oldPhysics.get():0);for(int k=0;k<24;++k)rhs.bytes[k]=(unsigned char)(state+k);for(int j=0;j<12;++j)phy.bytes[0xc+j]=(unsigned char)(state+j*2);
 CallSelected(act.get(),0);if(alive!=bit(0) || target!=int(bit(0) && bit(1)) || freed!=target || rh!=bit(2) || params!=rh || typed!=rh || added!=rh || destroyed!=rh || ended!=rh || ReadField<void*>(act.bytes,0x34) || pushable!=int(!bit(3) && !bit(5)) || interrupted!=bit(6))return 1;
 }puts("00714730_TEST PASS");return 0;}

// Uncalled sibling service and virtual-table boundaries in this production object.
extern "C" void __cdecl UnusedActionBoundary0(){ printf("Unexpected ??0CBaseClassNonCopyable@@IAE@XZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:??0CBaseClassNonCopyable@@IAE@XZ=_UnusedActionBoundary0")
extern "C" void __cdecl UnusedActionBoundary1(){ printf("Unexpected ??1CCharString@@QAE@XZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:??1CCharString@@QAE@XZ=_UnusedActionBoundary1")
extern "C" void __cdecl UnusedActionBoundary2(){ printf("Unexpected ??_GCTCParamsBase@@UAEPAXI@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:??_GCTCParamsBase@@UAEPAXI@Z=_UnusedActionBoundary2")
extern "C" void __cdecl UnusedActionBoundary3(){ printf("Unexpected ??_GCTCParamsPhysicsBase@@UAEPAXI@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:??_GCTCParamsPhysicsBase@@UAEPAXI@Z=_UnusedActionBoundary3")
extern "C" void __cdecl UnusedActionBoundary4(){ printf("Unexpected ?AddTC@CThing@@QAEPAVCTCBase@@ABVCCharString@@_NPBVCTCParamsBase@@@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?AddTC@CThing@@QAEPAVCTCBase@@ABVCCharString@@_NPBVCTCParamsBase@@@Z=_UnusedActionBoundary4")
extern "C" void __cdecl UnusedActionBoundary5(){ printf("Unexpected ?InterruptNavigation@CTCCreatureNavigation@@QAEXXZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?InterruptNavigation@CTCCreatureNavigation@@QAEXXZ=_UnusedActionBoundary5")
extern "C" void __cdecl UnusedActionBoundary6(){ printf("Unexpected ?SetActionPointAsFree@CTCUserActionPointBase@@QAEXJ@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:?SetActionPointAsFree@CTCUserActionPointBase@@QAEXJ@Z=_UnusedActionBoundary6")
extern "C" void __cdecl UnusedActionBoundary7(){ printf("Unexpected ??1CBaseClass@@UAE@XZ\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:??1CBaseClass@@UAE@XZ=_UnusedActionBoundary7")
extern "C" void __cdecl UnusedActionBoundary8(){ printf("Unexpected ??_GCBaseClass@@UAEPAXI@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:??_GCBaseClass@@UAEPAXI@Z=_UnusedActionBoundary8")
extern "C" void __cdecl UnusedActionBoundary9(){ printf("Unexpected ??_GCBaseClassNonCopyable@@MAEPAXI@Z\n"); fflush(stdout); exit(16); }
#pragma comment(linker,"/alternatename:??_GCBaseClassNonCopyable@@MAEPAXI@Z=_UnusedActionBoundary9")