// 006ac910 CThingPlayerCreature::Create (catalog: Create; the row's own progress strings name it)
// Flags: /O2 /Oy /W3 /Gr
// Leaf: Create
#include "fable_compiler.h"
#include <new>
namespace NFactory006ac910 {
// Layout: factory object physics pointer +0x60; temporary orientation two three-float vectors.
struct C3DVector {float x,y,z;FABLE_FORCEINLINE C3DVector(float a,float b,float c):x(a),y(b),z(c){}};
struct CRightHandedSet {C3DVector forward,up;FABLE_FORCEINLINE CRightHandedSet():forward(0,0,1),up(0,1,0){}};
// Layout: 6a06e0 constructs a polymorphic 40-byte object: base vptr0, position4, axes16; base destructor99a300.
#include "engine/CBaseClass.h"                         // CBaseClass() 0x0099A2D0, ~CBaseClass 0x0099A2E0 (slot 0), implicit copy
struct CTCParamsPhysicsBase:CBaseClass {C3DVector position;CRightHandedSet axes;CTCParamsPhysicsBase(const C3DVector&,const CRightHandedSet&);};
struct Physics {virtual void v0()=0;virtual void v1()=0;virtual void v2()=0;virtual void Set(const CTCParamsPhysicsBase&)=0;};
void* __fastcall Allocate(unsigned charSize,bool);
} // (hoisted to global scope: naming wave 22, the PDB CCharString)
class CCharString { public:void* data;CCharString(const char*,int=-1);~CCharString();};
// Naming (NF438 gen, 2026-11-25): callee-only rebind of this row's calls to their PDB spellings (T1 tracker; the target
//   self rows' Leaf / PDB name sets), through a bodiless declaration (no layout; rulings r2/r3):
//   0x004C9CA0 ?DoActivationSequence@CThing@@QAE_NXZ (was ?DoActivationSequence@CThingPlayerCreature@NFactory006ac910@@QAE_NXZ)
class CThing { public: bool DoActivationSequence(); };
// Naming (NF481 gen): 0x009E9F40 ?DisplayProgress@NProgressDisplay@@YIXABVCCharString@@M_N1@Z (was ?DisplayProgress@NFactory006ac910@@YIXABVCCharString@@_NMH@Z, FREE; NF485: arguments in the PDB order, float then bool)
namespace NProgressDisplay { void __fastcall DisplayProgress(CCharString const &, float, bool, bool); }  // NF481: PDB declaration (bodiless, r3)
namespace NFactory006ac910 {
void __fastcall DisplayProgress(const CCharString&,bool,float,int);
struct Extra {void Set(void*);};struct Handle {virtual void v0()=0;virtual void* Get()=0;};
struct CThingPlayerCreature {char prefix[96];Physics* physics;char gap[108];Extra extra;CThingPlayerCreature();bool ConstructFromParams(int,const C3DVector&,int,int);bool Init8(int,int,int,int,int,int,int,int);bool DoActivationSequence();void Add(const CCharString&,int,int);static CThingPlayerCreature* __fastcall Create(int,const C3DVector&,int,int);};
CThingPlayerCreature* __fastcall CThingPlayerCreature::Create(int a,const C3DVector& position,int b,int c){CThingPlayerCreature* result=0;CThingPlayerCreature* p=new(Allocate(0x208,false))CThingPlayerCreature;if(p&&p->ConstructFromParams(a,position,b,c)){NProgressDisplay::DisplayProgress("CThingPlayerCreature::Create 1",-1.0f,false,false);Physics* physics=p->physics;physics->Set(CTCParamsPhysicsBase(position,CRightHandedSet()));if(reinterpret_cast<CThing*>(p)->DoActivationSequence())result=p;NProgressDisplay::DisplayProgress("CThingPlayerCreature::Create 2",-1.0f,false,false);}return result;}
}