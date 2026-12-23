// CCombatAction_Guildmaster_SpeedUpFollowersRelease: class body of headers/CCombatAction_Guildmaster_FollowersRelease.h (complete header there)
class CCombatAction_Guildmaster_SpeedUpFollowersRelease : public CCombatActionBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
private:
    virtual CCreatureActionBase *Clone() const;
public:
    virtual void Initialise();
    virtual void FinishAction();

public:
    CCombatAction_Guildmaster_SpeedUpFollowersRelease(CThingCreatureBase& creature)
        : CCombatActionBase(creature, 150, GetSoundPair(creature, "SWORD_SWING")) { }
};
