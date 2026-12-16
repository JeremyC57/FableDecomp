# Plan 3 kit S1_SIG2: five shot-definition constructors gain their registered spellings at every binder, and nine S1 rows take their PDB signatures

Staged and gated by N3 (S1 sweep, round 2). Nothing is landed. The kit holds two route-first kinds over S1_02..S1_46: **respell_onto_registered** and the first in-place batch of the mixed-shape **signature** lines. Mixing kinds is allowed (coordinator ruling Q1). Built with `naming_batch/respell_batch.py` (prep / build) and gated by the shared kit gate (stub `land_check.sh`).

- **15 landed rows change**, all below 0x00840000. No header or test changes.
- **Tables:** 8 `reloc_bindings.tsv` deletes and 5 adds; 7 `self_symbols.tsv` replacements.
- **14 tracker moves** (`EXPECTED_MOVES.tsv` = the tracker).
- No K04-K07, identity-screen, excl10 or two-homes address. No STLport, GetDef or vftable line.
- No pending kit names these rows. I grepped the OWNERS.tsv / FILES.tsv of every pending kit at origin, including N1_E1A and the queued S1_SIG1 (that kit holds 3 of the 5 EnterCrowdState binders; those lines stay LEFT).
- Gated on origin/FullDecomp c1a93d51d6 (`logs/GATED_AT.txt`). Run 3 ends with `KIT_S1_SIG2_GATES_PASS` (`logs/land_check.log`).

## Changes (each proven by OBJEQ_RENAME against HEAD)
**respell_onto_registered.** The targets are registered descriptive names (`rebuild/oracles/descriptive_names.tsv`, basis one-source:caller-binding: no PDB, RTTI or string name exists). Their landed selves already spell them. The binders took the stand-in `void*` spellings. No new DESCRIPTIVE lines.

