// NThingShot::CTCShotDefinitionDrainLife::~CTCShotDefinitionDrainLife() -- kills the soul effect (+0xac) if it is still alive, then the member pointer and the CTCShotDefinitionBase base are destroyed
// Leaf: ??1CTCShotDefinitionDrainLife
// Naming (NF191, 2026-11-20, q4492): the local CIntelligentPointer_CThing stand-in replaced by the shared CIntelligentPointer<CThing>
//   (engine/CIntelligentPointer.h) and the IS_THING_ALIVE template declaration (the out-of-line instance 0x004CC340, as the landed
//   CTCInventoryWeapons rows declare it): the call binds the FableWin.pdb
//   ??$IS_THING_ALIVE@V?$CIntelligentPointer@VCThing@@@@@@YI_NABV?$CIntelligentPointer@VCThing@@@@@Z.
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007BD80A, length 59 bytes; called from the scalar deleting destructor at
// 0x004DB1A9.
// Callees: IS_THING_ALIVE<CIntelligentPointer<...>>(const CIntelligentPointer&) @ 0x004CC340 (__fastcall: non-null item
// whose +0x91 bit 0 is clear), CBaseIntelligentPointer::GetPItem @ 0x00A01B50, CThing::Kill(bool) @ 0x004C9B80,
// ~CBaseIntelligentPointer @ 0x00A01C10, NThingShot::CTCShotDefinitionBase::~CTCShotDefinitionBase @ 0x007BF2B0 (tail
// jump). Vtable 0x012403F4 = NThingShot::CTCShotDefinitionDrainLife.
// Layout: PSoulEffect at +0xac (PDB +0xb0; the retail base is 0x9c bytes, as in the landed constructor 0x004DB15E).
// Shape: the member's address is formed once (`lea edi,[esi+0ACh]`) before the vtable store; the CIntelligentPointer
// member has a compiler-generated destructor (no vtable reset, just the base destructor call); the base destructor
// becomes the tail jump.
#define FABLE_RETAIL_CTCBASE
class CBaseObject;

#include "engine/CThing.h"

#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/CIntelligentPointer.h"
#include "engine/CTCBase.h"
class C3DVector; class CCharString; class CThing; enum ECollideType; enum EHeroExperienceStatCategory; enum ETCInterfaceType;

template <class T> bool FABLE_FASTCALL IS_THING_ALIVE(const T& thing);   // 0x004CC340

namespace NThingShot {

class CTCShotDefinitionBase : public CTCBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual ~CTCShotDefinitionBase();
    virtual ETCInterfaceType GetInterfaceType() const;
    virtual void OnRemove();
    virtual void OnKill();
    virtual void OnCollision(ECollideType, const C3DVector &, const C3DVector &, CThing *);
    virtual void OnHitByMelee(CThing &, CThing *, const C3DVector &, const C3DVector &, bool, bool);
    virtual bool GetStatToModifyOnHit(EHeroExperienceStatCategory &);
    virtual float GetShotDamage() const;
    virtual long GetWeaponTrailGraphic() const;
protected:
    virtual void InitMovement();
    virtual void InitAttachedEffects();
    virtual void UpdateMovement();
    virtual void UpdateFacingDirection();
    virtual void UpdateCollision(bool &);
    virtual void UpdateEffects();
    virtual void UpdateCreatureAwarenessOfMe();
    virtual void OnSubShotTrigger();
    virtual void OnPassingTarget();
    virtual bool IsNegatedHit() const;
    virtual bool IsCreateParticleEffectOnHit() const;
 public:
    unsigned char _body[0x90];           // retail base: 0x9c bytes
};

class CTCShotDefinitionDrainLife : public CTCShotDefinitionBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual CCharString GetClassTypeName() const;
    virtual ~CTCShotDefinitionDrainLife();
    virtual bool GetStatToModifyOnHit(EHeroExperienceStatCategory &);
protected:
    virtual void InitMovement();
    virtual void UpdateMovement();
    virtual void InitAttachedEffects();
    virtual void UpdateCollision(bool &);
    virtual bool IsNegatedHit() const;
    virtual bool IsCreateParticleEffectOnHit() const;
 public:
    float                      MaxCosAngleToTurn;   // +0x9c
    float                      MaxAngleToTurn;      // +0xa0
    float                      AmountToHeal;        // +0xa4
    float                      Speed;               // +0xa8
    CIntelligentPointer<CThing> PSoulEffect;        // +0xac
};

CTCShotDefinitionDrainLife::~CTCShotDefinitionDrainLife()
{
    if (IS_THING_ALIVE(PSoulEffect))
        PSoulEffect->Kill(true);
}

}