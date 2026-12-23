// CCreatureAction_GetUpFromSitting: class body of headers/CCreatureAction_GetUpFromSitting.h (complete header there)
class CCreatureAction_GetUpFromSitting : public CCombatActionBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual bool IsPreventingNormalMovement() const;
    virtual bool IsPreventingLookTurning() const;
    virtual bool IsMovementUsingPhysics() const;
    virtual void Initialise();
    virtual void PerformAction();
    virtual void OnAnimationLoaded();
    virtual CCreatureActionBase *Clone() const;

public:
    CCreatureAction_GetUpFromSitting(CThingCreatureBase& creature, const CCharString& animation, long sittingMode,
                                     bool removeOnPerformAction);        // 0x00860150
private:
    long SittingMode;                                                    // +0x114
    bool RemoveOnPerformAction;                                          // +0x118
};
