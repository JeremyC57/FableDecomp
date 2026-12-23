// CCombatAction_WillForcePushInto: class body of headers/CCombatAction_WillForcePushInto.h (complete header there)
class CCombatAction_WillForcePushInto : public CCombatActionBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
private:
    virtual CCreatureActionBase *Clone() const;
public:
    virtual void Initialise();
    virtual void FinishAction();
    virtual bool IsToFaceTarget() const;

public:
    CCombatAction_WillForcePushInto(CThingCreatureBase& owner) : CCombatActionBase(owner, 150, GetSoundPair(owner, "SWORD_SWING")) { }
};
