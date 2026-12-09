# agent DEF74 hand-back (2026-12-09, naming lane, account A)

Work dir: this directory. Base: wt_T1B2 at af5aa756af (main moved while I worked: glob1 was landed; later gates ran against that main). No git run; nothing written outside this directory.

## Runs (6, 28 rows), each handed back by message; all RELOCATION_MATCH + test PASS with allgates run
| run | rows | what | queue lines partial -> closed | state |
|---|---|---|---|---|
| glob1 | 0040bb30 009a60d0 00aa0090 00aa0fa0 00aa2110 00a9f540 00b01900 | GEnableTutorials, g_Head/TailPendingLoadedGlyphs, GFastCosTable (+ GFastArcCosTable in passing); 4 table deletes | 8888 11700 13882 14412 14413 | LANDED (batches/2026-12-09_landing_def74_glob1) |
| vscr | 0069e980 0048f50c 00499d90 009ead60 009e2330 009e22c0 009e20f0 009e1f50 009e2240 009e1e70 | VIRTUAL_SCREEN_WIDTH / HEIGHT, nine made-up spellings; 9 table deletes | 2461 2462 2551 2552 7426 7427 11712 11713 (+ free-text 2555) | LANDED (batches/2026-12-09_landing_def74_vscr) |
| sdef | 00ee2a80 | pGlobalScriptDef onto CDefPointer<const CScriptDef>; 1 delete | 3273 8893 10421 10533 12251 12351 13179 | LANDED (batches/2026-12-09_landing_def74_sdef) |
| tin | 00756d00 | CPersistTraitsSLONG::TransferIn / TransferOut callee names; 1 delete | none (address 009e2590 -> agree_pdb; lines 671 5192 5213 7484 stay partial, F-DEF74-3) | LANDED (batches/2026-12-09_landing_def74_tin) |
| arccos | 00a22590 00a9eb90 00aa3c50 00aa3390 00aa3560 00b05620 | GFastArcCosTable; no table change | none (hygiene; relsym 6 -> 0) | LANDED (batches/2026-12-09_landing_def74_arccos) |
| smem | 0088fba0 0088fbb0 00a69830 | CTCAIScratchpad::CountBetMoneyDown, CTextureManager::ReuseBusyTextures through existing header opt-ins; 3 deletes | 7433 11524 | land-ready, handed back, not yet in main |
No run changes a header, a test, the catalog, descriptive_names or a self symbol; no new macro; HAND_TABLE_CHANGES and T3_PULL are empty everywhere. Landing order: any (no shared row or table line). runs/EXPECTED_MOVES_ALL.tsv: 10 moves. 22 queue lines go partial -> closed (evidence/QUEUE_STATUS_diff.txt in each run).

## Not started
- Brief scope 2 except its third item (0x009F0240 / 0x009F02C0 GetSectionDesc spellings, 0x009F0E30 / 0x009F0D90 are not started; T3 nf303 0x009F7250 is proven stale, F-DEF74-10), scope 3 (0x0070A570 full re-port), scope 4 (CTCFineDialogue header, 0x0093D580).
- Queue: everything else. tools/qcand.py rebuilds the ranked list after `python3 tools/trk.py x/trk_before` (8 s; I deleted the 51 MB baseline) (open T1 / T2 queue lines, wrong binders, T3 / UNMATCHED / B-pool blocks): 470 addresses, 65 without a block at the start of this session.

## Held / blocked (HELD.tsv)
00b03ca0 (T3 pickany debt line), GPEnvironmentDef (a B row among the binders), GPSubPrimitiveRenderer (T3 nf300 unit rows), and the same-TU strong-copy lines 005955ab / 00582027 / 0066bc10 / 007e7450 (T3). Two unstarted cheap candidates are listed there too: 00859a20 FinishAction (six lines) and 005d94b0 CacheDef (three lines).

## Inferred, not proven
- smem: that retail reads ReuseBusyTextures through the FableWin-only accessor GetReuseBusyTextures (one PDB; same bytes either way).
- sdef: nothing in the name; the row-local CScriptDef stays a partial model.
- tin F-DEF74-3: the cause of the lines staying partial (bare Leaf line) is a guess.
- Every census in these runs is a grep of identifier / declaration forms over rebuild/src + rebuild/include (worktree and main), not a compile census. It is sound for distinctive made-up identifiers; it would miss a row that reaches the old spelling through a macro or a differently named declaration (none known).
- Checked: tools/bchk.sh positive control `00b53f60 Bclaim=1`; no B claim line (worktree or main) names any of the 28 rows; no $S/w23/agentNF215 dir exists (F-DEF74-5). Line 11699 was already `closed` before my runs (F-DEF74-11).
- "A row" means: no B claim line, not in a hand3c / acctB / landB batch rows.txt, no account-B text in the source (tools/bchk.sh) plus rowchk. That is my reading of "A rows only".

## Next candidates, screened but not started (from qcand, cheapest first)
- NEngineInternal globals: 0x01436E58 GPPrimitiveOcclusionManager (rows 00babf70 00b9a4a0 00b91140 class-typed; 00b92450 00b936e0 through a derived `...Methods` struct: declare the real pointer and static_cast; lines 2375 / 7126); 0x01436E1C GPDisplayManager (00bea110 00b2cb40 00b5af80 00b54e30 class-typed; 00b5a160 00b99d90 00b86a10 stand-in types; line 8889); 0x01436E8C GPEngineWorldMap (00b77e20 00b63010 +; lines 9903 / 12521). Form: `namespace NEngineInternal { extern T* GPx; }`.
- 0x009E2560 TransferOut family (DEBT D-DEF74-2). Rows by grep: TransferOutLong: 00755a30 007ad7d0 005cc6c0 004aa410 004b8680 00685860 0057f78f 006d3880 006c78f0 006c7960 005d8185 0040f970 0040fa20 0040e910 00405a10 0040fba0 00614080 00614290 004cbd30 004cbe00; TransferOut_009e2560: 007b41a0 00eb6730 00eb68e0 004aa340 00e9e400 0077fdc0 00e38f60 00f2d660 00cdcc00 00cdcdb0 00cdcf60; others: 0057f95e 006859f0 00463334 00475026 0047550f; self 009e2560.
- Not cheap although one binder: 0x0049C6F0 / 0x0049C700 (binder 007fdb10 is a stand-in class + stand-in self), 0x013D2880 GEnableSIMD (old name lives in shared headers NVectorMath.h / CMatrix4x4AlignedSSE.h: a rename there is not add-only), 0x01375550 ConstantFPS and 0x0143E8F8 pDSTGame (old identifiers in 144 / 198 sources).

## Things a later agent should know
- A plain data respell run costs about 5 minutes: mkrun.sh, sed, grade_run2.sh (1 min), mktab3.py (new: exact-symbol table lines with a census note), mkres.py, allgates.sh (3.5 min), qstat.sh (new: QUEUE_STATUS diff + EXPECTED_MOVES), mkreadme.py (new: README from the run files + NOTES_FRAGMENT.md), censusg.py / pdbn.sh (new evidence writers), bchk.sh (new B check).
- The witness stage shows stand-in data spellings that have no table line as `('missing','other_spelling','data')` and relsym counts them as problems: fix them in the same run (glob1's g_ArcCosTable).
- mkrun.sh waits on $S/LANDING_IN_PROGRESS; the worktree does not move when main does, so never rework a row that already landed from this worktree (0069e980 for RN74-1).
- allgates.sh rebuilds x/trkm_before each time; do not run two allgates at once.
