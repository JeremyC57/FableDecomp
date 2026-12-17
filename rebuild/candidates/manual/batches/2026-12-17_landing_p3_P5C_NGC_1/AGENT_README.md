# P5C_NGC_1: 25 NGlobalConsole globals take their Ego_d names (agent C, PLAN5 round 4, unit class:NGlobalConsole), 25 tracker moves

The NGlobalConsole unit of lane C: the C12 pins (`plan5/assign/c/C12_egod_pins.tsv`, 17 records, committed 9759cf353c), the four D3
stand-ins in the 0x01375755..0x0137575B block, the C3 record 0x01375744 and the three B7 split_fixable records 0x013756F0 / 0x01375710 /
0x013B86CA. Every name is an Ego_d PUB32 `?<Name>@NGlobalConsole@@3...` (one PDB set; owner ruling 2026-11-30: used as proven, noted
through the tracker's ONE_PDB record, no descriptive line). Each address is pinned by a binder relocation plus matching behaviour, the way
0x01375749 was pinned in P5C_C3_1 (round-3 ruling). DECISIONS.tsv holds the evidence per address; decisions_check
`--pending --rows rows.txt`: all pass (25 decisions).

| datum | old spelling | new name (NGlobalConsole::) | pin (binder: behaviour) |
|---|---|---|---|
| 0x013756F6 | g_bRegionLoadingEnabled | UseMapRegions | 0x00502500 / 0x00502850 / 0x005063E0 CWorldMap: regions load / cache only when set |
| 0x01375718 | g_LoadMapCellsPerSuspend | NoMapCellsToLoadPerSuspend (long) | 0x00821A80 CMap::LoadFromFile: cells loaded between suspends |
| 0x01375720 | g_DebugMapDrawLevel | GDrawThingMapLevel (long) | 0x00435530 DoRender: draws the thing map at this level when >= 0 |
| 0x01375730 | NSpeechGainManager::g_bSpeechGainManagementEnabled | EnableDialogueGainLayering | 0x006E2B70 GetTargetGain: 1.0 unless set, else per dialogue layer |
| 0x01375731 | g_bFollowersEnemyProxyEnabled | EnableFollowersEnemyProxy | 0x0076CFE0 CalculateEnemyTC: the follower enemy proxy (same name as the CTCEnemy member it pairs with) |
| 0x01375744 | HUDRingAlpha (EA / JA) | GCloverLeafAlpha (long) | 0x00651B04 / 0x00652FA4 / 0x00657580: the dword 255 the HUD ability ring (clover leaf) is drawn with |
| 0x01375750 | g_MeleeUsesCameraDirection | TargetingAttackInCameraDirectionIfNotOverridden | 0x006AABE0 SetActionForMelee: aims along the camera when set |
| 0x01375755 | g_UpdateThingsEnabled_01375755 | EnableUpdateEntities | 0x0051FCC0 WorldUpdateThings: master gate of the thing update loop |
| 0x01375757 | g_bVolumeTrackingEnabled (EA) | EnableUpdateVolumeContainmentTracker | 0x00785B40 CTCVolumeContainmentTracker::FrameUpdate returns unless set |
| 0x01375759 | g_UpdateThingType5Enabled_01375759 | EnableUpdateObjects | 0x0051FCC0: gate of thing type 5 (THING_TYPE_OBJECT) |
| 0x0137575A | g_UpdateThingType1Enabled_0137575a | EnableUpdateCreatures | 0x0051FCC0: gate of thing type 1 (THING_TYPE_AI_CREATURE) |
| 0x0137575B | g_mouseCursorVisible_0137575b | EnableMouseCursor | 0x006571D0 CDrawMouseCursor::Draw draws only when set |
| 0x013756F0 | g_LightingChannelDrawFilter | MultipleStaticMeshesToDraw (long) | already bound at the address by 0x0077BA40; 0x007E15C0 reads the same dword |
| 0x01375710 | g_fadeDistanceOverride_01375710 | PrimitiveFadeDistance (long) | already bound by 0x004BC180; 0x004BD2E0 reads it |
| 0x013B86CA | g_fadeDistanceOverridden_013b86ca (EA) | ForcePrimitiveFadeDistance | already bound by 0x004BC180; 0x004BD2E0 tests it |
| 0x013B86C5 | g_SprintEnabled | EnableHeroSprint | 0x007E0700 / 0x0085F470: sprint available only when set |
| 0x013B86C7 | g_bPlayerInvulnerable | HeroGodMode | 0x006A62E0 InternalModifyHealth: no damage when ThingClass 2 (player) |
| 0x013B86C8 | g_bCreaturesInvulnerable | EnemyGodMode | 0x006A62E0: no damage when ThingClass 1 (AI creature) |
| 0x013B86D0 | g_StrikeHitPauseFrames | GCombatActionHitThingsPauseFrames (long) | 0x00858130 (+ its Option S thin rows 0x00858400 / 0x00858590 / 0x008587B0): pause frames on a strike hit |
| 0x013B86D5 | g_CombatStressTestEnabled | GCombatStressTestDebug | 0x00834760 WorldUpdate runs CombatStressTestDebug when set; closes the TRUTH X7 line (same name) |
| 0x013B86E5 | g_JumpingEnabled | EnableHeroJump | 0x006A4040 ProcessJumping (and 0x0062D3D0) |
| 0x013B86E6 | g_RollingWithProjectileWeaponEnabled | EnableHeroRollWhenInProjectileWeaponMode | 0x0062D3D0 EAControlledCreatureRoll in projectile weapon mode |
| 0x013B86E7 | g_DrawBuildVersion | ShowBuildNumber | 0x00435530 DoRender draws GVersionString when set |
| 0x013B86E9 | g_RepopulateVillages | RespawnVillage | 0x0065C781 CTCVillage::FrameUpdate repopulates and clears it (a one-shot console command) |
| 0x013B86EA | g_bForceStandAroundBrain | AllAIsStandStill | 0x008338D0 InitialiseFromDef forces BRAIN_STAND_AROUND_LIKE_A_MORON |

**Edits.** Each binder declares the name with a row-local `namespace NGlobalConsole { extern <type> <Name>; }`. This is how the landed
P5C_C3_1 rows and the CombatParticleEffects rows declare it; `engine/NGlobalConsole.h` is not touched. 0x006E2B70 declares it outside
its `namespace NSpeechGainManager` block. The row tests are respelt the same way. The 24 NCreatureMode tests that only define a
self-contained `g_SprintEnabled` copy are left as they are, because their rows do not bind 0x013B86C5. Comments that called these names descriptive
now say Ego_d, one PDB. Type changes: 0x00785B40 and 0x004BD2E0 go from `unsigned char` to `bool`, and 0x00651B04 from `unsigned char` to `long`
(read through an `(unsigned char)` cast, as 0x00652FA4 already does). Every row still proves by objeq_rename.

**Built with** `respell_batch.py prep` / `build --cache <lane mirror>` at 2dc52d646d. The lane census mirror adds the current-hash
entry for 0x00435530, which the shared cache lacks. The tool proved 24 rows. Four rows were added by hand:
- **0x00651B04:** the tool refuses this row because of its size-TU `// Flags:` line. It gets an owner line, a RENAME line and an
  HDR_AS_HEAD line (SHARED_HEADER_AVAILABLE at HEAD already).
- **0x00858400 / 0x00858590 / 0x008587B0:** Option S thin rows of 0x00858130. Each gets a one-line comment, plus owner, RENAME and
  OPTION_S lines. The tool's own HEAD compile of a thin row reads the edited parent, so these rows are proven by the gate.
- **0x00856040:** a fourth thin row of 0x00858130 that the include gate found. Its source is unchanged; it gets owner, RENAME and
  OPTION_S lines.
- **CombatActionStrikeFixture.inc:** the test fixture of those five rows, staged so that their tests link.

TABLE_CHANGES has 26 deletes, one for each old spelling (each loses its last address), and 22 adds. DESCRIPTIVE.tsv has 18 deletes
(`was:` lines) of the retired descriptive names. LEFT.tsv and FINDINGS.tsv are empty: the tool's 4 LEFT lines are the hand rows above, and
its 2 FINDINGS mismatches came from those rows. Both are superseded by the dry run.

**Tracker moves: 25** (EXPECTED_MOVES = dry run = gate):
- 17 agree_descriptive -> agree_pdb (the C12 pins);
- 4 standin -> agree_pdb (0x01375755, 0x01375759, 0x0137575A, 0x0137575B);
- 1 split_unknown -> agree_pdb (0x01375744);
- 3 split_fixable -> agree_pdb (0x013756F0, 0x01375710, 0x013B86CA).

No record moves backward. Per kind: C12 17/17 passed; D3 4/4; C3 1/1; B7 3/3.

## Gate

Gated at c7486cdcc9 (second gate): **KIT_P5C_NGC_1_GATES_PASS** (`logs/land_check.log`). Gate 1 stopped at regrade 26 / 32 for two reasons:
- the fixture .inc was not staged, which gave LINK_FAIL on the five strike rows;
- 0x00651B04 had HEADER_POLICY at HEAD.
Both are fixed above.

| Step | Result |
|---|---|
| 1 | include_gate: 42 changed paths, 12 includer lines, 0 not carried; placeholder_gate 0 new; header policy 0 gained warnings |
| 3 | 48 table lines (26 delete, 22 add); multi-target 43 -> 43; 18 descriptive lines retired; 0 left on an old spelling |
| 3d / 3b | 26 symbols lose their last address, all cleared; residual binders 0 |
| 4 | regrade **32 / 32** MATCH or RELOCATION_MATCH with PASS (strict headers + strict leaf) |
| 5 | pk_all EQ 151, NOADDR 854, NEQ 0 gained (38 NEQ copies the HEAD objects also have, unchanged) |
| 6 / 6b | vtgate2 5 objects, 5 OK; strong-definition 0 clashes (31 HEAD debt); 0 new selves |
| 7c | owner link: 0 LNK2005 / LNK1169 lines (HEAD objects 17); 0 gained |
| 8 | moves **25**, expected 25 |
| 9 | UNMATCHED_ROWS drops 0; T3_PORT_QUEUE unchanged (no T3 line names a kit address; the row T3 lines nf307 / nf311 / nf312 / nf340 / nf346 are about other symbols) |

## Known / LEFT

- SHARED_ROWS: 0x00651B04 (A, C) and 0x004BD2E0 (C, CODEX). No pending kit or plan5/decisions file holds either at c7486cdcc9, and
  neither is in RESERVED.tsv. The kit changes only the NGlobalConsole references in both.
- Left with their binder owners (coordinator ruling): 0x01375714 NoThingsToLoadPerSuspend (binder 0x00520D00, lane B), 0x01375754
  EnableParticles (0x00402510, lane A), 0x013B86D6 GPlayerModesDebug (0x006345C0, Codex RESERVED).
- Not pinned, because the behaviour match is weak: 0x013756EA, 0x0137571C, 0x01375728, 0x0137573C, 0x0137573E, 0x0137574C..4E,
  0x01375752, 0x01375758, 0x013B86C0, 0x013B86C4, 0x013B86C6, 0x013B86CD, 0x013B86D8, 0x013B86E8, 0x013B86EB.
- Phase P: the placeholder identifiers of this unit's rows are gone from code. File names are unchanged, because sources are never renamed.

## Landing block

- Queue subject: `land: P5C_NGC_1, 25 NGlobalConsole globals take their Ego_d names (17 C12 pins, 4 stand-ins, 1 C3, 3 B7), 29 rows, 25 tracker moves`
- Body: `PLAN5 lane C, unit class:NGlobalConsole: every binder of 25 NGlobalConsole data globals now spells the Ego_d PUB32 name (one PDB, pinned by binder relocation plus behaviour; DECISIONS.tsv), 26 old spellings deleted, 18 descriptive lines retired. 29 rows (24 proven by respell_batch; 0x00651B04 and the four Option S thin rows of 0x00858130 proven by the gate's objeq_rename), with the strike test fixture. Gated at c7486cdcc9: 25 moves = expected (17 agree_descriptive, 4 standin, 1 split_unknown, 3 split_fixable -> agree_pdb).`
