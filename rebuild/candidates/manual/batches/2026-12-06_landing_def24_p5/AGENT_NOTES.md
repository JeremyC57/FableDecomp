# Agent DEF24 (2026-12-06): the def lane after DEF23 (worktree wt_DEF24, HEAD eea6211a71)

## Status
| hand-back | rows | state |
|---|---|---|
| runs/p5 | scope 1 (0x0053A0A1) + campaign run 5: the five public-`2V` emitters of 0x013B8A98 (0x0053A0A1, 0x0053B321, 0x00549440, 0x00555CF0, 0x0041E6D3) now emit the protected `1V` (FABLE_RETAIL_PASS22_SLIDER_PROCESS_EVENT; non-members via CList::GetPreviousSelected()); bytes unchanged; TABLE_CHANGES deletes the `2V` line; relabel 0x00555CF0 vfunc_1 -> ProcessEvent; one unit | **READY on ruling** (RULINGS_NEEDED line 2: 0x00555CF0 / 0x0041E6D3 stay strict HEADER_POLICY as at HEAD; fallback in the run README) |
| runs/pe | scope 1 (0x0053673B, campaign run 3): CList::ProcessEvent row-local model (made-up `g_ComponentList`, self `EEventType`) ported onto NUISystem_CList.h / CManager.h / CUIDef.h / CDefPointer.h; header opt-in FABLE_RETAIL_CMANAGER_GETRESTORING; TABLE_CHANGES delete; SELF_SYMBOLS | **READY** (strict RM PASS 68 / 68) |
| runs/lc | scope 3: 0x0043F230 `_List_base<CIntelligentPointer<const CThing>>::clear` self + 0x0043FCD0 (the made-up binder's row = the same list's STLport ~_List_base); TABLE_CHANGES delete; SELF_SYMBOLS x2; relabel x2 | **READY** (strict RM PASS x2) |
| runs/rm | scope 3: 0x0067CF40's `??4CReactionMatchList` binder: 0x0067CE50's made-up list struct -> shared std::list<CReactionMatch*> (operator= declared only); TABLE_CHANGES delete | **READY on ruling** (RULINGS_NEEDED line 2: bytes unchanged; strict HEADER_POLICY as at HEAD) |
| runs/vd | scope 4: the Ego_d PViewportListeningToMouse static is NUISystem_CScrollingViewport.h's default path (made-up extern removed); header only | **READY on ruling** (RULINGS_NEEDED line 1: object proof in place of hdrcheck2 =same; no rows, land_check not run) |
| held | 0x00531BA0, campaign run 3 rest / run 4 / run 5 rest, 0x0062A180 and the CWorld rows | HELD.tsv (not attempted: context) |

## Landing order
p5, pe, lc, rm, vd; all independent (no shared row, header or table line; p5 and pe both touch 0x013B8A98 lines but different ones).
EXPECTED_MOVES measured cumulatively in that order with gen/trkruns.sh (tables incl. relabel / SELF_SYMBOLS / TABLE_CHANGES AND the run
sources swapped in): p5 none; pe 0x0053673B agree_unverified -> agree_pdb; lc 0x0043F230 split_unknown -> agree_std, 0x0043FCD0 standin ->
agree_std; rm 0x0067CF40 split_fixable -> agree_pdb; vd none. relsym 0 problems for pe / lc / rm (p5 identical to HEAD). One derived line
to expect: rm's `??4?$list@PAVCReactionMatch@@...` -> 0x0067CF40 (witness 0x0067CE50), the self spelling (move unchanged). Measured at
eea6211a71; BEH29 landed on main meanwhile: every run's orig/ and every header I diff are identical in the worktree and main, and ppcheck
reruns against main's headers are all `same`. Not done: a post-land sandbox regrade of the runs together.

## T3 lines ported
None (land_check pre stops only at the claim line for p5 / pe / lc / rm; land_check_rest reports no T3 line, live lock or open claim).

## Headers
Both are NUISystem headers (my set since DEF22); neither is in BRIEF_BEH29.md's set.
- engine/NUISystem_CManager.h (runs/pe): add-only opt-in FABLE_RETAIL_CMANAGER_GETRESTORING = `public: bool GetRestoring() { return Restoring; }`
  (FableWin ?GetRestoring@CManager@NUISystem@@QAE_NXZ, one PDB set; inline in retail). hdrcheck2 default=same and every pre-existing macro
  =same (the only DIFF is the new macro); 324 landed includers preprocess identically. No static assert in the header.
