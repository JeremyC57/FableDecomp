# Plan 3 kit S1_SIG3: seventeen RTTI-placed S1 members become the virtuals the PDB names, and seven more S1 rows take their PDB signatures

Staged and gated by N3 (S1 sweep, round 2). Nothing is landed. The kit holds route-first lines over S1_02..S1_46: the **letters_virtual** kind (E2 rows below 0x00840000, assigned to N3 for now) and a second in-place **signature** batch. Mixing kinds is allowed (coordinator ruling Q1). Built with `naming_batch/respell_batch.py` (prep / build) and gated by the shared kit gate (stub `land_check.sh`).

- **24 landed rows change**, all below 0x00840000. No header or test changes.
- **Tables:** 16 `reloc_bindings.tsv` adds (the new virtual selves at their own addresses). `self_symbols.tsv`: 19 replaced and 5 added.
- **24 tracker moves** (`EXPECTED_MOVES.tsv` = the tracker).
- No K04-K07, identity-screen, excl10 or two-homes address. No STLport or GetDef line.
- vft_coupled check: no rename map line holds a `??_7` / `??_R` / `??_G` / `??_E` symbol, and vtgate2 shows 2 objects OK with unchanged verdicts. (Three rows are constructors: 0x006C26B0, 0x006CABA0, 0x007AB450; the vft scope test holds on the rename maps and the unchanged verdicts.)
- No pending kit names these rows. I grepped the OWNERS.tsv / FILES.tsv of every pending kit at origin, N1_E1A included.
- Gated on origin/FullDecomp (`logs/GATED_AT.txt`). Run 3 ends with `KIT_S1_SIG3_GATES_PASS` (`logs/land_check.log`).

## Changes (each proven by OBJEQ_RENAME against HEAD; Ego_r + FableWin unless marked **one PDB**)
**letters_virtual.** These are RTTI-placed slot selves. On each row's own local model, the member becomes `virtual` with its PDB signature. Where the model padded or named the +0 word, the vptr takes it.

| row | self | change |
|---|---|---|
| 0x00430470 | `?GetSizeofClass@CControlsDef@@UAEKXZ` | virtual, `unsigned long` |
| 0x00434280 | `?GetSizeofClass@CConfigOptionsDefaultsDef@@UAEKXZ` | same |
| 0x00453F3F | `?Copy@CCombatAbilityGetHitCounterAttackDef@@UAEXPBVCDefClassBase@@@Z` (**one PDB**, FableWin) | the local CDefClassBase gains its vptr (`_b[0x24]`); the header gate notes one declaration added to that HEAD-debt local model |
| 0x00454248 | `?Copy@CGuildMasterDef@@UAEXPBVCDefClassBase@@@Z` (**one PDB**, FableWin) | virtual, `const CDefClassBase*`; the body copies by raw offsets |
| 0x0045E620 | `?Copy@CVillagerInteractionsDef@@UAEXPBVCDefClassBase@@@Z` | parameter `const CDefClassBase*`, downcast to the row's class |
| 0x004E1DDC | `?Copy@CCarryingDef@@UAEXPBVCDefClassBase@@@Z` | the row now defines the slot-19 virtual its model already declared |
| 0x004E249B | `?Copy@CContainerRewardHeroDef@@UAEXPBVCDefClassBase@@@Z` | virtual; the vptr takes +0 (`pad[0x24]`) |
| 0x0049E350 | `?DrawGetEnvironment@CWorld@@UBEPBVCIDrawEnvironment@@XZ` | virtual const; the vptr takes +0 |
| 0x004DF3C6 | `?IsMovementBlockedAt@CObstacleNavigatorExternalInterface@@UBE_NABVC3DVector@@0AA_N1@Z` | virtual const, the PDB parameters (same `ret 10h`) |
| 0x004DF3CB | `?GetTerrainDesirabilityAt@CObstacleNavigatorExternalInterface@@UBEMABVC3DVector@@@Z` | virtual const |
| 0x004DF3E6 | `?GetNavigationLevelAt@CObstacleNavigatorExternalInterface@@UBEJABVC3DVector@@@Z` (**one PDB**, FableWin) | virtual const, `long` |
| 0x004DF3EB | `?PeekNavigatorRadius@CObstacleNavigatorExternalInterface@@UBEM_N@Z` | virtual const thiscall (the stand-in was `__fastcall` with a dummy edx); the vptr replaces `field_0` |
| 0x004FC690 | `?GetMapPos@CWorldMap@@UBE?AVC2DCoordI@@J@Z` | virtual const; the vptr replaces `f0` |
| 0x005202F0 / 0x005215F0 | `?OnCreateClass@CThingManager@@MAEXAAVCClass@@@Z` / `?OnDeleteClass@...` | protected virtual over `CClass&`; the body reads the same object through its CThing view (offset 0) |
| 0x006E79E0 | `?RegisterTimer@CGameScriptInterface@@UAEJXZ` | thiscall, not `__fastcall` |
| 0x0074DB70 | `?IsToFaceTargetAtStart@CCreatureAction_RiseUp@@UBE_NXZ` (**one PDB**, FableWin) | virtual const `bool`; the vptr takes +0 |

