#ifndef FABLE_ENGINE_CCOMBATACTION_GUILDMASTER_FOLLOWERSINTO_H
#define FABLE_ENGINE_CCOMBATACTION_GUILDMASTER_FOLLOWERSINTO_H
// The three "into" actions of the guildmaster stand in one header, like the three "release" actions in CCombatAction_Guildmaster_FollowersRelease.h.
#include "engine/CCombatActionBase.h"
#include "engine/CSoundPair.h"
class CCreatureActionBase;
class CThing;
class CThingCreatureBase;
// CCombatAction_Guildmaster_HealFollowersInto: functions and access from the class records of Ego_r.pdb and FableWin.pdb, slots from Fable.exe's class table 0x0129846C (81 slots; the other slots are those of CCombatActionBase).
// Size 0x114: Clone 0x00978650 allocates it.
class CCombatAction_Guildmaster_HealFollowersInto : public CCombatActionBase {
private:
    virtual CCreatureActionBase* Clone() const;                                  // 11 0x00978650
public:
    CCombatAction_Guildmaster_HealFollowersInto(CThingCreatureBase&);            // 0x009784A0. In the class in retail as well; one home, called at 0x00978043
    virtual void Initialise();                                                   // 12 0x008C1900
    // Both PDBs mark the destructor and the copy constructor as the compiler's. Slot 0: 0x009785F0.
};
FABLE_STATIC_ASSERT(sizeof(CCombatAction_Guildmaster_HealFollowersInto) == 0x114);
// CCombatAction_Guildmaster_ShieldFollowersInto: functions and access from the class records of Ego_r.pdb and FableWin.pdb, slots from Fable.exe's class table 0x012985B4 (81 slots; the other slots are those of CCombatActionBase).
// Size 0x114: Clone 0x00978680 allocates it.
class CCombatAction_Guildmaster_ShieldFollowersInto : public CCombatActionBase {
private:
    virtual CCreatureActionBase* Clone() const;                                  // 11 0x00978680
public:
    CCombatAction_Guildmaster_ShieldFollowersInto(CThingCreatureBase&);          // 0x00978510. In the class in retail as well; one home, called at 0x00978066
    virtual void Initialise();                                                   // 12 0x008C1A10
    // Both PDBs mark the destructor and the copy constructor as the compiler's. Slot 0: 0x00978610.
};
FABLE_STATIC_ASSERT(sizeof(CCombatAction_Guildmaster_ShieldFollowersInto) == 0x114);
// CCombatAction_Guildmaster_SpeedUpFollowersInto: functions and access from the class records of Ego_r.pdb and FableWin.pdb, slots from Fable.exe's class table 0x012986FC (81 slots; the other slots are those of CCombatActionBase).
// Size 0x114: Clone 0x009786B0 allocates it.
class CCombatAction_Guildmaster_SpeedUpFollowersInto : public CCombatActionBase {
private:
    virtual CCreatureActionBase* Clone() const;                                  // 11 0x009786B0
public:
    CCombatAction_Guildmaster_SpeedUpFollowersInto(CThingCreatureBase&);         // 0x00978580. In the class in retail as well; one home, called at 0x0097801D
    virtual void Initialise();                                                   // 12 0x008C1B20
    // Both PDBs mark the destructor and the copy constructor as the compiler's. Slot 0: 0x00978630.
};
FABLE_STATIC_ASSERT(sizeof(CCombatAction_Guildmaster_SpeedUpFollowersInto) == 0x114);
#endif
