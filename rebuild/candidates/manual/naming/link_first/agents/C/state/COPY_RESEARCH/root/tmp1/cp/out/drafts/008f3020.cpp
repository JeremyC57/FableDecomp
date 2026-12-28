// CCreatureAction_DragonFlight::PerformAction() -- with a target, fetch the owner's ability def and fire its shot at the target (accuracy from the owner's shot-accuracy percentage)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008F3020, length 212 bytes (+ int3 padding), plain `ret` (virtual, no arguments).
// Callees: CBaseIntelligentPointer::GetPItem 0x00A01B50, CDefClassBase::GetSubDef<CWeaponDef>(CDefPointer*) 0x0042B1A6 (on the
// owner's def-class base at +0x70), CThingCreatureBase::GetShotAccuracyPercentage 0x00663B10, CreateShot(long, CThing*, CThing*,
// CThing*, float, float, float, CDefPointer<CMeleeCombatAbilityDef>*, C3DVector*, CRightHandedSet*) 0x007C0AD0 (`__fastcall`),
// the defs' virtual slot 1 on the last release.
// Shape: the owner argument goes through the intelligent pointer's inline conversion (fetched before the stack arguments);
// the melee def pointer releases through the def's inline ReleaseTemporary (ref-count base at +4).
// GetSubDef<CWeaponDef> has its real body visible (engine/CDefinitionManager.h): VC7.1 then knows the ability
//   holder does not escape and keeps the def in ebx from the call to the release (8-byte frame, the slot reused); the
//   def-class base is a named local so GetPItem is called before the out pointer is pushed, as retail.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFPOINTER_RELEASE_SELFDELETING_POINTEE
#define FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_RELEASE_DELETES
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_GLOBAL_BODY
#define FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD
#define FABLE_RETAIL_CDEFPOINTER_CDEFCLASSBASE_RELEASE_SIZE_BODY   // 0x00485033, 0x0048550C
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_BODY
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_CWEAPONDEF_SIZE_BODY   // the copy of GetSubDef<CWeaponDef> is its home 0x0042B1A6
#include "fable_string.h"
#include "engine/CDefClassBase.h"
#include "engine/CDefPointer.h"
#include "engine/CWeaponDef.h"
#include "engine/CGameDefinitionManager.h"
class CThing;
class C3DVector;
class CRightHandedSet;

struct CRefCounted {
    long m_count;
    void DecRef() { --m_count; }
    long GetRefCount() const { return m_count; }
};
struct CDefVirtual {
    virtual void v00();
    virtual void Destroy();                      // slot 1
};
class CMeleeCombatAbilityDef : public CDefVirtual, public CRefCounted { public:
    void ReleaseTemporary()
    {
        DecRef();
        if (GetRefCount() == 0)
            Destroy();
    }
};
struct CDefPointerMelee {                        // CDefPointer<const CMeleeCombatAbilityDef>
    CMeleeCombatAbilityDef* m_p;
    CDefPointerMelee() : m_p(0) { }
    ~CDefPointerMelee() { if (m_p) m_p->ReleaseTemporary(); }
};


class CThing { public:
    unsigned char _pad00[0x70];
    CDefClassBase* PhysicsTC;                    // +0x70 (the def-class base queried for the sub def)
};
CThing* __fastcall CreateShot(long shotDef, CThing* owner, CThing* parent, CThing* target, float accuracy, float a, float b,
                              CDefPointerMelee* meleeDef, C3DVector* offset, CRightHandedSet* hands);   // 0x007C0AD0

class CBaseObject;
struct CBaseIntelligentPointer {
    void*   __vftable;
    CThing* m_pItem;                             // +0x04
    CBaseObject* GetPItem() const;                    // 0x00A01B50
    operator CThing*() const { return ((CThing*)GetPItem()); }
};

class CCombatActionBase {
public:
    virtual void v00();
    unsigned char           _pad04[4];
    CBaseIntelligentPointer PCreature;           // +0x08
    unsigned char           _pad10[0xa8 - 0x10];
    CBaseIntelligentPointer PTarget;             // +0xa8
    unsigned char           _padb0[0x114 - 0xb0];
};

class CCreatureAction_DragonFlight : public CCombatActionBase {
public:
    bool  FaceTarget;                            // +0x114 (PDB +0x12c)
    float TurnRate;                              // +0x118 (PDB +0x130)
    virtual void PerformAction();
};

// Naming (NF438 gen, 2026-11-25): callee-only rebind of this row's calls to their PDB spellings (T1 tracker; the target
//   self rows' Leaf / PDB name sets), through a bodiless declaration (no layout; rulings r2/r3):
//   0x00663B10 ?GetShotAccuracyPercentage@CThingCreatureBase@@QBEJXZ (was ?GetShotAccuracyPercentage@CThing@@QAEJXZ)
class CThingCreatureBase { public: long GetShotAccuracyPercentage() const; };
void CCreatureAction_DragonFlight::PerformAction()
{
    if (PTarget.GetPItem()) {
        CDefPointer<const CWeaponDef> ability;
        CDefClassBase* defClass = ((CThing*)PCreature.GetPItem())->PhysicsTC;
        if (defClass->GetSubDef(&ability)) {
            long shotDef = ability->Shot;
            long accuracy = reinterpret_cast<const CThingCreatureBase*>(((CThing*)PCreature.GetPItem()))->GetShotAccuracyPercentage();
            CDefPointerMelee melee;
            CreateShot(shotDef, PCreature, 0, ((CThing*)PTarget.GetPItem()), (float)accuracy, 1.0f, 1.0f, &melee, 0, 0);
        }
    }
}