| row | target | change |
|---|---|---|
| 0x004D8D9C, 0x004D8E14, 0x004D8E50, 0x004DEB0B, 0x004DEB83 (Alloc factories) | 0x004D545A / 0x004D5500 / 0x004D5575 / 0x004DCA91 / 0x004DCAE9 `??0CTCShotDefinition<X>@@QAE@PAVCThing@@@Z` | the local ctor takes `CThing*`; the factory passes `static_cast<CThing*>(owner)` (the factory's own stand-in self is unchanged) |
| 0x004D54B2 (CTCShotDefinitionThrowPredictive ctor) | 0x004D545A `??0CTCShotDefinitionThrow@@QAE@PAVCThing@@@Z` | the base was the stand-in `N_004d545a::CEnginePrimitiveGroupManager(void*)`; it is now `CTCShotDefinitionThrow(CThing*)`. The derived vftable symbol is unchanged; vtgate2 is OK and its verdict unchanged; the rename map holds no `??_7` / `??_R` / `??_G` / `??_E` symbol |

**signature.** Every target is in Ego_r + FableWin unless marked.

| row | target | change |
|---|---|---|
| 0x005485B0 | `?IsCameraYZInverted@CUserProfileManager@@QBE_NXZ` (**one PDB**, FableWin) | const bool getter; the two profile flags are `bool` members |
| 0x00548610 | `?IsHUDTooltipEnabled@CUserProfileManager@@QBE_NXZ` (**one PDB**, FableWin) | same |
| 0x0056E674 | `?GetHeroTrainableAbilityType@CTCInventoryExperience@@QAE?AW4EHeroAbility@@J@Z` | MS forward enum return |
| 0x0059C447 | `?GetTypeFromDefIndexPC@CTCInventoryTrade@@AAE?AW4EItem_Menu_Type@1@J@Z` | private; a nested MS forward enum return. The header gate notes one declaration added to the row's existing local model of CTCInventoryTrade, which is HEAD debt (HDR_AS_HEAD) |
| 0x00656CAA | `??0CQuestInfoElementMiniGameBar@CDrawQuestInfo@NPlayerGui@@QAE@W4EMiniGameType@@@Z` | EMiniGameType moves out of the namespaces to global scope |
| 0x00697AC0 | `?HasCameraMode@CGameCameraManager@@QBE_NW4EMode@NCameraModes@@@Z` | const; `NCameraModes::EMode` as engine/CGameCameraManager.h forward-declares it |
| 0x00747790 | `?IsAvailableToPerformStealthAttack@CTCStealth@@QBE_NABVCThing@@@Z` | const, `const CThing&`; the weapon call passes `const_cast<CThing*>(&target)` |
| 0x00787620 (binder of 0x0063E590) | `?GetNavigationLayerAt@CWorldMap@@QBEJABVC3DVector@@PBVCThing@@@Z` | `const CThing*` parameter in the local declaration |
| 0x007EDFD0 (binder of 0x007EDEE0) | `?OnActionUseCommon@CTCCarriedActionUseTrophy@@AAEXAAVCThing@@@Z` | private, `CThing&`; called with `*user` |

Each self row carries a `// Naming (N3 S1_SIG2):` comment with its evidence.

## Gates (`logs/land_check.log`, run 3)
Earlier runs stopped as follows; one build round per row, so the failing row left each time:
- **Run 1, step 3d** (`logs/land_check_run1_3d.txt`): 0x005CC6C0. Three landed rows (0x0057F78F, 0x006C78F0, 0x00755A30) still define the old `TransferOut<long>` spelling.
- **Run 2, step 6b** (`logs/land_check_run2_6b.txt`): 0x0057A43E. 0x0057FB86, 0x0057FBBB and 0x0057FBF0 emit pick-any copies of the new self.
- **Before gating:** 0x007FC820 SetPhase failed objeq_rename in the build. Its binder 0x007FC8E0 was reverted with it.

| gate | result |
|---|---|
| header policy | 15 staged sources, 0 gained warnings (2 NOTE: the new local class CTCShotDefinitionThrow, which has no shared header; the 0x0059C447 nested-enum declaration) |
| tables | 8 delete + 5 add, misses 0; multi-target 44 -> 44, none new; self_symbols 7 replaced, 2+-address symbols 1027 -> 1027 |
| 3d orphans | 15 symbols lose their last address; 3,053 landed candidate objects; 0 orphans |
| regrade | 15 / 15 MATCH or RELOCATION_MATCH with test PASS (strict headers + strict leaf) |
| pk_all (step 5) | NEQ 0 gained (NEQ_AMBIG included); debt copies changed 0 |
| vtgate2 | 2 objects with a vftable, 2 OK, no VT_ACCEPT |
| 6b | 0 clashes, 0 HEAD debt, selection changes 0; new-self check: 7 new selves, 110 candidate objects, 0 define them |
| rename equality | OBJEQ_RENAME PASS 15 / 15 |
| owner link 7b | 15 owner objects: 0 LNK2005, 0 LNK1169 (HEAD 0 / 0) |
| tracker | 14 moves = EXPECTED_MOVES; no address gains a spelling outside it |

**N1_TOOLS3 lines:**
- Debt copies changed: 0.
- No-home pick-any copies: 0 gained, 0 booked, 0 stopping.
- Orphan census: 15 symbols, 3,053 candidates, 0 orphans.

**Known gaps, checked by hand:**
- (1) Same-object callee: rows here do define COMDATs (see pk_all). OBJEQ_RENAME shows each object's COMDATs and relocation names identical to HEAD apart from the mapped pair, so no same-object callee changed.
- (2) Row-v-library LNK2005: none in the owner link.
- (3) Table-delete test: binders and definers were checked with the census (`binders.py`). The 3d census stopped run 1 on the one row whose old self had other definers (0x005CC6C0), so that row is out of the kit.

**LNK2005, kept apart from LNK1169:** 0 and 0 (HEAD 0 and 0). **Multi-target before / after:** 44 / 44.

## Tracker moves (14)
- **split_fixable -> agree_pdb (9):** 0x005485B0, 0x00548610, 0x0056E674, 0x0059C447, 0x0063E590, 0x00656CAA, 0x00697AC0, 0x00747790, 0x007EDEE0.
- **split_unknown -> agree_descriptive (5):** 0x004D545A, 0x004D5500, 0x004D5575, 0x004DCA91, 0x004DCAE9. respell_batch predicted none of these, so they were added to EXPECTED_MOVES by hand (FINDINGS S1_SIG2-1; the build's own check is in FINDINGS_build.tsv).

## Rate per kind (pool at the tip; the reason for every LEFT line is in LEFT.tsv)
| kind | lines (addr) | passed | failed (one round, T3) | LEFT, no build | unopened |
|---|---|---|---|---|---|
| respell_onto_registered | 10 (9) | 6 lines / 5 addresses | 0 | 4: 0x0067C330, 0x00812130, 0x008278B0 vft_coupled (deleting-destructor rows, the ruling Q2 class); 0x006C27D0 self_forced (forwarder), all for N1 | 0 |
| signature | 94 (87) | 9 lines / 9 addresses | 3: 0x007FC820 (objeq), 0x005CC6C0 (3d), 0x0057A43E (6b) | 2: 0x00784600 / 0x00784920 EnterCrowdState (3 of its 5 binders are queued S1_SIG1 rows) | 80 (2 of them, 0x0042E3CE and 0x0064CC11, already failed in S1_SIG1 and are booked by that kit's T3_ADD) |
| std_key_letters | 35 (35) | - | - | 35 stlport (STLport template families, for N1) | 0 |

## T3
- **Added:** 3 lines.
  - 0x007FC820: SetPhase objeq fail.
  - 0x005CC6C0: three definers of the old spelling.
  - 0x0057A43E: three pick-any copies of the new self.
- **Fixed:** none. I grepped T3_PORT_QUEUE.tsv for every row and target address; none has a line.

## S kit
No S kit follows. No COMDAT selection change.

## Landing
    KIT_DIR=rebuild/candidates/manual/pending/2026-12-15_plan3 TAG=adv \
      bash tools/decomp_pipeline/linux_lane/lane_tools/coordinator/c32/land_followon.sh S1_SIG2 \
      "land: five shot-definition constructors gain their registered spellings at every binder, and nine S1 rows take their PDB signatures (PLAN3 kit S1_SIG2)" \
      "PLAN3 N3 route-first respell_onto_registered + signature kit: the four Alloc factories and the ThrowPredictive base call bind the CThing* constructors; nine rows take their Ego_r / FableWin signatures (enums, const, references, access). OBJEQ_RENAME 15/15; 14 tracker moves (9 split_fixable -> agree_pdb, 5 split_unknown -> agree_descriptive); 8 table deletes + 5 adds; 3 T3 lines (0x007FC820, 0x005CC6C0, 0x0057A43E)."
