# NE3_AES_2: 17 script classes: CreateActiveEntityScript and the deleting destructor of CActiveEntityScript<T> take their PDB names

34 rows (17 pairs), 53 tracker moves: 2 split_fixable -> agree_pdb, 47 standin -> agree_pdb, 2 agree_descriptive -> agree_pdb, 2 agree_unverified -> agree_pdb.

**Problem.** Each CreateActiveEntityScript row modelled five classes in a namespace of its own, so it bound private spellings of the class table, 0x00CE1110 and 0x00CE10B0. Each deleting destructor row
was a hand-written free function under one shared stand-in name.

**Names.** From the reviewed list NR5 (FAMILY_ActiveEntityScript.tsv), one rule for all:
- The CreateActiveEntityScript row stores the class table of CActiveEntityScript<T>; slot 4 of that table is the landed SuspendableProcess of T. All 17 names are in Ego_r.pdb and in FableWin.pdb.
- The deleting destructor is slot 0 of the same table, which no other code stores. It is compiler-generated, so the row is a thin row that includes its owner, as the 86 landed siblings are.
- 0x00CE1110 and 0x00CE10B0 leave their split: with NE3_AES_1 landed, no caller binds a row-local spelling of them any more. **This kit must land after NE3_AES_1.**
- CQ_SecretPassageScript has no shared header yet; its owner row declares it as `class X : public CLevelScriptBase<CQ_SunnyvaleMasterData> { };`.

**Edit.** No header changes. The owners use the shared headers; the thin rows hold comments and one include.

**Compiler flag.** All 34 rows get /d2inlS20 with FABLE_RETAIL_CSPAWNEDFUNCBASE_DTOR_DECL_ONLY, the form of docs/pipeline/INLINE_DEPTH_REVISIT.md for the landed pairs; the flags are in CATALOG_EDITS.tsv.
- logs/flags_leaf_check.log: HEAD's object at HEAD's flags against the new object at the new flags, own function equal for all 34 rows. The numbers are from the fixed checker (2026-12-22 03:13 UTC), which compiles a thin row with this kit's text of its host; the earlier one used HEAD's.
- logs/no_flag_check.log: without the flag every ??_G is 30 bytes instead of 48. The owners' own functions are equal without it too. They need the flag because the same unit emits the ??_G that the
  thin row takes; without it the owner would add a differing copy of ??_G.
- The kit was built through $S/gen4/tools/rb_ne2.py, which gives respell_batch the new flags for the new objects only; HEAD's objects are compiled at HEAD's flags.

**Class tables.** The script classes have no RTTI, so gate step 6 finds no table for them. Each table was read against the one that the class's constructor stores (logs/vtnortti_<address>.txt): all 7 slots of CActiveEntityScript<T> and both slots of CEntityScriptBinding<T> agree in all 34 rows. A deleting destructor row does not store its table itself; its log names the constructor row of this kit that does. VT_ACCEPT.tsv has one line per row, with the expected verdict in logs/vt_<address>.expected.

**Tests.** Unchanged.

| owner | deleting destructor | T (NScript::) | class table |
|---|---|---|---|
| 0x00DDEEE0 | 0x00DDF060 | CQ_PrisonWardenGameScript | 012dcd2c |
| 0x00DEC5B0 | 0x00DEC730 | CQ_RansomVictimChiefsHouseScript | 012ddc04 |
| 0x00DEF220 | 0x00DEF380 | CQ_SecretPassageScript | 012ddf08 |
| 0x00DF3550 | 0x00DF36B0 | CQ_SummoningTheShipScript | 012de350 |
| 0x00DF4A50 | 0x00DF4BB0 | CQ_TentacleKrakenBossFightScript | 012de5e4 |
| 0x00DFC100 | 0x00DFC260 | CQ_TraderConflictGoodScript | 012dee4c |
| 0x00E05170 | 0x00E05300 | CQ_TraderEscortScript | 012df7d4 |
| 0x00EFA210 | 0x00EFA390 | Cguy_scriptScript | 012f69cc |
| 0x00EFAD80 | 0x00EFAF00 | Cbandit_level_cutsceneScript | 012f6a8c |
| 0x00EFB9C0 | 0x00EFBB40 | CHitSwitchTestScript | 012f6bb8 |
| 0x00EFBF80 | 0x00EFC100 | CGuildSealTriggerTestScript | 012f6c3c |
| 0x00EFDA90 | 0x00EFDC10 | CMarkTestScriptsScript | 012f6e60 |
| 0x00EFF5C0 | 0x00EFF740 | CTonyTestScriptsScript | 012f7038 |
| 0x00F01150 | 0x00F012D0 | COracleMinigameTestScript | 012f72a8 |
| 0x00F01D20 | 0x00F01E80 | CQ_CinemaTestScript | 012f7354 |
| 0x00F09B10 | 0x00F09CA0 | CQ_AmbushTradersScript | 012f8178 |
| 0x00F1CB50 | 0x00F1CCB0 | CQ_ArenaScript | 012f9ec0 |

**One PDB.** Each deleting destructor name is in one PDB name set; the other lists the vector form ??_E of the same destructor.

| address | T | name set |
|---|---|---|
| 0x00DDF060 | CQ_PrisonWardenGameScript | FableWin.pdb |
| 0x00DEC730 | CQ_RansomVictimChiefsHouseScript | FableWin.pdb |
| 0x00DEF380 | CQ_SecretPassageScript | FableWin.pdb |
| 0x00DF36B0 | CQ_SummoningTheShipScript | Ego_d.pdb |
| 0x00DF4BB0 | CQ_TentacleKrakenBossFightScript | Ego_d.pdb |
| 0x00DFC260 | CQ_TraderConflictGoodScript | FableWin.pdb |
| 0x00E05300 | CQ_TraderEscortScript | FableWin.pdb |
| 0x00EFA390 | Cguy_scriptScript | Ego_d.pdb |
| 0x00EFAF00 | Cbandit_level_cutsceneScript | FableWin.pdb |
| 0x00EFBB40 | CHitSwitchTestScript | Ego_d.pdb |
| 0x00EFC100 | CGuildSealTriggerTestScript | FableWin.pdb |
| 0x00EFDC10 | CMarkTestScriptsScript | Ego_d.pdb |
| 0x00EFF740 | CTonyTestScriptsScript | Ego_d.pdb |
| 0x00F012D0 | COracleMinigameTestScript | Ego_d.pdb |
| 0x00F01E80 | CQ_CinemaTestScript | FableWin.pdb |
| 0x00F09CA0 | CQ_AmbushTradersScript | Ego_d.pdb |
| 0x00F1CCB0 | CQ_ArenaScript | FableWin.pdb |

**Copies.** Every draft object was checked for pick-any copies that differ from their retail home, with the corrected check (pk.sh from 2026-12-22 02:40 UTC on, which names the row's own function): 34 rows, none new.

**Definers.** The 34 new selves were compared with every landed object that defines one of them (gate step 3d's definer census over all landed objects, before the build): no landed object holds a copy, so step 6b has nothing to stop on.

## Landing
- Queue subject: `land: 17 script classes take the PDB names of CreateActiveEntityScript and of the CActiveEntityScript deleting destructor, 53 tracker moves (kit NE3_AES_2)`
- Body: `The owners move from row-local models to the shared script headers and take the exact Ego_r.pdb / FableWin.pdb names; the deleting destructors become thin rows of them, as the 86 landed siblings. All 34 rows carry /d2inlS20.`
