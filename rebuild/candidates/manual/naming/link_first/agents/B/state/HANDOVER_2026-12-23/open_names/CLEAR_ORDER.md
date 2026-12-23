# Order of clear() twins: table for the correction kit

Rule (main, 2026-12-23, agreed with A): VC7.1 writes a called function before its caller into the object. In one unit the lower address is
`_Rb_tree::clear`, the higher one `map::clear` or `set::clear`.

Trials (/O2 and /O2 /Ob0, stlport/fable_map.h, map and set of unsigned long, map of CCharString). Symbol order in every object:
`_M_erase`, `_Rb_tree::clear`, `map::clear`, `~_Rb_tree`, `~map`. A unit that only destroys its map has no `map::clear` at all.
Trial sources and objects: <lane>/mo (mo1 to mo3).

Destructors, the same rule: six ~map / ~set addresses have callers in retail, each the higher of its pair: 004ad4a0 004d0e20 0051b720 0052e1e0
007add50 00cdbfb0.

Two units: the first unit holds `_M_erase` and one clear. `map::clear` calls `_Rb_tree::clear`, so a unit with `map::clear` always has the
tree's too; one clear alone is therefore the tree's. The later unit brings `map::clear`, and its copy of the tree's clear is dropped by the linker.
So the lower address is `_Rb_tree::clear` in these pairs as well. Example: 009aace0 (bank file manager, which only destroys the map) and
009ef320 (console, which clears its string binding map).

Unit: read from the objects of Ego_r.pdb and FableWin.pdb for the named rows around both addresses.
"swap" = the two rows exchange their names. Rows that bind one of the two names by address have to follow; "calls" counts the retail call sites.

Decision on 009aace0 / 009ef320 (main, 2026-12-23): the two rows keep HEAD's names although they stand the wrong way round. Kit O2_CLEARB is dropped.
O2_8 already leaves one name at 009aace0, so the exchange would close no address. It would bring nine unused 5-byte copies of the other name into the script
callers, and no landed row emits that copy, so PK_DEBT has no emitter to compare them with. The table below keeps the right names for a later header change.

