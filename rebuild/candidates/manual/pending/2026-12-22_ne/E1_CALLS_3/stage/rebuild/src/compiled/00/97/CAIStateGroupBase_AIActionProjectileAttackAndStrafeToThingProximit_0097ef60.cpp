// Leaf: ?AIAction_ProjectileAttackAndStrafeToThingProximity@CAIStateGroupBase@@IAE?AW4EAIActionReturn@@W4EAIActionRepeat@@V?$CIntelligentPointer@$$CBVCThing@@@@1MAA_NW4EMovementType@@_N@Z
// CAIStateGroupBase::AIAction_ProjectileAttackAndStrafeToThingProximity(EAIActionRepeat, CIntelligentPointer<const CThing>, CIntelligentPointer<const CThing>, float, bool&, EMovementType, bool) -- strafe to within `proximity` of a thing (creature mode 0x19 while the will-power indicator allows it), then fire the missile weapon at the target if it is still alive
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Plan phase 2 (2026-11-04), CVectorMap wave (stand-in map): the local CInterfaceMap stand-in (and its same-TU LowerBound body) replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<ETCInterfaceType,CTCBase*,CKeyPairCompareLess<..> > derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D; the same-TU noinline LowerBound is the header's); entries read as pair first/second, the map end through end(). Spellings unified: 0040f020: ?LowerBound@CInterfaceMap@@QAEPAUSEntry@1@PBJ@Z -> ?LowerBound@?$CVectorMap@W4ETCInterfaceType@@PAVCTCBase@@V?$CKeyPairCompareLess@W4ETCInterfaceType@@PAVCTCBase@@@@@@QAEPAU?$pair@W4ETCInterfaceType@@PAVCTCBase@@@std@@ABW4ETCInterfaceType@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0097EF60, 540 bytes (ret 24h). Sibling of 0x0097F3A0 (ToPos).
// Callees: CThingCreatureBase::GetCombatTypeDef 0x00666D10, CDefClassBase::GetSubDef<CCombatAbilityUseProjectileWeaponDef>
//   0x006696B0 (shared noinline body, same TU), CVectorMap::LowerBound 0x0040F020 (same-TU stand-in; inlined GetInterface 0x31 =
//   CTCCreatureModeManager, bit 17 of +0x24), CTCCreatureModeManager::HasMode 0x0073A8A0 / AddMode 0x0073AE10 /
//   RemoveMode 0x0073ABA0, CAIStateGroupBase::AIAction_MoveToThingProximity 0x0097E380, CBaseIntelligentPointer ctor 0x00A01B10 /
//   SetPItem 0x00A01B90 / GetPItem 0x00A01B50 /
//   ~CBaseIntelligentPointer 0x00A01C10, CCreatureAction_FireMissileWeapon(CThingCreatureBase*, const CThing*) 0x008D5110,
//   CThingCreatureBase::SetCurrentAction 0x006644F0, ~CCreatureActionBase 0x00693EF0 (catalog "~CPhysicsMeshInfo", propagated).
// Layout: the state group follows engine/CAIStateGroupBase.h (PBrain +4), modelled locally to declare the members; the
// brain's creature at +0x18; the indicator def's flag at +0x40; CCreatureAction_FireMissileWeapon is the landed retail
// 0xC8-byte model (0x008D6320: PTarget +0xA8, PSpecialShotDef +0xC4).
// Shape: the mode lookup is the bitset::test GetInterface (the test bool is stored); the strafe flag is a named bool set
// true then cleared; the action is a temporary built inside the SetCurrentAction call and destroyed inline (def
// release + null, PTarget dtor, base dtor); the indicator def is released by hand at the end. The thing to move to is
// passed on by value (a copy built in the argument slots: base ctor, vtable store, SetPItem(GetPItem())).
// Name fix (agentNF7 2026-11-10): the local CIntelligentPointer wrapper structs replaced by the shared CIntelligentPointer<T> (engine/CIntelligentPointer.h), so the vtables bind ??_7?$CIntelligentPointer@VCThing@@@@6B@ 0x01238C6C / ??_7?$CIntelligentPointer@$$CBVCThing@@@@6B@ 0x01237F1C.
// Name fix (agentNF7 2026-11-10): AIAction_MoveToThingProximity 0x0097E380 and this row are protected members (Ego_r.pdb IAE).
// NF170 (q4268, 2026-11-20): the sub-def call 0x006696B0 is the shared CDefClassBase::GetSubDef<CCombatAbilityUseProjectileWeaponDef>
//   template (Ego_r.pdb + FableWin.pdb ??$GetSubDef@VCCombatAbilityUseProjectileWeaponDef@@@CDefClassBase@@QBE_NPAV?$CDefPointer@$$CBVCCombatAbilityUseProjectileWeaponDef@@@@@Z;
//   the callee body pushes the literal 'CCombatAbilityUseProjectileWeaponDef'), its noinline body visible (engine/CDefClassBase_GetSubDef.h
//   FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_NOINLINE), on the shared CDefPointer / CCombatTypeDef / CCombatAbilityUseProjectileWeaponDef. The
//   flag at +0x40 is CombatAbility (+0x28) .AbleToStrafeAndShoot (+0x18, Ego_r CCombatAbilityProjectileAttackData). Was a local
//   CDefClassBase / CDefPointer / CCombatTypeDef model with a stand-in GetSubDef(CAICreatureWillPowerIndicatorDef**) body. The action's
//   PSpecialShotDef is CDefPointer<const CMeleeCombatAbilityDef> (engine/CCreatureAction_FireMissileWeapon.h).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CCOMBATTYPEDEF
#define FABLE_RETAIL_CCOMBATABILITYDATA
#define FABLE_RETAIL_CCOMBATABILITYPROJECTILEATTACKDATA
#define FABLE_RETAIL_CCOMBATABILITYUSEPROJECTILEWEAPONDEF_STATGETTYPENAME
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_NOINLINE
#include "fable_compiler.h"
#include "engine/CCombatTypeDef.h"
#include "engine/CCombatAbilityUseProjectileWeaponDef.h"
#include "engine/CDefClassBase_GetSubDef.h"
class CTCBase;

