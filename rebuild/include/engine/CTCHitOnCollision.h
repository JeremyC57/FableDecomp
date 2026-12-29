#ifndef FABLE_ENGINE_CTCHITONCOLLISION_H
#define FABLE_ENGINE_CTCHITONCOLLISION_H
#include "engine/CTCBase.h"
#include "stlport/fable_containers.h"
class CThing;
class CThingGameObject;
class C3DVector;

// Ego_d and Ego_r type records; retail vector ends at +0x18.
#ifdef FABLE_RETAIL_VT_CTCHITONCOLLISION
class CCharString; enum ETCInterfaceType;
#endif
class CTCHitOnCollision : public CTCBase
{
#ifdef FABLE_RETAIL_VT_CTCHITONCOLLISION
// Off by default. Every virtual function of the class, in the order of the FableWin.pdb class record. Declarations only.
private:
    CTCHitOnCollision(CThing &);
public:
    virtual ETCInterfaceType GetInterfaceType() const;
    virtual CCharString GetClassTypeName() const;
    virtual void OnRemove();
#endif
public:
#ifdef FABLE_RETAIL_CTCHITONCOLLISION_ALLOC
    // Opt-in (row 0x004D56F3): the factory, a static member in all three PDBs: ?Alloc@CTCHitOnCollision@@SIPAVCTCBase@@AAVCThing@@@Z. Declaration only.
    static CTCBase* FABLE_FASTCALL Alloc(CThing& owner);
#endif
    void OnCollision(const C3DVector&, const C3DVector&, CThing&);
#ifdef FABLE_RETAIL_CTCHITONCOLLISION_SETTERS
    // Opt-in (row 0x008C4680 CCreatureAction_ScorpionCharge::Initialise): FableWin.pdb ?SetPushSidewaysOnHit@CTCHitOnCollision@@QAEX_N@Z (0x02A238E0) and
    // ?SetDamage@CTCHitOnCollision@@QAEXM@Z (0x029F77F0), no Ego_r.pdb copy: inline in retail, expanded as `mov byte ptr [esi+1Bh],1` / `mov [esi+1Ch],eax`.
    void SetPushSidewaysOnHit(bool push) { PushSideways = push; }
    void SetDamage(float damage) { Damage = damage; }
#endif
#ifdef FABLE_RETAIL_CTCHITONCOLLISION_BLOCK_SETTERS
    // Opt-in (row 0x008CC8E0 CCreatureAction_BalverineLungeAttack::Initialise): FableWin.pdb and Ego_d.pdb ?SetBlockable@CTCHitOnCollision@@QAEX_N@Z and
    // ?SetPassThroughWhenHit@CTCHitOnCollision@@QAEX_N@Z, no Ego_r.pdb copy: inline in retail, `mov byte ptr [esi+19h],1` / `mov byte ptr [esi+1Ah],0`. No layout change.
    void SetBlockable(bool blockable) { Blockable = blockable; }
    void SetPassThroughWhenHit(bool pass_through) { PassThroughIfBlocked = pass_through; }
#endif
#ifdef FABLE_RETAIL_KNOCKDOWN_INITIALISE_PASS28
    // FableWin IsThrowThingsOutLaterally and the native byte test at +0x1b.
    bool IsThrowThingsOutLaterally() const { return PushSideways; }
#endif
private:
    std::vector<CThingGameObject*> CollidedList;
    bool DontHitWhenCombatAction;
    bool Blockable;
    bool PassThroughIfBlocked;
    bool PushSideways;
    float Damage;
};
FABLE_STATIC_ASSERT_AT(22, sizeof(CTCHitOnCollision) == 0x20);
#endif
