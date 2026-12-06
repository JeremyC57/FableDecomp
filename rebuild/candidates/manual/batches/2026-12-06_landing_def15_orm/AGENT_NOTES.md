# Agent DEF15 (2026-12-06): the def lane after DEF14 (worktree $S/w23/wt_DEF15, HEAD 619989759f)

## Status
| hand-back | rows | state |
|---|---|---|
| runs/orm | 0x00679740 COpinionReactionManagerDef::Transfer PORT (T3 nf311 binder, PRIORITY def16) + owners 0x0045DEE9 / 0x004ECD36 re-authored pick-any + TABLE_CHANGES delete x13 | READY with RULINGS 1-3: RM PASS strict x3 (owners with the full leaf), pk 0 NEQ x3, symeq owners = HEAD, link test 0 LNK2005, vtgate 0 vftables, ppcheck same x3, relsym 3 UNDEF (all intended), tracker = EXPECTED_MOVES (10), land_check pre PASS after the claim check |

3 run rows, 0 new rows. Not run: HELD.tsv (0x0062CBB0 decoded, 0x0062A180, the def7 / def8 campaign plan, the R1 follow-up). No header edited (none of
BEH19's set touched). T3: runs/orm is the nf311 binder port (T3_PORT_QUEUE lines 1114-1120 name 0x00679740 as the binder of 0x0045DF5E, 0x004ECDAC,
0x0045DF1E, 0x004ECD6B, 0x0067B8B0, 0x0067B930, 0x0067B9B0): after it six of the seven are agree_pdb; 0x004ECD6B's line stays open on its own row
(self `WriteState_004ecd6b`, NAME_FIXES 6). land_check does not hold the run (the lines name the callees, not 0x00679740). I ran no git command and wrote
only under $A.

**Landing order:** runs/orm as one unit (the three rows in one commit: 0x00679740 with the HEAD owners fails to link, LNK2005 x2), TABLE_CHANGES deletes
with it, then close T3 nf311 lines 1114-1116 and 1118-1120 (1117, 0x004ECD6B, waits for NAME_FIXES 6).

## Findings / recipes
- **A strong explicit specialization owner blocks any shared-header includer** of the same instance (LNK2005, GOTCHAS nf135). 0x0045DEE9 / 0x004ECD36 were
  `template<> void CPersistContext::TransferMap<V,K>(...)` (COMDAT NoDuplicates). An explicit instantiation of the shared body
  (`template void CPersistContext::TransferMap<V,K>(...);`) gives the same bytes as a pick-any COMDAT (symeq = HEAD). The other landed TransferMap owners
  in that form (`grep -l 'template <> void CPersistContext::TransferMap'`, e.g. 0x0046FA22, 0x0045EBFD) will need the same before any includer instantiates them.
- **Trailing `#pragma optimize("s", on)` fixes the pick-any copies of an /O2 includer.** VC7.1 builds template instances in the mode at the END of the TU
  (GOTCHAS 2026-11-24): the inlined copies keep /O2 (`sub eax,2`), the emitted COMDATs get the owners' /Os body (`dec eax ; dec eax`, 53 B) instead of a
  new 56 B /O2 variant (pk NEQ). No per-type specialization needed when the shared body is the owner's.
- **TLC one-argument persist spellings:** `??$Transfer@<T>@CPersistContext@@QAEXAA<T>@Z` (81 landed rows) reads agree_unverified in the tracker when self
  and binder agree (0x0046F8DA), so binding it is right even with no PDB record (the PDBs carry only the named `QAEXPBDAA` forms).
- 0x0067D6B0 reads agree_std (not agree_pdb) after the port: its one-argument std::vector spelling is the TLC form; DEF14 NAME_FIXES 1 is closed.
- gen/ = DEF14's set retargeted (agentDEF15, wt_DEF15, DEF15 claim). Tracker: trk/base v trk/r1 (rows substituted + reloc_bindings less 13 deletes plus the
  9 new leaf-relocation pairs, runs/orm/evidence/NEW_BINDINGS.tsv).
- Measured: 26 landed rows define a TransferMap instance as a strong `template <> void CPersistContext::TransferMap` specialization (0x0046FA22,
  0x0045EBFD, ...); each blocks a future shared-header includer of the same instance until re-authored as runs/orm's owners are.
