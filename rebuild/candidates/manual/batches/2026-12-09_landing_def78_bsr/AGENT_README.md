# run bsr (agent DEF78, 2026-12-09): F-DEF77-2: four propagated BoughtSomething selves respelled to their real classes (CWorld, CTCBuyableHouse, CTCLifeTimer, CTCLightningOrb) + binder 0x0074E560

HAND_TABLE_CHANGES: 0 lines. Headers changed: see below. Tests shipped in tests/. CATALOG_CHANGES: 0 lines; DESCRIPTIVE_NAMES: 0 lines; relabel.tsv: 4 lines. SELF_SYMBOLS: 4 lines. 4 tracker moves. T3_PULL: 0 lines. Base wt_T1B2 at 63f9a69ada.
Rows (5; rowchk + bchk + bchk2 2026-12-09: UNMATCHED 0, B pools 0, no B claim, not a landed row of any acctB / hand3c / landB batch (every file searched), T3 and claims as listed in evidence/ROWCHK.txt): 0047cfee 006bf7b0 007e5950 007f2100 0074e560.

| row | self (new; old in brackets when it changes) | change |
|---|---|---|
| 0x0047CFEE | `?SetAsStarting3DRendering@CWorld@@QAEXXZ` (old `?BoughtSomething@CAIStateGroup_BuyFromSeller@@QAEXXZ`) | F-DEF77-2 identification: FableWin.pdb (one PDB |
| 0x006BF7B0 | `?ForceCheckIfWeNeedToCreateAnything@CTCBuyableHouse@@AAEXXZ` (old `?BoughtSomething@CAIStateGroup_BuyFromSeller@@QAEXXZ`) | F-DEF77-2: Ego_r + FableWin, unique Ego_r twin 0x006F7920 |
| 0x007E5950 | `?SetLifeTimeInSeconds@CTCLifeTimer@@QAEXM@Z` (old `?BoughtSomething@CAIStateGroup_BuyFromSeller@@QAEXM@Z`) | F-DEF77-2: Ego_r + FableWin, unique Ego_r twin 0x007E0D80, caller pairing 0x0074E560 |
| 0x007F2100 | `?SetLifeTime@CTCLightningOrb@@QAEXM@Z` (old `?BoughtSomething@CAIStateGroup_BuyFromSeller@@QAEXM@Z`) | F-DEF77-2: Ego_r + FableWin, Ego_r 0x007EB720, caller pairing 0x008CB250 |
| 0x0074E560 | `?CreateNewObject@CTCContainerRewardHero@@AAEPAVCThingObject@@JABVC3DVector@@0ABVCCharString@@@Z` | binder respell (self unchanged): its CTCLifeTimer model now calls the two-PDB SetLifeTimeInSeconds (was the made-up SetLifeTime) and names the Ego_r members FadeOutBeforeKill / PerformOnDie (were Active / Expired) |

**Read first.**
- **Two shared headers change, both add-only.**
  - `engine/CWorld.h`: `FABLE_RETAIL_CWORLD_SETASSTARTING3DRENDERING_OUTOFLINE` declares `void SetAsStarting3DRendering();` when FABLE_RETAIL_CWORLD_QUESTCOMPLETIONUI, which carries the inline body, is not defined. This is the same pattern as the header's IsPerformingRegionLoad declaration under FABLE_RETAIL_MINION_INTERACTION_UPDATE_PASS29, whose out-of-line copy is row 0x0048DB13.
  - `engine/CTCBuyableHouse.h`: `FABLE_RETAIL_CTCBUYABLEHOUSE_FORCECHECK`, nested in the FRAMEUPDATE branch's private section, declares `void ForceCheckIfWeNeedToCreateAnything();`.
  - Plain HEADERS overlay. Includer proof: HEADERS/logs/ppid.txt. 1804 includers: 1803 same, and 1 DIFF only in `__FILE__` paths (0x00839420, assert strings of engine/GFDebugPDynamicCast.h in the ppid symlink copy; same once the include root is normalised, evidence/PPID_DIFF_normalised.txt). Positive controls: 0x0047CFEE and 0x006BF7B0 DIFF.
- **TABLE_CHANGES.tsv: 1 delete and 1 add, same witness 0074e560.** `?SetLifeTime@CTCLifeTimer@@QAEXM@Z` becomes `?SetLifeTimeInSeconds@CTCLifeTimer@@QAEXM@Z` (0x007E5950). No HAND_TABLE_CHANGES, no DESCRIPTIVE_NAMES, no CATALOG_CHANGES.
- **relabel.tsv has 4 lines.** They move the catalog Module / Function of the four rows off the propagated CAIStateGroup_BuyFromSeller / BoughtSomething, as DEF77 cbb did.
- **One PDB: 0x0047CFEE.** `?SetAsStarting3DRendering@CWorld@@QAEXXZ` is in FableWin.pdb only; Ego_r inlines it. Per the 2026-11-30 rule it is used as proven, with no descriptive_names line; the tracker notes it.
- **Pick-any note (not a hold).** Ten landed sources already emit inline COMDAT copies of `?SetAsStarting3DRendering@CWorld@@QAEXXZ`. Once this self names 0x0047CFEE, they become its pick-any copies. Nine are byte-EQ to retail. The tenth, in the TU of 0x004A3740 CWorld::UpdateRegionLoad, is 12 bytes because GetFrame is inlined there as the static Frame read. That object does not reference the copy, and retail has no reference to 0x0047CFEE (evidence/RETAIL_REFS.txt), so it is unreachable. See evidence/CENSUS_compile.txt.

**What (F-DEF77-2).** Four rows carried the propagated label CAIStateGroup_BuyFromSeller::BoughtSomething. The real member is Ego_r 0x0093D4B0: it sits at +0x14, is private, and is inline in the landed 0x00919AE0. Each row is identified below and moved onto its real class:

| Row | Name | PDB sets | Evidence | Model |
|---|---|---|---|---|
| 0x0047CFEE | CWorld::SetAsStarting3DRendering | FableWin.pdb 0x01AAB55B (one PDB) | Ego_r CWorld +0x8C FrameStarted3DRendering, the GetFrame store Ego_r inlines in CloseInventory / StartGameRendering | engine/CWorld.h |
| 0x006BF7B0 | CTCBuyableHouse::ForceCheckIfWeNeedToCreateAnything (private) | two | unique Ego_r byte twin 0x006F7920; +0x34 FrameToNextCheckIfWeNeedToCreateAnything; retail neighbours are CTCBuyableHouse rows | engine/CTCBuyableHouse.h, FRAMEUPDATE branch |
| 0x007E5950 | CTCLifeTimer::SetLifeTimeInSeconds | two | unique Ego_r twin 0x007E0D80; retail call 0x0074E696 in CTCContainerRewardHero::CreateNewObject = the Ego_r caller; +0x0C FramesLeft | no CTCLifeTimer header: local class on the shared CTCBase with the Ego_r members |
| 0x007F2100 | CTCLightningOrb::SetLifeTime | two | Ego_r 0x007EB720; retail call 0x008CB47E in CCreatureAction_SummonerLightningOrbOutOf::PerformAction = the Ego_r caller, which excludes CTCDPhysicalObstruction::SetLifeTimeSeconds | engine/CTCLightningOrb.h, already declared |

**Binder 0x0074E560.** Its CTCLifeTimer model is respelled: SetLifeTime becomes SetLifeTimeInSeconds, and Active / Expired become the Ego_r members FadeOutBeforeKill / PerformOnDie (+0x10 / +0x11). The test follows. Its self is unchanged.

**Tests.** The four tests are rewritten on the real class names and members, with layout asserts. Pass patterns are unchanged.

**Evidence and inference.**
- Verified: every row is RELOCATION_MATCH + PASS non-strict.
- Verified strict: the four selves now pass. At HEAD they failed with HEADER_POLICY or SHARED_HEADER_AVAILABLE.
- Strict on 0x0074E560: it keeps its pre-existing SHARED_HEADER_AVAILABLE warnings for CWorld, CTCBase and others. This is not a regression: HEAD strict fails identically, and porting that row onto shared headers is out of scope.
- Verified: PKLAND 0 findings; postsim 0 holds; land_check pre and rest PASS; purity genuine; the tracker moves all four to agree_pdb.
- Inferred: the four identities rest on PDB names plus Ego_r byte twins and caller pairing. That is two independent lines each, except 0x0047CFEE, which has one PDB plus the Ego_r layout and inline twin.

## Table (TABLE_CHANGES, 2 lines: 1 deletes, 1 adds)
- delete `?SetLifeTime@CTCLifeTimer@@QAEXM@Z` -> 007e5950 (witness 0074e560)
- add `?SetLifeTimeInSeconds@CTCLifeTimer@@QAEXM@Z` -> 007e5950 (witness 0074e560)
- Census before the deletes: evidence/CENSUS_compile.txt (compile census at HEAD, object symbols) and evidence/CENSUS_only_binder.txt (identifier grep, worktree and main).

## Queue lines (evidence/QUEUE_STATUS_diff.txt, main tracker before v after)

## Gates (evidence/)
- Non-strict: RELOCATION_MATCH PASS head 5, new 5, after 5 of 5 rows. Strict: head 0, new 4; verdict lines DIFFERENT at head and new (R-NFB11-3: strict exactly as at HEAD).
- relsym: head `relsym: 5 objects, 0 problems, 0 vftables unbound at the retail address`; new `relsym: 5 objects, 0 problems, 0 vftables unbound at the retail address`; after `relsym: 5 objects, 0 problems, 0 vftables unbound at the retail address`.
- pk (main tables + run): 0 distinct NEQ. postsim holds: 0.
- purity: ## crawl/purity.py classify, HEAD (orig/) / new (rows/): 0047cfee genuine/genuine 006bf7b0 genuine/genuine 007e5950 genuine/genuine 007f2100 genuine/genuine 0074e560 genuine/genuine
- passchk: passchk: 0 bad; ppcheck: 10 same / 0 DIFF; vtgate2 / vtmi: all OK.
- land_check pre: PASS pre: /tmp/claude-0/-home-user-FableDecomp/40effb6c-294b; rest: PASS (after the claim check).
- witness: {'table_lines': 1, 'reproduced': 1, 'reproduced_leaf': 1}; missing pairs: 0.
- Tracker (main, fresh before): 0047cfee standin -> agree_pdb; 006bf7b0 standin -> agree_pdb; 007e5950 split_unknown -> agree_pdb; 007f2100 split_fixable -> agree_pdb.