enum ETCInterfaceType { };                                   // CTCBase interface type (values unused here)
#include "engine/CVectorMap.h"
typedef CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > CInterfaceMap;

struct CDefCounted {
    virtual void v00();
    virtual void DeleteThis();                  // slot 1 (+4)
    long m_refCount;                            // +4
    void DecRef() { --m_refCount; }
    long GetRefCount() const { return m_refCount; }
    void Release() { DecRef(); if (GetRefCount() == 0) DeleteThis(); }
};
class CMeleeCombatAbilityDef : public CDefCounted { public: };
class CTCCreatureModeManager { public:                 // interface type 0x31
    bool IsModeActive(unsigned long) const;           // 0x0073A8A0
    bool AddMode(unsigned long mode);           // 0x0073AE10
    void RemoveMode(unsigned long mode);        // 0x0073ABA0
};

class CThing { public:
    unsigned char _pad0[0x20];
    unsigned long m_presentBits[9];             // +0x20 std::bitset of interface types
    CInterfaceMap m_interfaces;                 // +0x44
    unsigned char _pad54[0x3d];
    unsigned char m_flags91;                    // +0x91 bit 0: dead
    bool TestTC(long interfaceType) const
    {
        return ((m_presentBits[interfaceType >> 5] >> (interfaceType & 31)) & 1) != 0;
    }
    template<class T> FABLE_FORCEINLINE bool GetInterfaceT(T** ppOut, long interfaceType)
    {
        bool has = TestTC(interfaceType);
        if (has) {
            long type = interfaceType;
            CInterfaceMap* map = &m_interfaces;
            CInterfaceMap::value_type* it = map->LowerBound((const ETCInterfaceType&)type);
            if (it == map->end() || interfaceType < it->first)
                it = map->end();
            *ppOut = (T*)it->second;
        }
        return has;
    }
};
class CCreatureActionBase;
class CThingCreatureBase : public CThing { public:
    const CCombatTypeDef& GetCombatTypeDef() const;         // 0x00666D10
    bool SetCurrentAction(const CCreatureActionBase& action);   // 0x006644F0
};

class CBaseObject;
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#include "engine/CIntelligentPointer.h"
// CIntelligentPointerConstThing = the shared CIntelligentPointer<const CThing> (engine/CIntelligentPointer.h).
FABLE_FORCEINLINE bool IS_THING_ALIVE(const CBaseIntelligentPointer& p)
{
    if (((CThing*)p.GetPItem()) != 0) {
        if (!(((CThing*)p.GetPItem())->m_flags91 & 1))
            return true;
    }
    return false;
}

