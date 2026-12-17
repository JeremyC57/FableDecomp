// 006e11f0 CTCDParticleEmitter::Create
// Flags: /O2 /Oy /W3
// Leaf: ?Create@X_006e11f0@@YIPAUCThing@1@HHMABUC3DVector@1@_N@Z
// Fidelity: cast, not retail: CreateInterpolatedEmitter gets this row's stand-in C3DVector / CRightHandedSet through casts to the global
// types, and its NParticleEngine emitter result is cast to the row's ::CParticleEmitter (no code). The port onto the shared C3DVector /
// CRightHandedSet / NParticleEngine::CParticleEmitter headers is queued.
#define FABLE_RETAIL_CWORLDMAP_FLAT_ISLOADINGANYMAP // NF292: IsLoadingAnyMap 0x004FB4A0 from CWorldMap.h (Ego_r + FableWin QBE). Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8). Also: the local CCountedPointer members data->Data, info->Info are the header CCountedPointer's (same offsets).
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEFGLOBALINDEXFROMNAME   // P5C_DM_3: 0x009AD410 from engine/CDefinitionManager.h (Ego_r + FableWin QBE)
#include "fable_compiler.h"
#include <stdlib.h>
#include <string.h>
#include "engine/CTCPhysicsBase.h"
#include "engine/CDefinitionManager.h"
#include "engine/CWorldMap.h"
#include "engine/CWorld.h"
#include "engine/CParticleEmitter.h"
// NF47 (round 7): 0x013B86A0 is ?PMainGameComponent@CMainGameComponent@@1PAV1@A (protected static, read through the inline
//   CMainGameComponent::Get(), engine/CMainGameComponent.h), its world (PWorld +0x24) through the inline PeekWorld()
//   (engine/CMainGameComponent.h WORLD); the row's CWorldVirtualSlots view of that world is unchanged; was the stand-in X_006e11f0::CMainGameComponent* g_pMainGameComponent (a local model of the class inside the stand-in namespace).
// NF166 (round 10, q11679 / q11691 / q11725): 0x01375550 is ?ConstantFPS@CMainGameComponent@@1JA, read through the inline
//   CMainGameComponent::GetConstantFPS() (engine/CMainGameComponent.h); was the stand-in X_006e11f0::Frame.
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT_WORLD
#include "engine/CMainGameComponent.h"
void* __cdecl operator new[](unsigned int);
void __cdecl operator delete[](void*);
// PLAN3 N1 round 4 (kit N1_TCP): the physics parameters are the shared ::CTCParamsPhysicsBase (was the stand-in
//   X_006e11f0::CTCParamsPhysicsBase). Ego_r / FableWin: ~CTCParamsPhysicsBase is compiler-generated, so the temporary's destruction
//   calls ~CBaseClassNonCopyable 0x0099A300 directly; the params ctor is the out-of-line 0x006A06E0 (declaration). The row's stand-in
//   C3DVector / CRightHandedSet reach it through casts to the global types (the queued C3DVector / CRightHandedSet port, see above).
#define FABLE_RETAIL_CRIGHTHANDEDSET
#define FABLE_RETAIL_CRIGHTHANDEDSET_RIGHT_COMPONENTS      // GetRight in components (no C3DVector operator^ here; unused)
#include "engine/CTCParamsPhysicsBase.h"
namespace X_006e11f0 {
struct C3DVector {float X,Y,Z;FABLE_FORCEINLINE C3DVector(){}FABLE_FORCEINLINE C3DVector(const C3DVector&a):X(a.X),Y(a.Y),Z(a.Z){}};struct CRightHandedSet {C3DVector Up,Forward;FABLE_FORCEINLINE CRightHandedSet(){}FABLE_FORCEINLINE CRightHandedSet(const CRightHandedSet&a):Up(a.Up),Forward(a.Forward){}};extern CRightHandedSet DefaultAxes;
#include "engine/CBaseClass.h"                         // CBaseClass() 0x0099A2D0, ~CBaseClass 0x0099A2E0 (slot 0), implicit copy
// PLAN3 N4_FIX1 (pre-3d orphan sweep, N1_TCP follow-on): the stand-in X_006e11f0::CBaseClassNonCopyable is the shared ::CBaseClassNonCopyable
//   (engine/CBaseClassNonCopyable.h, through engine/CTCParamsPhysicsBase.h): its local copy still emitted calls to the removed stand-in
//   ??1CBaseClassNonCopyable@X_006e11f0@@UAE@XZ from the params classes' destructors; they now reach the PDB protected
//   ??0CBaseClassNonCopyable@@IAE@XZ / ??1CBaseClassNonCopyable@@MAE@XZ (0x0099A2F0 / 0x0099A300), as the leaf already does.
using ::CBaseClassNonCopyable;
// Method-only virtual dispatch view of actual flattened CTCPhysicsBase, not an original class reconstruction.
struct CTCPhysicsBaseVirtualSlots {virtual void v0()=0;virtual void v1()=0;virtual void v2()=0;virtual void ConstructFromParams(const ::CTCParamsPhysicsBase&)=0;};
#pragma pack(push,1)
template<class Char>struct CBasicString{Char*PData;unsigned StringLength,DataLength;bool UseFastExtend;};
struct CCharStringData{CBasicString<char>Data;int NoRefs;};
#pragma pack(pop)
extern int StringInstances;
struct CCharString {CCharStringData*Data;__declspec(noinline) CCharString(const char*p,int n=-1):Data(0){++StringInstances;if(!p||!*p)return;if(n<0)n=(int)strlen(p);Data=new CCharStringData;Data->Data.PData=new char[n+1];memcpy(Data->Data.PData,p,n);Data->Data.PData[n]=0;Data->Data.StringLength=n;Data->Data.DataLength=n+1;Data->Data.UseFastExtend=true;Data->NoRefs=1;}__declspec(noinline) CCharString(const CCharString&p):Data(0){++StringInstances;if(this!=&p&&p.Data){Data=p.Data;++Data->NoRefs;}}__declspec(noinline) ~CCharString(){if(Data&&--Data->NoRefs<=0){if(Data->Data.PData){::operator delete[](Data->Data.PData);Data->Data.PData=0;}Data->Data.StringLength=0;Data->Data.DataLength&=0x80000000u;delete Data;}Data=0;--StringInstances;}const char*Text()const{return Data?Data->Data.PData:"";}};
template<class K,class V>struct CParticleUpdateParamDesc:CBaseClassNonCopyable{void*Callback;V Index;};
template<class K,class V>struct CVectorMap {struct Entry{K Key;V Value;};Entry*first,*last,*end;unsigned char flags[4];CVectorMap():first(0),last(0),end(0){flags[1]=0;}~CVectorMap(){for(Entry*p=first;p!=last;++p)p->~Entry();if(first)free(first);}};
template<class K,class V>struct CParticleUpdateParameters:CBaseClassNonCopyable {CVectorMap<K,C3DVector>VectorParams;CVectorMap<K,CParticleUpdateParamDesc<K,V> >UpdateParams;};
struct CParticleCreationParameters {unsigned char flags[4];int start,end;float fraction;CRightHandedSet axes;CParticleUpdateParameters<unsigned,unsigned> update;__declspec(noinline) CParticleCreationParameters(int a,int b,float f,const CRightHandedSet& X):start(a),end(b),fraction(f),axes(X){flags[0]=1;flags[1]=flags[2]=flags[3]=0;}};
#include "engine/CCountedPointer.h"
void __fastcall DeleteRequest(void*data){delete (CParticleCreationParameters*)data;}
struct CTCDParticleEmitter {char pad[16];int zero;char gap[36];int frame;CCountedPointer<CParticleCreationParameters> pointer;unsigned char flags;};
struct CThing {char pad[40];unsigned flags;char gap[48];CTCDParticleEmitter* extra;::CTCPhysicsBase* physics;void Kill(bool);};
struct CWorldMapVirtualSlots {
virtual void v0()=0;
virtual void v1()=0;
virtual void v2()=0;
virtual void v3()=0;
virtual void v4()=0;
virtual void v5()=0;
virtual void v6()=0;
virtual void v7()=0;
virtual void v8()=0;
virtual void v9()=0;
virtual void v10()=0;
virtual void v11()=0;
virtual void v12()=0;
virtual void v13()=0;
virtual void v14()=0;
virtual void v15()=0;
virtual int GetMapNumberAt(const C3DVector&)const=0;};struct CThingManager {char pad[40];::CWorldMap*WorldMap;};extern CThingManager* g_pThingManager;
struct CWorldMapAdapter: ::CWorldMap {}; /* IsLoadingAnyMap 0x004FB4A0: the CWorldMap.h member (NF292) */struct CWorldVirtualSlots {virtual void v0()=0;
virtual void v1()=0;
virtual void v2()=0;
virtual void v3()=0;
virtual void v4()=0;
virtual void v5()=0;
virtual void v6()=0;
virtual void v7()=0;
virtual void v8()=0;
virtual void v9()=0;
virtual void v10()=0;
virtual void v11()=0;
virtual void v12()=0;
virtual const ::CWorldMap& PeekWorldMap()const=0;};
struct CDefinitionManagerAdapter: ::CDefinitionManager {}; /* GetDefGlobalIndexFromName 0x009AD410: the CDefinitionManager.h const member (P5C_DM_3) */extern const float Scale;
CThing* __fastcall Create(int a,int b,float c,const C3DVector& position,bool persistent);
}
// Naming (P5C_DM_3): 0x009AD410 is Ego_r.pdb / FableWin.pdb ?GetDefGlobalIndexFromName@CDefinitionManager@@QBEJABVCCharString@@@Z, the
//   engine/CDefinitionManager.h const member (the self row's Leaf); the row's X_006e11f0::CCharString temporary is passed as the global
//   CCharString (reference reinterpretation, no code). Was the stand-in ?GetDefGlobalIndexFromName@CDefinitionManagerAdapter@X_006e11f0@@
//   QAEHABUCCharString@2@@Z.
// Naming (NF570, 2026-12-01): callee-only rebind of three calls to their PDB spellings (T1 tracker; the target self rows' Leaf;
//   engine/CThing.h and engine/CTCDParticleEmitter.h declare them), through bodiless declarations (the row's X_006e11f0 views keep
//   the layout and are passed at the same address); SetPEmitter is private, so the row's function is named a friend:
//   0x004C9CA0 ?DoActivationSequence@CThing@@QAE_NXZ (was ?DoActivationSequence@CThing@X_006e11f0@@QAE_NXZ)
//   0x004CA1D0 ?Create@CThing@@SIPAV1@JJJ_N@Z (was ?Create@X_006e11f0@@YIPAUCThing@1@HHH_N@Z)
//   0x006E1080 ?SetPEmitter@CTCDParticleEmitter@@AAEXPAVCParticleEmitter@NParticleEngine@@@Z (was
//     ?SetPEmitter@CTCDParticleEmitter@X_006e11f0@@QAEXPAUCParticleEmitter@@@Z)
namespace NParticleEngine { class CParticleEmitter; }
class CThing { public: bool DoActivationSequence(); static CThing* __fastcall Create(long def, long type, long map, bool flag); };
class CTCDParticleEmitter { void SetPEmitter(NParticleEngine::CParticleEmitter* emitter);
    friend X_006e11f0::CThing* __fastcall X_006e11f0::Create(int,int,float,const X_006e11f0::C3DVector&,bool); }; class CGameDefinitionManager : public X_006e11f0::CDefinitionManagerAdapter { public: static CGameDefinitionManager& __fastcall Get(); };   // 0x0044C6B0 ?Get@CGameDefinitionManager@@SIAAV1@XZ