**signature**:

| row | self | change |
|---|---|---|
| 0x005EADC0 / 0x005EAF30 | `?SetStateAfterYesNoAlt` / `?SetStateAfterYesNo@CTCTavernGame@@IAEX...W4ETavernGameStates@1@...` | protected; ETavernGameStates nested in the class (header-gate NOTE: a declaration added to the HEAD-debt local model) |
| 0x0065AC0E | `?BuildingContainsPlayer@CTCVillage@@AAE_NPAVCThingBuilding@@@Z` | private; CThingBuilding forward-declared and compared as its CThing |
| 0x006C26B0 | `??0CLevelLoader@@QAE@AAVCThingManager@@AAVCWorldMap@@AAVCWorld@@@Z` | three references, stored as addresses |
| 0x006CABA0 | `??0CCompositeBlendDesc@@QAE@W4ECompositeBlendType@@KABVCRGBColour@@1@Z` (**one PDB**, FableWin) | MS forward enum for the blend type |
| 0x007AA9E0 | `?GetValidTeleportPos@CTCAssassinRush@@AAE?AVC3DVector@@PBVCTCPhysicsBase@@@Z` | private; the rusher as its CTCPhysicsBase, read through the row's CThing view |
| 0x007AB450 | `??0CScriptModuleCameraOnAStick@NCameraModes@@QAE@PAVCThing@@ABVC3DVector@@1@Z` (**one PDB**, FableWin) | `CThing*` target |

Each row carries a `// Naming (N3 S1_LV1)` or `// Naming (N3 S1_SIG3)` comment with its evidence. The six one-PDB rows say so.

## Build note
0x007AB450 (a missing `class CThing;`) and 0x006E79E0 (the out-of-line definition kept `__fastcall`) failed to compile on the first build because of edit typos. Each took a second compile after the fix. These were compile errors, not measured respell failures, but they are reported against the one-build-round budget.

## Gates (`logs/land_check.log`, run 3)
- **Run 1, step 6b** (`logs/land_check_run1_6b.txt`): 0x004CBC70. Landed 0x004C84B0 and 0x004CA390 define the new `CPersistTraits<short>::TransferBinaryIn` self strongly.
- **Run 2:** passed. It was rerun as run 3 after a comment-only fix that marks six rows one-PDB (same objects).

| gate | result |
|---|---|
| header policy | 24 staged sources, 0 gained warnings (3 NOTE: declarations added to HEAD-debt local models of CDefClassBase / CTCTavernGame) |
| tables | 16 add, misses 0; multi-target 44 -> 44, none new; self_symbols 19 replaced + 5 added, 2+-address symbols 1027 -> 1027 |
| 3d orphans | 19 symbols lose their last address; 25,471 landed candidate objects; 0 orphans |
| regrade | 24 / 24 MATCH or RELOCATION_MATCH with test PASS (strict headers + strict leaf) |
| pk_all (step 5) | NEQ 0 gained (NEQ_AMBIG included); debt copies changed 0; 4 owner NEQ copies unchanged from HEAD |
| vtgate2 | 2 objects with a vftable, 2 OK, no VT_ACCEPT |
| 6b | 0 clashes. 2 HEAD debt, unchanged: 0x005EADC0 / 0x005EAF30 pick-any `??0CGameEvent@@QAE@J@Z` v strong 0x004159B0, which this kit does not touch. Selection changes 0. New-self check: 24 new selves, 566 candidate objects, 0 define them |
| rename equality | OBJEQ_RENAME PASS 24 / 24 |
| owner link 7b | 24 owner objects: 0 LNK2005, 0 LNK1169 (HEAD 0 / 0) |
| tracker | 24 moves = EXPECTED_MOVES; no address gains a spelling outside it |