class CCreatureActionBase { public:                    // retail sizeof 0xa8
    virtual void v00();
    unsigned char _body[0xa8 - 4];
    virtual ~CCreatureActionBase();                     // 0x00693EF0
};
class CCreatureAction_FireMissileWeapon : public CCreatureActionBase { public:   // vtable 0x01285424
    CIntelligentPointer<const CThing> PTarget;                  // +0xa8
    float ShotAccuracyPercentage;                           // +0xb0
    float ShotDamageMultiplier;                             // +0xb4
    float ShotBuildupTime;                                  // +0xb8
    bool Decapitate;                                        // +0xbc
    long DelayTimer;                                        // +0xc0
    CDefPointer<const CMeleeCombatAbilityDef> PSpecialShotDef;    // +0xc4
    CCreatureAction_FireMissileWeapon(CThingCreatureBase& creature, const CThing* target);   // 0x008D5110
};

class CAIBrain { public:
    unsigned char _pad00[0x18];
    CThingCreatureBase* Creature;               // +0x18
};
enum EAIActionRepeat { AI_ACTION_REPEAT_ONCE = 0, AI_ACTION_REPEAT_UNTIL_DONE = 1, AI_ACTION_REPEAT_POLL = 2 };
enum EAIActionReturn { AI_ACTION_STOPPING = 1, AI_ACTION_DONE = 2, AI_ACTION_ABORTED = 3, AI_ACTION_RUNNING = 4 };
enum EMovementType { MOVEMENT_DEFAULT };

class CAIStateGroupBase { public:
    virtual void v00();
    CAIBrain* PBrain;                           // +0x04
    unsigned char _pad08[0x0c];
    CThingCreatureBase* GetCreature() const { return PBrain->Creature; }
protected:                                      // both protected in Ego_r.pdb (IAE)
    EAIActionReturn AIAction_MoveToThingProximity(EAIActionRepeat repeat, CIntelligentPointer<const CThing> thing, float proximity,
                                                 bool& speed, EMovementType anim, bool strafe, bool b2, bool extra, bool b4,
                                                 float f);   // 0x0097E380
    EAIActionReturn AIAction_ProjectileAttackAndStrafeToThingProximity(EAIActionRepeat repeat,
                                                                      CIntelligentPointer<const CThing> moveTo,
                                                                      CIntelligentPointer<const CThing> target, float proximity,
                                                                      bool& speed, EMovementType anim, bool extra);
};

EAIActionReturn CAIStateGroupBase::AIAction_ProjectileAttackAndStrafeToThingProximity(EAIActionRepeat repeat,
                                                                                     CIntelligentPointer<const CThing> moveTo,
                                                                                     CIntelligentPointer<const CThing> target,
                                                                                     float proximity, bool& speed,
                                                                                     EMovementType anim, bool extra)
{
    bool useStrafe = false;
    CDefPointer<const CCombatAbilityUseProjectileWeaponDef> indicator;
    if (GetCreature()->GetCombatTypeDef().GetSubDef(&indicator))
        useStrafe = indicator->CombatAbility.AbleToStrafeAndShoot;
    CTCCreatureModeManager* modes;
    GetCreature()->GetInterfaceT(&modes, 0x31);
    if (useStrafe && !modes->IsModeActive(0x19))
        modes->AddMode(0x19);
    bool notStrafing = true;
    if (modes->IsModeActive(0x19))
        notStrafing = false;
    EAIActionReturn result;
    do
        result = AIAction_MoveToThingProximity(AI_ACTION_REPEAT_POLL, moveTo, proximity, speed, anim, notStrafing, false, extra,
                                               true, 0.0f);
    while (repeat == AI_ACTION_REPEAT_UNTIL_DONE && result == AI_ACTION_RUNNING);
    if (useStrafe) {
        if (result != AI_ACTION_RUNNING)
            modes->RemoveMode(0x19);
        if (IS_THING_ALIVE(target)) {
            CThingCreatureBase* creature = GetCreature();
            creature->SetCurrentAction(CCreatureAction_FireMissileWeapon(*creature, ((CThing*)target.GetPItem())));
        }
    }
    return result;
}