// NF158 (q4754 family): the row's local stand-in X_006e11f0::NParticleEngine::CParticleEmitterManager is dropped for the shared
//   engine/CParticleEmitterManager.h in its declaration-only mode (INTERPOLATED_ONLY: the row models its vectors and counted pointer
//   inside the stand-in namespace, so the full header cannot be included). 0x00AEAAF0 is Ego_r.pdb / FableWin.pdb
//   ?GetParticleEmitterManager@NParticleEngine@@YIAAVCParticleEmitterManager@1@XZ (free __fastcall, reference return; was the stand-in
//   static Get()); 0x00AEB8C0 is Ego_r.pdb 0x00AAFFF0 / FableWin.pdb 0x02EF5E50 ?CreateInterpolatedEmitter@CParticleEmitterManager@
//   NParticleEngine@@QAEPAVCParticleEmitter@2@JJMABVC3DVector@@ABVCRightHandedSet@@_N@Z. This row keeps its X_006e11f0 vector / set /
//   emitter stand-ins, so the call passes their addresses as the global classes (reference reinterpretation, no code) and hands the
//   emitter to SetPEmitter as the row's emitter view.
#define FABLE_RETAIL_CPARTICLEEMITTERMANAGER_INTERPOLATED_ONLY
#include "engine/CParticleEmitterManager.h"
namespace X_006e11f0 {
// Layout: Matrix6a06e0 is vptr+position12+Axes24=40. Request6e2640 is flags4+IDs8+float4+Axes24+Update36=76.
// Ptr6e2710 holds data+0/control+4; CCPPointerInfo refs+0/callback+4/object+8.
// Layout: thing flags+0x28, extra+0x5c; extra flags+0x44,time+0x38,pointer+0x3c.
CThing* __fastcall Create(int a,int b,float c,const C3DVector& position,bool persistent){if(!persistent&&((const CWorldMapAdapter&)((const CWorldVirtualSlots*)&::CMainGameComponent::Get()->PeekWorld())->PeekWorldMap()).IsLoadingAnyMap())persistent=true;CThing*object=0;int id=((const CWorldMapVirtualSlots*)g_pThingManager->WorldMap)->GetMapNumberAt(position);if(id>0){int def;{CCharString name("PARTICLE_EMITTER_NORMAL");def=::CGameDefinitionManager::Get().GetDefGlobalIndexFromName(reinterpret_cast<const ::CCharString&>(name));}object=(CThing*)::CThing::Create(def,4,id,true);CRightHandedSet axes=DefaultAxes;CTCPhysicsBaseVirtualSlots*physics=(CTCPhysicsBaseVirtualSlots*)object->physics;physics->ConstructFromParams(::CTCParamsPhysicsBase(reinterpret_cast<const ::C3DVector&>(position),reinterpret_cast<const ::CRightHandedSet&>(axes)));CTCDParticleEmitter*extra=0;if(object->flags&0x800)extra=object->extra;extra->zero=0;extra->flags=(extra->flags&0xf9)|((persistent&1)<<1);reinterpret_cast< ::CThing*>(object)->DoActivationSequence();::NParticleEngine::CParticleEmitterManager&effects=::NParticleEngine::GetParticleEmitterManager();::CParticleEmitter*effect=(::CParticleEmitter*)effects.CreateInterpolatedEmitter(a,b,c,(const ::C3DVector&)position,(const ::CRightHandedSet&)axes,persistent);if(effect)reinterpret_cast< ::CTCDParticleEmitter*>(extra)->SetPEmitter((NParticleEngine::CParticleEmitter*)effect);else if(!persistent){extra->flags|=1;extra->frame=(int)(::CMainGameComponent::GetConstantFPS()*Scale);extra->pointer.Reset(new CParticleCreationParameters(a,b,c,axes));}else{object->Kill(false);object=0;}}return object;}
}