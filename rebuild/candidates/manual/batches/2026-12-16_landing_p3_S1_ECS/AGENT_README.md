# Plan 3 kit S1_ECS: EnterCrowdState and OnHeroLeaveBoastingArea become one unit, and every binder calls EnterCrowdState by its PDB name

Staged and gated by N3 (S1 sweep, round 3). Nothing is landed. This is the EnterCrowdState line (target 0x00784260) as one small unit kit, following the coordinator's ruling. Land it ahead of S1_SIG4.

- **6 landed rows change**, 0x00784260..0x00784BD0. No header, test or catalog change.
- **Tables:** 2 `reloc_bindings.tsv` deletes. No self_symbols change.
- **1 tracker move** (`EXPECTED_MOVES.tsv` = the tracker).
- Scope checks: none of the six rows is an identity-screen, excl10, K04-K07 or TWO_HOMES_TRIAGE entry. None is in a pending kit (FILES / OWNERS / rows of every unlanded kit at origin grepped). No T3 line names any of them.
- Gated on origin/FullDecomp da28c496e5 (`logs/GATED_AT.txt`). The last line of `logs/land_check.log` is `KIT_S1_ECS_GATES_PASS`.

## Why a unit
Round 2 left the line with two owners, 0x00784600 and 0x00784920. The census showed only those two on the old spelling, because 0x00784500, 0x007846B0 and 0x00784BD0 have no census-cache entry since S1_SIG1 changed their sources. `$S/orphan_cache` has the full set:
- `?EnterCrowdState@CTCCreatureGroupBoastingCrowd@@QAEXJ@Z` is referenced by 0x00784500, 0x00784600, 0x00784920 and 0x00784BD0.
- 0x007846B0 **defines** that spelling. Its TU carried a strong out-of-line copy of EnterCrowdState, because retail inlines the state-9 call in OnHeroLeaveBoastingArea, so the row needs the body.

Measured with no edit: HEAD 0x007846B0's in-TU copy (660 B with the jump table) is masked-equal to retail 0x00784260, and every table-named relocation reaches its target. It was a second, byte-correct strong copy of the home under the old name. That copy also bound 0x00700780 as a made-up `?AddOpinionSource@COpinionReactionManager@@QAE_NPAVCThing@@ABVCCharString@@ABUCOpinionSourceParams@@@Z`, which no PDB carries.

Respelling that copy in place would give the home's self a second strong definer, and making it `inline` would change a selection against a strong home. So the two functions become one translation unit. This follows the coordinator's ruling: an out-of-line member that a same-object row defines strongly, because retail inlines it there, is settled by unit membership.

**Unit evidence.** Ego_r and FableWin both list EnterCrowdState and OnHeroLeaveBoastingArea in `tc_creature_group_boasting_crowd.obj`: Ego_r procs 4 and 8, FableWin procs 18 and 13 (`ghidra_out/egor_obj_functions.tsv`, `fablewin_obj_functions.tsv`).

**0x00700780's name.** Ego_r and FableWin both carry `?AttachOpinionSource@COpinionReactionManager@@QBE_NAAVCThing@@ABVCCharString@@PAPAVCTCOpinionSource@@@Z` (opinion_reaction_manager.obj, procs 43 / 13). It is also the home's landed self. No PDB set has an AddOpinionSource: Ego_d's carved names list none, and they hold only the names absent from the other two. So the unit binds AttachOpinionSource. It is a two-PDB name, not an identity question.

**Direction.**
- **0x007846B0 is the unit (owner).** Its file already held both bodies, in retail address order. Its HEAD text already carries every header-policy warning class that 0x00784260's does.
- **0x00784260 is the thin row.** The other direction failed the header-policy gate: putting OnHeroLeaveBoastingArea's model into 0x00784260 gains three warning classes 0x00784260's HEAD text lacks (CTBaseSingletonNoDefaultAlloc, CQuestManager, CMainGameComponent). That was measured on a first draft, before the build.
- **One definition survives,** in the unit, with the 0x00784260 row's proven model:
  - EnterCrowdState is private, with the nested `EBoastingCrowdState`;
  - it calls AttachOpinionSource (const, `CThing&`, `CTCOpinionSource**` out pointer).
  - The local `COpinionSourceParams` stand-in is gone.
  - The two bodies differed only in that callee: the same switch, strings and deed log calls.

## Changes (Ego_r + FableWin `?EnterCrowdState@CTCCreatureGroupBoastingCrowd@@AAEXW4EBoastingCrowdState@1@@Z`)
| row | change | proof |
|---|---|---|
| 0x007846B0 OnHeroLeaveBoastingArea (unit) | EnterCrowdState private with the nested enum; AttachOpinionSource for 0x00700780; unit comment | LEAFEQ PASS, 624 B, 42 relocations, map: EnterCrowdState QAEXJ -> AAEXW4..., AddOpinionSource -> AttachOpinionSource (two callee lines). The inlined state-9 call survives |
| 0x00784260 EnterCrowdState (thin row) | `#include` of the unit, with its own `// Leaf:` and Option S comment (`OPTION_S.tsv`: thin 00784260, parent 007846b0) | LEAFEQ PASS, 660 B, 53 relocations, no map line (the self is unchanged) |
| 0x00784500 FrameUpdate | nested enum + private declaration; three call sites cast to the enum | OBJEQ_RENAME PASS (1 map line) |
| 0x00784600 OnHeroApproachBoastingArea | same; one call site | OBJEQ_RENAME PASS |
| 0x00784920 OnHeroBoast | same; one call site; respell_batch added the bare `// Leaf:` line | OBJEQ_RENAME PASS |
| 0x00784BD0 ~CTCCreatureGroupBoastingCrowd | same; one call site | OBJEQ_RENAME PASS |

