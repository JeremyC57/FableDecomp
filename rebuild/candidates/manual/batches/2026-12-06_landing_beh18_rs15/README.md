# Landing BEH18 (2026-12-06): CThing slot 15 CreateFromDef (rs15) and the last local classes of two OnCollision rows (rsPT, rsAR)

| record | rows | kind |
|---|---|---|
| this (rs15) | 0x004CA930 `?CreateFromDef@CThing@@MAEXABVCThingBaseDef@@@Z` (Ego_r + FableWin; retail CThing vftable 0x01239ABC slot 15), off the made-up local CThingDef / STCDefEntry / CComponentMap models; callee 0x004CC9B0 rebound to its landed self `vector<pair<ETCInterfaceType,CTCBase*> >::reserve` (TABLE_CHANGES replace of the made-up `?reserve@CComponentMap@@QAEXK@Z`); new add-only CSmallVector.h `_CONST_ACCESS` and CThingComponentSet.h `_GETCOMPONENT` (FableWin names) | port |
| `..._beh18_rsPT` | 0x00832840 CThingAICreature::OnCollision: local CTCPerceiveThing dropped (existing opt-ins); object identical to HEAD's | port |
| `..._beh18_rsAR` | 0x004C8DA0 CThing::OnCollision: local CTCAssassinRush dropped (new add-only CTCAssassinRush.h `_SETTHINGCOLLISIONPTR`); object identical to HEAD's | port |

Coordinator checks: header bases unchanged since the agent's worktree (82ae6fc45c); every diff add-only inside new `#ifdef`s nothing in
the repo defines, moved asserts pinned with `FABLE_STATIC_ASSERT_AT`; BEH18's includer proofs 1 / 1,268 SAME. land_check pre PASS x3 at
HEAD ba1527141f; land 3, 0 held; TABLE_CHANGES replace 1; tracker exactly the 2 expected moves (0x004CA930 agree_unverified -> agree_pdb,
0x004CC9B0 split_fixable -> agree_pdb; agree_pdb 33,479); pk 0 NEQ x3; witness OK x3. T3 nf374's line for 0x004CC9B0 (binder 0x004CA930)
closed by hand: this run is its port and the line names no other row (T3_CLOSED.tsv). Made-up names removed: `m_loadingSavedGame` is
`CWorld::SerialisingHeroState`, read through `GetPCurrentThingManager()->GetWorld().IsSerialisingHeroState()`.

## Ruling on RULINGS_NEEDED.tsv
1. **The two def-lane opt-ins are granted with rs15.** No def agent was running at landing time (DEF14 had landed; DEF15 starts from this
   commit), neither file had a staged def-lane copy, and both blocks are add-only declarations (DEF_LANE_REQUEST.diff). DEF15 inherits them.
   BEH17's CTCPerceiveThing.h request is withdrawn: the existing opt-ins cover it.

Follow-ups: 0x00835AA0 `CThingDeadCreature::CreateFromDef` self is QAE where both PDBs have MAE (NAME_FIXES 3, `PRIORITY beh19`); rsC
(0x004C9030 + binders, NoThings) is now unblocked: slots 15, 41 and 44 all bind PDB spellings. rsPT keeps HEAD's C-style downcast.

Worktree HEAD at hand-back 82ae6fc45c; landed on ba1527141f.