| _M_erase | lower | name at HEAD | calls | higher | name at HEAD | calls | right names | same unit | unit of the lower | unit of the higher |
|---|---|---|---|---|---|---|---|---|---|---|
| 004aa650 | 004abb90 | map::clear | 0 | 004c6790 | _Rb_tree::clear | 0 | swap | no | global_console.obj | bullet_time_manager.obj |
| 004aba70 | 004ac190 | set::clear | 0 | 00708dd0 | _Rb_tree::clear | 0 | swap | no | global_console.obj | tc_hero_attachable_appearance_modifiers.obj |
| 004ad690 | 004adc70 | map::clear | 0 | 006c3560 | _Rb_tree::clear | 0 | swap | no | world.obj | skeletal_morph_resource_manager.obj |
| 004cf810 | 004cff70 | _Rb_tree::clear | 1 | 008ac500 | set::clear | 0 | none, right at HEAD | no | subtitled_message.obj | game_script_interface_actions.obj |
| 00527910 | 005284e0 | map::clear | 0 | 006ae460 | _Rb_tree::clear | 0 | swap | no | thing_manager.obj | tc_region_follower.obj |
| 00553690 | 005537b0 | map::clear | 0 | 00553ba0 | _Rb_tree::clear | 0 | swap | yes | ui_table.obj | ui_table.obj |
| 00567980 | 005680b0 | map::clear | 0 | 00568890 | _Rb_tree::clear | 0 | swap | yes | tc_hero_online_scoreboard.obj | tc_hero_online_scoreboard.obj |
| 0056d440 | 0056d810 | map::clear | 0 | 0056dc80 | _Rb_tree::clear | 0 | swap | yes | tc_boast_ui.obj | tc_boast_ui.obj |
| 005e8c00 | 005e8e10 | map::clear | 0 | 005e8f90 | _Rb_tree::clear | 0 | swap | yes | tc_quest_completion_ui.obj | tc_quest_completion_ui.obj |
| 00613ae0 | 00615250 | map::clear | 0 | 006166e0 | _Rb_tree::clear | 1 | swap | yes | tc_inventory_map.obj | tc_inventory_map.obj |
| 006196d0 | 006199d0 | map::clear | 0 | 00619c10 | _Rb_tree::clear | 0 | swap | yes | tc_inventory_map.obj | tc_inventory_map.obj |
| 00623560 | 00623a40 | map::clear | 0 | 006240c0 | _Rb_tree::clear | 0 | swap | yes | tc_inventory_quests.obj | tc_inventory_quests.obj |
| 0067a7c0 | 0067af20 | map::clear | 0 | 0067b1c0 | _Rb_tree::clear | 0 | swap | yes | opinion_reaction_manager_def.obj | opinion_reaction_manager_def.obj |
| 0067a800 | 0067af90 | map::clear | 0 | 0067b220 | _Rb_tree::clear | 0 | swap | yes | opinion_reaction_manager_def.obj | opinion_reaction_manager_def.obj |
| 0067a840 | 0067b000 | map::clear | 0 | 0067b280 | _Rb_tree::clear | 0 | swap | yes | opinion_reaction_manager_def.obj | opinion_reaction_manager_def.obj |
| 00738eb0 | 00739510 | map::clear | 0 | 007397c0 | _Rb_tree::clear | 0 | swap | yes | tc_combat.obj | tc_combat.obj |
| 00755e80 | 007560c0 | map::clear | 0 | 007563e0 | _Rb_tree::clear | 1 | swap | yes | tc_hero_remember_crimes.obj | tc_hero_remember_crimes.obj |
| 00769650 | 00769f70 | map::clear | 0 | 0076a620 | _Rb_tree::clear | 0 | swap | yes | tc_object_augmentations.obj | tc_object_augmentations.obj |
| 00776aa0 | 00776ef0 | map::clear | 0 | 007774a0 | _Rb_tree::clear | 0 | swap | yes | tc_shop.obj | tc_shop.obj |
| 00882bc0 | 008832c0 | set::clear | 0 | 00883c20 | _Rb_tree::clear | 0 | swap | yes | screen_effect_priority_stack.obj | screen_effect_priority_stack.obj |
| 009aa830 | 009aace0 | map::clear | 12 | 009ef320 | _Rb_tree::clear | 0 | swap | no | lib_bank_file_manager.obj | lib_console2.obj |
| 00a60a00 | 00a61210 | map::clear | 0 | 00a61400 | _Rb_tree::clear | 0 | swap | yes, by distance (0x1f0 bytes) | lib_checksum_cache_file.obj | lib_checksum_cache_file.obj |

21 pairs to swap. Full names at HEAD (the pair exchanges them):

