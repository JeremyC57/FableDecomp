# Agent BEH66 (2026-12-08): the last tier-1 row (0x00EE9450, R57-2), then the BEH naming lines (worktree wt_BEH66)
Tools: BEH65's tools/ copied and repointed (agentBEH66 / wt_BEH66 / BEH66), unpatched; grade.sh's oracle tag BEH52_ -> BEH66_. Shared symeq / vtgate2 /
vtnortti / slotscreen from $S/w23/tools. No git. Every grade / compile / pk / link / land_check waits on $S/LANDING_IN_PROGRESS (tools/env.sh); one wait
happened (the DEF55 landing at ~01:30).

## Running count
| state | n | rows |
|---|---:|---|
| tier-1 landed-ready | 1 of 1 | nDC 00ee9450 CGlobal_DebugCycleThroughSpeechScript::Alloc (after uLS) |
| tier-1 held | 0 | |
| port landed-ready | 1 | uLS 00cdd2f0 CLevelScriptNoMasterBase ctor re-landed pick-any (R57-2) |
| naming lines landed-ready | 4 rows / 3 runs | uJB 008e3700 + 008e3720 (beh66), uMG 00900dc2 (beh66), uAF 00739db0 (beh65) |
| naming lines held | 1 built + 4 not built | uPS 0073fcb0 (built, held: inherited vtgate2 BAD); 007441a0 / 00743d40 / 00744130 (Hover chain); 0091e660 (+ the 0091e4b0 ExitPoint debt): HELD.tsv |
| not attempted | | 00743db0 (beh65 new row); PRIORITY beh64 (CanFire getters) .. beh60: context |

## Landing order (batch 1: R57-2 + the last tier-1 row)
1. uLS (land_scripted; 1 row 0x00CDD2F0, self unchanged; header overlay HEADERS/engine/CLevelScriptNoMasterBase.h (new add-only opt-in
   FABLE_RETAIL_CLEVELSCRIPTNOMASTERBASE_CTOR_INLINE, BEH57's draft; static assert already pinned at 18); no TABLE_CHANGES; DERIVED 4 slot lines (witness 00cdd2f0,
   each the target's own self); no relabel, no descriptive line; test unchanged (HEAD's)).
2. nDC (batch form; new row 0x00EE9450; NEWFILES.tsv; catalog line $S/batch/BEH66_nDC_oracle.tsv; headers: uLS's + engine/CGlobal_DebugCycleThroughSpeechScript.h (new add-only
   opt-in FABLE_RETAIL_CGLOBAL_DEBUGCYCLETHROUGHSPEECHSCRIPT_ALLOC); no TABLE_CHANGES; DERIVED 3 slot lines (witness 00ee9450)). RN66-1 / RN66-2 (RULINGS_NEEDED).
EXPECTED_MOVES_ALL: uLS none; nDC 1 (0x00EE91E0 None -> agree_pdb, the derived slot-2 Main line).
pk_all against main HEAD bindings: uLS EQ 1 / NEQ 0; nDC EQ 0 / NEQ 0 (post uLS: EQ 1 / NEQ 0). No NEQ copy anywhere, so no symeq question.

