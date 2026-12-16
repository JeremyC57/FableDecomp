// CCreatureAction_DragonFlight::FrameUpdate() -- turn current facing and rebuild right-handed orientation before base update.
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Native008F2E00 length246. Actual physics header retained, field-free native ABI adapters;
// slot70 by-value GetFacingVector lowered to explicit result buffer (ECXthis,EAXbuffer,ret4),
// physics-standard723C00 verified; slot75 SetRHSet7239C0 copies24bytes,ret4.
// Leaf: ?FrameUpdate@CCreatureAction_DragonFlight@@UAEXXZ
// Name fix (PLAN3 S2_E2W, RTTI vtable slot + Ego_r.pdb / FableWin.pdb): the member is virtual in retail (its vftable slot, RTTI class CCreatureAction_DragonFlight);
//   the local model declares it public virtual; the local CCombatActionBase model takes its vptr from its own virtual FrameUpdate (Ego_r.pdb / FableWin.pdb ?FrameUpdate@CCombatActionBase@@UAEXXZ,
//   0x00859D80; the qualified base call stays a direct call) in place of the `void* __vftable` word (same layout).
#include "fable_compiler.h"
#define CCreatureAction_DragonFlight CCreatureAction_DragonFlight_PDB
#include "engine/CCreatureAction_DragonFlight.h"
#undef CCreatureAction_DragonFlight
#define CCombatActionBase CCombatActionBase_PDB
#include "engine/_quarantine/CCombatActionBase.h"
#undef CCombatActionBase
#define CThing CThing_PDB
#include "engine/_quarantine/CThing.h"
#undef CThing
#include "engine/CTCPhysicsBase.h"
class C3DVector { public:
 float X,Y,Z;
 C3DVector(){}
 C3DVector(float x,float y,float z):X(x),Y(y),Z(z){}
 void RotateXY(float turns); //00A14040 adds turns to atan2(X,Y), preserves inclination
 C3DVector Cross(const C3DVector& v) const {return C3DVector(Y*v.Z-Z*v.Y,Z*v.X-X*v.Z,X*v.Y-Y*v.X);}
};
class CRightHandedSet { public:C3DVector Up,Forward;CRightHandedSet(const C3DVector& u,const C3DVector& f):Up(u),Forward(f){}};
struct CPhysicsMethods : CTCPhysicsBase {
 const C3DVector& GetFacingVectorInto(C3DVector&) const;
 void SetRHSet(const CRightHandedSet&);
};
union CPhysicsSlot {
 void* Address;
 const C3DVector& (CPhysicsMethods::*GetFacingVectorInto)(C3DVector&) const;
 void (CPhysicsMethods::*SetRHSet)(const CRightHandedSet&);
};
inline const C3DVector& CPhysicsMethods::GetFacingVectorInto(C3DVector& out) const {return (this->*reinterpret_cast<CPhysicsSlot*>(__vftable)[70].GetFacingVectorInto)(out);}
inline void CPhysicsMethods::SetRHSet(const CRightHandedSet& value){(this->*reinterpret_cast<CPhysicsSlot*>(__vftable)[75].SetRHSet)(value);}
FABLE_STATIC_ASSERT(sizeof(CPhysicsSlot)==4);
FABLE_STATIC_ASSERT(sizeof(CPhysicsMethods)==sizeof(CTCPhysicsBase));
class CThing { public:
 unsigned char _nativeBeforePhysics[0x60];
 CPhysicsMethods* PPhysics;
 FABLE_FORCEINLINE CPhysicsMethods* GetPhysics() const {return PPhysics;}
};
class CBaseObject;
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/CIntelligentPointer.h"
class CCreatureActionBase { public:
    long GetTotalTimeWorldFrames() const;   // 0x006925B0 (Ego_r.pdb ?GetTotalTimeWorldFrames@CCreatureActionBase@@QBEJXZ)
};
class CCombatActionBase { public:
 void* IntelligentPointer;
 CBaseIntelligentPointer PCreature;
 long TotalTime;
 unsigned char _nativeBeforeDerived[0x100];
 virtual void FrameUpdate(); //00859D80 (Ego_r.pdb / FableWin.pdb ?FrameUpdate@CCombatActionBase@@UAEXXZ)
};
class CCreatureAction_DragonFlight : public CCombatActionBase { public:
 bool FaceTarget;float TurnRate;
 virtual void FrameUpdate();
};
FABLE_STATIC_ASSERT(offsetof(CCreatureAction_DragonFlight,TurnRate)==0x118);
void CCreatureAction_DragonFlight::FrameUpdate()
{
 if(TurnRate!=0.0f){
  long frames=((CCreatureActionBase*)this)->GetTotalTimeWorldFrames();
  C3DVector facing;
  ((CThing*)PCreature.GetPItem())->GetPhysics()->GetFacingVectorInto(facing);
  facing.RotateXY(TurnRate/frames);
  C3DVector side(facing.Y,-facing.X,0.0f);
  C3DVector up=side.Cross(facing);
  CPhysicsMethods& physics=*((CThing*)PCreature.GetPItem())->GetPhysics();
  CRightHandedSet orientation(up,facing);
  physics.SetRHSet(orientation);
 }
 CCombatActionBase::FrameUpdate();
}