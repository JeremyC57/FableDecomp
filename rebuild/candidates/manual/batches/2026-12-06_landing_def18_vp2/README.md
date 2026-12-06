# Landing DEF18 (2026-12-06): `PRIORITY def19` (def19) and the 0x013B8AAC campaign run 2 (vp2)

| record | rows | kind |
|---|---|---|
| `..._def18_def19` | 0x00678250 made-up self -> Ego_r + FableWin `?TransferBinaryOut@?$CPersistTraits@V?$list@PAVCReactionMatch@@...` (member specialisation on the shared headers); 0x004AC800 ~COpinionReactionManager onto engine/COpinionReactionManager.h `_DTOR` (add-only); TABLE_CHANGES deletes the made-up `??1CReactionMatchList` (0x004AB420) and `?clear@COpinionSourceList` (0x0043F230) lines | port x2 |
| this (vp2) | 0x0053E950, 0x0053FC10, 0x0053FC20, 0x0053FC30, 0x0053EBF0, 0x0041DA2D emit the Ego_d (one PDB set) static `?PViewportListeningToMouse@CScrollingViewport@NUISystem@@1PAV12@A` at 0x013B8AAC; 0x0041DA2D also the 1V GPreviousSelected; three rows leave row-local models for the NUISystem headers (now strict); 0x0053FC30's three made-up `??_7` spellings gone; add-only NUISystem_CScrollingViewport.h (size assert pinned) / NUISystem_CManager.h | port x6 |

Coordinator checks: header bases unchanged since the agent's worktree (1e7af89edf); all three diffs add-only (one pinned assert). DEF18's
includer proofs 34 / 5 + 366, 0 differ. vtgate2 cannot read the multiple-inheritance `??_7` of these classes (BAD on HEAD too): DEF18
compared the `??_7` relocation lists by hand, identical to HEAD (0x0053FC30's now equal 0x0053E950's). land_check pre PASS x2; land 8, 0 held;
TABLE_CHANGES 7 deletes; hand step: the 0x013B8AAC descriptive_names line deleted (the address now carries its Ego_d name, one PDB set =
proven). pk 0 NEQ x2; witness OK x2. Derived lines: 25 applied (the 0x004AB420 `~_List_base` and 0x013B8AAC bindings, 23 NUISystem vftable
slots); 29 not applied (SLOT_CONFLICTS_not_applied.txt: made-up / QAE NUISystem::CComponent and CChangingStateComponent selves, a family for
the next agent); 1 applied and then removed (0x0041C580 `?SetPreventObserving@CObserver@NUISystem@@UAEX_N@Z`: its self is the catalog
stand-in `vfunc_7`, which slotscreen did not see; queued). Tracker exactly 25 moves (agree_pdb 33,547): the agent's 3 (0x004AB420 ->
agree_std, 0x00678250 -> agree_pdb, 0x013B8AAC -> agree_pdb) plus 22 untracked addresses newly reading agree_pdb through slot bindings
(EXPECTED_MOVES.tsv; agent files kept as EXPECTED_MOVES_agent.tsv). No rulings were needed.

Follow-ups (`PRIORITY def20`): the NUISystem::CComponent / CChangingStateComponent slot family (29 conflicts); 0x0041C580's self; 0x0043F230
self + binder (`_List_base<CIntelligentPointer<const CThing>>::clear`); 0x0067CF40's made-up `??4CReactionMatchList` binder; make the Ego_d
static the default path in NUISystem_CScrollingViewport.h; campaign runs 3-5 (DEF15's plan; DEF18 NOTES); T3 nf480 lines 3123 / 3125 stay open.
Held as before: 0x0062A180 (not run), 0x0062AE50, 0x0062D190, 0x0062B8E0 / 0x0062BB70, 0x0062CBB0, 0x0040EFB0.

Worktree HEAD at hand-back 1e7af89edf; landed on 46ec71e054.