## Landing order (batch 2: PRIORITY beh66 / beh65 naming lines; independent of batch 1 and of each other)
3. uJB (land_scripted; 0x008E3700 respell + 0x008E3720 port, both thin rows `#include` of 0x008D7E60; TABLE_CHANGES 1 add (??1CModeJackOfBladesFlash -> 0x008E3720,
   witness 008e3700); relabel.tsv 1 (`scalar deleting destructor'); no header, no descriptive line; tests HEAD's).
4. uMG (land_scripted; 0x00900DC2 respell, thin row `#include` of 0x00900D9E; no table line; relabel.tsv 1).
5. uAF (land_scripted; 0x00739DB0 port + respell onto engine/CAnimFilterOfGroup.h (existing INLINE_CTOR branch), NF542 helper; no table line; relabel.tsv 1;
   T3_SETASIDE.tsv nf303 line 522, pulled for pre / land and restored unchanged).
EXPECTED_MOVES_ALL: uJB 1 (0x008E3700 agree_unverified -> agree_pdb), uMG 1 (0x00900DC2 rtti_identified -> agree_pdb), uAF none (0x00739DB0 stays split_fixable on the
two made-up binder lines of T3 nf303).
pk_all against main HEAD bindings: uJB 0x008E3700 EQ 12 / NEQ 0, 0x008E3720 EQ 11 / NEQ 0; uMG EQ 3 / NEQ 0; uAF EQ 2 / NEQ 0. Column 2: the one NEQ is
??_GCAnimFilterBase EQ_AMBIG (EQ 0x00834CD0, NEQ 0x00429A45) in uJB / uAF, symeq 2bac4ed7ec7e = the copy landed 0x008D7E60 / 0x0073FC10 already emit (NF532-4). Every pick-any copy of the
thin rows is the owner row's own TU text (symeq-identical to the landed owner object); uAF's 4 COMDATs are byte-and-reloc identical to landed 0x0073FC10's.

RULINGS_NEEDED RN66-3 (uAF T3 set-aside), RN66-4 (thin-row LNK2005 count), RN66-5 (uPS on inherited vtable debt). vtgate2: uJB / uAF only the ??_ECAnimFilterBase
note, uMG OK. s_unit_check: both units OK.

## Findings (batch 2)
- Thin rows (`#include` of the owner row, the uCG 0x0073FD80 form) give the Option S LNK2005 of the included strong owner (one FableWin compiland each: creature_modes.obj,
  ai_brain_tables.obj, tc_creature_mode_manager.obj). Census links in each run's logs/LINK_census.txt.
- STANDIN_LEAF WARN on a `??_G` thin row comes from the catalog label `scalar_deleting_destructor' (underscores); relabel.tsv fixes it. Graded with the relabelled
  oracle name: no WARN.
- 0x008E3720 was a landed row (BEH65 thought not) that defined ??0CModeJackOfBladesFlash strongly with a made-up body; uJB removes that (HEAD's object NEQ 2 -> 0).
- 0x0073FCB0 (uPS) is held only for the vtable its owner 0x0073FC10 emits (flat view; vtgate2 BAD at HEAD too).
- PDB sets checked: ??_GCAIStateGroup_MinionLeaveRegion is FableWin's own spelling; ??_GCModeJackOfBladesFlash / ??_GCModeCarryingPlateStand are Ego_d only;
  ??1CAnimFilterOfGroup FableWin only; ??_GCModeWalkInAllDirections Ego_r + FableWin.
- Header set (batch 2): no header edited.

## Findings (batch 1)
- R57-2 evidence (the queue line's "PDBs mark it inline" test): FableWin.pdb register_scripts.obj S_FRAMEPROC flags ??0CLevelScriptNoMasterBase `marked inline`
  (register_scripts.cpp's own LoadDataFromMarker / ConsolePlayCutscene / RegisterScripts: not; AUTH30's method), and /Od emits it right after its first user
  (CGlobal_WatchForHeroDeathScript's inline ctor, fablewin_obj_functions 5968 / 5969). Reading it needs the 4 KB repack (anniv/repack4k.py) then
  `llvm-pdbutil dump -symbols -modi=11` (18 MB text); the repacked PDB was deleted after.
- Form: the NF542 / 0x00873A10 pick-any form (in-class inline + anonymous-namespace `inline_depth(0)` placement-new helper). 27 bytes EQ, COMDAT selection 2.
- VC7.1 emits the inlined ctor chain (derived ctor, base ctor, both ??_G, base ??1) as pick-any COMDATs in every Alloc object here, even though Alloc expands them.
  So HEAD's strong 0x00CDD2F0 gave LNK2005 with 0x00CDD310 too (not only the 3 Allocs R57-2 named): 4 at HEAD, 0 after.
- Census: 15 landed sources name CLevelScriptNoMasterBase; the 8 nB1 Allocs and 0x00DA2490 define none of its symbols (nB1 derive from CScriptBase directly: DEBT).
- vtgate2 cannot find no-RTTI vftables; vtnortti (R56-1) is the gate. Both RETAIL_LONGER notes are followed by bound vftables (not failures).
- Header set: engine/CLevelScriptNoMasterBase.h and engine/CGlobal_DebugCycleThroughSpeechScript.h. Neither matches the BEH globs literally (CScript*/CQ_*/NScript*);
  they are NScript script headers, which BRIEF_DEF55 assigns to the BEH lane; BEH57 drafted both opt-ins. Not in DEF55's set; no DEF workspace overlay touches them.

## Main-HEAD drift
- At start of batch 1 the DEF55 landing (def55_cc / me / mi) changed self_symbols / reloc_bindings / descriptive_names / functions.tsv on main after wt_BEH66 was cut.
  None of the changed lines names CLevelScript*, CGlobal_DebugCycle*, CScriptBase or any address of batch 1; both headers and every batch-1 source are identical
  between wt_BEH66 and main HEAD.
- End of session: every row source, header, and the T3 nf303 line that batches 1 and 2 touch are identical between wt_BEH66 and main HEAD. The newest main landing is still
  def55_cc / me / mi, and no self_symbols line for a batch address changed.
