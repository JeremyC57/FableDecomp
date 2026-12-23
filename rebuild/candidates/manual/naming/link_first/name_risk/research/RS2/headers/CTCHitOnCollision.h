#ifndef FABLE_ENGINE_CTCHITONCOLLISION_H
#define FABLE_ENGINE_CTCHITONCOLLISION_H
#include "engine/CTCBase.h"
#include "stlport/fable_containers.h"
class CThing;
class CThingGameObject;
class C3DVector;

class CCharString; enum ETCInterfaceType;
// Ego_d and Ego_r type records; retail vector ends at +0x18.
class CTCHitOnCollision : public CTCBase
{
// Functions the rows call on this class, as FableWin.pdb declares them.
private:
    CTCHitOnCollision(CThing &);
private:
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual ETCInterfaceType GetInterfaceType() const;
    virtual CCharString GetClassTypeName() const;
    virtual void OnRemove();

public:
    void OnCollision(const C3DVector&, const C3DVector&, CThing&);
#ifdef FABLE_RETAIL_CTCHITONCOLLISION_SETTERS
    // Opt-in (row 0x008C4680 CCreatureAction_ScorpionCharge::Initialise): FableWin.pdb ?SetPushSidewaysOnHit@CTCHitOnCollision@@QAEX_N@Z (0x02A238E0) and
    // ?SetDamage@CTCHitOnCollision@@QAEXM@Z (0x029F77F0), no Ego_r.pdb copy: inline in retail, expanded as `mov byte ptr [esi+1Bh],1` / `mov [esi+1Ch],eax`.
    void SetPushSidewaysOnHit(bool push) { PushSideways = push; }
    void SetDamage(float damage) { Damage = damage; }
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
