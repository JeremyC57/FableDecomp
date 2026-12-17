# PLAN5 kit P4A_CM1: the CCombatManager unit (B6b), CreatureUnsheathWeapon takes its PDB spelling with its three binders, 1 tracker move

PLAN5 agent A, round 21 (2026-12-17). Work order item 3 (B6b): 0x006EBDD0's self takes the enum spelling
?CreatureUnsheathWeapon@CCombatManager@@QAEXAAVCThingCreatureBase@@W4EUnsheatheWeaponType@@@Z (Ego_r + FableWin), with binders:
- 0x00890BA0 CGameScriptInterface::EntitySheatheWeapons: the local CCharString / CCombatManager_Retail stand-ins give way to
  fable_string.h (FABLE_RETAIL_CCHARSTRING) and engine/CCombatManager.h (existing opt-in FABLE_RETAIL_CCOMBATMANAGER_UNSHEATH, plus
  FABLE_RETAIL_DEF_CLASS_BASE and FABLE_RETAIL_CINTELLIGENTPOINTER, without which CDefPointer.h sends cl into a CPU-bound hang).
- 0x0092B3E0 CAIStateGroup_SkillPractice::PracticeSkills and 0x006ED510 CCombatManager::DeregisterAttackingCombatant: their
  existing local CCombatManager models respelled in place (modes 4/5/1 and 3 become the EUnsheatheWeaponType enumerators).
No header edits. All four leaves BYTES EQ to HEAD with only the callee relocation renamed (268, 112, 932, 941).
0x0092B3E0's vtgate2 BAD (??_7CIntelligentPointerConstThing@@6B@ not found) is pre-existing on HEAD.
