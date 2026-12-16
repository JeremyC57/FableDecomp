# PLAN3 kit N1_E1A: the E1 thin-row pilot, where 38 RTTI deleting destructors become Option S thin rows of the units that emit them

Staged and gated; nothing is landed. PLAN3 family E1 (`E1_rtti_emit_deleting_dtor`), N1 round 9, item 1. This is the pilot of K02's route on
rtti_identified rows (EXTRA_RULES 2026-12-15, "rtti_conflict and RTTI deleting destructors"). It rewrites 38 landed rows in place and adds no
new row. Gated on the origin tip `b77b88cdbf` (`logs/GATED_AT.txt`, `logs/land_check.log`); the last line is `KIT_N1_E1A_GATES_PASS`.

**Tracker moves: 39** (EXPECTED_MOVES.tsv = tracker):
- 38 rows go rtti_identified -> agree_pdb;
- 0x00953470 goes split_fixable -> agree_pdb. Its second spelling was a stand-in destructor name that only the old 0x00953960 row bound
  (`?CCreatureAction_DragonTakeOffIntoFlying_dtor@@YIXPAVCCreatureAction_DragonTakeOffIntoFlying@@@Z`, whose table line is deleted
  here). See "S2_16" below.

**Pilot result: 40 picked, 38 passed, 2 failed, 0 unopened.** Both failures were found before the build (vtgate2 on the parent):
- 0x008CFAE0 (parent 0x008CF700) and 0x00968070 (parent 0x00967A20). The parent's vftable model names a placeholder (`?v00@<Class>@@UAEXXZ`)
  in slot 0, at the E1 address. A thin row would leave a second, wrong spelling there: the K02b 0x00834CD0 case.
- Both get T3 lines and are not backfilled.

## The funnel (do not read the pilot rate as the family rate)
| step | addresses | source |
|---|---:|---|
| E1 rtti_identified with a `??_G` / `??_E` RTTI name | 762 | census 110a0fe10b |
| excluded (T3, K02b, TWO_HOMES) / no landed emitter / emitter | 27 / 172 / 563 | coordinator `e1m/plan.py` |
| the emitter's `??_G` grades NOHOME_EQ at the E1 address | 304 | `e1m/grade.py` (pk_all `--nohome addr:`) |
| both PDBs place the deleting destructor in exactly one object, and that object also holds the emitter's own function | 290 | `tools_used/member.py`, `logs/MEMBERSHIP.tsv` |
| neither the row nor its parent is in an unlanded pending kit | 289 | 0x0074DDF0 dropped (its parent 0x0074AF50 is in G06) |
| screen clean at the tip (below) | 232 | `tools_used/screen.py`, `logs/SCREEN.tsv` |
| every LEAFEQ map pair binds the same retail target on both sides | 194 | `tools_used/maptgt.py` |
| picked: the 194 sorted by address, every (194/40)-th | 40 | |
| parent's vftable model sound at the E1 slot (vtgate2) | 38 | this kit |

What the screen dropped from the 289:
- 36 parents with gained NEQ copies;
- 25 parents that are split_fixable, not agree_pdb;
- 7 with reached no-home copies that would stop step 5;
- 2 whose old self has a second spelling;
- 1 with three map pairs.

