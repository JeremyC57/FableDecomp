#ifndef FABLE_ENGINE_CCOMBATANTINFO_H
#define FABLE_ENGINE_CCOMBATANTINFO_H
// Original PDB type and retail layout evidence: Codex pass 11 row 0x007355F0 NAMING_EVIDENCE.md.
#include "engine/CAttackingCombatantInfo.h"
#include "engine/CDefendingCombatantInfo.h"
#ifdef FABLE_RETAIL_CCOMBATANTINFO_COPIES_OUTOFLINE
struct CCombatantInfo {CThingCreatureBase* Parent;CAttackingCombatantInfo AttackerInfo;CDefendingCombatantInfo DefenderInfo;
 // Opt-in (row 0x006ED270): the implicit default and copy constructors, called out of line in retail (0x006F4A00 / 0x006F4990, both landed),
 // declared so that the caller binds those homes instead of emitting its own copy. Declarations only: no layout change.
 CCombatantInfo();                                          // 0x006F4A00
 CCombatantInfo(const CCombatantInfo& other);               // 0x006F4990
};
#else
struct CCombatantInfo {CThingCreatureBase* Parent;CAttackingCombatantInfo AttackerInfo;CDefendingCombatantInfo DefenderInfo;};
#endif
FABLE_STATIC_ASSERT_AT(7, sizeof(CCombatantInfo)==0x70);
#endif
