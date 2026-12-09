# run chkdel (agent DEF72, 2026-12-09): the two unreferenced boost::checked_delete copies 0x00566150 / 0x009C1E70 (self `@OnDie@4`, F-DEF71-1)

TABLE_CHANGES and HAND_TABLE_CHANGES are empty. No header, test or descriptive change. relabel.tsv: 2 lines. CATALOG_CHANGES: Module `_global` -> `boost` x2
(as the landed 0x00668ED0). 2 tracker moves. No T3 pull. Base wt_T1B2 at 0f5fed3ff6. Independent of every other DEF72 run.
Rows (rowchk 2026-12-09: UNMATCHED 0, B pools 0, acctB rows.txt 0, no T3 line, no claim line): 00566150 009c1e70.

| row | self old -> new | form |
|---|---|---|
| 0x00566150 | `@OnDie@4` -> `??$checked_delete@VLHHttp2@LHNetworkLib@@@boost@@YIXPAVLHHttp2@LHNetworkLib@@@Z` | row-local `boost::checked_delete` template (fastcall, as retail's /Gr) + explicit instantiation, on engine/LHHttp2.h (`FABLE_RETAIL_LHHTTP2`, `_DTOR`) |
| 0x009C1E70 | `@OnDie@4` -> `??$checked_delete@VCVsyncCallbackTimer@@@boost@@YIXPAVCVsyncCallbackTimer@@@Z` | same, on engine/CVsyncCallbackTimer.h (`FABLE_RETAIL_CVSYNCCALLBACKTIMER_DTOR`) |

## Evidence / inference
- Both names: FableWin.pdb S_PUB32 only (Ego_r and the Ego_d carved set do not hold these two instances) = ONE PDB, used as proven and to be noted as one.
- Neither function is referenced anywhere in retail (callers.py rel32 scan and absolute scan: 0), so T is INFERRED from the body: each is
  `if (x) { x->~T(); operator delete(x); }` whose destructor callee is the table-bound `??1LHHttp2@LHNetworkLib@@QAE@XZ` (0x008410D0, witness 00562e70)
  resp. `??1CVsyncCallbackTimer@@QAE@XZ` (0x009F7330, witness 009c01c0), and FableWin names exactly one checked_delete instance for each T.
- 0x009F7330 is bound under two spellings in the table (~CVsyncCallbackTimer and ~CDynamicTextureList) and has no self_symbols line (FLAGS F-DEF72-3);
  if the other spelling is the true one, 0x009C1E70's T follows it.
- Tests unchanged (self-contained models).

## Gates (evidence/)
- Non-strict: 2 x RELOCATION_MATCH PASS at head, new and after. Strict: head 2 x LEAF_MISMATCH(@OnDie@4); new and after 2 x RELOCATION_MATCH PASS.
- relsym 0 problems new and after (HEAD 2). pk (worktree; main + run): 1 NOADDR each (the pick-any `??_GLHHttp2@LHNetworkLib@@QAEPAXI@Z` /
  `??_GCVsyncCallbackTimer@@QAEPAXI@Z` the delete-expression emits; no table address), 0 NEQ.
- postsim 0 holds; purity genuine x2; passchk 0 bad; ppcheck 2 same; vtgate2 / vtmi OK; witness: 0 missing pairs, 0 other-spelling.
- land_check pre PASS, rest PASS (after the claim check). Tracker (main, fresh before): both standin -> agree_pdb.