The membership check reads only `proc_name` in `ghidra_out/egor_obj_functions.tsv` and `fablewin_obj_functions.tsv`
(`<Class>::`scalar deleting destructor'` / `vector deleting destructor'`). The `decorated_public` column is by VA, and Ego_r folds bodies.

## Evidence, per address (two sources each)
- **Retail RTTI.** `rebuild/manifest/rtti-vtables.tsv` puts the address in a slot of the class's own vftable. The row header names the slot and
  the table.
- **PDB placement.** Ego_r and FableWin both list `<Class>::`scalar deleting destructor'` in one object, the same object that holds the
  parent unit's own function (the K02 / N1_DIS membership check).
- **The unit, measured at the tip.** The parent's object defines `??_G<Class>@@UAEPAXI@Z` and `??_7<Class>@@6B@`, so it stores the
  vptr. Its `??_G` equals the HEAD row's leaf in size, characteristics and bytes. Its relocations equal the leaf's under the map, and each map
  pair binds the same retail target (old name: the HEAD row's census pair; new name: `reloc_bindings.tsv` or `self_symbols.tsv`).
  pk_all grades it EQ at the E1 address.
- **Spelling (GOTCHAS NF424).** The body is scalar (`test byte ptr [esp+4],1`), so the leaf is `??_G`. The PDB publics split, and the
  README notes both spellings, as N1_DIS did for 0x00996ED0:
  - 37 rows: one set spells `??_G` and another spells the vftable-slot alias `??_E` (Ego_d via `ghidra_out/egod_carved_names.tsv`).
  - 0x00903079: FableWin `??_G`, Ego_r `??_E`.
  - 0x00900341: Ego_r and FableWin `??_G`, Ego_d `??_E`.
  - The tracker reads every new leaf as agree_pdb.

| address | was (old self) | now | parent unit | PDB object (Ego_r = FableWin) | `??_G` in | `??_E` in |
|---|---|---|---|---|---|---|
| 0x0044F6BA | `?CPhysicsDef_scalar_deleting_destructor@@YIPAXPAVCPhysicsDef@@HI@Z` | `??_GCPhysicsDef@@UAEPAXI@Z` | 0x0044F67C | definition_manager.obj | FableWin | Ego_d |
| 0x0044F9D3 | `?ScalarDeletingDestructor@CBonusItemDef@@QAEPAXI@Z` | `??_GCBonusItemDef@@UAEPAXI@Z` | 0x0044F9AF | definition_manager.obj | FableWin | Ego_d |
| 0x0044FF31 | `?ScalarDeletingDestructor@CAugmentationDef@@QAEPAXI@Z` | `??_GCAugmentationDef@@UAEPAXI@Z` | 0x0044FF0D | definition_manager.obj | FableWin | Ego_d |
| 0x0045008F | `?ScalarDeletingDestructor@CGuildMasterDef@@QAEPAXI@Z` | `??_GCGuildMasterDef@@UAEPAXI@Z` | 0x0045006B | definition_manager.obj | Ego_d | FableWin |
| 0x004594B1 | `?ScalarDeletingDestructor@CThingSwitchDef@@QAEPAXI@Z` | `??_GCThingSwitchDef@@UAEPAXI@Z` | 0x0045948D | definition_manager.obj | FableWin | Ego_d |
| 0x004D7CDD | `?CSpotLightDef_scalar_deleting_destructor@@YIPAXPAVCSpotLightDef@@HI@Z` | `??_GCSpotLightDef@@UAEPAXI@Z` | 0x004D7CB9 | tc_register.obj | Ego_d | FableWin |
| 0x004D8108 | `?CLookDef_scalar_deleting_destructor@@YIPAXPAVCLookDef@@HI@Z` | `??_GCLookDef@@UAEPAXI@Z` | 0x004D80E4 | tc_register.obj | FableWin | Ego_d |
| 0x004D8695 | `?CHighlightItemDef_scalar_deleting_destructor@@YIPAXPAVCHighlightItemDef@@HI@Z` | `??_GCHighlightItemDef@@UAEPAXI@Z` | 0x004D8671 | tc_register.obj | FableWin | Ego_d |
| 0x004D8A10 | `?CGuardDef_scalar_deleting_destructor@@YIPAXPAVCGuardDef@@HI@Z` | `??_GCGuardDef@@UAEPAXI@Z` | 0x004D89EC | tc_register.obj | Ego_d | FableWin |
| 0x004D8CB5 | `?CDrunkennessDef_scalar_deleting_destructor@@YIPAXPAVCDrunkennessDef@@HI@Z` | `??_GCDrunkennessDef@@UAEPAXI@Z` | 0x004D8C91 | tc_register.obj | FableWin | Ego_d |
| 0x004D8F75 | `?CTavernGameCoinBaseDef_scalar_deleting_destructor@@YIPAXPAVCTavernGameCoinBaseDef@@HI@Z` | `??_GCTavernGameCoinBaseDef@@UAEPAXI@Z` | 0x004D8F51 | tc_register.obj | FableWin | Ego_d |
| 0x004D9176 | `?CTeleporterDef_scalar_deleting_destructor@@YIPAXPAVCTeleporterDef@@HI@Z` | `??_GCTeleporterDef@@UAEPAXI@Z` | 0x004D9152 | tc_register.obj | Ego_d | FableWin |
| 0x004D9345 | `?CFishingRodDef_scalar_deleting_destructor@@YIPAXPAVCFishingRodDef@@HI@Z` | `??_GCFishingRodDef@@UAEPAXI@Z` | 0x004D9321 | tc_register.obj | Ego_d | FableWin |
| 0x004D9701 | `?CBettingDef_scalar_deleting_destructor@@YIPAXPAVCBettingDef@@HI@Z` | `??_GCBettingDef@@UAEPAXI@Z` | 0x004D96DD | tc_register.obj | Ego_d | FableWin |
| 0x004DA78B | `?CCarryableDef_scalar_deleting_destructor@@YIPAXPAVCCarryableDef@@HI@Z` | `??_GCCarryableDef@@UAEPAXI@Z` | 0x004DA767 | tc_register.obj | FableWin | Ego_d |
| 0x00690E10 | `?CCombatAction_GenericBreakOffDrain_scalar_deleting_destructor@@YIPAXPAVCCombatAction_GenericBreakOffDrain@@HI@Z` | `??_GCCombatAction_GenericBreakOffDrain@@UAEPAXI@Z` | 0x00690E30 | input_process_paralysed.obj | FableWin | Ego_d |
| 0x0074DDD0 | `?CCreatureAction_RiseUp_scalar_deleting_destructor@@YIPAXPAVCCreatureAction_RiseUp@@HI@Z` | `??_GCCreatureAction_RiseUp@@UAEPAXI@Z` | 0x0074DF10 | tc_creature_generator.obj | Ego_d | FableWin |
| 0x0085BC20 | `?CCreatureActionHeroJump_scalar_deleting_destructor@@YIPAXPAVCCreatureActionHeroJump@@HI@Z` | `??_GCCreatureActionHeroJump@@UAEPAXI@Z` | 0x0085BC80 | creature_action_hero_movement.obj | FableWin | Ego_d |
| 0x008B8800 | `?CCreatureAction_ChargeStrike_scalar_deleting_destructor@@YIPAXPAVCCreatureAction_ChargeStrike@@HI@Z` | `??_GCCreatureAction_ChargeStrike@@UAEPAXI@Z` | 0x008B8A90 | combat_action.obj | Ego_d | FableWin |
| 0x008BE010 | `?CCreatureAction_CastWillSummonSpell_scalar_deleting_destructor@@YIPAXPAVCCreatureAction_CastWillSummonSpell@@HI@Z` | `??_GCCreatureAction_CastWillSummonSpell@@UAEPAXI@Z` | 0x008BE870 | creature_action_will.obj | Ego_d | FableWin |
| 0x008BE270 | `?CCreatureAction_ReleaseAndLoopUnholyPowerSpell_scalar_deleting_destructor@@YIPAXPAVCCreatureAction_ReleaseAndLoopUnholyPowerSpell@@HI@Z` | `??_GCCreatureAction_ReleaseAndLoopUnholyPowerSpell@@UAEPAXI@Z` | 0x008BECC0 | creature_action_will.obj | Ego_d | FableWin |
| 0x008C0060 | `?CCreatureAction_DiagonalStrafeBL_scalar_deleting_destructor@@YIPAXPAVCCreatureAction_DiagonalStrafeBL@@HI@Z` | `??_GCCreatureAction_DiagonalStrafeBL@@UAEPAXI@Z` | 0x008C0210 | combat_action_bandit.obj | FableWin | Ego_d |
| 0x008C5CD0 | `?CCreatureAction_WaspQueenDie_scalar_deleting_destructor@@YIPAXPAVCCreatureAction_WaspQueenDie@@HI@Z` | `??_GCCreatureAction_WaspQueenDie@@UAEPAXI@Z` | 0x008C52C0 | combat_action_scorpion.obj | Ego_d | FableWin |
| 0x008CC480 | `?CCreatureAction_SummonerLightningOrbOutOf_scalar_deleting_destructor@@YIPAXPAVCCreatureAction_SummonerLightningOrbOutOf@@HI@Z` | `??_GCCreatureAction_SummonerLightningOrbOutOf@@UAEPAXI@Z` | 0x008CBE10 | combat_action_summoner.obj | Ego_d | FableWin |
| 0x008E4C40 | `?CCreatureAction_IceTrollIcicleAssaultLoop_scalar_deleting_destructor@@YIPAXPAVCCreatureAction_IceTrollIcicleAssaultLoop@@HI@Z` | `??_GCCreatureAction_IceTrollIcicleAssaultLoop@@UAEPAXI@Z` | 0x008DE7A0 | creature_modes.obj | FableWin | Ego_d |
| 0x008E6E30 | `?CCreatureAction_CastStrengthBerserk_scalar_deleting_destructor@@YIPAXPAVCCreatureAction_CastStrengthBerserk@@HI@Z` | `??_GCCreatureAction_CastStrengthBerserk@@UAEPAXI@Z` | 0x008E6EB0 | combat_action_hero_special_moves.obj | FableWin | Ego_d |
| 0x008EDB90 | `?CCreatureAction_Die_scalar_deleting_destructor@@YIPAXPAVCCreatureAction_Die@@HI@Z` | `??_GCCreatureAction_Die@@UAEPAXI@Z` | 0x008EDBD0 | combat_action_stunned.obj | FableWin | Ego_d |
| 0x008FEE2D | `?CAIStateGroup_MinionGossip_ScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCAIStateGroup_MinionGossip@@UAEPAXI@Z` | 0x008FEE09 | ai_brain_tables.obj | FableWin | Ego_d |
| 0x008FF832 | `?CAIStateGroup_FireflyWander_ScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCAIStateGroup_FireflyWander@@UAEPAXI@Z` | 0x008FF80E | ai_brain_tables.obj | Ego_d | FableWin |
| 0x008FFE7C | `?CAIStateGroup_ThrowLogsOnFire_ScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCAIStateGroup_ThrowLogsOnFire@@UAEPAXI@Z` | 0x008FFE58 | ai_brain_tables.obj | Ego_d | FableWin |
| 0x00900341 | `?CAIStateGroup_GameMaster_ScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCAIStateGroup_GameMaster@@UAEPAXI@Z` | 0x009025C7 | ai_brain_tables.obj | Ego_r,FableWin | Ego_d |
| 0x0090105E | `?CAIStateGroup_CreatureIdleUnderground_ScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCAIStateGroup_CreatureIdleUnderground@@UAEPAXI@Z` | 0x0090103A | ai_brain_tables.obj | Ego_d | FableWin |
| 0x00901CB7 | `?CAIStateGroup_BanditPlayDice_ScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCAIStateGroup_BanditPlayDice@@UAEPAXI@Z` | 0x00901C93 | ai_brain_tables.obj | FableWin | Ego_d |
| 0x00903079 | `?CAIStateGroup_JackOfBladesBase_ScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCAIStateGroup_JackOfBladesBase@@UAEPAXI@Z` | 0x009032BC | ai_brain_tables.obj | FableWin | Ego_r |
| 0x00945D20 | `?CCreatureAction_GetItemOutOfPocket_scalar_deleting_destructor@@YIPAXPAVCCreatureAction_GetItemOutOfPocket@@HI@Z` | `??_GCCreatureAction_GetItemOutOfPocket@@UAEPAXI@Z` | 0x00946070 | ai_state_group_sit_for_meal.obj | Ego_d | FableWin |
| 0x00953960 | `?CCreatureAction_DragonTakeOffIntoFlying_scalar_deleting_destructor@@YIPAXPAVCCreatureAction_DragonTakeOffIntoFlying@@HI@Z` | `??_GCCreatureAction_DragonTakeOffIntoFlying@@UAEPAXI@Z` | 0x00953BC0 | ai_state_group_dragon.obj | Ego_d | Ego_r,FableWin |
| 0x0097B4C0 | `?CCreatureAction_JumpOutFromCover_scalar_deleting_destructor@@YIPAXPAVCCreatureAction_JumpOutFromCover@@HI@Z` | `??_GCCreatureAction_JumpOutFromCover@@UAEPAXI@Z` | 0x0097A1B0 | ai_state_group_creature_ranged_combat_use_cover.obj | Ego_d | FableWin |
| 0x00A379E0 | `?CClass_scalar_deleting_destructor@@YIPAXPAVCClass@@HI@Z` | `??_GCClass@@UAEPAXI@Z` | 0x00A372D0 | lib_class_factory.obj | Ego_d | Ego_r,FableWin |

## Change per row (K02's shape)
- Each row is now a thin row. It holds comments, its full `// Leaf: ??_G<Class>@@UAEPAXI@Z`, its parent's `// Flags:` line when the parent
  has catalog flags, and one `#include` of the parent unit's source. The row-local stand-in model is gone.
- Files move to `<Class>_ScalarDeletingDestructor_<addr>` (FILES.tsv `add` + `delete`; CATALOG_EDITS Source / TestSource). The tests keep
  their text: each one is self-contained and includes no row source.
- CATALOG_EDITS also sets Module to the RTTI class, and CompilerFlags to the parent's where they differ.
- All 38 oracle names (ORACLE_EDITS) and 38 manifest labels (MANIFEST_RELABEL) take `scalar deleting destructor'` (GOTCHAS NF424).
- `self_symbols.tsv`: 28 lines replaced, 10 added (those rows had no self line at HEAD).

## Gates (`logs/land_check.log`, shared gate via the two-line stub; tip `b77b88cdbf`)
| gate | result |
|---|---|
| 0e / 1e header policy | 76 staged sources / tests, 0 gained warnings, 0 notes |
| 1b / 1c / 2 | catalog edits 76, oracle edits 38, relabel 38; flags bad 0 |
| 3 tables | 55 lines (38 add, 17 delete), misses 0. **Multi-target 44 -> 44**, new none |
| 3c | self_symbols symbols at 2+ addresses **1,027 -> 1,027**, widened or new 0 |
| 3d orphans | 45 symbols lose their last address (38 old selves and 7 stand-in names); 1,806 candidate objects (all symbol-cache hits); 0 uncleared |
| 3b residual binders | 0 |
| 4 regrade | **38 / 38** MATCH or RELOCATION_MATCH with PASS (strict headers + strict leaf, catalog flags) |
| 5 pk_all (N1_TOOLS3) | EQ 114, NOADDR 203, **NEQ 0 gained** (NEQ_AMBIG included); debt copies changed 0; PK_DEBT 0. No-home pick-any copies gained: **0 stopping**, 202 listed (unbooked, unreached; `logs/NOHOME_gained.txt`) |
| 6 vtgate2 | 38 objects: 27 GATE2 OK; 11 read their parent's own verdict line for line (VT_ACCEPT.tsv, `logs/vt_<addr>.expected`); in each, the thin row's own slot reads OK, bytes EQ |
| 6b | 0 clashes, 23 HEAD debt; selection change 0; new selves 38, 0 defined elsewhere |
| 7d LEAFEQ | **38 / 38** PASS. Each parent's `??_G<Class>` equals the old row's leaf under the map (41 lines: 21 rows with no map pair, 14 with one, 3 with two) |
| 7b owner link | **LNK2005 0**, gained 0 (HEAD side 0). LNK1169: none on either side |
| 8 tracker | moves 39 = EXPECTED_MOVES 39; no address gains a spelling |
| 8b | T3_PORT_QUEUE lines added 4 |

**N1_TOOLS3 lines:**
- step 5 NEQ 0 gained;
- no-home: 0 stopping, 202 listed;
- 3d: 45 removed, 0 uncleared;
- 6b: 0 clashes.

**LNK2005:** 0 on both sides (kept apart from LNK1169, which is none). **Multi-target:** 44 -> 44. **Step 3c:** 1,027 -> 1,027.

## Tables
- `reloc_bindings.tsv`: 38 adds, `??_G<Class>@@UAEPAXI@Z` at each address, with the parent unit (whose vftable binds it) as witness.
- 17 deletes, of lines whose only binder was the old row (`TABLE_CHANGES.tsv`):
  - 11 stand-in vftable names at 0x01230BA0 (`?g_C*Def_vftable@@3QAXA` / `?CPhysicsDef_vftable@@3QAXA`);
  - 4 stand-in `?Dtor@C*Def@@QAEXXZ` at 0x009FC550 / 0x00454B4C;
  - `?CCreatureAction_DragonTakeOffIntoFlying_dtor@@...` at 0x00953470;
  - `?CClass_dtor@@YIXPAVCClass@@@Z` at 0x0099A430.
- No rewitness was needed.
- RENAMED.tsv: the 38 old selves. RESIDUAL_OK: none needed.
- No rename map (RENAME.tsv empty), no bookings (NOHOME_BOOK.tsv empty), no descriptive names, no labels.
- No shared header is staged.

## Rows at or above 0x00840000 (23, all E1 rows, so N1's range; thin rows of their own units, no N2 sweep row edited)
0x0085BC20 0x008B8800 0x008BE010 0x008BE270 0x008C0060 0x008C5CD0 0x008CC480 0x008E4C40 0x008E6E30 0x008EDB90 0x008FEE2D 0x008FF832 0x008FFE7C 0x00900341 0x0090105E 0x00901CB7 0x00903079 0x00945D20 0x00953960 0x0097B4C0 0x00A379E0 

## S2_16
0x00953470 now reads agree_pdb, so S2_16's header_test_first line there (`??1CCreatureAction_DragonTakeOffIntoFlying@@UAE@XZ`) may be stale
after this kit lands. Its owner rows include the 0x00953960 / 0x00953BC0 pair. The split came from the stand-in destructor name the old
0x00953960 row bound; the coordinator checked N2's work and found no collision now. A later S2 header round should re-read that line before
building.

## T3 lines (T3_ADD.tsv, 4 lines; every row address was grepped in T3_PORT_QUEUE.tsv: no existing line names one)
- **0x008CFAE0, 0x00968070** (`thin-row parent vftable slot`): the parent's vftable model holds a placeholder at this slot. Fix the slot
  first, then the row joins E1.
- **MAP_NO_HOME: 38 screened-clean rows held** (`MAP_NO_HOME.tsv`). Each parent's `??_G` grades EQ, but one LEAFEQ map pair has a new
  callee name with no table home at the old callee's target. They split in two:
  - **7 possible identity errors in the parents' models** (`thin-row parent identity`). The parent's `??_G` calls a derived class's own
    `??1CCreatureAction_*` / `??1CCombatAction_*` where the HEAD row and retail reach `??1CCombatActionBase@@UAE@XZ` at 0x0062E900 (its
    landed self). The derived destructor may be implicit or inline in retail. Check FableWin per class before a thin row.
  - **31 callee rows with a stand-in self** (`thin-row callee self first`). The parent binds the destructor's PDB-style name, for example
    `??1CCombatManager@@UAE@XZ` or `??1CAIStateGroup_MazeBase@@UAE@XZ`, while the landed destructor at that target still has a stand-in
    self (`?Dtor@C...`, `?C..._dtor@@YI...`, `@FableDestVal_...`). A thin row would add a second spelling at the callee's address. The
    callee row is respelt first, and then the row joins E1.

## For G4 (the generator, not built here)
- The route held on every gated row: 38 / 38 through the full gate in one build round.
- The first-round tracker stop was not a row failure. A 39th move, 0x00953470, was a side effect of deleting a stand-in table line. Rule for
  the generator: predict moves for the targets of every deleted line.
- The first measured filter after membership is the screen: 232 / 289 clean, then 194 with sound map pairs.
- The vftable-slot check (vtgate2 on the parent, the E1 slot must read OK) belongs in the screen. It caught 2 of 40.

## Landing block
- Queue subject: `land: 38 RTTI deleting destructors become Option S thin rows of the units that emit them with retail's bytes, each on its PDB class name (PLAN3 kit N1_E1A, the E1 pilot)`
- Body: `PLAN3 E1 pilot: 38 rtti_identified rows (stand-in deleting-destructor models) are rewritten in place as thin rows of the landed unit whose
  object both PDBs name for the destructor and which emits ??_G<Class> equal to retail (LEAFEQ 38/38, regrade 38/38). Tracker 39 moves
  (38 rtti_identified -> agree_pdb, 0x00953470 split_fixable -> agree_pdb); LNK2005 0; multi-target 44 -> 44; step 3c 1,027 -> 1,027; 4 T3
  lines (2 parent vftable placeholders, 38 held rows in two groups).`

`tools_used/`: the coordinator's `plan.py` / `grade.py` and this kit's member, screen, maptgt, build and stage scripts. They are read-only on
the tree and kept for the record; nothing runs them at landing.
