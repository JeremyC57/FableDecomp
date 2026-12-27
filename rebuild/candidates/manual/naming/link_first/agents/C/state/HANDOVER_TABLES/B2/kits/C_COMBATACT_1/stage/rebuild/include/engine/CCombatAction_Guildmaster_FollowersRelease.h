#ifndef FABLE_ENGINE_CCOMBATACTION_GUILDMASTER_FOLLOWERSRELEASE_H
#define FABLE_ENGINE_CCOMBATACTION_GUILDMASTER_FOLLOWERSRELEASE_H
#ifdef FABLE_RETAIL_VT_CCOMBATACTION_GUILDMASTER_FOLLOWERSRELEASE
#include "engine/CCombatActionBase.h"
#include "engine/CSoundPair.h"
class CCreatureActionBase;
class CThing;
class CThingCreatureBase;
// CCombatAction_Guildmaster_HealFollowersRelease: functions and access from the class records of Ego_r.pdb and FableWin.pdb, slots from Fable.exe's class table 0x012869BC (81 slots; the other slots are those of CCombatActionBase).
// Size 0x114: Clone 0x008E5070 allocates it.
class CCombatAction_Guildmaster_HealFollowersRelease : public CCombatActionBase {
private:
    virtual CCreatureActionBase* Clone() const;                                  // 11 0x008E5070
public:
    CCombatAction_Guildmaster_HealFollowersRelease(CThingCreatureBase&);         // 0x008E4860. In the class in retail as well; one home, called at 0x008E003D
    virtual void Initialise();                                                   // 12 0x008C0630
    virtual void FinishAction();                                                 //  4 0x008C19B0
    // Both PDBs mark the destructor and the copy constructor as the compiler's. Slot 0: 0x008E4D20.
};
FABLE_STATIC_ASSERT(sizeof(CCombatAction_Guildmaster_HealFollowersRelease) == 0x114);
// CCombatAction_Guildmaster_ShieldFollowersRelease: functions and access from the class records of Ego_r.pdb and FableWin.pdb, slots from Fable.exe's class table 0x01286B04 (81 slots; the other slots are those of CCombatActionBase).
// Size 0x114: Clone 0x008E50A0 allocates it.
class CCombatAction_Guildmaster_ShieldFollowersRelease : public CCombatActionBase {
private:
    virtual CCreatureActionBase* Clone() const;                                  // 11 0x008E50A0
public:
    // In the class: Fable.exe expands it in 0x008E20F0 and never calls the copy 0x008E48D0; FableWin.pdb has it, Clone and the deleting destructor beside that function.
    CCombatAction_Guildmaster_ShieldFollowersRelease(CThingCreatureBase& creature) : CCombatActionBase(creature, 150, GetSoundPair(creature, "SWORD_SWING")) { }
    virtual void Initialise();                                                   // 12 0x008C0670
    virtual void FinishAction();                                                 //  4 0x008C1AC0
    // Both PDBs mark the destructor and the copy constructor as the compiler's. Slot 0: 0x008E4D40.
};
FABLE_STATIC_ASSERT(sizeof(CCombatAction_Guildmaster_ShieldFollowersRelease) == 0x114);
// CCombatAction_Guildmaster_SpeedUpFollowersRelease: functions and access from the class records of Ego_r.pdb and FableWin.pdb, slots from Fable.exe's class table 0x01286C4C (81 slots; the other slots are those of CCombatActionBase).
// Size 0x114: Clone 0x008E50D0 allocates it.
class CCombatAction_Guildmaster_SpeedUpFollowersRelease : public CCombatActionBase {
private:
    virtual CCreatureActionBase* Clone() const;                                  // 11 0x008E50D0
public:
    // In the class: Fable.exe expands it in 0x008E24F0 and never calls the copy 0x008E4940; FableWin.pdb has it, Clone and the deleting destructor beside that function.
    CCombatAction_Guildmaster_SpeedUpFollowersRelease(CThingCreatureBase& creature) : CCombatActionBase(creature, 150, GetSoundPair(creature, "SWORD_SWING")) { }
    virtual void Initialise();                                                   // 12 0x008C06B0
    virtual void FinishAction();                                                 //  4 0x008C1BD0
    // Both PDBs mark the destructor and the copy constructor as the compiler's. Slot 0: 0x008E4D60.
};
FABLE_STATIC_ASSERT(sizeof(CCombatAction_Guildmaster_SpeedUpFollowersRelease) == 0x114);
#else
// New header (chunk Q3, rows 0x008E20F0 / 0x008E24F0): the guildmaster's "release" combat actions, Ego_r.pdb
// ??0CCombatAction_Guildmaster_ShieldFollowersRelease@@QAE@AAVCThingCreatureBase@@@Z (vtable 0x01286B04) and
// ??0CCombatAction_Guildmaster_SpeedUpFollowersRelease@@QAE@AAVCThingCreatureBase@@@Z. Retail expands both constructors in the
// mode FrameUpdates (0x008E247B..0x008E24C4: CCharString "SWORD_SWING", GetSoundPair 0x008561A0, CCombatActionBase(creature, 150,
// sound) 0x00858030, then the vtable store); the implicit destructor is ~CCombatActionBase 0x0062E900. No data members of their own.
// Needs FABLE_RETAIL_CCOMBATACTIONBASE_SOUNDCTOR (engine/CCombatActionBase.h) and engine/CSoundPair.h.
#include "engine/CCombatActionBase.h"
#include "engine/CSoundPair.h"
class CCombatAction_Guildmaster_ShieldFollowersRelease : public CCombatActionBase {
public:
    CCombatAction_Guildmaster_ShieldFollowersRelease(CThingCreatureBase& creature)
        : CCombatActionBase(creature, 150, GetSoundPair(creature, "SWORD_SWING")) { }
};
class CCombatAction_Guildmaster_SpeedUpFollowersRelease : public CCombatActionBase {
public:
    CCombatAction_Guildmaster_SpeedUpFollowersRelease(CThingCreatureBase& creature)
        : CCombatActionBase(creature, 150, GetSoundPair(creature, "SWORD_SWING")) { }
};
#endif // FABLE_RETAIL_VT_CCOMBATACTION_GUILDMASTER_FOLLOWERSRELEASE
#endif
