// Leaf: ?StayIdleAndTurnToFace@DragonMethods@@QAEXMABVC3DVector@@@Z
// CAIStateGroup_JackDragon::StayIdleAndTurnToFace(float,const C3DVector&) -- interpolate facing while idling until the duration expires or the enemy becomes invalid.
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Plan phase 4 (2026-11-05), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail0094feb0 length311. Shared JackDragon/Base/Brain headers; narrow thing view exposes retail physics60 and dead91.
#include "fable_compiler.h"
#ifdef _MSC_VER
#include "engine/CAIStateGroup_JackDragon.h"
#define CAIStateGroupBase CAIStateGroupBaseLayout   // engine/CAIStateGroupBase.h flattens the vptr
#include "engine/CAIStateGroupBase.h"
#undef CAIStateGroupBase
#include "engine/CAIBrain.h"
#else
class CAIBrain{ public:char prefix[24];void* Creature;};
class CAIStateGroupBase{ public:void* vtable;CAIBrain* PBrain;char state[12];};
struct CAIStateGroup_JackDragon:CAIStateGroupBase{void* PEnemy[2];};
#define __forceinline inline
#endif
#include "engine/C3DVector.h"
class CRightHandedSet{ public:C3DVector Up,Forward;CRightHandedSet(const C3DVector& direction){Forward=direction;Up=C3DVector(0,0,1);}CRightHandedSet Interpolate(const CRightHandedSet&,float)const;}; //00a23190
struct CDragonPhysics {
virtual ~CDragonPhysics();
virtual void slot1();
virtual void slot2();
virtual void slot3();
virtual void slot4();
virtual void slot5();
virtual void slot6();
virtual void slot7();
virtual void slot8();
virtual void slot9();
virtual void slot10();
virtual void slot11();
virtual void slot12();
virtual void slot13();
virtual void slot14();
virtual void slot15();
virtual void slot16();
virtual void slot17();
virtual void slot18();
virtual void slot19();
virtual void slot20();
virtual void slot21();
virtual void slot22();
virtual void slot23();
virtual void slot24();
virtual void slot25();
virtual void slot26();
virtual void slot27();
virtual void slot28();
virtual void slot29();
virtual void slot30();
virtual void slot31();
virtual void slot32();
virtual void slot33();
virtual void slot34();
virtual void slot35();
virtual void slot36();
virtual void slot37();
virtual void slot38();
virtual void slot39();
virtual void slot40();
virtual void slot41();
virtual void slot42();
virtual void slot43();
virtual void slot44();
virtual void slot45();
virtual void slot46();
virtual void slot47();
virtual void slot48();
virtual void slot49();
virtual void slot50();
virtual void slot51();
virtual void slot52();
virtual void slot53();
virtual void slot54();
virtual void slot55();
virtual void slot56();
virtual void slot57();
virtual void slot58();
virtual void slot59();
virtual void slot60();
virtual void slot61();
virtual void slot62();
virtual void slot63();
virtual void slot64();
virtual void slot65();
virtual void slot66();
virtual void slot67();
virtual void slot68();
virtual void slot69();
virtual void slot70();
virtual void slot71();
virtual const CRightHandedSet& GetFacing()const; //slot72,00724bd0
virtual void slot73();virtual void slot74();virtual void SetFacingAnglesFromRHSet(const CRightHandedSet&); //slot75,007239c0
};
struct CDragonThing{char prefix[0x60];CDragonPhysics* Physics;char beforeDead[0x2d];unsigned char dead;};
class CBaseObject;
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/CIntelligentPointer.h"
struct CDragonPointer{}; //00a01b50
// NF166 (round 10, q11679 / q11691 / q11725): 0x01375550 is ?ConstantFPS@CMainGameComponent@@1JA (protected static long,
//   engine/CMainGameComponent.h), read through the inline public accessor GetConstantFPS() (Ego_r + FableWin
//   ?GetConstantFPS@CMainGameComponent@@SIJXZ) as retail code outside the class does; was the row-local stand-in FramesPerSecond.
#include "engine/CMainGameComponent.h"
class CWorld { public: static long __fastcall GetFrame(); }; //0049d870
// Naming (NF443 gen, 2026-11-25): callee-only rebind of this row's calls to their PDB spellings (T1 tracker; the target
//   self rows' Leaf / PDB name sets), through a bodiless declaration or the row's own model (no layout; rulings r2/r3, NF438 q1 friend):
//   0x008FCF40 ?Terminate@CAIStateGroupBase@@QAEXXZ (was ?Terminate@DragonMethods@@QAEXXZ)
#include "engine/fable_ai_action_enums.h"
class CAIStateGroupBase { protected:   // engine/CAIStateGroupBase.h flattens the vptr: the getter only
    CWorld& GetWorld() const;   // 0x008FCFC0 (Ego_r.pdb ?GetWorld@CAIStateGroupBase@@IBEAAVCWorld@@XZ)
 public: void Terminate();
 protected: EAIActionReturn AIAction_DoNothing(); };   // 0x0097E200 (Ego_r.pdb protected)
struct DragonMethods : public CAIStateGroupBase, CAIStateGroup_JackDragon {
void Terminate();bool IsStopping(); //008fcfc0,008fcf40,008fd010
FABLE_FORCEINLINE CDragonThing* Creature(){return (CDragonThing*)((CAIStateGroupBaseLayout*)this)->PBrain->Creature;}
FABLE_FORCEINLINE CDragonPointer& Enemy(){return *(CDragonPointer*)PEnemy;}
void StayIdleAndTurnToFace(float,const C3DVector&);
};
void DragonMethods::StayIdleAndTurnToFace(float duration,const C3DVector& facing){
long start=GetWorld().GetFrame();
CRightHandedSet orientation(facing);
long frames;
do{
AIAction_DoNothing();
orientation=Creature()->Physics->GetFacing().Interpolate(orientation,0.1f);
Creature()->Physics->SetFacingAnglesFromRHSet(orientation);
if(!((CDragonThing*)((CBaseIntelligentPointer*)&(Enemy()))->GetPItem())||(((CDragonThing*)((CBaseIntelligentPointer*)&(Enemy()))->GetPItem())->dead&1)||IsStopping()){reinterpret_cast<CAIStateGroupBase*>(this)->Terminate();return;}
frames=GetWorld().GetFrame()-start;
}while((float)frames/CMainGameComponent::GetConstantFPS()<duration);
}