The binders use the home's enum form (`EBCS_FORCE_LONG = 0x7fffffff`, the states as the landed numbers).

## Gates (`logs/land_check.log`)
| gate | result |
|---|---|
| header policy | 6 staged sources, 0 gained warnings. HDR_AS_HEAD covers all 6. 5 NOTEs: one declaration added to the HEAD-debt local CTCCreatureGroupBoastingCrowd model (the enum) |
| tables | 2 deletes, misses 0; multi-target 44 -> 44, none new; self_symbols unchanged (2+-address symbols 1027 -> 1027) |
| 3b residual census | 1 text hit, cleared by RESIDUAL_OK: the 0x00784260 behaviour test, a host-side model that never links a row |
| 3d orphans | 2 symbols lose their last address; 11 landed candidate objects; 0 orphans |
| regrade | 6 / 6 MATCH or RELOCATION_MATCH with test PASS (strict headers + strict leaf) |
| pk_all (step 5) | NEQ 0 gained (NEQ_AMBIG included); debt copies changed 0 |
| no-home copies | 0 stopping. 4 listed, unbooked and unreached, all on 0x00784260 (`logs/NOHOME_gained.txt`): `??D` CCountedPointer<CQuestManager>, BoastsEmpty, CTBaseSingletonNoDefaultAlloc<CQuestManager>::Get, GetConstantFPS. They are the unit's own pick-any copies, which HEAD 0x007846B0's object already emits; they read as gained only against the old 0x00784260 object |
| vtgate2 | 1 object with a vftable (0x00784BD0), OK; no VT_ACCEPT |
| 6b | 6 row objects, 0 clashes, 0 HEAD debt; selection changes 0; new selves 0 |
| 7c / 7d | OBJEQ_RENAME PASS 4 / 4; LEAFEQ PASS 2 / 2 |
| owner link 7b | 6 owner objects: 0 LNK2005, 0 LNK1169 (HEAD 0 / 0) |
| tracker | 1 move = EXPECTED_MOVES; no address gains a spelling outside it |

**N1_TOOLS3 lines:**
- Debt copies changed: 0.
- No-home pick-any copies: 0 stopping, 4 listed (unreached, the unit's existing copies), 0 booked.
- Orphan census: 2 symbols, 11 candidates, 0 orphans.

**LNK2005, kept apart from LNK1169:** 0 and 0 (HEAD 0 and 0). **Multi-target before / after:** 44 / 44.

## Tables
- delete `?EnterCrowdState@CTCCreatureGroupBoastingCrowd@@QAEXJ@Z` 0x00784260 (witness 0x00784920). Every binder moves, and the unit's one definition carries the PDB name.
- delete `?AddOpinionSource@COpinionReactionManager@@QAE_NPAVCThing@@ABVCCharString@@ABUCOpinionSourceParams@@@Z` 0x00700780 (witness 0x007846B0, its only binder). The AttachOpinionSource QBE line (witness 0x00682810) stays.

## Tracker moves (1)
- **split_fixable -> agree_pdb:** 0x00784260.
- 0x00700780 stays split_fixable: it drops from 3 spellings to 2. 0x007849C0 still binds `?AttachOpinionSource@...@@QAE_NPAVCThing@@...`, a header_test_first pool line, not this kit's.

## Rate per kind
| kind | lines (addr) | passed | failed (one round, T3) | LEFT | unopened |
|---|---|---|---|---|---|
| signature, EnterCrowdState target | 5 owner lines (round 2 counted 2; the other 3 were census misses) | 5 | 0 | 0 | 0 |
| signature, 0x00700780 AddOpinionSource (found here, in the unit) | 1 | 1 | 0 | 0 | 0 |

## T3
- **Added:** none (the line closed).
- **Fixed:** none. T3_PORT_QUEUE.tsv has no line for any of the six rows or 0x00700780.

## Finding for the coordinator (not in this kit)
0x00784920's own self is `?OnHeroBoast@CTCCreatureGroupBoastingCrowd@@QAEXPBUCBoast@@@Z`. Ego_r and FableWin spell it `?OnHeroBoast@CTCCreatureGroupBoastingCrowd@@QAEXPBVCBoast@CQuestManager@@@Z`: CBoast is a class nested in CQuestManager. No sweep pool line covers it.

## S kit
No S kit follows. No COMDAT selection change.

## Landing
    KIT_DIR=rebuild/candidates/manual/pending/2026-12-15_plan3 TAG=adv \
      bash tools/decomp_pipeline/linux_lane/lane_tools/coordinator/c32/land_followon.sh S1_ECS \
      "land: EnterCrowdState and OnHeroLeaveBoastingArea become one unit, and all five binders call EnterCrowdState by its PDB name (PLAN3 kit S1_ECS)" \
      "N3 unit kit: 0x007846B0 is the unit, holding the one EnterCrowdState body (it had a strong in-TU copy under the old spelling because retail inlines its state-9 call; both PDBs place the two procs in tc_creature_group_boasting_crowd.obj), and 0x00784260 becomes its Option S thin row. The unit binds 0x00700780 as Ego_r + FableWin AttachOpinionSource instead of a made-up AddOpinionSource. 0x00784500 / 0x00784600 / 0x00784920 / 0x00784BD0 take the private nested-enum spelling. LEAFEQ 2/2 + OBJEQ_RENAME 4/4; 2 table deletes; 0x00784260 split_fixable -> agree_pdb."