- pk of 0x00679740 (evidence/pk_new_00679740.tsv): the two owner instances EQ at 0x0045DEE9 / 0x004ECD36 (53 B); the other three instances
  (<EOpinionAttitudeType|EOpinionTargetingConditionType|float, EOpinionReactionType>) NOADDR pick-any 53 B (no retail address bound), leafref n.
- EXPECTED_MOVES uses DEF14's basis (deletes only: 12 moves). The alternate basis (plus the 9 new binder lines) differs only for 0x0067C020 / C110 / C200
  (split_fixable instead of agree_std) and 0x0067BFB0 / B820 (split_unknown instead of standin): evidence/TRACKER_MOVES_with_new_bindings.txt.

## Plan: 0x013B8A98 / 0x013B8AAC (PRIORITY def7 / def8), more than one run (not started)
Target spellings (NAME_FIXES_QUEUE 13898 / 13904): 0x013B8A98 `?GPreviousSelected@CList@NUISystem@@1V?$list@PAVCList@NUISystem@@V?$allocator@...@std@@@std@@A`
(Ego_d protected static; FableWin accessor GetPreviousSelected; engine/NUISystem_CList.h FABLE_RETAIL_PASS22_SLIDER_PROCESS_EVENT); 0x013B8AAC
`?PViewportListeningToMouse@CScrollingViewport@NUISystem@@1PAV12@A` (Ego_d, one PDB set; engine/NUISystem_CScrollingViewport.h).
reloc_bindings today: 0x013B8A98 binds 12 spellings (witnesses 0x0041DA2D g_ActiveListHead, 0x0047E07F g_frontEndNodeList, 0x00536A30 / 0x0053852B /
0x00587A41 g_ListRegistry x3 forms, 0x0053673B g_ComponentList, 0x0053A0A1 the public 2V, 0x0056BE00 g_BoastList, 0x00625ED0 g_QuickAccessList,
0x0053D200 g_PendingList, 0x0053DDD0 MenuStack_013b8a98, 0x0054AC90 the target 1V); 0x013B8AAC binds g_pActiveScrollingViewport (witness 0x0041DA2D).
Source census by token (rebuild/src/compiled): g_frontEndNodeList 4 (0x0047E07F, 0x0059C8AE, 0x00621720, 0x00621C80), g_ListRegistry 4 (0x00536A30,
0x0053852B, 0x0053B7F0, 0x00587A41), g_ComponentList 2 (0x0053673B, 0x005367F3), g_ActiveListHead / g_BoastList / g_QuickAccessList / g_PendingList /
MenuStack 1 each (0x0041DA2D, 0x0056BE00, 0x00625ED0, 0x0053D200, 0x0053DDD0), GPreviousSelected 29 files (1V or 2V or comment only: compile each and
read its relocation to split them), g_pActiveScrollingViewport 4 (0x0041DA2D, 0x0053E950, 0x0053EBF0, 0x0053FC30).
Proposed runs (each: port onto the shared NUISystem header, objdump the relocation, symeq census of every landed emitter, TABLE_CHANGES delete of the
spelling once its last emitter moves): (1) census only: compile the 29 GPreviousSelected files + the 14 token files, table of emitted spelling per row;
(2) def8 run: 0x0041DA2D, 0x0053E950, 0x0053EBF0, 0x0053FC30 onto NUISystem_CScrollingViewport.h (0x0041DA2D also carries g_ActiveListHead: do its
def7 spelling in the same row); (3) the list-registry run: 0x00536A30, 0x0053852B, 0x0053B7F0, 0x00587A41, 0x0053673B, 0x005367F3, 0x0053D200,
0x0053DDD0 (first verify each really touches the CList::GPreviousSelected list, not a different list at a neighbouring address); (4) the front-end
run: 0x0047E07F, 0x0059C8AE, 0x00621720, 0x00621C80 (DEF2 run previousselected held; 0x0059C8AE landed with 2V); (5) the 2V emitters from the census
(0x005E41E0, 0x0053A0A1, ...) plus 0x0056BE00 / 0x00625ED0.