- 004abb90 ?clear@?$map@PAXVCBulletTimeInfo@CBulletTimeManager@@U?$less@PAX@std@@V?$allocator@U?$pair@QAXVCBulletTimeInfo@CBulletTimeManager@@@std@@@4@@std@@QAEXXZ
- 004c6790 ?clear@?$_Rb_tree@PAXU?$pair@QAXVCBulletTimeInfo@CBulletTimeManager@@@std@@U?$_Select1st@U?$pair@QAXVCBulletTimeInfo@CBulletTimeManager@@@std@@@2@U?$less@PAX@2@V?$allocator@U?$pair@QAXVCBulletTimeInfo@CBulletTimeManager@@@std@@@2@@std@@QAEXXZ
- 004ac190 ?clear@?$set@VCCharString@@U?$less@VCCharString@@@std@@V?$allocator@VCCharString@@@3@@std@@QAEXXZ
- 00708dd0 ?clear@?$_Rb_tree@VCCharString@@V1@U?$_Identity@VCCharString@@@std@@U?$less@VCCharString@@@3@V?$allocator@VCCharString@@@3@@std@@QAEXXZ
- 004adc70 ?clear@?$map@VCCharString@@V?$CCountedPointer@VC3DSkeletalMorphTarget@@@@U?$less@VCCharString@@@std@@V?$allocator@U?$pair@$$CBVCCharString@@V?$CCountedPointer@VC3DSkeletalMorphTarget@@@@@std@@@4@@std@@QAEXXZ
- 006c3560 ?clear@?$_Rb_tree@VCCharString@@U?$pair@$$CBVCCharString@@V?$CCountedPointer@VC3DSkeletalMorphTarget@@@@@std@@U?$_Select1st@U?$pair@$$CBVCCharString@@V?$CCountedPointer@VC3DSkeletalMorphTarget@@@@@std@@@3@U?$less@VCCharString@@@3@V?$allocator@U?$pair@$$CBVCCharString@@V?$CCountedPointer@VC3DSkeletalMorphTarget@@@@@std@@@3@@std@@QAEXXZ
- 004cff70 ?clear@?$_Rb_tree@KKU?$_Identity@K@std@@U?$less@K@2@V?$allocator@K@2@@std@@QAEXXZ
- 008ac500 ?clear@?$set@KU?$less@K@std@@V?$allocator@K@2@@std@@QAEXXZ
- 005284e0 ?clear@?$map@W4EGameAction@@U?$pair@VC3DVector@@J@std@@U?$less@W4EGameAction@@@3@V?$allocator@U?$pair@$$CBW4EGameAction@@U?$pair@VC3DVector@@J@std@@@std@@@3@@std@@QAEXXZ
- 006ae460 ?clear@?$_Rb_tree@W4EGameAction@@U?$pair@$$CBW4EGameAction@@U?$pair@VC3DVector@@J@std@@@std@@U?$_Select1st@U?$pair@$$CBW4EGameAction@@U?$pair@VC3DVector@@J@std@@@std@@@3@U?$less@W4EGameAction@@@3@V?$allocator@U?$pair@$$CBW4EGameAction@@U?$pair@VC3DVector@@J@std@@@std@@@3@@std@@QAEXXZ
- 005537b0 ?clear@?$map@W4ETableSprites@NUISystem@@V?$CCountedPointer@VCComponent@NUISystem@@@@U?$less@W4ETableSprites@NUISystem@@@std@@V?$allocator@U?$pair@$$CBW4ETableSprites@NUISystem@@V?$CCountedPointer@VCComponent@NUISystem@@@@@std@@@5@@std@@QAEXXZ
- 00553ba0 ?clear@?$_Rb_tree@W4ETableSprites@NUISystem@@U?$pair@$$CBW4ETableSprites@NUISystem@@V?$CCountedPointer@VCComponent@NUISystem@@@@@std@@U?$_Select1st@U?$pair@$$CBW4ETableSprites@NUISystem@@V?$CCountedPointer@VCComponent@NUISystem@@@@@std@@@4@U?$less@W4ETableSprites@NUISystem@@@4@V?$allocator@U?$pair@$$CBW4ETableSprites@NUISystem@@V?$CCountedPointer@VCComponent@NUISystem@@@@@std@@@4@@std@@QAEXXZ
- 005680b0 ?clear@?$map@JV?$CCountedPointer@VCTexture@@@@U?$less@J@std@@V?$allocator@U?$pair@$$CBJV?$CCountedPointer@VCTexture@@@@@std@@@3@@std@@QAEXXZ
- 00568890 ?clear@?$_Rb_tree@JU?$pair@$$CBJV?$CCountedPointer@VCTexture@@@@@std@@U?$_Select1st@U?$pair@$$CBJV?$CCountedPointer@VCTexture@@@@@std@@@2@U?$less@J@2@V?$allocator@U?$pair@$$CBJV?$CCountedPointer@VCTexture@@@@@std@@@2@@std@@QAEXXZ
- 0056d810 ?clear@?$map@PAVCMenuEntry@NUISystem@@VCBoast@CQuestManager@@U?$less@PAVCMenuEntry@NUISystem@@@std@@V?$allocator@U?$pair@QAVCMenuEntry@NUISystem@@VCBoast@CQuestManager@@@std@@@6@@std@@QAEXXZ
- 0056dc80 ?clear@?$_Rb_tree@PAVCMenuEntry@NUISystem@@U?$pair@QAVCMenuEntry@NUISystem@@VCBoast@CQuestManager@@@std@@U?$_Select1st@U?$pair@QAVCMenuEntry@NUISystem@@VCBoast@CQuestManager@@@std@@@4@U?$less@PAVCMenuEntry@NUISystem@@@4@V?$allocator@U?$pair@QAVCMenuEntry@NUISystem@@VCBoast@CQuestManager@@@std@@@4@@std@@QAEXXZ
- 005e8e10 ?clear@?$map@JKU?$less@J@std@@V?$allocator@U?$pair@$$CBJK@std@@@2@@std@@QAEXXZ
- 005e8f90 ?clear@?$_Rb_tree@JU?$pair@$$CBJK@std@@U?$_Select1st@U?$pair@$$CBJK@std@@@2@U?$less@J@2@V?$allocator@U?$pair@$$CBJK@std@@@2@@std@@QAEXXZ
- 00615250 ?clear@?$map@W4ECategory@CHeroLogBookEntry@CHeroLogBook@@PAVCComponent@NUISystem@@U?$less@W4ECategory@CHeroLogBookEntry@CHeroLogBook@@@std@@V?$allocator@U?$pair@$$CBW4ECategory@CHeroLogBookEntry@CHeroLogBook@@PAVCComponent@NUISystem@@@std@@@7@@std@@QAEXXZ
- 006166e0 ?clear@?$_Rb_tree@W4ECategory@CHeroLogBookEntry@CHeroLogBook@@U?$pair@$$CBW4ECategory@CHeroLogBookEntry@CHeroLogBook@@PAVCComponent@NUISystem@@@std@@U?$_Select1st@U?$pair@$$CBW4ECategory@CHeroLogBookEntry@CHeroLogBook@@PAVCComponent@NUISystem@@@std@@@5@U?$less@W4ECategory@CHeroLogBookEntry@CHeroLogBook@@@5@V?$allocator@U?$pair@$$CBW4ECategory@CHeroLogBookEntry@CHeroLogBook@@PAVCComponent@NUISystem@@@std@@@5@@std@@QAEXXZ
- 006199d0 ?clear@?$map@JVCRegion@@U?$less@J@std@@V?$allocator@U?$pair@$$CBJVCRegion@@@std@@@3@@std@@QAEXXZ
- 00619c10 ?clear@?$_Rb_tree@JU?$pair@$$CBJVCRegion@@@std@@U?$_Select1st@U?$pair@$$CBJVCRegion@@@std@@@2@U?$less@J@2@V?$allocator@U?$pair@$$CBJVCRegion@@@std@@@2@@std@@QAEXXZ
- 00623a40 ?clear@?$map@PAVCThing@@PAVCComponent@NUISystem@@U?$less@PAVCThing@@@std@@V?$allocator@U?$pair@QAVCThing@@PAVCComponent@NUISystem@@@std@@@5@@std@@QAEXXZ
- 006240c0 ?clear@?$_Rb_tree@PAVCThing@@U?$pair@QAVCThing@@PAVCComponent@NUISystem@@@std@@U?$_Select1st@U?$pair@QAVCThing@@PAVCComponent@NUISystem@@@std@@@3@U?$less@PAVCThing@@@3@V?$allocator@U?$pair@QAVCThing@@PAVCComponent@NUISystem@@@std@@@3@@std@@QAEXXZ
- 0067af20 ?clear@?$map@W4EOpinionReactionType@@W4EOpinionAttitudeType@@U?$less@W4EOpinionReactionType@@@std@@V?$allocator@U?$pair@$$CBW4EOpinionReactionType@@W4EOpinionAttitudeType@@@std@@@4@@std@@QAEXXZ
- 0067b1c0 ?clear@?$_Rb_tree@W4EOpinionReactionType@@U?$pair@$$CBW4EOpinionReactionType@@W4EOpinionAttitudeType@@@std@@U?$_Select1st@U?$pair@$$CBW4EOpinionReactionType@@W4EOpinionAttitudeType@@@std@@@3@U?$less@W4EOpinionReactionType@@@3@V?$allocator@U?$pair@$$CBW4EOpinionReactionType@@W4EOpinionAttitudeType@@@std@@@3@@std@@QAEXXZ
- 0067af90 ?clear@?$map@W4EOpinionReactionType@@W4EOpinionTargetingConditionType@@U?$less@W4EOpinionReactionType@@@std@@V?$allocator@U?$pair@$$CBW4EOpinionReactionType@@W4EOpinionTargetingConditionType@@@std@@@4@@std@@QAEXXZ
- 0067b220 ?clear@?$_Rb_tree@W4EOpinionReactionType@@U?$pair@$$CBW4EOpinionReactionType@@W4EOpinionTargetingConditionType@@@std@@U?$_Select1st@U?$pair@$$CBW4EOpinionReactionType@@W4EOpinionTargetingConditionType@@@std@@@3@U?$less@W4EOpinionReactionType@@@3@V?$allocator@U?$pair@$$CBW4EOpinionReactionType@@W4EOpinionTargetingConditionType@@@std@@@3@@std@@QAEXXZ
- 0067b000 ?clear@?$map@W4EOpinionReactionType@@MU?$less@W4EOpinionReactionType@@@std@@V?$allocator@U?$pair@$$CBW4EOpinionReactionType@@M@std@@@3@@std@@QAEXXZ
- 0067b280 ?clear@?$_Rb_tree@W4EOpinionReactionType@@U?$pair@$$CBW4EOpinionReactionType@@M@std@@U?$_Select1st@U?$pair@$$CBW4EOpinionReactionType@@M@std@@@3@U?$less@W4EOpinionReactionType@@@3@V?$allocator@U?$pair@$$CBW4EOpinionReactionType@@M@std@@@3@@std@@QAEXXZ
- 00739510 ?clear@?$map@W4ECombatAbilityDataType@@U?$pair@V?$CCountedPointer@VCCombatAbilityData@@@@VCCombatAbility@@@std@@U?$less@W4ECombatAbilityDataType@@@3@V?$allocator@U?$pair@$$CBW4ECombatAbilityDataType@@U?$pair@V?$CCountedPointer@VCCombatAbilityData@@@@VCCombatAbility@@@std@@@std@@@3@@std@@QAEXXZ
- 007397c0 ?clear@?$_Rb_tree@W4ECombatAbilityDataType@@U?$pair@$$CBW4ECombatAbilityDataType@@U?$pair@V?$CCountedPointer@VCCombatAbilityData@@@@VCCombatAbility@@@std@@@std@@U?$_Select1st@U?$pair@$$CBW4ECombatAbilityDataType@@U?$pair@V?$CCountedPointer@VCCombatAbilityData@@@@VCCombatAbility@@@std@@@std@@@3@U?$less@W4ECombatAbilityDataType@@@3@V?$allocator@U?$pair@$$CBW4ECombatAbilityDataType@@U?$pair@V?$CCountedPointer@VCCombatAbilityData@@@@VCCombatAbility@@@std@@@std@@@3@@std@@QAEXXZ
- 007560c0 ?clear@?$map@VCCharString@@U?$pair@JJ@std@@U?$less@VCCharString@@@3@V?$allocator@U?$pair@$$CBVCCharString@@U?$pair@JJ@std@@@std@@@3@@std@@QAEXXZ
- 007563e0 ?clear@?$_Rb_tree@VCCharString@@U?$pair@$$CBVCCharString@@U?$pair@JJ@std@@@std@@U?$_Select1st@U?$pair@$$CBVCCharString@@U?$pair@JJ@std@@@std@@@3@U?$less@VCCharString@@@3@V?$allocator@U?$pair@$$CBVCCharString@@U?$pair@JJ@std@@@std@@@3@@std@@QAEXXZ
- 00769f70 ?clear@?$map@W4EObjectAugmentationType@@VCObjectAugmentationSoundSet@@U?$less@W4EObjectAugmentationType@@@std@@V?$allocator@U?$pair@$$CBW4EObjectAugmentationType@@VCObjectAugmentationSoundSet@@@std@@@4@@std@@QAEXXZ
- 0076a620 ?clear@?$_Rb_tree@W4EObjectAugmentationType@@U?$pair@$$CBW4EObjectAugmentationType@@VCObjectAugmentationSoundSet@@@std@@U?$_Select1st@U?$pair@$$CBW4EObjectAugmentationType@@VCObjectAugmentationSoundSet@@@std@@@3@U?$less@W4EObjectAugmentationType@@@3@V?$allocator@U?$pair@$$CBW4EObjectAugmentationType@@VCObjectAugmentationSoundSet@@@std@@@3@@std@@QAEXXZ
- 00776ef0 ?clear@?$map@JVCShopItem@@U?$less@J@std@@V?$allocator@U?$pair@$$CBJVCShopItem@@@std@@@3@@std@@QAEXXZ
- 007774a0 ?clear@?$_Rb_tree@JU?$pair@$$CBJVCShopItem@@@std@@U?$_Select1st@U?$pair@$$CBJVCShopItem@@@std@@@2@U?$less@J@2@V?$allocator@U?$pair@$$CBJVCShopItem@@@std@@@2@@std@@QAEXXZ
- 008832c0 ?clear@?$set@PAUCStackEntry@CScreenEffectPriorityStack@NScreenEffect@@U?$less@PAUCStackEntry@CScreenEffectPriorityStack@NScreenEffect@@@std@@V?$allocator@PAUCStackEntry@CScreenEffectPriorityStack@NScreenEffect@@@5@@std@@QAEXXZ
- 00883c20 ?clear@?$_Rb_tree@PAUCStackEntry@CScreenEffectPriorityStack@NScreenEffect@@PAU123@U?$_Identity@PAUCStackEntry@CScreenEffectPriorityStack@NScreenEffect@@@std@@U?$less@PAUCStackEntry@CScreenEffectPriorityStack@NScreenEffect@@@5@V?$allocator@PAUCStackEntry@CScreenEffectPriorityStack@NScreenEffect@@@5@@std@@QAEXXZ
- 009aace0 ?clear@?$map@VCCharString@@V1@U?$less@VCCharString@@@std@@V?$allocator@U?$pair@$$CBVCCharString@@V1@@std@@@3@@std@@QAEXXZ
- 009ef320 ?clear@?$_Rb_tree@VCCharString@@U?$pair@$$CBVCCharString@@V1@@std@@U?$_Select1st@U?$pair@$$CBVCCharString@@V1@@std@@@3@U?$less@VCCharString@@@3@V?$allocator@U?$pair@$$CBVCCharString@@V1@@std@@@3@@std@@QAEXXZ
- 00a61210 ?clear@?$map@VCWideString@@UCEntry@CChecksumCacheFile@@U?$less@VCWideString@@@std@@V?$allocator@U?$pair@$$CBVCWideString@@UCEntry@CChecksumCacheFile@@@std@@@5@@std@@QAEXXZ
- 00a61400 ?clear@?$_Rb_tree@VCWideString@@U?$pair@$$CBVCWideString@@UCEntry@CChecksumCacheFile@@@std@@U?$_Select1st@U?$pair@$$CBVCWideString@@UCEntry@CChecksumCacheFile@@@std@@@3@U?$less@VCWideString@@@3@V?$allocator@U?$pair@$$CBVCWideString@@UCEntry@CChecksumCacheFile@@@std@@@3@@std@@QAEXXZ

