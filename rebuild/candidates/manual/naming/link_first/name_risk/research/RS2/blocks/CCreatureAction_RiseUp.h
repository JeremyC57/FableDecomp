// CCreatureAction_RiseUp: class body of headers/CCreatureAction_RiseUp.h (complete header there)
class CCreatureAction_RiseUp : public CCombatActionBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual CCreatureActionBase *Clone() const;
    virtual void Initialise();
    virtual void FinishAction();
    virtual void PerformAction();
    virtual bool IsKnockdownStrike() const;
    virtual bool IsBlockable() const;
    virtual bool IsToEvadeAllHits() const;
    virtual bool IsToFaceTargetAtStart() const;
    virtual long GetAnimationTransitionInTime() const;
    virtual bool IsOverrideableByActionOfSamePriority() const;

public:
    CCreatureAction_RiseUp(CThingCreatureBase& creature);                    // 0x008BD880
    CCreatureAction_RiseUp(CThingCreatureBase& creature, CThing& target);    // (Ego_r; not bound here)
#ifdef FABLE_RETAIL_RISE_REMOVE_UNDERGROUND_PASS33
protected:
    void RemoveUndergroundMode();
#endif
private:
    bool FaceTarget;                                                         // +0x114 (Ego_r +300)
};