- engine/NUISystem_CScrollingViewport.h (runs/vd): default path changed by design (see runs/vd/README.md and the ruling line).

## Findings
- **0x013B8A98 `2V` was exactly five rows** (compiled census of 179 landed sources, evidence/CENSUS_8A98.txt): the PASS22 opt-in alone moves a
  CList member to `1V`; a non-member reads CList::GetPreviousSelected() (inline FableWin getter) with identical bytes. Spellings left after
  p5 + pe: g_frontEndNodeList (0x0047E07F), g_ListRegistry x3 (0x00536A30 + 0x0053B7F0 share one line, 0x0053852B, 0x00587A41),
  g_PendingList (0x0053D200), MenuStack_013b8a98 (0x0053DDD0), g_BoastList (0x0056BE00), g_QuickAccessList (0x00625ED0).
- **0x0053673B ported on the first compile** with the 0x005367F3 TU form; the only header need was CManager::GetRestoring (Restoring +0xA4 is
  protected). Retail has three unreferenced `mov al,[ecx+0A4h] ; ret` bodies (0x00415B00, 0x00535D1F, 0x00B9CDC0); none claimed.
- **0x0043FCD0 was a mislabelled STLport destructor** (`call clear ; if (node) free(node)`): the explicit instantiation of ~_List_base with
  FABLE_RETAIL_STLP_LIST_CLEAR_OUTOFLINE reproduces it (11 / 11); 0x0043F230 is the 0x004855A3 form for the CIntelligentPointer list (29 / 29).
- **A made-up row-local container struct whose only role is an out-of-line call** (0x0067CE50's CReactionMatchList) is replaced by the shared
  STLport container with that member declared only (here FABLE_RETAIL_STLP_LIST_ASSIGN_POPBACK_DECL); bytes unchanged.
- **Header default-path changes** cannot pass hdrcheck2 =same; gen/objinc.sh compiles every includer with and without the overlay; compare
  disassembly (normalize `$L` label numbers: the counter shifts with declarations), nm, and non-debug section bytes (.debug$S holds the path).
- tracker: relabel.tsv columns are address / module (class) / short name; a full `Class::Name` in column 2 doubles the name.
- 0x00555CF0 keeps a row-local Observer base whose made-up binder `?ProcessEvent@Observer@NUISystem@@UAEXH@Z` -> 0x0052E830 forces the self's
  `int` parameter (PDB: EEvent); NAME_FIXES.tsv.

## Gate notes for the coordinator
- p5: 0x00555CF0 / 0x0041E6D3 strict HEADER_POLICY at HEAD and new (pre-existing row-local types); non-strict RM PASS both; pk identical NEQ
  sets; vtgate2 on 0x0041E6D3 GATE2 BAD (??_7CAnimFilterNoGroup / CSurface) identical at HEAD (evidence/VTGATE2_0041e6d3_*.txt).
- rm: 0x0067CE50 strict HEADER_POLICY at HEAD and new; its // Leaf: line was the prefix `??4COpinionReactionManagerDef`, now the full self.
- pe / lc / rm emit NOADDR pick-any COMDATs only (GetRestoring, deallocate, ~allocator, ~_STLP_alloc_proxy); pk 0 NEQ.

## Process disclosures
- My first cl1.sh call for 0x0053673B used relative paths: cl1.sh cds into the worktree, so cl looked for a missing source and spun at 100%
  CPU. I killed my own PIDs (5688 cl.exe, 5687 / 5686 python and timeout) by PID; nothing was written under the worktree (checked: no $W/x).
  All later calls used absolute paths. My first 0x0067CE50 compile was started while BEH29's landing held the flag and was moved to the
  background; after the flag cleared I started a second compile of the same source into the same directory, so both ran (identical input).
- Native g++ smoke runs of the new tests wrote binaries to the session scratchpad (outside $A); deleted.
- runs/p5 was graded while the GetRestoring overlay was already in $A/HEADERS: harmless (macro undefined in p5's rows; default=same).
- No git; land_check ran with the real git (shim off PATH); the shim was on PATH only for naming_status (trk.py). Every grade / compile /
  land_check waited on LANDING_IN_PROGRESS. Wrote only under $A.