**N1_TOOLS3 lines:**
- Debt copies changed: 0.
- No-home pick-any copies: 0 gained, 0 booked, 0 stopping.
- Orphan census: 19 symbols, 25,471 candidates, 0 orphans.

**Known gaps, checked by hand:**
- (1) Same-object callee: rows here do define COMDATs (see pk_all). OBJEQ_RENAME shows each object's COMDATs and relocation names identical to HEAD apart from the mapped pair, so no same-object callee changed.
- (2) Row-v-library LNK2005: none in the owner link.
- (3) No table deletes in this kit.

**LNK2005, kept apart from LNK1169:** 0 and 0 (HEAD 0 and 0). **Multi-target before / after:** 44 / 44.

## Tracker moves (24)
- **rtti_identified -> agree_pdb (16):** 0x00434280, 0x00453F3F, 0x00454248, 0x0045E620, 0x0049E350, 0x004DF3C6, 0x004DF3CB, 0x004DF3E6, 0x004DF3EB, 0x004E1DDC, 0x004E249B, 0x004FC690, 0x005202F0, 0x005215F0, 0x006E79E0, 0x0074DB70.
- **split_fixable -> agree_pdb (8):** 0x00430470, 0x005EADC0, 0x005EAF30, 0x0065AC0E, 0x006C26B0, 0x006CABA0, 0x007AA9E0, 0x007AB450.

## Rate per kind (pool at the tip; the reason for every LEFT line is in LEFT.tsv)
| kind | lines (addr) | passed in this kit | failed (one round, T3) | LEFT, no build | unopened |
|---|---|---|---|---|---|
| letters_virtual | 29 (29) | 17 | 0 | 0 | 12: the 10 Clone rows (not opened; S2_LV1 treated its Clone rows as header ports, but 0x004AB210, 0x0073E2F0 and 0x0073EA70 are already virtual and may be in-place return-type changes), 0x004FB2B0 (struct return), 0x00698430 |
| signature (cumulative with S1_SIG2) | 94 (87) | 7 here (16 in all) | 1 here: 0x004CBC70, 6b (4 in all) | 2 (S1_SIG2's EnterCrowdState lines) | 72 |

## T3
- **Added:** 1 line, 0x004CBC70 (two strong definers of the new self).
- **Fixed:** none. I grepped T3_PORT_QUEUE.tsv for every row and target address; none has a line.

## S kit
No S kit follows. No COMDAT selection change.

## Landing
    KIT_DIR=rebuild/candidates/manual/pending/2026-12-15_plan3 TAG=adv \
      bash tools/decomp_pipeline/linux_lane/lane_tools/coordinator/c32/land_followon.sh S1_SIG3 \
      "land: seventeen RTTI-placed S1 members become the virtuals the PDB names, and seven more S1 rows take their PDB signatures (PLAN3 kit S1_SIG3)" \
      "PLAN3 N3 route-first letters_virtual + signature kit: the def Copy / GetSizeofClass slots, the obstacle-navigator interface stubs, CWorld / CWorldMap / CThingManager / RiseUp virtuals and RegisterTimer take their RTTI-slot PDB selves; TavernGame, CLevelLoader, CCompositeBlendDesc, village, assassin-rush and camera rows take their signatures. OBJEQ_RENAME 24/24; 24 tracker moves (16 rtti_identified + 8 split_fixable -> agree_pdb); 16 table adds; 1 T3 line (0x004CBC70)."
