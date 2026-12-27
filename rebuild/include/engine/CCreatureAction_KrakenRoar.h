#ifndef FABLE_ENGINE_CCREATUREACTION_KRAKENROAR_H
#define FABLE_ENGINE_CCREATUREACTION_KRAKENROAR_H
#include "engine/CCombatActionBase.h"
// Opt-in FABLE_RETAIL_KRAKEN_IMPLICIT_COPY (account C, 2026-12-25), off by default: the copy members are the compiler's own (both PDBs), so Clone has them expanded as in Fable.exe.
namespace {
// Layout: original 0x54c3a, complete member set; retail base276.
class CCreatureAction_KrakenRoarLoop:public CCombatActionBase {
public:
 virtual CCreatureActionBase * Clone() const;
#ifndef FABLE_RETAIL_KRAKEN_IMPLICIT_COPY
 CCreatureAction_KrakenRoarLoop(const CCreatureAction_KrakenRoarLoop & p0);
#endif
 CCreatureAction_KrakenRoarLoop(CThingCreatureBase & p0, long p1);
 virtual void FinishAction();
 virtual bool IsUsingAnimationMovement() const;
private:
 long LoopNum;
public:
#ifndef FABLE_RETAIL_KRAKEN_IMPLICIT_COPY
 CCreatureAction_KrakenRoarLoop & operator=(const CCreatureAction_KrakenRoarLoop & p0);
#endif
};
// Layout: original 0x54c4b, complete member set; retail base276.
class CCreatureAction_KrakenRoarOutOf:public CCombatActionBase {
public:
 virtual CCreatureActionBase * Clone() const;
#ifndef FABLE_RETAIL_KRAKEN_IMPLICIT_COPY
 CCreatureAction_KrakenRoarOutOf(const CCreatureAction_KrakenRoarOutOf & p0);
#endif
 CCreatureAction_KrakenRoarOutOf(CThingCreatureBase & p0);
 virtual bool IsUsingAnimationMovement() const;
#ifndef FABLE_RETAIL_KRAKEN_IMPLICIT_COPY
 CCreatureAction_KrakenRoarOutOf & operator=(const CCreatureAction_KrakenRoarOutOf & p0);
#endif
};
}
#ifdef FABLE_RETAIL_KRAKEN_ATTACK_ACTIONS
// Opt-in: the other Kraken actions of the retail file's anonymous namespace. Member functions: the FableWin.pdb / Ego_r.pdb name sets (?A0xe2035276); data members: Ego_r.pdb
// (struct_layouts_egor.tsv; retail base 0x114 against 0x12C there). The compiler-made members are not declared.
// The including row defines, above its first #include: FABLE_RETAIL_BASE_OBJECT, FABLE_RETAIL_DEF_CLASS_BASE, FABLE_RETAIL_CCREATUREACTIONBASE, FABLE_RETAIL_KRAKEN_ROAR.
class CThing;
namespace {
class CCreatureAction_KrakenRiseUp : public CCombatActionBase {   // retail sizeof 0x114
public:
    CCreatureAction_KrakenRiseUp(CThingCreatureBase& creature, CThing& target);
    virtual CCreatureActionBase* Clone() const;
    virtual void FinishAction();
    virtual void Initialise();
    virtual bool IsUsingAnimationMovement() const;
    virtual bool IsToFaceTargetAtStart() const;
};
class CCreatureAction_KrakenReturnToWater : public CCombatActionBase {   // retail sizeof 0x114
public:
    CCreatureAction_KrakenReturnToWater(CThingCreatureBase& creature);
    virtual CCreatureActionBase* Clone() const;
    virtual void FinishAction();
    virtual void Initialise();
    virtual bool IsUsingAnimationMovement() const;
};
class CCreatureAction_KrakenLowPoseInto : public CCombatActionBase {   // retail sizeof 0x114
public:
    CCreatureAction_KrakenLowPoseInto(CThingCreatureBase& creature, CThing& target);
    virtual CCreatureActionBase* Clone() const;
    virtual void FinishAction();
    virtual void Initialise();
    virtual bool IsUsingAnimationMovement() const;
};
class CCreatureAction_KrakenLowChargeLoop : public CCombatActionBase {   // retail sizeof 0x11C
public:
    CCreatureAction_KrakenLowChargeLoop(CThingCreatureBase& creature, CThing& target, long loopNum);
    virtual CCreatureActionBase* Clone() const;
    virtual void FinishAction();
    virtual void FrameUpdate();
    virtual bool IsUsingAnimationMovement() const;
private:
    long LoopNum;                   // +0x114
    float StartHealth;              // +0x118
};
class CCreatureAction_KrakenLowAttackInto : public CCombatActionBase {   // retail sizeof 0x114
public:
    CCreatureAction_KrakenLowAttackInto(CThingCreatureBase& creature, CThing& target);
    virtual CCreatureActionBase* Clone() const;
    virtual void OnAnimationLoaded();
    virtual void PerformAction();
    virtual void FinishAction();
    virtual void Initialise();
    virtual bool IsUsingAnimationMovement() const;
};
class CCreatureAction_KrakenLowAttackLoop : public CCombatActionBase {   // retail sizeof 0x11C
public:
    CCreatureAction_KrakenLowAttackLoop(CThingCreatureBase& creature, CThing& target, long loopNum, bool interrupt);
    virtual CCreatureActionBase* Clone() const;
    virtual void FinishAction();
    virtual void Initialise();
    virtual void FrameUpdate();
    virtual bool IsUsingAnimationMovement() const;
private:
    bool Interrupt;                 // +0x114
    long LoopNum;                   // +0x118
};
class CCreatureAction_KrakenLowAttackOutOf : public CCombatActionBase {   // retail sizeof 0x114
public:
    CCreatureAction_KrakenLowAttackOutOf(CThingCreatureBase& creature);
    virtual CCreatureActionBase* Clone() const;
    virtual void Initialise();
    virtual bool IsUsingAnimationMovement() const;
};
class CCreatureAction_KrakenHighAttackInto : public CCombatActionBase {   // retail sizeof 0x114
public:
    CCreatureAction_KrakenHighAttackInto(CThingCreatureBase& creature, CThing& target);
    virtual CCreatureActionBase* Clone() const;
    virtual void FinishAction();
    virtual void Initialise();
    virtual bool IsUsingAnimationMovement() const;
};
class CCreatureAction_KrakenHighAttackLoop : public CCombatActionBase {   // retail sizeof 0x11C
public:
    CCreatureAction_KrakenHighAttackLoop(CThingCreatureBase& creature, CThing& target, long loopNum, bool interrupt);
    virtual CCreatureActionBase* Clone() const;
    virtual void FinishAction();
    virtual void Initialise();
    virtual void FrameUpdate();
    virtual bool IsUsingAnimationMovement() const;
private:
    bool Interrupt;                 // +0x114
    long LoopNum;                   // +0x118
};
class CCreatureAction_KrakenHighAttackOutOf : public CCombatActionBase {   // retail sizeof 0x114
public:
    CCreatureAction_KrakenHighAttackOutOf(CThingCreatureBase& creature);
    virtual CCreatureActionBase* Clone() const;
    virtual void Initialise();
    virtual bool IsUsingAnimationMovement() const;
};
class CCreatureAction_KrakenRoarInto : public CCombatActionBase {   // retail sizeof 0x114
public:
    CCreatureAction_KrakenRoarInto(CThingCreatureBase& creature);
    virtual CCreatureActionBase* Clone() const;
    virtual void FinishAction();
    virtual bool IsUsingAnimationMovement() const;
};
}
#endif // FABLE_RETAIL_KRAKEN_ATTACK_ACTIONS
#endif