## Destructors of std::list: one more pair (question of account C, 2026-12-23)

Element CCountedPointer<CCreatureActionBase>, clear 00669b50.

| lower | name at HEAD | calls | higher | name at HEAD | calls | right names | same unit |
|---|---|---|---|---|---|---|---|
| 00669df0 | list_T_00669df0::~list_T_00669df0 | 0 | 0066a1c0 | ~_List_base | 1 (00719cb6) | 00669df0 = ~_List_base, 0066a1c0 = ~list | yes, thing_creature_base.obj (named rows 00664680 to 0066a5b0; the class's list members are in that object of FableWin.pdb and in no other) |

- Same element: both bodies are 25 bytes and call 00669b50 (at 00669df3 and 0066a1c3).
- There is no 5-byte jump. A search of the whole code section for e8 and e9 finds one reference to 0066a1c0 (the call at 00719cb6) and none to 00669df0; no table holds
  either address. What stands before 0066a1c0 is the constructor of the list, 0066a1a0 (ends 0066a1bd, ret 4). The one jump in this group, 00663606, goes to clear 00669b50.
  The note in the row 0066a1c0 is wrong there. The jump rule of sheet LISTDTOR holds for bodies with clear expanded (62 bytes), which are too large to expand in ~list.
- Trial with the shared stlport headers (clear out of line, one class with a list member): the object holds ~_List_base and ~list as two full bodies of 25 bytes with the
  same calls, in the order _List_base constructor, ~_List_base, list constructor, ~list. Source: <lane>/ld.cpp.
- The same form is landed already with these names: 004b8940 = ~_List_base, 004b96f0 = ~list (quest_manager.obj). The sheet had left that pair open; the order rule settles it as landed.
- A call alone does not decide it: an expanded empty ~list calls ~_List_base (004b8940 has 13 calls).
Rows for the correction kit: 00669df0, 0066a1c0 and the caller 00719cb0 (binds 0066a1c0).
00669df0/0066a1c0: caller 00719cb0 held by C until C_BASEDTOR lands
